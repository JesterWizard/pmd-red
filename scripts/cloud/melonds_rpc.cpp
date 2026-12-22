/*
 * melonds_rpc: a headless Nintendo DS emulator (melonDS core) driven over
 * stdin/stdout, the DS twin of mgba_rpc.
 *
 * Used to run Explorers of Sky (the reference the sky demake ports from) the
 * same way the sky regression suite runs pmd_red.gba, so the two can be
 * compared by script instead of by eye.
 *
 * Boots ROM by direct boot with melonDS's FreeBIOS and generated firmware (no
 * BIOS or firmware dumps needed), no save file, the clock fixed at
 * 2008-01-01 12:00:00, the interpreter (no JIT) and the software 3D
 * renderer: runs are deterministic, the same commands give the same answers.
 * With SAV, the save file is loaded from SAV at boot (it is never written
 * back). --jit runs the ARM code through melonDS's JIT: several times faster,
 * for long pre-rolls; its savestates load in either mode.
 *
 * Usage: melonds_rpc [--jit] ROM.nds [SAV]
 *
 * Commands (numbers are decimal or 0x hex):
 *   run N KEYS       emulate N frames holding KEYS (a DS key bit mask:
 *                    A=1 B=2 SELECT=4 START=8 RIGHT=16 LEFT=32 UP=64 DOWN=128
 *                    R=256 L=512 X=1024 Y=2048).  -> "ok FRAME"
 *   touch X Y        hold the stylus on the touch screen at (X, Y) until
 *                    "release" (applies from the next "run")   -> "ok"
 *   release          lift the stylus                         -> "ok"
 *   read ADDR LEN    LEN bytes from the ARM9's view of memory (main RAM is
 *                    0x02000000). Reads go through the bus like a CPU load:
 *                    avoid IO registers with read side effects.
 *                                                 -> "ok LEN\n" + LEN bytes
 *   write ADDR HEX   write bytes (hex, e.g. 0a00ff) through the ARM9 bus:
 *                    main RAM is 0x02000000 (to patch a loaded script)
 *                                                 -> "ok LEN"
 *   fb               the last frame, top screen above bottom, as 256*384
 *                    RGB bytes.                   -> "ok 294912\n" + bytes
 *   png PATH         write the last frame (both screens) as a PNG -> "ok"
 *   save PATH        write a save state to PATH   -> "ok"
 *   load PATH        load a save state from PATH  -> "ok FRAME"
 *   frame            the number of frames run     -> "ok FRAME"
 *   setframe N       set that frame counter (after a load)
 *   quit             exit 0
 * Errors answer "err MESSAGE" and the server keeps going.
 *
 * Standalone tool: built by scripts/cloud/Makefile against the melonDS core in
 * third_party/melonDS (scripts/cloud/build_emulators.sh), not by the root
 * Makefile.
 */

#include <cerrno>
#include <chrono>
#include <condition_variable>
#include <cstdarg>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <memory>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

#include <png.h>

#include "NDS.h"
#include "NDSCart.h"
#include "Args.h"
#include "Platform.h"
#include "Savestate.h"
#include "GPU.h"
#include "GPU_Soft.h"

using namespace melonDS;

/* ---- Platform: the hooks the melonDS core expects from a frontend ---- */

namespace melonDS::Platform
{

static bool g_verbose = getenv("MELONDS_RPC_VERBOSE") != nullptr;

void SignalStop(StopReason, void*) {}

static FILE* AsFile(FileHandle* f) { return reinterpret_cast<FILE*>(f); }

FileHandle* OpenFile(const std::string& path, FileMode mode)
{
    if ((mode & FileMode::ReadWrite) == FileMode::None)
        return nullptr;
    if ((mode & FileMode::NoCreate) && !FileExists(path))
        return nullptr;
    const char* m;
    if (mode & FileMode::Append)
        m = (mode & FileMode::Read) ? "a+" : "a";
    else if ((mode & FileMode::Write) && (mode & FileMode::Preserve))
        m = FileExists(path) ? "r+" : "w+";
    else if (mode & FileMode::Write)
        m = (mode & FileMode::Read) ? "w+" : "w";
    else
        m = "r";
    std::string fm = std::string(m) + ((mode & FileMode::Text) ? "" : "b");
    return reinterpret_cast<FileHandle*>(fopen(path.c_str(), fm.c_str()));
}

std::string GetLocalFilePath(const std::string& filename) { return filename; }
FileHandle* OpenLocalFile(const std::string& path, FileMode mode) { return OpenFile(path, mode); }
bool FileExists(const std::string& name)
{
    FILE* f = fopen(name.c_str(), "rb");
    if (!f) return false;
    fclose(f);
    return true;
}
bool LocalFileExists(const std::string& name) { return FileExists(name); }
bool CheckFileWritable(const std::string&) { return false; }
bool CheckLocalFileWritable(const std::string&) { return false; }
bool CloseFile(FileHandle* f) { return fclose(AsFile(f)) == 0; }
bool IsEndOfFile(FileHandle* f) { return feof(AsFile(f)) != 0; }
bool FileReadLine(char* str, int count, FileHandle* f) { return fgets(str, count, AsFile(f)) != nullptr; }
u64 FilePosition(FileHandle* f) { return (u64)ftell(AsFile(f)); }
bool FileSeek(FileHandle* f, s64 offset, FileSeekOrigin origin)
{
    int w = origin == FileSeekOrigin::Start ? SEEK_SET : origin == FileSeekOrigin::Current ? SEEK_CUR : SEEK_END;
    return fseek(AsFile(f), (long)offset, w) == 0;
}
void FileRewind(FileHandle* f) { rewind(AsFile(f)); }
u64 FileRead(void* data, u64 size, u64 count, FileHandle* f) { return fread(data, size, count, AsFile(f)); }
bool FileFlush(FileHandle* f) { return fflush(AsFile(f)) == 0; }
u64 FileWrite(const void* data, u64 size, u64 count, FileHandle* f) { return fwrite(data, size, count, AsFile(f)); }
u64 FileWriteFormatted(FileHandle* f, const char* fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    int n = vfprintf(AsFile(f), fmt, ap);
    va_end(ap);
    return n < 0 ? 0 : (u64)n;
}
u64 FileLength(FileHandle* f)
{
    long pos = ftell(AsFile(f));
    fseek(AsFile(f), 0, SEEK_END);
    long len = ftell(AsFile(f));
    fseek(AsFile(f), pos, SEEK_SET);
    return len < 0 ? 0 : (u64)len;
}

void Log(LogLevel level, const char* fmt, ...)
{
    if (!g_verbose && level < LogLevel::Warn)
        return;
    va_list ap;
    va_start(ap, fmt);
    vfprintf(stderr, fmt, ap);  // stdout carries the protocol
    va_end(ap);
}

struct Thread { std::thread t; };
Thread* Thread_Create(std::function<void()> func) { return new Thread{std::thread(std::move(func))}; }
void Thread_Free(Thread* t) { if (t->t.joinable()) t->t.detach(); delete t; }
void Thread_Wait(Thread* t) { if (t->t.joinable()) t->t.join(); }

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
    if (!s->cv.wait_for(l, std::chrono::milliseconds(timeout_ms), [s] { return s->count > 0; }))
        return false;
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
u64 GetMSCount() { return GetUSCount() / 1000; }
u64 GetUSCount()
{
    using namespace std::chrono;
    return (u64)duration_cast<microseconds>(steady_clock::now().time_since_epoch()).count();
}

// Saves never leave the emulator: runs start from the same state every time.
void WriteNDSSave(const u8*, u32, u32, u32, void*) {}
void WriteGBASave(const u8*, u32, u32, u32, void*) {}
void WriteFirmware(const Firmware&, u32, u32, void*) {}
void WriteDateTime(int, int, int, int, int, int, void*) {}

void MP_Begin(void*) {}
void MP_End(void*) {}
int MP_SendPacket(u8*, int, u64, void*) { return 0; }
int MP_RecvPacket(u8*, u64*, void*) { return 0; }
int MP_SendCmd(u8*, int, u64, void*) { return 0; }
int MP_SendReply(u8*, int, u64, u16, void*) { return 0; }
int MP_SendAck(u8*, int, u64, void*) { return 0; }
int MP_RecvHostPacket(u8*, u64*, void*) { return 0; }
u16 MP_RecvReplies(u8*, u64, u16, void*) { return 0; }
int Net_SendPacket(u8*, int, void*) { return 0; }
int Net_RecvPacket(u8*, void*) { return 0; }

void Camera_Start(int, void*) {}
void Camera_Stop(int, void*) {}
void Camera_CaptureFrame(int, u32* frame, int width, int height, bool, void*)
{
    memset(frame, 0, (size_t)width * height * sizeof(u32));
}

void Mic_Start(void*) {}
void Mic_Stop(void*) {}
int Mic_ReadInput(s16*, int, void*) { return 0; }

struct AACDecoder {};
AACDecoder* AAC_Init() { return nullptr; }
void AAC_DeInit(AACDecoder*) {}
bool AAC_Configure(AACDecoder*, int, int) { return false; }
bool AAC_DecodeFrame(AACDecoder*, const void*, int, void*, int) { return false; }

bool Addon_KeyDown(KeyType, void*) { return false; }
void Addon_RumbleStart(u32, void*) {}
void Addon_RumbleStop(void*) {}
float Addon_MotionQuery(MotionQueryType, void*) { return 0.0f; }

struct DynamicLibrary {};
DynamicLibrary* DynamicLibrary_Load(const char*) { return nullptr; }
void DynamicLibrary_Unload(DynamicLibrary*) {}
void* DynamicLibrary_LoadFunction(DynamicLibrary*, const char*) { return nullptr; }

} // namespace melonDS::Platform

/* ---- The server ---- */

static const int W = 256, H = 192;

static std::vector<u8> ReadFile(const char* path)
{
    std::vector<u8> out;
    FILE* f = fopen(path, "rb");
    if (!f) return out;
    fseek(f, 0, SEEK_END);
    long n = ftell(f);
    fseek(f, 0, SEEK_SET);
    if (n > 0) {
        out.resize((size_t)n);
        if (fread(out.data(), 1, out.size(), f) != out.size()) out.clear();
    }
    fclose(f);
    return out;
}

static void Reply(const char* fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    vfprintf(stdout, fmt, ap);
    va_end(ap);
    fputc('\n', stdout);
    fflush(stdout);
}

// Both screens as 256x384 RGB, top screen first.
static void FrameRGB(NDS& nds, std::vector<u8>& out)
{
    out.assign((size_t)W * H * 2 * 3, 0);
    void* screens[2] = {nullptr, nullptr};
    if (!nds.GPU.GetFramebuffers(&screens[0], &screens[1]))
        return;
    for (int s = 0; s < 2; s++) {
        const u32* src = static_cast<const u32*>(screens[s]);
        if (!src) continue;
        u8* dst = out.data() + (size_t)s * W * H * 3;
        for (int i = 0; i < W * H; i++) {
            u32 c = src[i];  // 0xAARRGGBB, 6-bit components << 2
            u8 r = (c >> 16) & 0xFF, g = (c >> 8) & 0xFF, b = c & 0xFF;
            dst[i * 3 + 0] = r | (r >> 6);
            dst[i * 3 + 1] = g | (g >> 6);
            dst[i * 3 + 2] = b | (b >> 6);
        }
    }
}

static bool WritePNG(const char* path, const std::vector<u8>& rgb)
{
    FILE* f = fopen(path, "wb");
    if (!f) return false;
    png_structp png = png_create_write_struct(PNG_LIBPNG_VER_STRING, nullptr, nullptr, nullptr);
    png_infop info = png ? png_create_info_struct(png) : nullptr;
    if (!png || !info || setjmp(png_jmpbuf(png))) {
        png_destroy_write_struct(&png, &info);
        fclose(f);
        return false;
    }
    png_init_io(png, f);
    png_set_IHDR(png, info, W, H * 2, 8, PNG_COLOR_TYPE_RGB, PNG_INTERLACE_NONE,
                 PNG_COMPRESSION_TYPE_DEFAULT, PNG_FILTER_TYPE_DEFAULT);
    png_write_info(png, info);
    for (int y = 0; y < H * 2; y++)
        png_write_row(png, (png_const_bytep)(rgb.data() + (size_t)y * W * 3));
    png_write_end(png, nullptr);
    png_destroy_write_struct(&png, &info);
    return fclose(f) == 0;
}

static bool ParseNum(const char* s, unsigned long long& out)
{
    if (!s) return false;
    char* end;
    errno = 0;
    out = strtoull(s, &end, 0);
    return errno == 0 && end != s && *end == 0;
}

int main(int argc, char** argv)
{
    bool jit = false;
    if (argc > 1 && !strcmp(argv[1], "--jit")) {
        jit = true;
        argv[1] = argv[0];
        argv++;
        argc--;
    }
    if (argc < 2 || argc > 3) {
        fprintf(stderr, "usage: %s [--jit] ROM.nds [SAV]\n", argv[0]);
        return 2;
    }

    std::vector<u8> rom = ReadFile(argv[1]);
    if (rom.empty()) {
        fprintf(stderr, "melonds_rpc: can't read %s\n", argv[1]);
        return 1;
    }

    NDSArgs args;
    if (!jit)
        args.JIT = std::nullopt;
    auto nds = std::make_unique<NDS>(std::move(args));
    nds->SetRenderer(std::make_unique<SoftRenderer>(*nds));
    RendererSettings rs{1, false, false, false};  // native resolution, unthreaded
    nds->GetRenderer().SetRenderSettings(rs);

    std::optional<NDSCart::NDSCartArgs> cartArgs;
    std::vector<u8> sav;
    if (argc == 3) {
        sav = ReadFile(argv[2]);
        if (sav.empty()) {
            fprintf(stderr, "melonds_rpc: can't read %s\n", argv[2]);
            return 1;
        }
        NDSCart::NDSCartArgs ca {};
        ca.SRAM = std::make_unique<u8[]>(sav.size());
        memcpy(ca.SRAM.get(), sav.data(), sav.size());
        ca.SRAMLength = (u32)sav.size();
        cartArgs = std::move(ca);
    }
    auto cart = NDSCart::ParseROM(rom.data(), (u32)rom.size(), nullptr, std::move(cartArgs));
    if (!cart) {
        fprintf(stderr, "melonds_rpc: %s is not a DS ROM melonDS can load\n", argv[1]);
        return 1;
    }

    nds->SetNDSCart(std::move(cart));
    nds->Reset();
    nds->RTC.SetDateTime(2008, 1, 1, 12, 0, 0);
    nds->SetupDirectBoot("rom.nds");
    nds->Start();

    unsigned long long frame = 0;
    std::vector<u8> rgb;
    char line[4096];

    while (fgets(line, sizeof line, stdin)) {
        line[strcspn(line, "\r\n")] = 0;
        char* save_ptr = nullptr;
        char* cmd = strtok_r(line, " \t", &save_ptr);
        if (!cmd) continue;
        char* a1 = strtok_r(nullptr, " \t", &save_ptr);
        char* a2 = strtok_r(nullptr, " \t", &save_ptr);
        unsigned long long n1 = 0, n2 = 0;

        if (!strcmp(cmd, "run")) {
            if (!ParseNum(a1, n1) || !ParseNum(a2 ? a2 : "0", n2)) { Reply("err usage: run N KEYS"); continue; }
            nds->SetKeyMask((u32)(~n2 & 0xFFF));  // active low
            for (unsigned long long i = 0; i < n1; i++) {
                nds->RunFrame();
                // Drain audio so the SPU buffer never fills up.
                s16 drop[2048 * 2];
                while (nds->SPU.ReadOutput(drop, 2048) > 0) {}
                frame++;
            }
            Reply("ok %llu", frame);
        } else if (!strcmp(cmd, "touch")) {
            if (!ParseNum(a1, n1) || !ParseNum(a2, n2) || n1 >= (unsigned)W || n2 >= (unsigned)H) {
                Reply("err usage: touch X Y (0..255, 0..191)");
                continue;
            }
            nds->TouchScreen((u16)n1, (u16)n2);
            Reply("ok");
        } else if (!strcmp(cmd, "release")) {
            nds->ReleaseScreen();
            Reply("ok");
        } else if (!strcmp(cmd, "read")) {
            if (!ParseNum(a1, n1) || !ParseNum(a2, n2) || n2 > (16u << 20)) { Reply("err usage: read ADDR LEN"); continue; }
            std::vector<u8> buf((size_t)n2);
            for (size_t i = 0; i < buf.size(); i++)
                buf[i] = nds->ARM9Read8((u32)(n1 + i));
            Reply("ok %zu", buf.size());
            fwrite(buf.data(), 1, buf.size(), stdout);
            fflush(stdout);
        } else if (!strcmp(cmd, "write")) {
            size_t len = a2 ? strlen(a2) : 0;
            if (!ParseNum(a1, n1) || len == 0 || len % 2) { Reply("err usage: write ADDR HEX"); continue; }
            bool bad = false;
            for (size_t i = 0; i < len / 2 && !bad; i++) {
                char hx[3] = {a2[2 * i], a2[2 * i + 1], 0};
                char* end;
                unsigned long v = strtoul(hx, &end, 16);
                if (*end) bad = true;
                else nds->ARM9Write8((u32)(n1 + i), (u8)v);
            }
            if (bad) Reply("err bad hex");
            else Reply("ok %zu", len / 2);
        } else if (!strcmp(cmd, "fb")) {
            FrameRGB(*nds, rgb);
            Reply("ok %zu", rgb.size());
            fwrite(rgb.data(), 1, rgb.size(), stdout);
            fflush(stdout);
        } else if (!strcmp(cmd, "png")) {
            if (!a1) { Reply("err usage: png PATH"); continue; }
            FrameRGB(*nds, rgb);
            if (WritePNG(a1, rgb)) Reply("ok");
            else Reply("err can't write %s", a1);
        } else if (!strcmp(cmd, "save")) {
            if (!a1) { Reply("err usage: save PATH"); continue; }
            Savestate st;
            if (st.Error || !nds->DoSavestate(&st) || st.Error) { Reply("err savestate failed"); continue; }
            st.Finish();
            FILE* f = fopen(a1, "wb");
            if (!f || fwrite(st.Buffer(), 1, st.Length(), f) != st.Length()) {
                if (f) fclose(f);
                Reply("err can't write %s", a1);
                continue;
            }
            fclose(f);
            Reply("ok");
        } else if (!strcmp(cmd, "load")) {
            if (!a1) { Reply("err usage: load PATH"); continue; }
            std::vector<u8> data = ReadFile(a1);
            if (data.empty()) { Reply("err can't read %s", a1); continue; }
            Savestate st(data.data(), (u32)data.size(), false);
            if (st.Error || !nds->DoSavestate(&st) || st.Error) { Reply("err bad savestate %s", a1); continue; }
            Reply("ok %llu", frame);
        } else if (!strcmp(cmd, "frame")) {
            Reply("ok %llu", frame);
        } else if (!strcmp(cmd, "setframe")) {
            if (!ParseNum(a1, n1)) { Reply("err usage: setframe N"); continue; }
            frame = n1;
            Reply("ok %llu", frame);
        } else if (!strcmp(cmd, "quit")) {
            return 0;
        } else {
            Reply("err unknown command %s", cmd);
        }
    }
    return 0;
}
