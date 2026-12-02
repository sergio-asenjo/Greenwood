#include "SBNullstr.h"
#include "avitoolbox.h"
#include <string.h>
#include "RHSoundCore.h"
#include "SBDrawManagerCore.h"

extern "C" __declspec(dllimport) void __stdcall BinkNextFrame(RHUnkBink *);
extern "C" __declspec(dllimport) void __stdcall BinkCopyToBuffer(RHUnkBink *, void *, unsigned long, unsigned long, unsigned long, unsigned long, unsigned long);
extern "C" __declspec(dllimport) void __stdcall BinkClose(RHUnkBink *);
extern "C" __declspec(dllimport) int __stdcall BinkWait(RHUnkBink *);
extern "C" __declspec(dllimport) void __stdcall BinkGetSummary(RHUnkBink *, void *);
extern "C" __declspec(dllimport) RHUnkBink *__stdcall BinkOpen(const char *, unsigned long);
extern "C" __declspec(dllimport) const char *__stdcall BinkGetError();
extern "C" __declspec(dllimport) void *__stdcall BinkOpenDirectSound(unsigned long);
extern "C" __declspec(dllimport) void __stdcall BinkSetSoundSystem(void *(__stdcall *)(unsigned long), void *);
extern "C" __declspec(dllimport) void __stdcall BinkDoFrame(RHUnkBink *);

// FUNCTION: GAME 0x00401130
bool FUN_00401130(const char *name)
{
    bool redraw;
    bool cancelled;
    redraw = false;
    SBDrawViewport viewport;
    SBInputMouseState mouse;
    memset(&mouse, 0, sizeof(mouse));
    unsigned char keys[256];
    memset(keys, 0, sizeof(keys));
    char summary[124];
    SBDrawManager *draw = g_unk0x6c11d0;
    BinkSetSoundSystem(BinkOpenDirectSound, ((RHSound *)g_unk0x006c1070)->FUN_005a6f90());
    const char *(__stdcall *getError)() = BinkGetError;
    getError();
    RHUnkBink *movie = BinkOpen(name, 0);
    getError();
    BinkGetSummary(movie, summary);
    unsigned long y = (480 - *(unsigned long *)(summary + 4)) / 2;
    unsigned short depth = draw->m_depth;
    unsigned long format = 9 + (depth == 16);
    ((SBDrawManager *)draw)->FUN_005e61e0(0, 0, 0, 0);
    ((SBDrawManager *)draw)->FUN_005e5260();
    ((SBDrawManager *)draw)->FUN_005e61e0(0, 0, 0, 0);
    if (movie)
    {
        int (__stdcall *wait)(RHUnkBink *) = BinkWait;
        cancelled = false;
        for (;;)
        {
            while (FUN_005f0ce0() > 0)
            {
                FUN_005f1150(mouse, keys);
                if (mouse.m_left == 1 || keys[1])
                    cancelled = true;
            }
            FUN_005e17a0(keys);
            if (g_unk0x006a6d27 == 1)
            {
                BinkDoFrame(movie);
                if (redraw == true)
                    ((SBDrawManager *)draw)->FUN_005e61e0(0, 0, 0, 0);
                if (((SBDrawManager *)draw)->FUN_005e5a00(0, viewport, 0))
                {
                    BinkCopyToBuffer(movie, viewport.m_pixels, viewport.m_pitch, viewport.m_height, 0, y, format | 0x80000000);
                    ((SBDrawManager *)draw)->FUN_005e5ea0(viewport);
                    ((SBDrawManager *)draw)->FUN_005e5260();
                    FUN_005e1380();
                    while (wait(movie)) {}
                    if (movie->m_0c == movie->m_08 - 1)
                        break;
                    BinkNextFrame(movie);
                }
            }
            else
            {
                redraw = true;
                FUN_005e1400();
            }
            if (cancelled)
                break;
        }
        BinkClose(movie);
        return true;
    }
    SBAssert(0,
        // STRING: GAME 0x006a6b30
        "P:\\Robin Hood\\AviToolbox.cpp", 0xf4,
        // STRING: GAME 0x006a6b50
        "Unable to play cinematic %s", name);
    return false;
}

bool FUN_005f6400(const std::string &name);
int FUN_005f5a80(std::string &name, bool retry);

// FUNCTION: GAME 0x004013a0
void FUN_004013a0(const std::string &name)
{
    if (FUN_005f6400(name) || FUN_005f5a80(const_cast<std::string &>(name), false) == 0)
        FUN_00401130(name.c_str());
}
