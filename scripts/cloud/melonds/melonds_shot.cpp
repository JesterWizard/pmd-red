// melonds_shot: headless melonDS driver for scripted screenshots / RAM dumps.
//
// Usage: melonds_shot [options] ROM.nds [SCRIPT]
//   SCRIPT is a file of commands (one per line); '-' or omitted = stdin.
//   Options:
//     --sav FILE      load/save the cartridge save from/to FILE (default: none,
//                     the game starts with a blank save and nothing is written)
//     --nojit         use the interpreter instead of the JIT
//     --loadstate F   load savestate F right after boot
//     -v              print melonDS core log messages to stderr
//   See README.md for the command list.

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdarg>
#include <cctype>
#include <string>
#include <vector>
#include <memory>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <chrono>
#include <fstream>
#include <iostream>
#include <sstream>
#include <filesystem>

#include <png.h>

#include "NDS.h"
#include "NDSCart.h"
#include "GPU.h"
#include "GPU_Soft.h"
#include "Savestate.h"
#include "Platform.h"
#include "Args.h"
#include "SPI_Firmware.h"

using namespace melonDS;

static bool g_verbose = false;
static std::string g_savPath;

// ---------------------------------------------------------------------------
// Platform implementation
// ---------------------------------------------------------------------------
namespace melonDS::Platform
{

void SignalStop(StopReason, void*) {}

std::string GetLocalFilePath(const std::string& filename) { return filename; }

static std::string ModeString(FileMode mode, bool exists)
{
    std::string s;
    if (mode & FileMode::Append) s = "a";
    else if (!(mode & FileMode::Write)) s = "r";
    else if (mode & FileMode::NoCreate) s = "r";
    else if ((mode & FileMode::Preserve) && exists) s = "r";
    else s = "w";
    if ((mode & FileMode::ReadWrite) == FileMode::ReadWrite) s += '+';
    if (!(mode & FileMode::Text)) s += 'b';
    return s;
}

FileHandle* OpenFile(const std::string& path, FileMode mode)
{
    if ((mode & (FileMode::ReadWrite | FileMode::Append)) == FileMode::None) return nullptr;
    bool exists = std::filesystem::exists(path);
    if ((mode & FileMode::NoCreate) && !exists) return nullptr;
    FILE* f = fopen(path.c_str(), ModeString(mode, exists).c_str());
    return reinterpret_cast<FileHandle*>(f);
}
FileHandle* OpenLocalFile(const std::string& path, FileMode mode) { return OpenFile(path, mode); }
bool FileExists(const std::string& name) { return std::filesystem::exists(name); }
bool LocalFileExists(const std::string& name) { return FileExists(name); }
bool CheckFileWritable(const std::string& filepath)
{
    FILE* f = fopen(filepath.c_str(), "ab");
    if (!f) return false;
    fclose(f);
    return true;
}
bool CheckLocalFileWritable(const std::string& filepath) { return CheckFileWritable(filepath); }
bool CloseFile(FileHandle* file) { return fclose((FILE*)file) == 0; }
bool IsEndOfFile(FileHandle* file) { return feof((FILE*)file) != 0; }
bool FileReadLine(char* str, int count, FileHandle* file) { return fgets(str, count, (FILE*)file) != nullptr; }
u64 FilePosition(FileHandle* file) { return (u64)ftell((FILE*)file); }
bool FileSeek(FileHandle* file, s64 offset, FileSeekOrigin origin)
{
    int o = origin == FileSeekOrigin::Start ? SEEK_SET : origin == FileSeekOrigin::Current ? SEEK_CUR : SEEK_END;
    return fseek((FILE*)file, offset, o) == 0;
}
void FileRewind(FileHandle* file) { rewind((FILE*)file); }
u64 FileRead(void* data, u64 size, u64 count, FileHandle* file) { return fread(data, size, count, (FILE*)file); }
bool FileFlush(FileHandle* file) { return fflush((FILE*)file) == 0; }
u64 FileWrite(const void* data, u64 size, u64 count, FileHandle* file) { return fwrite(data, size, count, (FILE*)file); }
u64 FileWriteFormatted(FileHandle* file, const char* fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    u64 r = vfprintf((FILE*)file, fmt, args);
    va_end(args);
    return r;
}
u64 FileLength(FileHandle* file)
{
    FILE* f = (FILE*)file;
    long pos = ftell(f);
    fseek(f, 0, SEEK_END);
    long len = ftell(f);
    fseek(f, pos, SEEK_SET);
    return (u64)len;
}

void Log(LogLevel level, const char* fmt, ...)
{
    if (!g_verbose && level < LogLevel::Error) return;
    va_list args;
    va_start(args, fmt);
    vfprintf(stderr, fmt, args);
    va_end(args);
}

struct Thread { std::thread t; };
Thread* Thread_Create(std::function<void()> func) { auto* t = new Thread; t->t = std::thread(func); return t; }
void Thread_Free(Thread* thread) { if (thread->t.joinable()) thread->t.detach(); delete thread; }
void Thread_Wait(Thread* thread) { if (thread->t.joinable()) thread->t.join(); }

struct Semaphore { std::mutex m; std::condition_variable cv; int count = 0; };
Semaphore* Semaphore_Create() { return new Semaphore; }
void Semaphore_Free(Semaphore* s) { delete s; }
void Semaphore_Reset(Semaphore* s) { std::lock_guard<std::mutex> l(s->m); s->count = 0; }
void Semaphore_Wait(Semaphore* s)
{
    std::unique_lock<std::mutex> l(s->m);
    s->cv.wait(l, [s] { return s->count > 0; });
    s->count--;
}
bool Semaphore_TryWait(Semaphore* s, int timeout_ms)
{
    std::unique_lock<std::mutex> l(s->m);
    if (timeout_ms == 0)
    {
        if (s->count <= 0) return false;
        s->count--;
        return true;
    }
    if (!s->cv.wait_for(l, std::chrono::milliseconds(timeout_ms), [s] { return s->count > 0; })) return false;
    s->count--;
    return true;
}
void Semaphore_Post(Semaphore* s, int count)
{
    { std::lock_guard<std::mutex> l(s->m); s->count += count; }
    s->cv.notify_all();
}

struct Mutex { std::mutex m; };
Mutex* Mutex_Create() { return new Mutex; }
void Mutex_Free(Mutex* m) { delete m; }
void Mutex_Lock(Mutex* m) { m->m.lock(); }
void Mutex_Unlock(Mutex* m) { m->m.unlock(); }
bool Mutex_TryLock(Mutex* m) { return m->m.try_lock(); }

void Sleep(u64 usecs) { std::this_thread::sleep_for(std::chrono::microseconds(usecs)); }
u64 GetMSCount()
{
    return std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch()).count();
}
u64 GetUSCount()
{
    return std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now().time_since_epoch()).count();
}

void WriteNDSSave(const u8* savedata, u32 savelen, u32 writeoffset, u32 writelen, void*)
{
    if (g_savPath.empty()) return;
    FILE* f = fopen(g_savPath.c_str(), "wb");
    if (!f) return;
    fwrite(savedata, 1, savelen, f);
    fclose(f);
}
void WriteGBASave(const u8*, u32, u32, u32, void*) {}
void WriteFirmware(const Firmware&, u32, u32, void*) {}
void WriteDateTime(int, int, int, int, int, int, void*) {}

void MP_Begin(void*) {}
void MP_End(void*) {}
int MP_SendPacket(u8*, int len, u64, void*) { return len; }
int MP_RecvPacket(u8*, u64*, void*) { return 0; }
int MP_SendCmd(u8*, int len, u64, void*) { return len; }
int MP_SendReply(u8*, int len, u64, u16, void*) { return len; }
int MP_SendAck(u8*, int len, u64, void*) { return len; }
int MP_RecvHostPacket(u8*, u64*, void*) { return 0; }
u16 MP_RecvReplies(u8*, u64, u16, void*) { return 0; }

int Net_SendPacket(u8*, int len, void*) { return len; }
int Net_RecvPacket(u8*, void*) { return 0; }

void Camera_Start(int, void*) {}
void Camera_Stop(int, void*) {}
void Camera_CaptureFrame(int, u32* frame, int width, int height, bool, void*)
{
    memset(frame, 0, (size_t)width * height * 2);
}

void Mic_Start(void*) {}
void Mic_Stop(void*) {}
int Mic_ReadInput(s16* data, int maxlength, void*) { memset(data, 0, maxlength * sizeof(s16)); return maxlength; }

AACDecoder* AAC_Init() { return nullptr; }
void AAC_DeInit(AACDecoder*) {}
bool AAC_Configure(AACDecoder*, int, int) { return false; }
bool AAC_DecodeFrame(AACDecoder*, const void*, int, void* output, int outputlen) { memset(output, 0, outputlen); return false; }

bool Addon_KeyDown(KeyType, void*) { return false; }
void Addon_RumbleStart(u32, void*) {}
void Addon_RumbleStop(void*) {}
float Addon_MotionQuery(MotionQueryType type, void*)
{
    return type == MotionAccelerationZ ? 9.80665f : 0.0f;
}

DynamicLibrary* DynamicLibrary_Load(const char*) { return nullptr; }
void DynamicLibrary_Unload(DynamicLibrary*) {}
void* DynamicLibrary_LoadFunction(DynamicLibrary*, const char*) { return nullptr; }

} // namespace melonDS::Platform

// ---------------------------------------------------------------------------
// Driver
// ---------------------------------------------------------------------------

static std::unique_ptr<NDS> nds;
static u64 g_frame = 0;          // frames run since boot (restored by loadstate)
static u32 g_held = 0;           // sticky keys from 'hold'
static int g_everyK = 0;
static std::string g_everyPrefix;
static bool g_touching = false;
static int g_touchX = 0, g_touchY = 0;

static bool ReadFile(const std::string& path, std::vector<u8>& out)
{
    FILE* f = fopen(path.c_str(), "rb");
    if (!f) return false;
    fseek(f, 0, SEEK_END);
    long len = ftell(f);
    fseek(f, 0, SEEK_SET);
    out.resize(len);
    bool ok = fread(out.data(), 1, len, f) == (size_t)len;
    fclose(f);
    return ok;
}

static bool WritePNG(const std::string& path, const u32* pixels, int w, int h)
{
    FILE* f = fopen(path.c_str(), "wb");
    if (!f) return false;
    png_structp png = png_create_write_struct(PNG_LIBPNG_VER_STRING, nullptr, nullptr, nullptr);
    png_infop info = png_create_info_struct(png);
    if (setjmp(png_jmpbuf(png))) { png_destroy_write_struct(&png, &info); fclose(f); return false; }
    png_init_io(png, f);
    png_set_IHDR(png, info, w, h, 8, PNG_COLOR_TYPE_RGBA, PNG_INTERLACE_NONE,
                 PNG_COMPRESSION_TYPE_DEFAULT, PNG_FILTER_TYPE_DEFAULT);
    png_set_compression_level(png, 3);
    png_write_info(png, info);
    std::vector<u8> row(w * 4);
    for (int y = 0; y < h; y++)
    {
        for (int x = 0; x < w; x++)
        {
            u32 p = pixels[y * w + x]; // 0xAARRGGBB, components are 6-bit << 2
            u8 r = (p >> 16) & 0xFF, g = (p >> 8) & 0xFF, b = p & 0xFF;
            row[x*4+0] = r | (r >> 6);
            row[x*4+1] = g | (g >> 6);
            row[x*4+2] = b | (b >> 6);
            row[x*4+3] = 0xFF;
        }
        png_write_row(png, row.data());
    }
    png_write_end(png, nullptr);
    png_destroy_write_struct(&png, &info);
    fclose(f);
    return true;
}

// which: 0 = both stacked, 1 = top, 2 = bottom
static bool Shot(const std::string& path, int which)
{
    void* top = nullptr; void* bot = nullptr;
    if (!nds->GPU.GetFramebuffers(&top, &bot) || !top || !bot) return false;
    bool ok;
    if (which == 0)
    {
        std::vector<u32> buf(256 * 384);
        memcpy(buf.data(), top, 256 * 192 * 4);
        memcpy(buf.data() + 256 * 192, bot, 256 * 192 * 4);
        ok = WritePNG(path, buf.data(), 256, 384);
    }
    else ok = WritePNG(path, (const u32*)(which == 1 ? top : bot), 256, 192);
    printf("shot %s frame=%llu%s\n", path.c_str(), (unsigned long long)g_frame, ok ? "" : " FAILED");
    fflush(stdout);
    return ok;
}

// key bits (DS KEYINPUT order, plus X/Y as bits 10/11)
static u32 ParseKeys(const std::string& s)
{
    static const char* names[] = {"A","B","SELECT","START","RIGHT","LEFT","UP","DOWN","R","L","X","Y"};
    u32 mask = 0;
    std::stringstream ss(s);
    std::string tok;
    while (std::getline(ss, tok, '+'))
    {
        for (auto& c : tok) c = toupper(c);
        if (tok.empty() || tok == "NONE") continue;
        bool found = false;
        for (int i = 0; i < 12; i++)
            if (tok == names[i]) { mask |= 1u << i; found = true; }
        if (!found) { fprintf(stderr, "unknown key '%s'\n", tok.c_str()); exit(2); }
    }
    return mask;
}

// Run one frame with the given pressed keys (sticky 'hold' keys added).
static void Step(u32 keys)
{
    nds->SetKeyMask(~(keys | g_held) & 0xFFF);
    if (g_touching) nds->TouchScreen(g_touchX, g_touchY);
    else nds->ReleaseScreen();
    nds->RunFrame();
    g_frame++;
    if (g_everyK > 0 && (g_frame % g_everyK) == 0)
    {
        char name[1024];
        snprintf(name, sizeof(name), "%s_%06llu.png", g_everyPrefix.c_str(), (unsigned long long)g_frame);
        Shot(name, 0);
    }
}

static void Run(u32 keys, long n) { for (long i = 0; i < n; i++) Step(keys); }

static bool SaveState(const std::string& path)
{
    Savestate st;
    if (st.Error) return false;
    nds->DoSavestate(&st);
    if (st.Error) return false;
    FILE* f = fopen(path.c_str(), "wb");
    if (!f) return false;
    // trailer-free: melonDS state, then an 8-byte driver frame counter appended
    fwrite(st.Buffer(), 1, st.Length(), f);
    u64 fr = g_frame;
    fwrite("MSHTFRM0", 1, 8, f);
    fwrite(&fr, 8, 1, f);
    fclose(f);
    return true;
}

static bool LoadState(const std::string& path)
{
    std::vector<u8> buf;
    if (!ReadFile(path, buf)) return false;
    size_t len = buf.size();
    if (len > 16 && memcmp(&buf[len - 16], "MSHTFRM0", 8) == 0)
    {
        memcpy(&g_frame, &buf[len - 8], 8);
        len -= 16;
    }
    Savestate st(buf.data(), (u32)len, false);
    if (!nds->DoSavestate(&st) || st.Error) return false;
    return true;
}

static u32 ParseNum(const std::string& s) { return (u32)strtoul(s.c_str(), nullptr, 0); }

static void DumpVRAM(const std::string& path)
{
    GPU& g = nds->GPU;
    FILE* f = fopen(path.c_str(), "wb");
    if (!f) { printf("dumpvram %s FAILED\n", path.c_str()); return; }
    fwrite(g.VRAM_A, 1, sizeof(g.VRAM_A), f); // 0x00000 128K
    fwrite(g.VRAM_B, 1, sizeof(g.VRAM_B), f); // 0x20000 128K
    fwrite(g.VRAM_C, 1, sizeof(g.VRAM_C), f); // 0x40000 128K
    fwrite(g.VRAM_D, 1, sizeof(g.VRAM_D), f); // 0x60000 128K
    fwrite(g.VRAM_E, 1, sizeof(g.VRAM_E), f); // 0x80000 64K
    fwrite(g.VRAM_F, 1, sizeof(g.VRAM_F), f); // 0x90000 16K
    fwrite(g.VRAM_G, 1, sizeof(g.VRAM_G), f); // 0x94000 16K
    fwrite(g.VRAM_H, 1, sizeof(g.VRAM_H), f); // 0x98000 32K
    fwrite(g.VRAM_I, 1, sizeof(g.VRAM_I), f); // 0xA0000 16K
    fwrite(g.Palette, 1, sizeof(g.Palette), f); // 0xA4000 2K (A BG, A OBJ, B BG, B OBJ)
    fwrite(g.OAM, 1, sizeof(g.OAM), f);         // 0xA4800 2K (A 1K, B 1K)
    fwrite(g.VRAMCNT, 1, sizeof(g.VRAMCNT), f); // 0xA5000 9 bytes VRAMCNT_A..I
    u8 pad[7] = {0};
    fwrite(pad, 1, 7, f);
    // 0xA5010: IO registers 0x04000000..0x04000070 (engine A) and 0x04001000..0x04001070 (engine B)
    for (u32 base : {0x04000000u, 0x04001000u})
        for (u32 a = 0; a < 0x70; a += 2)
        {
            u16 v = nds->ARM9Read16(base + a);
            fwrite(&v, 2, 1, f);
        }
    fclose(f);
    printf("dumpvram %s frame=%llu\n", path.c_str(), (unsigned long long)g_frame);
}

static std::vector<std::string> Split(const std::string& line)
{
    std::vector<std::string> out;
    std::stringstream ss(line);
    std::string t;
    while (ss >> t) out.push_back(t);
    return out;
}

static int RunScript(std::istream& in)
{
    std::string line;
    int lineno = 0;
    while (std::getline(in, line))
    {
        lineno++;
        size_t hash = line.find('#');
        if (hash != std::string::npos) line = line.substr(0, hash);
        auto a = Split(line);
        if (a.empty()) continue;
        std::string cmd = a[0];
        auto need = [&](size_t n) {
            if (a.size() < n + 1) { fprintf(stderr, "line %d: '%s' needs %zu args\n", lineno, cmd.c_str(), n); exit(2); }
        };
        if (cmd == "wait") { need(1); Run(0, ParseNum(a[1])); }
        else if (cmd == "press") { need(2); Run(ParseKeys(a[1]), ParseNum(a[2])); Step(0); }
        else if (cmd == "tap")
        {
            need(1);
            long n = a.size() > 2 ? ParseNum(a[2]) : 1;
            u32 k = ParseKeys(a[1]);
            for (long i = 0; i < n; i++) { Run(k, 4); Run(0, 4); }
        }
        else if (cmd == "mash")
        {
            need(2);
            u32 k = ParseKeys(a[1]);
            long n = ParseNum(a[2]);
            for (long i = 0; i < n; i++) Step((i % 8) < 4 ? k : 0);
        }
        else if (cmd == "until" || cmd == "untilnot")
        {
            // until ADDR STRING MAXFRAMES [KEYS]: run (mashing KEYS like 'mash') until the bytes at
            // ADDR equal STRING ('untilnot': differ from it). Prints the frame it stopped at.
            need(3);
            u32 addr = ParseNum(a[1]);
            const std::string& want = a[2];
            long maxf = ParseNum(a[3]);
            u32 k = a.size() > 4 ? ParseKeys(a[4]) : 0;
            auto match = [&] {
                for (size_t j = 0; j < want.size(); j++)
                    if (nds->ARM9Read8(addr + j) != (u8)want[j]) return false;
                return true;
            };
            bool neg = cmd == "untilnot";
            long i = 0;
            for (; i < maxf && match() == neg; i++) Step((i % 8) < 4 ? k : 0);
            printf("%s %s %s frame=%llu%s\n", cmd.c_str(), a[1].c_str(), want.c_str(),
                   (unsigned long long)g_frame, i >= maxf ? " TIMEOUT" : "");
        }
        else if (cmd == "peekstr")
        {
            need(2);
            u32 addr = ParseNum(a[1]), len = ParseNum(a[2]);
            std::string str;
            for (u32 j = 0; j < len; j++) { u8 c = nds->ARM9Read8(addr + j); if (!c) break; str += (c >= 32 && c < 127) ? (char)c : '.'; }
            printf("%08X: \"%s\" frame=%llu\n", addr, str.c_str(), (unsigned long long)g_frame);
        }
        else if (cmd == "hold") { need(1); g_held = ParseKeys(a[1]); }
        else if (cmd == "release") { g_held = 0; }
        else if (cmd == "touch")
        {
            need(3);
            g_touching = true;
            g_touchX = ParseNum(a[1]); g_touchY = ParseNum(a[2]);
            Run(0, ParseNum(a[3]));
            g_touching = false;
            Step(0);
        }
        else if (cmd == "touchdown")
        {
            need(2);
            g_touching = true;
            g_touchX = ParseNum(a[1]); g_touchY = ParseNum(a[2]);
        }
        else if (cmd == "touchup") { g_touching = false; }
        else if (cmd == "shot")
        {
            need(1);
            if (a.size() >= 3 && (a[1] == "top" || a[1] == "bottom")) Shot(a[2], a[1] == "top" ? 1 : 2);
            else Shot(a[1], 0);
        }
        else if (cmd == "every")
        {
            need(1);
            g_everyK = ParseNum(a[1]);
            if (g_everyK > 0) { need(2); g_everyPrefix = a[2]; }
        }
        else if (cmd == "savestate")
        {
            need(1);
            bool ok = SaveState(a[1]);
            printf("savestate %s frame=%llu%s\n", a[1].c_str(), (unsigned long long)g_frame, ok ? "" : " FAILED");
        }
        else if (cmd == "loadstate")
        {
            need(1);
            bool ok = LoadState(a[1]);
            printf("loadstate %s frame=%llu%s\n", a[1].c_str(), (unsigned long long)g_frame, ok ? "" : " FAILED");
            if (!ok) return 1;
        }
        else if (cmd == "peek")
        {
            need(2);
            u32 addr = ParseNum(a[1]), len = ParseNum(a[2]);
            for (u32 i = 0; i < len; i += 16)
            {
                printf("%08X:", addr + i);
                for (u32 j = i; j < i + 16 && j < len; j++) printf(" %02X", nds->ARM9Read8(addr + j));
                printf("\n");
            }
        }
        else if (cmd == "poke8") { need(2); nds->ARM9Write8(ParseNum(a[1]), ParseNum(a[2])); }
        else if (cmd == "poke16") { need(2); nds->ARM9Write16(ParseNum(a[1]), ParseNum(a[2])); }
        else if (cmd == "poke32") { need(2); nds->ARM9Write32(ParseNum(a[1]), ParseNum(a[2])); }
        else if (cmd == "dump")
        {
            need(3);
            u32 addr = ParseNum(a[1]), len = ParseNum(a[2]);
            FILE* f = fopen(a[3].c_str(), "wb");
            if (!f) { printf("dump %s FAILED\n", a[3].c_str()); continue; }
            for (u32 i = 0; i < len; i++) { u8 b = nds->ARM9Read8(addr + i); fwrite(&b, 1, 1, f); }
            fclose(f);
            printf("dump %s 0x%08X+0x%X frame=%llu\n", a[3].c_str(), addr, len, (unsigned long long)g_frame);
        }
        else if (cmd == "dumpvram") { need(1); DumpVRAM(a[1]); }
        else if (cmd == "frame") { printf("frame=%llu\n", (unsigned long long)g_frame); }
        else if (cmd == "echo")
        {
            printf("%s\n", line.substr(line.find("echo") + 4).c_str());
        }
        else if (cmd == "quit" || cmd == "exit") break;
        else { fprintf(stderr, "line %d: unknown command '%s'\n", lineno, cmd.c_str()); return 2; }
        fflush(stdout);
    }
    return 0;
}

int main(int argc, char** argv)
{
    std::string rom, script, initState;
    bool jit = true;
    for (int i = 1; i < argc; i++)
    {
        std::string s = argv[i];
        if (s == "--sav" && i + 1 < argc) g_savPath = argv[++i];
        else if (s == "--nojit") jit = false;
        else if (s == "--loadstate" && i + 1 < argc) initState = argv[++i];
        else if (s == "-v") g_verbose = true;
        else if (rom.empty()) rom = s;
        else script = s;
    }
    if (rom.empty())
    {
        fprintf(stderr, "usage: %s [--sav FILE] [--nojit] [--loadstate F] [-v] ROM.nds [SCRIPT|-]\n", argv[0]);
        return 2;
    }

    std::vector<u8> romdata;
    if (!ReadFile(rom, romdata)) { fprintf(stderr, "cannot read %s\n", rom.c_str()); return 1; }

    NDSArgs args;
    if (!jit) args.JIT = std::nullopt;
    nds = std::make_unique<NDS>(std::move(args), nullptr);
    nds->SetRenderer(std::make_unique<SoftRenderer>(*nds));
    RendererSettings rs{1, false, false, false};
    nds->GetRenderer().SetRenderSettings(rs);

    NDSCart::NDSCartArgs cartargs{};
    std::vector<u8> sav;
    if (!g_savPath.empty() && ReadFile(g_savPath, sav) && !sav.empty())
    {
        cartargs.SRAM = std::make_unique<u8[]>(sav.size());
        memcpy(cartargs.SRAM.get(), sav.data(), sav.size());
        cartargs.SRAMLength = sav.size();
    }
    auto cart = NDSCart::ParseROM(romdata.data(), (u32)romdata.size(), nullptr, std::move(cartargs));
    if (!cart) { fprintf(stderr, "failed to parse ROM\n"); return 1; }
    nds->SetNDSCart(std::move(cart));
    nds->Reset();
    nds->SetupDirectBoot(std::filesystem::path(rom).filename().string());
    nds->Start();

    if (!initState.empty() && !LoadState(initState))
    {
        fprintf(stderr, "failed to load state %s\n", initState.c_str());
        return 1;
    }

    auto t0 = std::chrono::steady_clock::now();
    u64 f0 = g_frame;
    int rc;
    if (script.empty() || script == "-") rc = RunScript(std::cin);
    else
    {
        std::ifstream in(script);
        if (!in) { fprintf(stderr, "cannot open script %s\n", script.c_str()); return 1; }
        rc = RunScript(in);
    }
    double secs = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
    fprintf(stderr, "done: frame=%llu, %llu frames in %.1fs (%.0f fps)\n", (unsigned long long)g_frame,
            (unsigned long long)(g_frame - f0), secs, secs > 0 ? (g_frame - f0) / secs : 0.0);
    nds->Stop();
    return rc;
}
