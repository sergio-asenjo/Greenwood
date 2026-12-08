#include "SBNullstr.h"
#include "RHGameInputTranslator.h"
#include "SBUIRendererInputField.h"
#include "RHGamePad.h"
#include "RHFontManager.h"
#include "RHMessenger.h"
#include "RHEngine.h"
#include "RHActorMessage.h"
#include "RHMouseMessage.h"
#include "SBThreadedInput.h"
#include "RHElementActorHumanCore.h"
#include <string.h>
#include <iterator>
#include <stddef.h>
#include <new>

DECOMP_SIZE_ASSERT(RHGameInputTranslator, 0x19c)
DECOMP_STATIC_ASSERT(offsetof(RHGameInputTranslator, m_bounds) == 0x10c)
DECOMP_STATIC_ASSERT(offsetof(RHGameInputTranslator, m_deadZone) == 0x120)
DECOMP_STATIC_ASSERT(offsetof(RHGameInputTranslator, m_keys) == 0x14c)
DECOMP_STATIC_ASSERT(offsetof(RHGameInputTranslator, m_196) == 0x196)
DECOMP_STATIC_ASSERT(offsetof(RHUnk004e4500, m_dirty) == 0x14)
DECOMP_STATIC_ASSERT(offsetof(RHUnk004e4500, m_1c) == 0x1c)
DECOMP_SIZE_ASSERT(SBInputJoystickState, 0x50)
DECOMP_SIZE_ASSERT(RHGamePadSelection, 0x18)
DECOMP_STATIC_ASSERT(offsetof(RHGamePadSelection, m_current) == 0xc)
DECOMP_STATIC_ASSERT(offsetof(RHGamePadSelection, m_dirty) == 0x10)
DECOMP_STATIC_ASSERT(offsetof(RHGamePadSelection, m_index) == 0x14)
DECOMP_STATIC_ASSERT(offsetof(RHGamePadEngine, m_selection) == 0x49f8)

#include "RHPlayerProfileManagerStorage.h"

class RHUnk0051a4e0
{
public:
    char *FUN_0051a4e0();
};

class SBDrawManager;
extern SBDrawManager *g_unk0x6c11d0;
extern RHEngine *g_pEngine;
RHMessenger *RHUnk00546050();

#define SBGEO_VECTOR2D_VIEW
#include "RHUnk005fc3b0.h"

// GLOBAL: GAME 0x006c0b54
RHGameInputTranslator *RHGameInputTranslator::mpInstance = 0;

static inline bool RHGameInputUserLocked(const RHMessenger *messenger)
{
    return *(const bool *)((const char *)messenger + 0x23);
}

static inline double RHGameInputProfileDimension(unsigned offset)
{
    return *(float *)(((RHUnk0055dbb0 *)g_unk0x006c0e48)->FUN_0055dbb0() + offset);
}

// STUB: GAME 0x00517770
RHGameInputTranslator::RHGameInputTranslator()
{
    mpInstance = this;
    float height = *(float *)(((RHUnk0055dbb0 *)g_unk0x006c0e48)->FUN_0055dbb0() + 0x58);
    m_bounds.FUN_00609050(SBGeoPoint2D(0.0f, 0.0f), SBGeoPoint2D(RHGameInputProfileDimension(0x54), *(volatile float *)&height));
    m_196[1] = true;
    m_196[2] = false;
    m_196[0] = false;
    memset(m_keys, 0, sizeof(m_keys));
    ReflectActiveKeyConfig();
    m_keys[0x20] = 0x57;
    m_keys[0x1f] = 0xb7;
    m_keys[0x1d] = 1;
    memset(m_previousKeys, 0, sizeof(m_previousKeys));
}

// FUNCTION: GAME 0x00517900
void RHGameInputTranslator::TranslateMouseInput(SBGeoPoint2D &point, short wheel)
{
    RHMessenger *messenger = RHUnk00546050();
    if (RHGameInputUserLocked(messenger) != true)
    {
        if (point.m_x == 0.0f && !IsInDeadZone(point))
            messenger->RHUnk005460c0(RHUnk5490f0(4));
        float x = point.m_x;
        if (*(float *)(((RHUnk0055dbb0 *)g_unk0x006c0e48)->FUN_0055dbb0() + 0x54) - 1.0f <= x && !IsInDeadZone(point))
            messenger->RHUnk005460c0(RHUnk5490f0(3));
        if (point.m_y == 0.0f && !IsInDeadZone(point))
            messenger->RHUnk005460c0(RHUnk5490f0(2));
        float y = point.m_y;
        if (*(float *)(((RHUnk0055dbb0 *)g_unk0x006c0e48)->FUN_0055dbb0() + 0x58) - 1.0f <= y && !IsInDeadZone(point))
            messenger->RHUnk005460c0(RHUnk5490f0(1));
        if (wheel > 0)
            messenger->RHUnk005460c0(RHUnk5490f0(5));
        if (wheel < 0)
            messenger->RHUnk005460c0(RHUnk5490f0(6));
    }
}

#include "RHGameSyncCalls.h"
#include "SBInputKeyboardState.h"
#include "RHGame.h"
#include "RHSequenceInteractionAction.h"
#include <windows.h>

class RHUnk0048a970;
extern RHUnk0048a970 *g_unk0x6c0b3c;

// FUNCTION: GAME 0x00517af0
bool RHGameInputTranslator::TranslateKeyboardInput(SBInputKeyboardState &keys, unsigned long flags)
{
    bool handled = false;
    RHMessenger *messenger = RHUnk00546050();
    if (keys[m_keys[0x21]] == 0 && m_previousKeys[m_keys[0x21]] > 0)
    {
        handled = (messenger->RHUnk005460c0(RHUnk5490f0(0x15)), true);
    }
    if (keys[m_keys[0x1f]] == 0 && m_previousKeys[m_keys[0x1f]] > 0)
    {
        handled = (messenger->RHUnk005460c0(RHUnk5490f0(0x23)), true);
    }
    if ((flags & 4) && keys[m_keys[0x1d]] == 0 && m_previousKeys[m_keys[0x1d]] > 0)
    {
        handled = (messenger->RHUnk005460c0(RHUnk5490f0(0x26)), true);
    }
    if ((flags & 1) && keys[m_keys[0x1b]] == 0 && m_previousKeys[m_keys[0x1b]] > 0)
    {
        handled = (messenger->RHUnk005460c0(RHUnk5490f0(0xc)), true);
    }
    if ((flags & 2) && keys[m_keys[0x1a]] == 0 && m_previousKeys[m_keys[0x1a]] > 0)
    {
        handled = (messenger->RHUnk005460c0(RHUnk5490f0(0xb)), true);
    }
    if (flags & 8)
    {
        if (keys[m_keys[0x20]] == 0 && m_previousKeys[m_keys[0x20]] > 0)
        {
            handled = (messenger->RHUnk005460c0(RHUnk5490f0(0x24)), true);
        }
        if (keys[0xf] > 0 && keys[0x38] > 0)
        {
            handled = (messenger->RHUnk005460c0(RHUnk5490f0(0x28)), true);
        }
        if (keys[1] > 0 && keys[0x1d] > 0)
        {
            handled = (messenger->RHUnk005460c0(RHUnk5490f0(0x28)), true);
        }
        if (keys[1] > 0 && keys[0x9d] > 0)
        {
            handled = (messenger->RHUnk005460c0(RHUnk5490f0(0x28)), true);
        }
        if (keys[m_keys[0x1e]] == 0 && m_previousKeys[m_keys[0x1e]] > 0)
        {
            handled = (messenger->RHUnk005460c0(RHUnk5490f0(0x17)), true);
        }
        if (RHGameInputUserLocked(messenger) == true)
        {
            memcpy(m_previousKeys, &keys, sizeof(m_previousKeys));
        }
        else
        {
            if (keys[m_keys[0x10]] > 0 && m_previousKeys[m_keys[0x10]] == 0)
            {
                handled = (messenger->RHUnk005460c0(RHUnk5490f0(0xd)), true);
            }
            if (keys[m_keys[0x19]] > 0 && m_previousKeys[m_keys[0x19]] == 0)
            {
                handled = (messenger->RHUnk005460c0(RHUnk5490f0(0xe)), true);
            }
            if (keys[m_keys[0x15]] > 0 && m_previousKeys[m_keys[0x15]] == 0)
            {
                handled = (messenger->RHUnk005460c0(RHUnk5490f0(0xf)), true);
            }
            if (keys[m_keys[0x10]] == 0 && m_previousKeys[m_keys[0x10]] > 0)
            {
                handled = (messenger->RHUnk005460c0(RHUnk5490f0(0x10)), true);
            }
            if (keys[m_keys[0x19]] == 0 && m_previousKeys[m_keys[0x19]] > 0)
            {
                handled = (messenger->RHUnk005460c0(RHUnk5490f0(0x11)), true);
            }
            if (keys[m_keys[0x15]] == 0 && m_previousKeys[m_keys[0x15]] > 0)
            {
                handled = (messenger->RHUnk005460c0(RHUnk5490f0(0x12)), true);
            }
            if (keys[m_keys[0x23]] == 0 && m_previousKeys[m_keys[0x23]] > 0)
            {
                handled = (messenger->RHUnk005460c0((RHUnk5490f0 &)RHUnk00549250(0x26, 0)), true);
            }
            if (keys[m_keys[0x11]] == 0 && m_previousKeys[m_keys[0x11]] > 0)
            {
                handled = (messenger->RHUnk005460c0(RHUnk5490f0(0x27)), true);
            }
            if (keys[m_keys[0x24]] == 0 && m_previousKeys[m_keys[0x24]] > 0)
            {
                handled = (messenger->RHUnk005460c0(RHUnk5490f0(0x14)), true);
            }
            if (keys[m_keys[0x17]] == 0 && m_previousKeys[m_keys[0x17]] > 0)
            {
                handled = (messenger->RHUnk005460c0((RHUnk5490f0 &)RHUnk00549250(1, 0)), true);
            }
            if (keys[m_keys[0x18]] == 0 && m_previousKeys[m_keys[0x18]] > 0)
            {
                handled = (messenger->RHUnk005460c0((RHUnk5490f0 &)RHUnk00549250(4, 0)), true);
            }
            if (keys[m_keys[0xd]] == 0 && m_previousKeys[m_keys[0xd]] > 0)
            {
                handled = (messenger->RHUnk005460c0((RHUnk5490f0 &)RHUnk00549250(0x12, 0)), true);
            }
            if (keys[m_keys[0xc]] == 0 && m_previousKeys[m_keys[0xc]] > 0)
            {
                handled = (messenger->RHUnk005460c0((RHUnk5490f0 &)RHUnk00549250(0xd, 0)), true);
            }
            if (keys[m_keys[0x22]] == 0 && m_previousKeys[m_keys[0x22]] > 0)
            {
                handled = (messenger->RHUnk005460c0(RHUnk5490f0(0x13)), true);
            }
            if (keys[m_keys[4]] > 0)
            {
                handled = (messenger->RHUnk005460c0(RHUnk5490f0(4)), true);
            }
            if (keys[m_keys[5]] > 0)
            {
                handled = (messenger->RHUnk005460c0(RHUnk5490f0(3)), true);
            }
            if (keys[m_keys[2]] > 0)
            {
                handled = (messenger->RHUnk005460c0(RHUnk5490f0(2)), true);
            }
            if (keys[m_keys[3]] > 0)
            {
                handled = (messenger->RHUnk005460c0(RHUnk5490f0(1)), true);
            }
            if (keys[m_keys[1]] == 0 && m_previousKeys[m_keys[1]] > 0)
            {
                handled = (messenger->RHUnk005460c0(RHUnk5490f0(6)), true);
            }
            if (keys[m_keys[0]] == 0 && m_previousKeys[m_keys[0]] > 0)
            {
                handled = (messenger->RHUnk005460c0(RHUnk5490f0(5)), true);
            }
            if (keys[m_keys[0x12]] == 0 && m_previousKeys[m_keys[0x12]] > 0)
            {
                handled = (messenger->RHUnk005460c0((RHUnk5490f0 &)RHUnk00549250(0x15, 0, 0)), true);
            }
            if (keys[m_keys[0x13]] == 0 && m_previousKeys[m_keys[0x13]] > 0)
            {
                handled = (messenger->RHUnk005460c0((RHUnk5490f0 &)RHUnk00549250(0x15, 0, 1)), true);
            }
            if (keys[m_keys[0x14]] == 0 && m_previousKeys[m_keys[0x14]] > 0)
            {
                handled = (messenger->RHUnk005460c0((RHUnk5490f0 &)RHUnk00549250(0x15, 0, 2)), true);
            }
            if (keys[m_keys[7]] == 0 && m_previousKeys[m_keys[7]] > 0)
            {
                void *actor = (void *)((RHGameSyncCalls *)g_unk0x6c0b3c)->FUN_0050f160(0);
                if (actor)
                {
                    handled = (messenger->RHUnk005460c0((RHUnk5490f0 &)RHUnk00549250(0xe, actor)), true);
                }
            }
            if (keys[m_keys[8]] == 0 && m_previousKeys[m_keys[8]] > 0)
            {
                void *actor = (void *)((RHGameSyncCalls *)g_unk0x6c0b3c)->FUN_0050f160(1);
                if (actor)
                {
                    handled = (messenger->RHUnk005460c0((RHUnk5490f0 &)RHUnk00549250(0xe, actor)), true);
                }
            }
            if (keys[m_keys[9]] == 0 && m_previousKeys[m_keys[9]] > 0)
            {
                void *actor = (void *)((RHGameSyncCalls *)g_unk0x6c0b3c)->FUN_0050f160(2);
                if (actor)
                {
                    handled = (messenger->RHUnk005460c0((RHUnk5490f0 &)RHUnk00549250(0xe, actor)), true);
                }
            }
            if (keys[m_keys[0xa]] == 0 && m_previousKeys[m_keys[0xa]] > 0)
            {
                void *actor = (void *)((RHGameSyncCalls *)g_unk0x6c0b3c)->FUN_0050f160(3);
                if (actor)
                {
                    handled = (messenger->RHUnk005460c0((RHUnk5490f0 &)RHUnk00549250(0xe, actor)), true);
                }
            }
            if (keys[m_keys[0xb]] == 0 && m_previousKeys[m_keys[0xb]] > 0)
            {
                void *actor = (void *)((RHGameSyncCalls *)g_unk0x6c0b3c)->FUN_0050f160(4);
                if (actor)
                {
                    handled = (messenger->RHUnk005460c0((RHUnk5490f0 &)RHUnk00549250(0xe, actor)), true);
                }
            }
        }
    }
    memcpy(m_previousKeys, &keys, sizeof(m_previousKeys));
    return handled;
}

// FUNCTION: GAME 0x005185b0
void RHGameInputTranslator::ResetState()
{
    memset(m_previousKeys, 0, sizeof(m_previousKeys));
}

#define m_first (*(RHGameInputSegment **)((char *)&m_deadZone.m_segments + 4))
#define m_last (*(RHGameInputSegment **)((char *)&m_deadZone.m_segments + 8))
#define m_deadZoneChanged m_deadZone.m_dirty

// FUNCTION: GAME 0x005185c0
void RHGameInputTranslator::ClearDeadZone()
{
    RHGameInputSegment *source = m_last;
    RHGameInputSegment *end = m_last;
    RHGameInputSegment *destination = m_first;
    for (; source != end; ++source, ++destination)
        ((SBUIInputFieldBoxCalls *)destination)->FUN_0060a860((const RHMobileUnk006100e0 &)*source);
    end = m_last;
    for (RHGameInputSegment *entry = destination; entry != end; ++entry)
        entry->FUN_004611c0();
    m_last = destination;
    m_deadZoneChanged = true;
}

// FUNCTION: GAME 0x00518620
void RHGameInputTranslator::AddToDeadZone(const SBGeoPoint2D &first, const SBGeoPoint2D &second)
{
    m_deadZone.Append(SBGeoSegment2D(first, second));
}

// FUNCTION: GAME 0x005186a0
bool RHGameInputTranslator::IsInDeadZone(const SBGeoPoint2D &point) const
{
    unsigned int count = !m_first ? 0 : m_last - m_first;
    for (unsigned short index = 0; index < count; ++index) {
        const RHGameInputSegment *entries = m_first;
        if (entries[index].FUN_0060a880(point) == true)
            return true;
    }
    return false;
}

#undef m_first
#undef m_last
#undef m_deadZoneChanged

#include "RHKeyConfig.h"

// FUNCTION: GAME 0x00518700
void RHGameInputTranslator::ReflectActiveKeyConfig()
{
    RHKeyConfig keys(*(const RHKeyConfig *)(((RHUnk0055dbb0 *)g_unk0x006c0e48)->FUN_0055dbb0() + 0x34));
    memcpy(m_keys, keys.GetKeys(), keys.GetKeyCount() * sizeof(short));
}

// FUNCTION: GAME 0x005187a0
void RHGameInputTranslator::DeityCall()
{
    m_keys[0x23] = 0xc7;
    m_keys[0x1e] = 0x9c;
    m_keys[0x22] = 0xcf;
    m_keys[0x21] = 0x46;
}

// FUNCTION: GAME 0x00518930
RHGamePad::RHGamePad()
    : m_input(SBInputUnk005fb730::mpInput), m_messenger(RHUnk00546050()), m_engine(g_pEngine)
{
    RHUnk0051a4e0 *joysticks = m_input->FUN_005fafc0();
    void *window = *(void **)((char *)g_unk0x6c11d0 + 0x100);
    m_joystick = m_input->FUN_005fb410(*(std::string *)joysticks->FUN_0051a4e0(), 5, window);
    memset(&m_previous, 0, sizeof(m_previous));
    m_68 = 0;
    m_64 = false;
}

// SYNTHETIC: GAME 0x005189f0
// RHGamePad::`scalar deleting destructor'

// FUNCTION: GAME 0x00518a10
RHGamePad::~RHGamePad()
{
    m_input->FUN_005fb730(m_joystick);
}

// FUNCTION: GAME 0x00518ab0
void RHGamePad::ProcessGamepadInput()
{
    SBInputJoystickState state;
    bool lost;
    m_input->FUN_005fb770(m_joystick, &state, &lost);
    ManageScrollAxis(state);
    ManageMoveAxis(state);
    ManageMouseAxis(state);
    ManageQA(state);
    ManageCharacterSelect(state);
    ManageActionSelect(state);
    m_previous = state;
}

// FUNCTION: GAME 0x00518b30
void RHGamePad::ManageScrollAxis(SBInputJoystickState &state)
{
    switch (state.m_pov[0])
    {
    case 0:
        if (!state.m_buttons[5])
        {
            m_messenger->RHUnk005460c0(RHUnk5490f0(2));
            break;
        }
        m_messenger->RHUnk005460c0(RHUnk5490f0(5));
        return;
    case 4500:
        m_messenger->RHUnk005460c0(RHUnk5490f0(3));
        m_messenger->RHUnk005460c0(RHUnk5490f0(2));
        break;
    case 9000:
        m_messenger->RHUnk005460c0(RHUnk5490f0(3));
        break;
    case 13500:
        m_messenger->RHUnk005460c0(RHUnk5490f0(3));
        m_messenger->RHUnk005460c0(RHUnk5490f0(1));
        break;
    case 18000:
        if (!state.m_buttons[5])
        {
            m_messenger->RHUnk005460c0(RHUnk5490f0(1));
            break;
        }
        m_messenger->RHUnk005460c0(RHUnk5490f0(6));
        return;
    case 22500:
        m_messenger->RHUnk005460c0(RHUnk5490f0(1));
        m_messenger->RHUnk005460c0(RHUnk5490f0(4));
        break;
    case 27000:
        m_messenger->RHUnk005460c0(RHUnk5490f0(4));
        break;
    case 31500:
        m_messenger->RHUnk005460c0(RHUnk5490f0(4));
        m_messenger->RHUnk005460c0(RHUnk5490f0(2));
        break;
    default:
        return;
    }
    m_engine->SelectFollowElement(0);
}

// FUNCTION: GAME 0x00518ed0
void RHGamePad::ManageMoveAxis(SBInputJoystickState &state)
{
    if (((RHGamePadEngine *)m_engine)->m_selection.m_count)
    {
        RHGamePadSelection &selection = ((RHGamePadEngine *)m_engine)->m_selection;
        selection.GoTo(0);
        RHElementActorPC *pc = selection.m_current.node->pc;
        long x = state.m_axes[0];
        if (x || state.m_axes[1])
        {
            SBGeoVector2D move((float)x, (float)state.m_axes[1]);
            bool fast = ((RHUnk005fc3b0 &)move).Unk005fc6a0(1.0f) > 28000.0f;
            ((RHUnk005fc3b0 &)move).FUN_005fc7c0(1.0f);
            if (fast)
                ((RHUnk005fc3b0 &)move).FUN_005fc4d0(75.0f);
            else
                ((RHUnk005fc3b0 &)move).FUN_005fc4d0(25.0f);
            CheckValidityOfPosition(move, fast);
        }
        if (!*(int *)((char *)pc + 0x268) && !state.m_buttons[10] && m_previous.m_buttons[10])
        {
            int mode = *(int *)(*(char **)((char *)pc + 0x50) + 0x8c);
            m_messenger->RHUnk005460c0((RHUnk5490f0 &)RHUnk00549250(0x25, 0, mode != 10));
        }
        if (*(int *)((char *)pc + 0x268) && !state.m_buttons[10] && m_previous.m_buttons[10])
            m_messenger->RHUnk005460c0((RHUnk5490f0 &)RHUnk00549120(3, *(SBGeoPoint2D *)&SBThreadedInput::mpointPosition, 2));
    }
}

// STUB: GAME 0x005191e0
void RHGamePad::ManageCharacterSelect(SBInputJoystickState &state)
{
    RHElementActorPC **first = ((RHGamePadEngine *)g_pEngine)->m_493c;
    unsigned char count = first == 0 ? 0 : ((RHGamePadEngine *)g_pEngine)->m_4940 - first;
    unsigned char selected = GetSelectedIndexPC();
    if (!state.m_buttons[4] && m_previous.m_buttons[4] && !state.m_buttons[5])
    {
        unsigned char index = selected;
        if (index == 0 || index == 0xff)
            index = count;
        --index;
        m_messenger->RHUnk005460c0((RHUnk5490f0 &)RHUnk00549250(0xd, ((RHGamePadEngine *)g_pEngine)->PC(index)));
        RHElementActorPC *follow = ((RHGamePadEngine *)m_engine)->Follow();
        RHGamePadSelection &selection = ((RHGamePadEngine *)m_engine)->GetSelection();
        selection.GoTo(0);
        if (follow != selection.CurrentPC())
        {
            RHGamePadSelection &current = ((RHGamePadEngine *)m_engine)->GetSelection();
            current.GoTo(0);
            RHElementActorPC *pc = current.CurrentPC();
            m_engine->SelectFollowElement((RHElementActor *)pc);
        }
    }
    if (!state.m_buttons[4] && m_previous.m_buttons[4] && state.m_buttons[5])
    {
        unsigned char index;
        if (selected == 0 || selected == 0xff)
            index = count - 1;
        else
            index = selected - 1;
        m_messenger->RHUnk005460c0((RHUnk5490f0 &)RHUnk00549250(0xd, ((RHGamePadEngine *)g_pEngine)->PC(index)));
        RHElementActorPC *follow = ((RHGamePadEngine *)m_engine)->Follow();
        RHGamePadSelection &selection = ((RHGamePadEngine *)m_engine)->GetSelection();
        selection.GoTo(0);
        if (follow != selection.CurrentPC())
        {
            RHGamePadSelection &current = ((RHGamePadEngine *)m_engine)->GetSelection();
            current.GoTo(0);
            RHElementActorPC *pc = current.CurrentPC();
            m_engine->SelectFollowElement((RHElementActor *)pc);
        }
    }
    if (!state.m_buttons[6] && m_previous.m_buttons[6] && !state.m_buttons[5])
    {
        unsigned char index = selected;
        if (index == count - 1 || index == 0xff)
            index = 0;
        else
            ++index;
        m_messenger->RHUnk005460c0((RHUnk5490f0 &)RHUnk00549250(0xd, ((RHGamePadEngine *)g_pEngine)->PC(index)));
        RHElementActorPC *follow = ((RHGamePadEngine *)m_engine)->Follow();
        RHGamePadSelection &current = ((RHGamePadEngine *)m_engine)->GetSelection();
        current.GoTo(0);
        if (follow != current.CurrentPC())
        {
            RHGamePadSelection &selection = ((RHGamePadEngine *)m_engine)->m_selection;
            selection.Seek(0);
            RHElementActorPC *pc = selection.CurrentPC();
            m_engine->SelectFollowElement((RHElementActor *)pc);
        }
    }
    if (!state.m_buttons[6] && m_previous.m_buttons[6] && state.m_buttons[5])
    {
        unsigned char index = selected;
        if (index == count - 1 || index == 0xff)
            index = 0;
        else
            ++index;
        m_messenger->RHUnk005460c0((RHUnk5490f0 &)RHUnk00549250(0xd, ((RHGamePadEngine *)g_pEngine)->PC(index)));
    }
}

// FUNCTION: GAME 0x00519620
void RHGamePad::ManageMouseAxis(SBInputJoystickState &state)
{
    SBGeoVector2D move;
    if (!((RHGamePadEngine *)m_engine)->GetSelection().GetCount() || !*(int *)((char *)((RHGamePadEngine *)m_engine)->GetSelection().Selected() + 0x268))
    {
        if (state.m_axes[6] - 0x7fff)
            move.m_y = (state.m_axes[6] - 0x7fff) * 0.00061050063f;
        if (state.m_axes[5] - 0x8000)
            move.m_x = (state.m_axes[5] - 0x7fff) * 0.00061050063f;
        SBThreadedInput::ReachPosition((*(SBGeoPoint2D *)&SBThreadedInput::mpointPosition).Unk005fc190(move));
        if (state.m_buttons[11] && !m_previous.m_buttons[11])
            SBThreadedInput::PushButton(SBButtonLeft);
        if (!state.m_buttons[11] && m_previous.m_buttons[11])
            SBThreadedInput::ReleaseButton(SBButtonLeft);
    }
    if (((RHGamePadEngine *)m_engine)->GetSelection().GetCount() > 0 && *(int *)((char *)((RHGamePadEngine *)m_engine)->GetSelection().Selected() + 0x268))
    {
        if (state.m_axes[6] - 0x7fff)
            move.m_y = (state.m_axes[6] - 0x7fff) * 0.00061050063f;
        if (state.m_axes[5] - 0x8000)
            move.m_x = (state.m_axes[5] - 0x7fff) * 0.00061050063f;
        if (move.m_x == 0.0f && move.m_y == 0.0f)
        {
            if (m_points.size())
                RecognizeSwing();
        }
        else
            m_points.Append(move);
    }
}

static inline int *RHGamePadActions(RHElementActorPC *pc)
{
    return *(int **)((char *)pc + 0x5fc);
}

static inline unsigned RHGamePadOpponentCount(RHElementActorPC *pc)
{
    return *(unsigned *)((char *)pc + 0x268);
}

static inline unsigned short RHGamePadFacing(RHElementActorPC *pc)
{
    return *(unsigned short *)(*(char **)((char *)pc + 0x50) + 0xd8);
}

// FUNCTION: GAME 0x00519840
void RHGamePad::ManageActionSelect(SBInputJoystickState &state)
{
    if (((RHGamePadEngine *)m_engine)->m_selection.m_count)
    {
        RHGamePadSelection &selection = ((RHGamePadEngine *)m_engine)->m_selection;
        selection.GoTo(0);
        RHElementActorPC *pc = selection.m_current.node->pc;
        if (!RHGamePadOpponentCount(pc))
        {
            if (!state.m_buttons[1] && m_previous.m_buttons[1])
                m_messenger->RHUnk005460c0((RHUnk5490f0 &)RHUnk00549250(0x16, pc, RHGamePadActions(pc)[0x12]));
            if (!state.m_buttons[0] && m_previous.m_buttons[0])
                m_messenger->RHUnk005460c0((RHUnk5490f0 &)RHUnk00549250(0x16, pc, RHGamePadActions(pc)[0x13]));
            if (!state.m_buttons[2] && m_previous.m_buttons[2])
                m_messenger->RHUnk005460c0((RHUnk5490f0 &)RHUnk00549250(0x16, pc, RHGamePadActions(pc)[0x14]));
        }
        else
        {
            if (!state.m_buttons[1] && m_previous.m_buttons[1])
                ChooseOpponent(pc, (RHGamePadFacing(pc) + 8) % 16, 1);
            if (!state.m_buttons[0] && m_previous.m_buttons[0])
                ChooseOpponent(pc, (RHGamePadFacing(pc) + 15) % 16, -1);
            if (!state.m_buttons[2] && m_previous.m_buttons[2])
                ChooseOpponent(pc, RHGamePadFacing(pc) + 1, 1);
        }
    }
    if (state.m_buttons[3] && !m_previous.m_buttons[3])
        m_messenger->RHUnk005460c0((RHUnk5490f0 &)RHUnk00549120(3, *(SBGeoPoint2D *)&SBThreadedInput::mpointPosition, 0x80));
    if (!state.m_buttons[3] && m_previous.m_buttons[3])
        m_messenger->RHUnk005460c0((RHUnk5490f0 &)RHUnk00549120(3, *(SBGeoPoint2D *)&SBThreadedInput::mpointPosition, 2));
}

// Parked: target keeps a second frame slot for the clean-cursor seek and holds the count in ECX.
// STUB: GAME 0x00519080
unsigned char RHGamePad::GetSelectedIndexPC()
{
    RHElementActorPC **first = ((RHGamePadEngine *)g_pEngine)->m_493c;
    unsigned char count = first == 0 ? 0 : ((RHGamePadEngine *)g_pEngine)->m_4940 - first;
    RHGamePadSelection &selection = ((RHGamePadEngine *)m_engine)->m_selection;
    if (selection.m_count > 0)
    {
        RHElementActorPC *pc = selection.At(0);
        for (unsigned char index = 0; index < count; ++index)
        {
            if (((RHGamePadEngine *)g_pEngine)->m_493c[index] == pc)
                return index;
        }
    }
    return 0xff;
}


static inline SBGeoPoint2D &RHGamePadPosition(RHElementActorPC *actor)
{
    return *(SBGeoPoint2D *)(*(char **)((char *)actor + 0x50) + 0x24);
}

static inline unsigned short RHGamePadLayer(RHElementActorPC *pc)
{
    return *(unsigned short *)(*(char **)((char *)pc + 0x50) + 0xde);
}

static inline char *RHGamePadSector(unsigned short index)
{
    if (index == 0xffff)
        return *(char **)((char *)g_unk0x6c0a9c + 0x4184);
    return (*(char ***)((char *)g_unk0x6c0a9c + 0x4064))[index];
}

static inline float RHGamePadMapWidth(RHEngine *engine)
{
    return *(float *)((char *)engine + 0x4730);
}

static inline float RHGamePadMapHeight(RHEngine *engine)
{
    return *(float *)((char *)engine + 0x4734);
}

// Parked: target keeps the null constant in EBP for sector/patch tests and stores.
// STUB: GAME 0x00519a90
bool RHGamePad::CheckValidityOfPosition(SBGeoVector2D &move, bool fast)
{
    RHGamePadSelection &selection = ((RHGamePadEngine *)m_engine)->m_selection;
    selection.GoTo(0);
    RHElementActorPC *pc = selection.m_current.node->pc;
    SBGeoPoint2D position(RHGamePadPosition(pc));
    SBGeoPoint2D destination = position.Unk005fc190(move);
    bool valid = false;
    unsigned short layer = RHGamePadLayer(pc);
    if (*(unsigned *)((char *)m_engine + 0x4a94) % 5 == 0)
    {
        void *sector = 0;
        char *patch = 0;
        if (!(destination.m_x < RHGamePadMapWidth(m_engine) && destination.m_y < RHGamePadMapHeight(m_engine)
            && ((RHEngineGridCalls *)g_unk0x6c0a9c)->FUN_004e9760(destination, position, sector, layer) >= 0))
            sector = 0;
        else if (sector)
        {
            char *selectedSector = static_cast<char *>(sector);
            if ((unsigned short)(*(unsigned long *)(selectedSector + 0x30) >> 2) & 1)
            {
                patch = *(char **)(selectedSector + 0x58);
                selectedSector = RHGamePadSector(*(unsigned short *)(patch + 0x13e));
                sector = selectedSector;
                layer = *(unsigned short *)(patch + 0x13c);
            }
            valid = patch || (selectedSector && ((((unsigned short)*(unsigned long *)(selectedSector + 0x30) & 1) &&
                ((unsigned short)(*(unsigned long *)(selectedSector + 0x30) >> 1) & 1)) ||
                ((unsigned short)(*(unsigned long *)(selectedSector + 0x30) >> 12) & 1) ||
                (*(unsigned long *)(selectedSector + 0x30) & 0x8000) == 0x8000));
            if (valid)
                m_engine->FUN_004e3720(&destination, fast ? 10 : 6, layer, sector, patch);
        }
    }
    return valid;
}

static inline RHGamePadSelection &RHGamePadOpponents(RHElementActorPC *pc)
{
    return *(RHGamePadSelection *)((char *)pc + 0x260);
}

#include "RHSequenceManager.h"

// STUB: GAME 0x00519f10
void RHGamePad::RecognizeSwing()
{
    int index = 0;
    RHGamePadEngine *engine = (RHGamePadEngine *)m_engine;
    RHGamePadSelection &selection = engine->GetSelection();
    selection.GoTo(0);
    RHElementActorPC *pc = selection.GetCurrent();
    bool flags[4] = {false, false, false, false};
    bool state1 = false;
    bool state2 = false;
    int count = 0;
    unsigned int index1;
    unsigned int index2;
    SBGeoVector2D extreme(0.1f, 0.1f);
    for (RHGamePadSwing::iterator node = m_points.begin(); node != m_points.end(); ++node)
    {
        SBGeoVector2D &point = *node;
        ++index;
        if (point.m_x < 0.0f && point.m_y < 0.0f)
        {
            flags[0] = true;
            index2 = index;
        }
        if (point.m_x > 0.0f && point.m_y < 0.0f)
        {
            flags[1] = true;
            index1 = index;
        }
        if (point.m_x > 0.0f && point.m_y > 0.0f)
            flags[2] = true;
        if (point.m_x < 0.0f && point.m_y > 0.0f)
            flags[3] = true;
        if (point.Unk005fc6d0(1.0f) > extreme.Unk005fc6d0(1.0f))
            extreme = point;
        if (flags[0] && flags[1] && flags[2] && flags[3])
        {
            if (state1)
                state2 = true;
            else
                state1 = true;
            flags[0] = false;
            flags[1] = false;
            flags[2] = false;
            flags[3] = false;
        }
    }
    bool *flag = flags;
    for (int i = 4; i != 0; --i)
    {
        if (*flag)
            ++count;
        ++flag;
    }
    unsigned short facing = RHGamePadFacing(pc);
    unsigned short direction = ((RHUnk005fc3b0 &)extreme).FUN_005fcc50(1.0f);
    RHSequenceManager *manager = RHSequenceManager::Instance();
    const RHGamePadSelection &opponents = RHGamePadOpponents(pc);
    RHElementActorPC *target;
    if (opponents.m_count)
    {
        RHScriptIter first(opponents.m_head);
        first++;
        target = first.node->pc;
    }
    else
        target = 0;
    if ((short)count == 1)
    {
        if (facing == direction || (facing + 1) % 16 == direction || (facing - 1) % 16 == direction)
        {
            RHUnk00585ea0 *element;
            if (((RHUnk005fc3b0 &)extreme).Unk005fc6a0(1.0f) < 28000.0f)
                element = new RHUnk00585ea0(1, 0x3b, pc, target);
            else
                element = new RHUnk00585ea0(1, 0x3c, pc, target);
            manager->Unk0058a940("", 0, element);
        }
        if ((facing + 4) % 16 == direction || (facing + 5) % 16 == direction || (facing + 3) % 16 == direction)
        {
            RHUnk00585ea0 *element = new RHUnk00585ea0(1, 0x3e, pc, target);
            manager->Unk0058a940("", 0, element);
        }
        if ((facing + 0xc) % 16 == direction || (facing + 0xd) % 16 == direction || (facing + 0xb) % 16 == direction)
        {
            RHUnk00585ea0 *element = new RHUnk00585ea0(1, 0x3f, pc, target);
            manager->Unk0058a940("", 0, element);
        }
    }
    else
    {
        if (state2)
        {
            RHUnk00585ea0 *element = new RHUnk00585ea0(1, 0x3d, pc, target);
            manager->Unk0058a940("", 0, element);
        }
        else if (state1)
        {
            RHUnk00585ea0 *element;
            if (index2 < index1)
                element = new RHUnk00585ea0(1, 0x42, pc, target);
            else
                element = new RHUnk00585ea0(1, 0x42, pc, target);
            manager->Unk0058a940("", 0, element);
        }
    }
    m_points.clear();
}

// STUB: GAME 0x00519c70
void RHGamePad::ManageQA(SBInputJoystickState &state)
{
    if (((RHGamePadEngine *)m_engine)->m_selection.GetCount() > 0)
    {
        if (!state.m_buttons[7] && m_previous.m_buttons[7])
        {
            if (!state.m_buttons[5])
            {
                if (((RHGamePadEngine *)m_engine)->m_selection.GetCount() > 0)
                    ((RHGame *)g_unk0x6c0b3c)->FUN_00513ff0();
                return;
            }
            if (!m_64)
            {
                m_64 = true;
                m_68 = GetTickCount();
                return;
            }
            m_messenger->RHUnk005460c0((RHUnk5490f0 &)RHUnk00549250(1, 0, 0));
            m_64 = false;
            return;
        }
        if (m_64 && GetTickCount() > m_68 + 250)
        {
            RHGamePadEngine *engine = (RHGamePadEngine *)m_engine;
            engine->SeekSelection(0);
            m_messenger->RHUnk005460c0((RHUnk5490f0 &)RHUnk00549250(1, engine->m_selection.GetCurrent(), 0));
            m_64 = false;
        }
    }
}

// FUNCTION: GAME 0x0051a3c0
void RHGamePad::ChooseOpponent(RHElementActorPC *pc, unsigned short direction, short step)
{
    if (RHGamePadOpponents(pc).m_count > 1)
    {
        for (;;)
        {
            for (unsigned short i = 1; i < RHGamePadOpponents(pc).m_count; ++i)
            {
                RHGamePadSelection &opponents = RHGamePadOpponents(pc);
                opponents.GoTo(i);
                RHElementActorPC *opponent = opponents.m_current.node->pc;
                bool found = (unsigned short)((const RHUnk005fc3b0 &)RHGamePadPosition(opponent).Unk005fc110(RHGamePadPosition(pc))).FUN_005fcc50(1.0f) == direction;
                if (found)
                {
                    ((RHElementActorHuman *)pc)->FUN_0047d920((RHElementActorHuman *)opponent);
                    return;
                }
            }
            if (direction - step < 0)
                direction += step + 16;
            else
                direction = (direction + step) % 16;
        }
    }
}

// FUNCTION: GAME 0x0051a4e0
char *RHUnk0051a4e0::FUN_0051a4e0()
{
    void *value = *(void **)((char *)this + 4);
    return (char *)(*(void **)value) + 8;
}

static RHGameInputTranslator *ConstructRHGameInputTranslator(void *storage)
{
    return new (storage) RHGameInputTranslator;
}

void EmitRHGameInputTranslator(RHGameInputTranslator *translator, SBGeoPoint2D &point, SBInputKeyboardState &keys)
{
    RHGameInputTranslator *(*volatile construct)(void *) = &ConstructRHGameInputTranslator;
    translator->TranslateMouseInput(point, 0);
    translator->TranslateKeyboardInput(keys, 0);
    translator->ResetState();
    translator->ClearDeadZone();
    translator->AddToDeadZone(point, point);
    translator->IsInDeadZone(point);
    translator->ReflectActiveKeyConfig();
    translator->DeityCall();
}

void EmitRHGamePad()
{
    RHGamePad *pad = new RHGamePad;
    pad->ProcessGamepadInput();
    pad->GetSelectedIndexPC();
    delete pad;
}

void EmitRHUnk0051a4e0(RHUnk0051a4e0 *a)
{
    a->FUN_0051a4e0();
}
