// Anonymous cluster at 0x0060f24x.
// No __FILE__ or oracle evidence: class and method identity are unproven.
// 0x006772c8 is the original WINMM timeGetTime import slot, not a game global.

extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime();

// FUNCTION: GAME 0x0060f240
unsigned int FUN_0060f240()
{
    unsigned int stamp;
    __asm
    {
        rdtsc
        mov stamp, eax
    }
    return stamp;
}

// FUNCTION: GAME 0x0060f250
unsigned int FUN_0060f250()
{
    unsigned long (__stdcall *tick)() = timeGetTime;
    int start = (int)tick();
    int now = (int)tick();
    while (now - start <= 1)
        now = (int)tick();

    int cycles = (int)FUN_0060f240();
    while ((int)tick() - now <= 1000) {}

    unsigned int elapsed = (unsigned int)((int)FUN_0060f240() - cycles);
    return elapsed / 1000000;
}
