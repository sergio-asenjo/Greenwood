#ifndef RHGAME_H
#define RHGAME_H

#include "Decomp.h"
#include <string>

class SBFile;
class SBWidget;
class RHMenuCampaignMap;
class RHMenuMissionDescription;
class RHMenuBuyBlazons;
class RHWidgetBlazonBar;
class RHUnk005db7e0;
class RHSaveGame;
class RHUnk00536360;
class RHGameInputTranslator;

#include "SBGeoPoint2D.h"
#include "SBGeoBoundingBox2DCore.h"
#include "SBUIBase.h"
#include "RHMenuScreenView.h"
#include "RHGameOperation.h"
#include "RHMessenger.h"
#include "RHPortraitRootLifetime.h"
#include "RHGameWidgetLifetime.h"
#include "RHUnk0051d790.h"
#include "RHDrawManagerCore.h"
#include "RHMinimapCore.h"
#include "RHWidgetStateMap.h"
#include "RHPortraitAnimated.h"
#include "SBInputMouseState.h"
#include "SBInputKeyboardState.h"

class SBThreadedInput;
class SBDrawManager;
class RHMapResources;
class RHEngine;
class RHMission;
class RHSound;
class RHPortraitBar;
typedef RHPortraitWidgetEvent SBUIEvent;

// VTABLE: GAME 0x00678df8
// SIZE 0xfc
class RHGameLifetime00517630Area : public RHGameLifetime00517630
{
public:
    RHGameLifetime00517630Area()
    {
        m_e4 = 0;
        m_e6 = 0;
    }
    virtual void DrawWidget();
    virtual unsigned SelectWidgetResource(unsigned id);
    unsigned short m_e4;
    unsigned short m_e6;
    SBGeoBoundingBox2D m_e8;
};

// VTABLE: GAME 0x00678da0
// SIZE 0xec
class RHGameLifetime00515d30State : public RHGameLifetime00515d30, public RHPortraitAnimated
{
public:
    RHGameLifetime00515d30State() : RHPortraitAnimated(2)
    {
        m_map.FUN_00514e10(0) = 1;
        m_map.FUN_00514e10(2) = 0;
    }
    virtual RHPortraitWidgetEvent *HandleWidget(const RHPortraitWidgetInput &input);
};

// VTABLE: GAME 0x00678ca0
// SIZE 0x357c
class RHGame : public RHReceiverInterface
{
    friend struct RHGameWidgetOffsets;
public:
    RHGame(RHMission *mission, SBThreadedInput *input, RHSound *sound);
    virtual ~RHGame();
    virtual void ReceiveMessage(const RHMessage &message);
    int GameLoop();
    void FUN_0050f010();
    bool FUN_00514970();
    void Process_MSG_SELECT_ACTION(RHMessage *message);
    void Process_MSG_FOCUS_ACTION(RHMessage *message);
    void Process_MSG_SWITCH_MASKED_DISPLAY(RHMessage *message);
    bool Serialize(SBFile &file);
    bool Serialize(unsigned long missionID, RHSaveGame *saveGame, bool saving);
    void DisplayLostLeicester();
    void UpdateBlazons(RHMenuCampaignMap *map, RHMenuMissionDescription *description, RHMenuBuyBlazons *buy, bool flag);
    void FUN_0050e850();
    void FUN_0050e860();
    void DisplayCampaignMap();
    void DisplayInfo();
    void FUN_0050ea80(const std::wstring &text, int message, char mission);
    void FUN_0050eb80(bool value);
    void FUN_0050ebe0(char value);
    void FUN_0050eca0(char value);
    void FUN_0050ed10(bool value);
    void UpdateInformationBars();
    bool ChangeResolution(unsigned short width, unsigned short height);
    void FUN_0050ec40(char value);
    void FUN_0050e800();
    unsigned long GetCurrentPlayingTime();
    void FUN_0050e7b0();
    void FUN_00512310();
    void FUN_0050f1a0(RHSaveGame *saveGame);
    bool FUN_0050f2d0(bool loading);
    bool SerializeForSherwood();
    void Refresh(bool mouseEnabled, bool flip);
    bool FUN_00510750();
    bool ProcessEvent(SBUIEvent *event);
    int ConvertQuickActionWidgetToUICode(SBWidget *widget);
    void ResynchronizeAfterLoad();
    void FUN_00513d00(void *);
    void FUN_00512c90(void *);
    void FUN_00513ae0(void *);
    void FUN_00513ac0(void *);
    void FUN_00513070(void *);
    void FUN_00513d10(void *);
    void FUN_00513490(void *);
    void FUN_00513d70(void *);
    void FUN_00513090(void *);
    void FUN_005139b0(void *);
    void FUN_00513360(void *);
    void FUN_00513110(void *);
    void FUN_005131d0(void *);
    void FUN_00513d30(void *);
    void FUN_005139e0(void *);
    void FUN_00513a20(void *);
    void FUN_00513da0(void *);
    void FUN_00513620(void *);
    void FUN_005130c0(void *);
    void FUN_00513a60(void *);
    void FUN_005134c0(void *);
    void FUN_00513df0(void *event);
    void FUN_00513150(void *);
    void FUN_005140b0();
    void FUN_0050eff0();
    void FUN_00510fc0(unsigned short value);
    void FUN_005110e0(unsigned value);
    void FUN_00511210(unsigned value);
    void FUN_005145b0();
    void FUN_00514670();
    void GenerateDeadZoneForMouseInput();
    void FUN_00512be0(void *);
    void FUN_00513ff0();
    void FUN_00513390(void *);
    void FUN_00513520(void *);
    void FUN_005138b0(void *event);
    void FUN_00513210(void *);
    void FUN_00513e60();
    unsigned FUN_00514470();
    void Process_MSG_QUICK_LOAD(RHMessage *);
    void FUN_00513b00(void *event);
    void FUN_00512cb0(void *event);
    void FUN_00513670(void *event);
    void FUN_00514c50();
    void Emit(SBFile &file);

private:
    unsigned short m_04;
    unsigned short m_06;
    undefined m_08[0x04];
    SBThreadedInput *m_0c;
    SBDrawManager *m_10;
    RHMapResources *m_14;
    RHEngine *m_18;
    RHSound *m_1c;
    RHDrawManager *m_20;
    RHGameInputTranslator *m_24;
    unsigned long m_frameTimes[10];
    unsigned long m_frameStart;
    char m_54; // 0x54
    char m_55; // 0x55
    char m_56; // 0x56
    char m_57; // 0x57
    char m_58; // 0x58
    char m_59; // 0x59
    char m_5a; // 0x5a
    char m_5b; // 0x5b
    char m_5c; // 0x5c
    bool m_5d; // 0x5d
    char m_5e; // 0x5e
    char m_5f; // 0x5f
    char m_60; // 0x60
    char m_61; // 0x61
    char m_62; // 0x62
    char m_63;
    char m_64;
    undefined m_65[3];
    SBUI m_68;
    SBInputKeyboardState m_keyboard;
    SBInputMouseState m_mouse;
    RHPortraitBar *m_196c;
    RHPortraitRootLifetime m_1970;
    RHPortraitRootLifetime m_1a10;
    RHGameLifetime00516430 m_1ab0;
    RHGameLifetime00516430 m_1b7c;
    RHGameLifetime00516430 m_1c48;
    RHGameLifetime00516430 m_1d14;
    RHGameLifetime00516430 m_1de0;
    RHGameLifetime00516750 m_1eac;
    RHGameLifetime00516750 m_1f7c;
    RHGameLifetime00516430 m_204c;
    RHGameLifetime00516430 m_2118;
    RHGameLifetime00516430 m_21e4;
    RHGameLifetime00516c50 m_22b0;
    RHGameLifetime00517630Area m_23a4;
    RHGameLifetime00515f00 m_24a0;
    RHGameLifetime00515f00 m_256c;
    RHGameLifetime00515f00 m_2638;
    RHGameLifetime00515f00 m_2704;
    RHGameLifetime00515d30State m_27d0;
    RHGameLifetime00515d30State m_28bc;
    RHUnk00536360 *m_resultMenu;
    RHUnk005db7e0 *m_29ac;
    RHWidgetBlazonBar *m_29b0; // 0x29b0
    RHUnk0051d790 m_29b4;
    RHMinimap m_3424;
public:
    RHGameOperation m_operation;
private:
    char m_3558; // 0x3558
    char m_3559; // 0x3559
    char m_355a; // 0x355a
    char m_355b; // 0x355b
    unsigned short m_355c;
    undefined m_355e[2];
    unsigned m_3560; // 0x3560
    std::wstring m_3564;
    unsigned m_3574;
    RHMenuCampaignMap *m_3578; // 0x3578
};

#endif
