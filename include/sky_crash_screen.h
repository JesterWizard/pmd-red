#ifndef GUARD_SKY_CRASH_SCREEN_H
#define GUARD_SKY_CRASH_SCREEN_H

// Both show the report and do not return (A restarts the game).
void CrashScreen_Softlock(void) NORETURN;
void CrashScreen_Fatal(const u8 *file, u32 line, const u8 *message) NORETURN;

#endif
