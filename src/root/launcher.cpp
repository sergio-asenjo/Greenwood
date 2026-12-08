#include "SBNullstr.h"
#include "SBNarrowStringLiteral.h"
#include "launcher.h"
#include "SBInput.h"
#include "SBDrawManager.h"
#include "RHGameInputTranslator.h"
#include "RHSoundCore.h"
#include "RHUnk005ef320WindowView.h"
#include "Decomp.h"
#include <ddraw.h>
#pragma comment(lib, "advapi32.lib")

DECOMP_SIZE_ASSERT(RHUnk00408f50, 0x100)
DECOMP_STATIC_ASSERT(offsetof(RHUnk00408f50, m_captureInterval) == 0x06)
DECOMP_STATIC_ASSERT(offsetof(RHUnk00408f50, m_captureStep) == 0x08)
DECOMP_STATIC_ASSERT(offsetof(RHUnk00408f50, m_versionMode) == 0x0a)
DECOMP_STATIC_ASSERT(offsetof(RHUnk00408f50, m_versionText) == 0x0c)
DECOMP_STATIC_ASSERT(offsetof(RHUnk00408f50, m_60) == 0x60)
DECOMP_STATIC_ASSERT(offsetof(RHUnk00408f50, m_difficultyOverride) == 0x5c)
DECOMP_STATIC_ASSERT(offsetof(RHUnk00408f50, m_f0) == 0xf0)

// GLOBAL: GAME 0x006c0580
RHUnk00408f50 g_unk0x006c0580;

// GLOBAL: GAME 0x006c0681
bool g_showEngineVersion;

// FUNCTION: GAME 0x00408d60
RHUnk00408f50::~RHUnk00408f50()
{
}

// FUNCTION: GAME 0x00408f50
RHUnk00408f50::RHUnk00408f50()
{
}

class RHEngine;
#include "RHSoundInstance.h"
extern RHEngine *g_pEngine;
extern SBDrawManager *g_unk0x6c11d0;
extern unsigned char g_unk0x006a6d27;

// GLOBAL: GAME 0x006c06ac
unsigned char g_launcherQuitRequested = 0;

// FUNCTION: GAME 0x004094f0
LRESULT CALLBACK FUN_004094f0(HWND window, UINT message, WPARAM first, LPARAM second)
{
    SBInputUnk005fb730 *input = SBInputUnk005fb730::mpInput;
    SBDrawManager *draw = g_unk0x6c11d0;
    PAINTSTRUCT paint;
    switch (message)
    {
    case WM_PAINT:
        BeginPaint(window, &paint);
        EndPaint(window, &paint);
        return 0;
    case WM_DESTROY:
        g_launcherQuitRequested = 1;
        PostQuitMessage(0);
        return 0;
    case WM_ERASEBKGND:
        return 1;
    case WM_ACTIVATEAPP:
        if (input && draw)
        {
            if ((short)first == 0)
            {
                g_unk0x006a6d27 = 0;
                input->FUN_005f9ea0(0);
                ShowCursor(1);
                if (g_unk0x006c1070)
                    ((RHSound *)g_unk0x006c1070)->SetMode(RHsoundPause);
            }
            else if (g_unk0x006a6d27 == 0 || IsIconic(draw->GetWindow()))
            {
                g_unk0x006a6d27 = 1;
                ShowWindow(draw->GetWindow(), 9);
                while (IsIconic(draw->GetWindow())) {}
                draw->FUN_005e3f70();
                if (g_pEngine)
                    *(unsigned char *)((char *)g_pEngine + 0x48d1) = 0;
                input->FUN_005f9ea0(g_unk0x006a6d27);
                if (RHGameInputTranslator::mpInstance)
                    RHGameInputTranslator::mpInstance->ResetState();
                if (g_unk0x006c1070)
                    ((RHSound *)g_unk0x006c1070)->SetMode(RHsoundResume);
                while (ShowCursor(0) >= 0) {}
            }
        }
        return 0;
    case WM_SYSKEYDOWN:
    case WM_SYSKEYUP:
        return 0;
    }
    return DefWindowProcA(window, message, first, second);
}

#include "RHUnk005f4fc0.h"
#include <stdio.h>
#include <string.h>

int FUN_005f56b0(const std::string &name);

// FUNCTION: GAME 0x004090d0
void FUN_004090d0()
{
    unsigned index = 0;
    const char *languages[] = {
        // STRING: GAME 0x006a6dac
        "1031",
        // STRING: GAME 0x006a6da4
        "2047",
        // STRING: GAME 0x006a6d9c
        "1036",
        // STRING: GAME 0x006a6d94
        "1040",
        // STRING: GAME 0x006a6d8c
        "2070",
        // STRING: GAME 0x006a6d84
        "3082",
        // STRING: GAME 0x006a6d7c
        "1049",
        // STRING: GAME 0x006a6d74
        "1041",
        // STRING: GAME 0x006a6d6c
        "1029",
        // STRING: GAME 0x006a6d64
        "1045",
        // STRING: GAME 0x006a6d5c
        "1046",
        // STRING: GAME 0x006a6d54
        "1028",
        // STRING: GAME 0x006a6d4c
        "1042",
        // STRING: GAME 0x006a6d44
        "2052",
        // STRING: GAME 0x006a6d3c
        "1054",
        // STRING: GAME 0x006a6d34
        "0000"
    };
    {
        HKEY key;
        char language[12];
        DWORD type;
        DWORD size;
        if (RegOpenKeyExA(HKEY_LOCAL_MACHINE, "Software\\Spellbound Software\\Robin Hood 1.0", 0,
                KEY_READ, &key) == ERROR_SUCCESS)
        {
            size = sizeof(language);
            if (RegQueryValueExA(key,
                    // STRING: GAME 0x006a6d28
                    "Language", 0, &type, (unsigned char *)language, &size) == ERROR_SUCCESS)
            {
                if (FUN_005f6400(std::string(language)))
                {
                    FUN_005f56b0(std::string(language));
                    return;
                }
            }
        }
    }
    for (; strcmp(languages[index], "0000") != 0; ++index)
    {
        if (FUN_005f6400(std::string(languages[index])))
        {
            FUN_005f56b0(std::string(languages[index]));
            break;
        }
    }
}

// FUNCTION: GAME 0x004096b0
void FUN_004096b0()
{
    RHUnk005f4fc0 file;
    char buffer[132];
    {
        std::string name(
            // STRING: GAME 0x006a6f90
            "hunk.cfg");
        file.FUN_005f5090(name, 2);
    }
    sprintf(buffer,
        // STRING: GAME 0x006a6f80
        "Mask[ %d, %d ]\n", 0x46414345, 2);
    file.Access(buffer, strlen(buffer));
    sprintf(buffer,
        // STRING: GAME 0x006a6f6c
        "Motion[ %d, %d ]\n", 0x53544154, 2);
    file.Access(buffer, strlen(buffer));
    sprintf(buffer,
        // STRING: GAME 0x006a6f54
        "Animation[ %d, %d ]\n", 0x464c494d, 2);
    file.Access(buffer, strlen(buffer));
    sprintf(buffer,
        // STRING: GAME 0x006a6f40
        "Sight[ %d, %d ]\n", 0x574f4157, 3);
    file.Access(buffer, strlen(buffer));
    sprintf(buffer,
        // STRING: GAME 0x006a6f24
        "Miscellaneous[ %d, %d ]\n", 0x53504f4b, 3);
    file.Access(buffer, strlen(buffer));
    sprintf(buffer,
        // STRING: GAME 0x006a6f14
        "Bond[ %d, %d ]\n", 0x30303720, 2);
    file.Access(buffer, strlen(buffer));
    sprintf(buffer,
        // STRING: GAME 0x006a6f00
        "Patch[ %d, %d ]\n", 0x5455504f, 3);
    file.Access(buffer, strlen(buffer));
    sprintf(buffer,
        // STRING: GAME 0x006a6eec
        "Sound[ %d, %d ]\n", 0x4c4f5544, 2);
    file.Access(buffer, strlen(buffer));
    sprintf(buffer,
        // STRING: GAME 0x006a6ed8
        "Material[ %d, %d ]\n", 0x54455854, 2);
    file.Access(buffer, strlen(buffer));
    sprintf(buffer,
        // STRING: GAME 0x006a6ec8
        "Lift[ %d, %d ]\n", 0x20415a20, 2);
    file.Access(buffer, strlen(buffer));
    sprintf(buffer,
        // STRING: GAME 0x006a6eb4
        "Building[ %d, %d ]\n", 0x4641524d, 4);
    file.Access(buffer, strlen(buffer));
    sprintf(buffer,
        // STRING: GAME 0x006a6ea0
        "Light[ %d, %d ]\n", 0x4441524b, 2);
    file.Access(buffer, strlen(buffer));
    sprintf(buffer,
        // STRING: GAME 0x006a6e90
        "Jump[ %d, %d ]\n", 0x50505050, 4);
    file.Access(buffer, strlen(buffer));
    sprintf(buffer,
        // STRING: GAME 0x006a6e7c
        "Header[ %d, %d ]\n", 0x464f4f54, 4);
    file.Access(buffer, strlen(buffer));
    sprintf(buffer,
        // STRING: GAME 0x006a6e68
        "Actor[ %d, %d ]\n", 0x424f595a, 3);
    file.Access(buffer, strlen(buffer));
    sprintf(buffer,
        // STRING: GAME 0x006a6e54
        "Tactic[ %d, %d ]\n", 0x4849524e, 2);
    file.Access(buffer, strlen(buffer));
    sprintf(buffer,
        // STRING: GAME 0x006a6e40
        "Mobile[ %d, %d ]\n", 0x54494e47, 3);
    file.Access(buffer, strlen(buffer));
    sprintf(buffer,
        // STRING: GAME 0x006a6e30
        "Path[ %d, %d ]\n", 0x5241494c, 3);
    file.Access(buffer, strlen(buffer));
    sprintf(buffer,
        // STRING: GAME 0x006a6e1c
        "Scroll[ %d, %d ]\n", 0x534b524f, 4);
    file.Access(buffer, strlen(buffer));
    sprintf(buffer,
        // STRING: GAME 0x006a6e08
        "Bonus[ %d, %d ]\n", 0x5a4f5247, 2);
    file.Access(buffer, strlen(buffer));
    sprintf(buffer,
        // STRING: GAME 0x006a6df4
        "Script[ %d, %d ]\n", 0x47554c50, 2);
    file.Access(buffer, strlen(buffer));
    sprintf(buffer,
        // STRING: GAME 0x006a6de0
        "Tenant[ %d, %d ]\n", 0x43415645, 3);
    file.Access(buffer, strlen(buffer));
    file.FUN_005f5290();
}

// FUNCTION: GAME 0x00409d10
char **FUN_00409d10(char *command, unsigned *count)
{
    unsigned spaces = 0;
    for (unsigned position = 0; command[position]; ++position)
    {
        if (command[position] == ' ')
        {
            ++spaces;
            command[position] = 0;
        }
    }
    unsigned total = spaces + 1;
    *count = total;
    char **arguments = (char **)operator new(total * sizeof(char *));
    unsigned index = 0;
    arguments[0] = command;
    unsigned slot = 1;
    for (--total; total; ++index)
    {
        if (!command[index])
        {
            arguments[slot++] = command + index + 1;
            --total;
        }
    }
    return arguments;
}

#include <stdlib.h>

// LIBRARY: GAME 0x006429f0
// _atoi

extern bool g_unk0x006c0686;

extern char g_unk0x6c0691;
// GLOBAL: GAME 0x006c0696
bool g_unk0x006c0696;
// GLOBAL: GAME 0x006c0697
bool g_unk0x006c0697;
// GLOBAL: GAME 0x006c0698
bool g_unk0x006c0698;
// GLOBAL: GAME 0x006c0692
bool g_unk0x006c0692;
// GLOBAL: GAME 0x006c0699
bool g_unk0x006c0699;
// GLOBAL: GAME 0x006c069a
bool g_unk0x006c069a;
// GLOBAL: GAME 0x006c069e
short g_unk0x006c069e;

// FUNCTION: GAME 0x00409d70
bool FUN_00409d70(char **arguments, unsigned *index, unsigned)
{
    unsigned position = *index;
    const char *argument = arguments[position];
    if (strcmp(argument,
        // STRING: GAME 0x006a7030
        "-NOSCRIPT") == 0)
    {
        g_unk0x6c0691 = 0;
        ++*index;
        return true;
    }
    if (strcmp(argument,
        // STRING: GAME 0x006a7020
        "-SOUNDDEVICE") == 0)
    {
        g_unk0x006c069e = atoi(arguments[position + 1]);
        *index += 2;
        return true;
    }
    if (strcmp(argument,
        // STRING: GAME 0x006a7010
        "-CHECKSOUNDDATA") == 0)
    {
        g_unk0x006c0686 = true;
        ++*index;
        return true;
    }
    if (strcmp(argument,
        // STRING: GAME 0x006a6ffc
        "-GENERATESKIPDATA") == 0)
    {
        g_unk0x006c0696 = true;
        ++*index;
        return true;
    }
    if (strcmp(argument,
        // STRING: GAME 0x006a6ff4
        "-SETREG") == 0)
        goto setReg;
    if (strcmp(argument,
        // STRING: GAME 0x006a6fe4
        "-GETMAJORVER") == 0)
    {
        g_unk0x006c0580.m_versionMode = 1;
        ++*index;
        return true;
    }
    if (strcmp(argument,
        // STRING: GAME 0x006a6fd4
        "-GETMINORVER") == 0)
    {
        g_unk0x006c0580.m_versionMode = 2;
        ++*index;
        return true;
    }
    if (strcmp(argument,
        // STRING: GAME 0x006a6fc4
        "-GETBUILRHER") == 0)
    {
        g_unk0x006c0580.m_versionMode = 3;
        ++*index;
        return true;
    }
    if (strcmp(argument,
        // STRING: GAME 0x006a6fb8
        "-SIMULATE") == 0)
    {
        g_unk0x006c0698 = true;
        ++*index;
        return true;
    }
    if (strcmp(argument,
        // STRING: GAME 0x006a6fa8
        "-EXTRACTHUNK") == 0)
    {
        FUN_004096b0();
setReg:
        g_unk0x006c0697 = true;
        ++*index;
        return true;
    }
    if (strcmp(argument,
        // STRING: GAME 0x006a6f9c
        "-GAMEPAD") == 0)
    {
        g_unk0x006c069a = true;
        ++*index;
        return true;
    }
    return false;
}

// FUNCTION: GAME 0x0040a0d0
bool FUN_0040a0d0()
{
    HKEY key;
    unsigned long minor;
    unsigned long build;
    unsigned long major;
    unsigned long disposition;
    char buffer[0x1000];
    major = g_unk0x006c0580.m_00;
    minor = g_unk0x006c0580.m_02;
    build = g_unk0x006c0580.m_04;
    RegCreateKeyExA(HKEY_LOCAL_MACHINE, "Software\\Spellbound Software\\Robin Hood 1.0", 0,
        "Software\\Spellbound Software\\Robin Hood 1.0", 0, KEY_WRITE, 0, &key, &disposition);
    LONG (WINAPI *setValue)(HKEY, LPCSTR, DWORD, DWORD, const BYTE *, DWORD) = RegSetValueExA;
    setValue(key,
        // STRING: GAME 0x006a7074
        "Major Version", 0, REG_DWORD, (const unsigned char *)&major, 4);
    setValue(key,
        // STRING: GAME 0x006a7064
        "Minor Version", 0, REG_DWORD, (const unsigned char *)&minor, 4);
    setValue(key,
        // STRING: GAME 0x006a705c
        "Build", 0, REG_DWORD, (const unsigned char *)&build, 4);
    GetCurrentDirectoryA(0x1000, buffer);
    setValue(key,
        // STRING: GAME 0x006a7054
        "Path", 0, REG_SZ, (const unsigned char *)buffer, strlen(buffer) + 1);
    sprintf(buffer,
        // STRING: GAME 0x006a7040
        "v%d.%d.%03d (%s)", g_unk0x006c0580.m_00, g_unk0x006c0580.m_02, g_unk0x006c0580.m_04,
        g_unk0x006c0580.m_versionText.c_str());
    setValue(key,
        // STRING: GAME 0x006a703c
        "ID", 0, REG_SZ, (const unsigned char *)buffer, strlen(buffer) + 1);
    RegCloseKey(key);
    return true;
}

void EmitLauncherRegistry()
{
    FUN_004090d0();
    FUN_0040a0d0();
}

#include "rh_005f9760.h"
#include "RHCampaignCore.h"
#include "RHCampaignMissionStatus.h"
#include "RHMissionProfile.h"
#include "RHCivilianProfile.h"
#include "RHFrameHolder.h"
#include "RHGame.h"
#include "RHGameCampaignView.h"
#include "RHMenuIntro.h"
#include "RHPlayerProfile.h"
#include "RHPlayerProfileManager.h"
#include "RHPlayerProfileManagerStorage.h"
#include "RHSectorProductionCampaign.h"
#include "SBFile.h"
#include "SBResourceManager.h"
#include "ToolboxDisplay.h"
#include <time.h>

extern bool g_unk0x006c0682;
extern bool g_unk0x006c0683;
extern char g_unk0x6c0689;
extern bool g_unk0x006c068d;
extern char g_unk0x006c068f;
extern unsigned char g_cacheLogging;
extern bool g_unk0x6c069c;
extern RHMapResources *g_unk0x006c1840;

// GLOBAL: GAME 0x006c0680
bool g_launcherExit;
// GLOBAL: GAME 0x006c0684
bool g_launcherFullscreen;
// GLOBAL: GAME 0x006c0687
bool g_unk0x006c0687;
// GLOBAL: GAME 0x006c0688
bool g_unk0x006c0688;
// GLOBAL: GAME 0x006c068e
bool g_unk0x006c068e;
// GLOBAL: GAME 0x006c0693
bool g_unk0x006c0693;
// GLOBAL: GAME 0x006c0695
bool g_unk0x006c0695;
// GLOBAL: GAME 0x006c069b
char g_unk0x006c069b;

SBGeoVector2D FUN_005fc580(const SBGeoVector2D &vector, float scale);

// STRING: GAME 0x006a7308
#define RH_LAUNCHER_TITLE "Robin Hood - Legend Of Sherwood"
// STRING: GAME 0x006a7298
#define RH_LAUNCHER_SAVEGAME "Data\\Savegame"
// STRING: GAME 0x006a723c
#define RH_LAUNCHER_ERROR "Error"
// STRING: GAME 0x006a71d8
#define RH_LAUNCHER_INTERFACE "Data\\Interface\\Default.res"
// STRING: GAME 0x006a7170
#define RH_LAUNCHER_TEXT "Data\\Text\\Level.res"
// STRING: GAME 0x006a714c
#define RH_LAUNCHER_SOUNDS "Data\\Sounds\\Exclamations\\actors.res"
// STRING: GAME 0x006a7184
#define RH_LAUNCHER_FILE "P:\\Robin Hood\\launcher.cpp"
// STRING: GAME 0x006a71a0
#define RH_LAUNCHER_RESOURCE_WARNING "Warning: unable to attach the the resource file '%s'"

// TEMPLATE: GAME 0x0040bc30
// ??1?$list@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V?$allocator@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@2@@std@@QAE@XZ

#include "SBList.h"

DECOMP_SIZE_ASSERT(SBList<std::string>, 0x30)
DECOMP_SIZE_ASSERT(RHUnk0040bc00, 0xc)
DECOMP_STATIC_ASSERT(offsetof(SBList<std::string>, m_dirty) == 0x10)
DECOMP_STATIC_ASSERT(offsetof(SBList<std::string>, m_20) == 0x20)
DECOMP_SIZE_ASSERT(RHMenuScreenView, 0x1990)
DECOMP_SIZE_ASSERT(RHMenuIntro, 0xa4c)
DECOMP_SIZE_ASSERT(RHGame, 0x357c)
DECOMP_STATIC_ASSERT(offsetof(RHGame, m_operation) == 0x3550)
DECOMP_STATIC_ASSERT(offsetof(RHGame, m_operation) + offsetof(RHGameOperation, m_save) == 0x3554)
DECOMP_STATIC_ASSERT(offsetof(RHPlayerProfile, m_graphics) + offsetof(RHGraphicConfig, m_point) == 0x54)
DECOMP_STATIC_ASSERT(offsetof(RHSaveGame, m_04) == 0x04)
DECOMP_STATIC_ASSERT(offsetof(RHCampaign, m_100) == 0x100)
DECOMP_STATIC_ASSERT(offsetof(RHCampaign, m_17c) == 0x17c)

class LauncherString : public std::string
{
public:
    __forceinline explicit LauncherString(const char *value)
    {
        std::string &(std::string::*assign)(const char *, unsigned) = &std::string::assign;
        (this->*assign)(value, strlen(value));
    }
};

class LauncherPathText
{
public:
    __forceinline explicit LauncherPathText(const char *value, const std::allocator<char> &allocator = std::allocator<char>())
    {
        m_allocator = *(const char *)&allocator;
        ((RHProfileText *)this)->FUN_00401ee0(false);
        ((std::string *)this)->assign(value);
    }
    ~LauncherPathText() { ((RHProfileText *)this)->FUN_00401ee0(true); }
    char m_allocator;
    char *m_chars;
    unsigned m_size;
    unsigned m_capacity;
};

DECOMP_SIZE_ASSERT(LauncherPathText, 0x10)

class LauncherOutroPath : public std::string
{
public:
    LauncherOutroPath(const char *value, unsigned count)
    {
        std::string &(std::string::*assign)(const char *, unsigned) = &std::string::assign;
        (this->*assign)(value, count);
    }
};

static __forceinline void SetLauncherString(std::string &destination, const char *value)
{
    LauncherPathText temporary(value);
    destination = (const std::string &)temporary;
}

__forceinline void RHUnk00408f50::SetDefaultDirectories()
{
    SetLauncherString(m_70,
        // STRING: GAME 0x006a72f4
        "Data\\Levels");
    SetLauncherString(m_80,
        // STRING: GAME 0x006a72e8
        "Data\\Sounds");
    SetLauncherString(m_90,
        // STRING: GAME 0x006a72dc
        "Data\\Musics");
    SetLauncherString(m_a0,
        // STRING: GAME 0x006a72cc
        "Data\\Characters");
    SetLauncherString(m_b0,
        // STRING: GAME 0x006a72bc
        "Data\\Animations");
    SetLauncherString(m_c0, "Data\\Configuration");
    SetLauncherString(m_60, RH_LAUNCHER_SAVEGAME);
    SetLauncherString(m_d0,
        // STRING: GAME 0x006a7288
        "Data\\Interface");
    SetLauncherString(m_e0,
        // STRING: GAME 0x006a727c
        "Data\\Text");
    SetLauncherString(m_f0,
        // STRING: GAME 0x006a726c
        "Data\\Cinematics");
}

__forceinline void LauncherInitFlags()
{
    g_launcherFullscreen = true;
    g_unk0x006c0688 = false;
    g_unk0x6c0689 = 0;
    g_unk0x006c068d = false;
    g_unk0x006c0687 = false;
    g_unk0x006c0685 = 1;
    g_unk0x006c0686 = false;
    g_unk0x006c068e = false;
    g_unk0x006c068f = 0;
    g_unk0x6c0691 = 1;
    g_unk0x006c0693 = false;
    g_unk0x006c069e = 0;
    g_unk0x006c0682 = false;
    g_unk0x006c0580.m_captureInterval = 1;
    g_unk0x006c0580.m_captureStep = 1;
    g_unk0x006c0683 = false;
    g_cacheLogging = 0;
    g_unk0x006c0695 = false;
    g_unk0x006c0696 = false;
    g_showEngineVersion = true;
    g_unk0x006c0697 = false;
    g_unk0x006c0698 = false;
    g_unk0x006c0699 = false;
    g_unk0x006c0580.m_versionMode = 0;
    g_unk0x006c069a = false;
    g_unk0x006c069b = 0;
    g_unk0x6c069c = false;
    g_unk0x006c0580.m_difficultyOverride = 0;
}

#pragma inline_depth(9)

// FUNCTION: GAME 0x0040a230
int WINAPI WinMain(HINSTANCE instance, HINSTANCE, LPSTR command, int show)
{
    RHMission *mission;
    bool showExitSlides = false;
    RHUnk005f4fc0 file;
    RHUnk005f9760 dump;
    SBList<std::string> names;
    mission = 0;
    RHFrameHolder frames;
    srand(time(0));

    HWND existing = FindWindowA("SBDRAW", RH_LAUNCHER_TITLE);
    if (existing)
    {
        PostMessageA(existing, WM_ACTIVATEAPP, 0, 0);
        return 0;
    }
    SystemParametersInfoA(SPI_SETSCREENSAVEACTIVE, 0, 0, SPIF_SENDCHANGE);

    g_unk0x006c0580.m_00 = 1;
    g_unk0x006c0580.m_02 = 1;
    g_unk0x006c0580.m_04 = 0;
    SetLauncherString(g_unk0x006c0580.m_versionText, "");
    LauncherInitFlags();
    g_unk0x006c0580.SetDefaultDirectories();

    FUN_004090d0();
    if (!FUN_005f6400(LauncherString(RH_LAUNCHER_SAVEGAME)))
        FUN_005f5d30(LauncherString(RH_LAUNCHER_SAVEGAME));
    unsigned count;
    char **arguments = FUN_00409d10(command, &count);
    unsigned index = 0;
    while (index < count)
    {
        if (!FUN_00409d70(arguments, &index, count))
        {
            printf(
                // STRING: GAME 0x006a7244
                "Invalid arguments %s on command line\n", arguments[index]);
            break;
        }
    }
    operator delete(arguments);
    FUN_0040a0d0();
    if (g_unk0x006c0697 == true)
        return 0;
    switch (g_unk0x006c0580.m_versionMode)
    {
    case 1: return g_unk0x006c0580.m_00;
    case 2: return g_unk0x006c0580.m_02;
    case 3: return g_unk0x006c0580.m_04;
    }
    if (FUN_005e1440() < 0x700)
    {
        MessageBoxA(0,
            // STRING: GAME 0x006a7210
            "Please Install a newer version of DirectX", RH_LAUNCHER_ERROR, MB_ICONERROR);
        return -1;
    }

    SBInputUnk005fb730 *input = new SBInputUnk005fb730(instance);
    HICON icon = LoadIconA(instance, MAKEINTRESOURCE(101));
    SBDrawManager *draw = new SBDrawManager(instance, icon, show, g_launcherFullscreen, (void *)FUN_004094f0, 0);
    input->FUN_005fa240(0x45, draw->GetWindow());
    RHPlayerProfileManager &profiles = RHPlayerProfileManagerStorage::mInstance;
    profiles.Load();
    SBResourceManager *resources = new SBResourceManager;
    struct RHMouseState { SBThreadedInput *p; float width; float outroWidth; } mouse;
    mouse.p = new SBThreadedInput;
    {
        float height = ((RHPlayerProfile *)profiles.FUN_0055dbb0())->m_graphics.m_point.Y();
        mouse.width = ((RHPlayerProfile *)profiles.FUN_0055dbb0())->m_graphics.m_point.X();
        draw->FUN_005e41d0((unsigned short)mouse.width, (unsigned short)height, 1);
    }
    while (ShowCursor(FALSE) >= 0) {}
    draw->FUN_005e3f40(std::string(RH_LAUNCHER_TITLE));
    Toolbox::DisplayPicture(
        // STRING: GAME 0x006a71f4
        "Data\\Interface\\Start.sxt", false);
    frames.m_drawManager = draw;
    frames.InitializeSpriteBank();
    if (!((RHUnk005fd5c0 *)g_unk0x006c1840)->FUN_005fd5c0(std::string(RH_LAUNCHER_INTERFACE)))
        SBAssert(0, RH_LAUNCHER_FILE, 994, RH_LAUNCHER_RESOURCE_WARNING, std::string(RH_LAUNCHER_INTERFACE).c_str());
    if (!((RHUnk005fd5c0 *)g_unk0x006c1840)->FUN_005fd5c0(std::string(RH_LAUNCHER_TEXT)))
        SBAssert(0, RH_LAUNCHER_FILE, 995, RH_LAUNCHER_RESOURCE_WARNING, std::string(RH_LAUNCHER_TEXT).c_str());
    if (!((RHUnk005fd5c0 *)g_unk0x006c1840)->FUN_005fd5c0(std::string(RH_LAUNCHER_SOUNDS)))
        SBAssert(0, RH_LAUNCHER_FILE, 996, RH_LAUNCHER_RESOURCE_WARNING, std::string(RH_LAUNCHER_SOUNDS).c_str());

    RHCampaign campaign;
    if (!g_unk0x006c0580.m_3c.empty())
    {
        if (!g_unk0x006c0580.m_2c.empty())
            campaign.ForceNextMission(g_unk0x006c0580.m_3c, g_unk0x006c0580.m_2c, true);
        else
            campaign.ForceNextMission(g_unk0x006c0580.m_3c, g_unk0x006c0580.m_3c, true);
    }
    RHSound *sound = new RHSound(draw->GetWindow());
    const std::allocator<char> soundTextAllocator = std::allocator<char>();
    std::string soundError(soundTextAllocator);
    if (!sound->InitializeSoundEngine(soundError))
    {
        const char *prefix =
            // STRING: GAME 0x006a7100
            "The game can't be started because your sound device is not working. Cause: ";
        RHProfileText errorText(prefix, soundTextAllocator);
        std::string &message = (std::string &)errorText;
        message += soundError;
        MessageBoxA(draw->GetWindow(), message.c_str(), RH_LAUNCHER_ERROR, MB_ICONERROR);
        SBAssert(1, RH_LAUNCHER_FILE, 1029, message.c_str());
    }
    sound->ApplySoundSettings();
    g_unk0x006a6d27 = input->FUN_005f9ea0(1);
    SBThreadedInput::AttachToDisplay(0);
    SBThreadedInput::SetInstantRefreshMode(!g_unk0x006c0692);
    SBThreadedInput::Create(SBGeoPoint2D(0, 0), SBGeoVector2D(0, 0));
    mouse.p->Run();
    SBThreadedInput::SetCursor(17, true);
    SBThreadedInput::mpointPosition = FUN_005fc580(((RHPlayerProfile *)profiles.FUN_0055dbb0())->m_graphics.m_point, 0.5f);

    g_launcherExit = false;
    FUN_005f6490(FUN_005e18a0);
    if (g_unk0x006c0580.m_3c.empty() && g_unk0x006c0685)
    {
        mouse.p->SetMouseEnabled(false);
        draw->FUN_005e4810(640, 480, 16);
        Toolbox::PlaySlide((const std::string &)RHProfileText(
            // STRING: GAME 0x006a70ec
            "Slideshow_in.pak"), 4);
        FUN_004013a0((const std::string &)RHProfileText(
            // STRING: GAME 0x006a70d0
            "Data\\Cinematics\\Intro.vid"));
        float height = ((RHPlayerProfile *)profiles.FUN_0055dbb0())->m_graphics.m_point.Y();
        float width = ((RHPlayerProfile *)profiles.FUN_0055dbb0())->m_graphics.m_point.X();
        draw->FUN_005e4810((unsigned short)width, (unsigned short)height, 16);
        mouse.p->SetMouseEnabled(true);
    }
    FUN_005f6490(RHMenuYesNo::FileNotFound);
    RHMenuLoadSaveResult operation;
    sound->SetMode(RHsoundMenu);

    while (!g_launcherExit && !g_launcherQuitRequested)
    {
        bool returnToMenu = false;
        profiles.FUN_0055dbb0();
        if (g_unk0x006c0580.m_3c.empty())
        {
            bool reopen;
            do
            {
                RHMenuScreenView screen(0, 187, 0, 0);
                RHMenuIntro intro(&screen);
                reopen = false;
                intro.Create();
                intro.FUN_00544b80(true, true);
                RHPlayerProfile *profile = (RHPlayerProfile *)profiles.FUN_0055dbb0();
                switch (intro.FUN_0052ec40())
                {
                case 2:
                {
                    g_launcherExit = false;
                    RHSaveGame *continued = profile->FUN_0056fb70(RHSaveGameManager::sSaveGameFileContinue);
                    RHSaveGame *restart = profile->FUN_0056fb70(RHSaveGameManager::sSaveGameFileRestart);
                    RHSaveGame *save;
                    if (continued && restart)
                        save = *continued < *restart ? continued : restart;
                    else
                        save = continued ? continued : restart;
                    if (save)
                    {
                        mission = (RHMission *)((RHUnk00451f00 *)&campaign)->FUN_00451ff0(save->GetMissionID());
                        campaign.m_17c = mission;
                        operation.m_choice = 7;
                        operation.m_save = save;
                    }
                    else
                        campaign.FUN_004509c0();
                    break;
                }
                case 3:
                {
                    g_launcherExit = false;
                    operation.m_choice = 7;
                    operation.m_save = intro.FUN_0052ec50();
                    mission = (RHMission *)((RHUnk00451f00 *)&campaign)->FUN_00451ff0(operation.m_save->GetMissionID());
                    campaign.m_17c = mission;
                    break;
                }
                case 1:
                    g_launcherExit = true;
                    showExitSlides = false;
                    break;
                case 4:
                    reopen = true;
                    break;
                }
            } while (reopen == true);
        }

        while (!returnToMenu && !g_launcherExit && !g_launcherQuitRequested)
        {
            bool leaveMissionLoop = false;
            while (!returnToMenu && !leaveMissionLoop && !g_launcherQuitRequested)
            {
                if (g_unk0x006c0580.m_3c.empty())
                {
                    bool enabled = g_mouseEnabled;
                    mouse.p->SetMouseEnabled(false);
                    mouse.p->SetMouseEnabled(enabled);
                }
                if (mission)
                {
                    if (operation.m_choice == 7 && operation.m_save)
                        campaign.LoadFromSaveGame(operation.m_save);
                    RHGame *game = new RHGame(mission, mouse.p, sound);
                    if (operation.m_choice == 7 && operation.m_save)
                    {
                        game->m_operation = operation;
                        operation.m_choice = 0;
                    }
                    RHGameInputTranslator::mpInstance->ResetState();
                    switch (game->GameLoop())
                    {
                    case 6:
                        leaveMissionLoop = true;
                        returnToMenu = true;
                        if (!g_unk0x006c0580.m_3c.empty())
                            g_launcherExit = true;
                        break;
                    case 2:
                    case 3:
                        mouse.p->SetMouseEnabled(false);
                        mouse.p->SetMouseEnabled(true);
                        returnToMenu = false;
                        if (mission->m_profile->m_60 == 9 && mission->m_8 == 1 && campaign.m_100 == 9)
                        {
                            if (g_unk0x006c0685)
                            {
                                RHSound *activeSound = g_unk0x006c1070;
                                activeSound->SetMode(RHsoundPause);
                                mouse.p->SetMouseEnabled(false);
                                draw->FUN_005e4810(640, 480, 16);
                                {
                                    const char *path =
                                        // STRING: GAME 0x006a70b4
                                        "Data\\Cinematics\\Outro.vid";
                                    FUN_004013a0(LauncherOutroPath(path, strlen(path)));
                                }
                                float height = ((RHPlayerProfile *)profiles.FUN_0055dbb0())->m_graphics.m_point.Y();
                                mouse.outroWidth = ((RHPlayerProfile *)profiles.FUN_0055dbb0())->m_graphics.m_point.X();
                                draw->FUN_005e4810((unsigned short)mouse.outroWidth, (unsigned short)height, 16);
                                activeSound->SetMode(RHsoundResume);
                                mouse.p->SetMouseEnabled(true);
                            }
                            ((RHGameCampaignView *)&campaign)->FUN_00456e40(10);
                        }
                        else if (campaign.m_100 > 9)
                            returnToMenu = true;
                        break;
                    case 7:
                        operation = game->m_operation;
                        campaign.m_17c = (RHMission *)((RHUnk00451f00 *)&campaign)->FUN_00451ff0(operation.m_save->GetMissionID());
                        break;
                    }
                    mission = 0;
                    delete game;
                    if (campaign.m_100 == 10)
                    {
                        if (((RHSectorProductionCampaign *)&campaign)->FUN_005cb6f0()->size() < 7)
                            goto returnToLauncherMenu;
                        campaign.ForceNextMission(std::string("SherwoodOutro"), std::string("Sherwood"), true);
                        campaign.FUN_00455810();
                        ((RHGameCampaignView *)&campaign)->FUN_00456e40(11);
                    }
                }
                else
                    mission = campaign.FUN_004539f0();
            }
        }
    returnToLauncherMenu:
        continue;
    }
    mouse.p->SetMouseEnabled(false);
    if (showExitSlides == true)
    {
        if (((RHPlayerProfile *)profiles.FUN_0055dbb0())->m_graphics.m_point.X() != 640 ||
            ((RHPlayerProfile *)profiles.FUN_0055dbb0())->m_graphics.m_point.Y() != 480)
            draw->FUN_005e4810(640, 480, 16);
        Toolbox::PlaySlide(std::string().assign("SlideShow_out.pak"), 30);
    }
    mouse.p->Suspend();
    mouse.p->Destroy();
    delete mouse.p;
    delete resources;
    delete sound;
    delete input;
    delete draw;
    DestroyIcon(icon);
    return 0;
}

#include <list>

// TEMPLATE: GAME 0x0040bcc0
// ?clear@?$list@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V?$allocator@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@2@@std@@QAEXXZ

void EmitLauncherStringList(const std::allocator<std::string> &allocator)
{
    typedef std::list<std::string> Strings;
    Strings *strings = new Strings(allocator);
    void (Strings::*clear)() = &Strings::clear;
    (strings->*clear)();
    delete strings;
}

// GLOBAL: GAME 0x0067a668
GUID g_unk0x0067a668 = {0x0b2b8630, 0xad35, 0x11d0, {0x8e, 0xa6, 0x00, 0x60, 0x97, 0x97, 0xea, 0x5b}};

// GLOBAL: GAME 0x0067a678
GUID g_unk0x0067a678 = {0xda044e00, 0x69b2, 0x11d0, {0xa1, 0xd5, 0x00, 0xaa, 0x00, 0xb8, 0xdf, 0xbb}};

// GLOBAL: GAME 0x0067a688
GUID g_unk0x0067a688 = {0xb3a6f3e0, 0x2b43, 0x11cf, {0xa2, 0xde, 0x00, 0xaa, 0x00, 0xb9, 0x33, 0x56}};

// GLOBAL: GAME 0x0067a698
GUID g_unk0x0067a698 = {0x6536115a, 0x7b2d, 0x11d2, {0xba, 0x18, 0x00, 0x00, 0xf8, 0x75, 0xac, 0x12}};

// GLOBAL: GAME 0x0067a6a8
GUID g_unk0x0067a6a8 = {0x636b9f10, 0x0c7d, 0x11d1, {0x95, 0xb2, 0x00, 0x20, 0xaf, 0xdc, 0x74, 0x21}};

// GLOBAL: GAME 0x0067a788
GUID g_unk0x0067a788 = {0x15e65ec0, 0x3b9c, 0x11d2, {0xb9, 0x2f, 0x00, 0x60, 0x97, 0x97, 0xea, 0x5b}};

typedef IUnknown IDirectMusic;

// FUNCTION: GAME 0x005e1440
unsigned FUN_005e1440()
{
    typedef HRESULT(WINAPI * DirectDrawCreateFn)(GUID *, LPDIRECTDRAW *, IUnknown *);
    typedef HRESULT(WINAPI * DirectDrawCreateExFn)(GUID *, LPVOID *, REFIID, IUnknown *);

    LPDIRECTDRAW ddraw = 0;
    LPDIRECTDRAW2 ddraw2 = 0;
    LPDIRECTDRAWSURFACE surface = 0;
    LPDIRECTDRAWSURFACE3 surface3 = 0;
    IUnknown *surface4 = 0;
    DDSURFACEDESC desc;

    HMODULE ddrawModule = LoadLibraryA(
        // STRING: GAME 0x006b90fc
        "DDRAW.DLL");
    if (!ddrawModule)
        return 0;

    DirectDrawCreateFn directDrawCreate = (DirectDrawCreateFn)GetProcAddress(ddrawModule,
        // STRING: GAME 0x006b90e8
        "DirectDrawCreate");
    if (!directDrawCreate)
    {
        FreeLibrary(ddrawModule);
        OutputDebugStringA(
            // STRING: GAME 0x006b90c8
            "Couldn't LoadLibrary DDraw\r\n");
        return 0;
    }

    if (directDrawCreate(0, &ddraw, 0) < 0)
    {
        FreeLibrary(ddrawModule);
        OutputDebugStringA(
            // STRING: GAME 0x006b90b0
            "Couldn't create DDraw\r\n");
        return 0;
    }

    if (ddraw->QueryInterface(g_unk0x0067a688, (void **)&ddraw2) < 0)
    {
        ddraw->Release();
        FreeLibrary(ddrawModule);
        OutputDebugStringA(
            // STRING: GAME 0x006b9098
            "Couldn't QI DDraw2\r\n");
        return 0x100;
    }
    ddraw2->Release();

    HMODULE dinputModule = LoadLibraryA(
        // STRING: GAME 0x006b908c
        "DINPUT.DLL");
    if (!dinputModule)
    {
        OutputDebugStringA(
            // STRING: GAME 0x006b906c
            "Couldn't LoadLibrary DInput\r\n");
        ddraw->Release();
        return 0x200;
    }

    if (!GetProcAddress(dinputModule,
            // STRING: GAME 0x006b9058
            "DirectInputCreateA"))
    {
        FreeLibrary(dinputModule);
        FreeLibrary(ddrawModule);
        ddraw->Release();
        OutputDebugStringA(
            // STRING: GAME 0x006b9030
            "Couldn't GetProcAddress DInputCreate\r\n");
        return 0x200;
    }
    FreeLibrary(dinputModule);

    memset(&desc, 0, sizeof(desc));
    desc.dwSize = sizeof(desc);
    desc.dwFlags = DDSD_CAPS;
    desc.ddsCaps.dwCaps = DDSCAPS_PRIMARYSURFACE;
    if (ddraw->SetCooperativeLevel(0, DDSCL_NORMAL) < 0)
    {
        ddraw->Release();
        FreeLibrary(ddrawModule);
        OutputDebugStringA(
            // STRING: GAME 0x006b9014
            "Couldn't Set coop level\r\n");
        return 0;
    }

    if (ddraw->CreateSurface(&desc, &surface, 0) < 0)
    {
        ddraw->Release();
        FreeLibrary(ddrawModule);
        OutputDebugStringA(
            // STRING: GAME 0x006b8ff8
            "Couldn't CreateSurface\r\n");
        return 0;
    }

    if (surface->QueryInterface(g_unk0x0067a678, (void **)&surface3) < 0)
    {
        ddraw->Release();
        FreeLibrary(ddrawModule);
        return 0x300;
    }

    if (surface->QueryInterface(g_unk0x0067a668, (void **)&surface4) < 0)
    {
        ddraw->Release();
        FreeLibrary(ddrawModule);
        return 0x500;
    }

    surface->Release();
    ddraw->Release();

    IDirectMusic *music = 0;
    CoInitialize(0);
    if (CoCreateInstance(g_unk0x0067a6a8, 0, 1, g_unk0x0067a698, (void **)&music) < 0)
    {
        OutputDebugStringA(
            // STRING: GAME 0x006b8fd4
            "Couldn't create CLSID_DirectMusic\r\n");
        FreeLibrary(ddrawModule);
        return 0x600;
    }
    music->Release();
    CoUninitialize();

    DirectDrawCreateExFn directDrawCreateEx = (DirectDrawCreateExFn)GetProcAddress(ddrawModule,
        // STRING: GAME 0x006b8fc0
        "DirectDrawCreateEx");
    if (!directDrawCreateEx)
    {
        FreeLibrary(ddrawModule);
        return 0x601;
    }

    IUnknown *ddraw7;
    if (directDrawCreateEx(0, (void **)&ddraw7, g_unk0x0067a788, 0) < 0)
    {
        FreeLibrary(ddrawModule);
        return 0x601;
    }
    ddraw7->Release();

    HMODULE d3d8Module = LoadLibraryA(
        // STRING: GAME 0x006b8fb4
        "D3D8.DLL");
    if (!d3d8Module)
    {
        FreeLibrary(ddrawModule);
        return 0x700;
    }
    FreeLibrary(ddrawModule);
    FreeLibrary(d3d8Module);
    return 0x800;
}
