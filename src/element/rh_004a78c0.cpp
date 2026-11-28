#include "SBNullstr.h"
#include "RHElementBonusCore.h"

#include "RHCampaignValueCalls.h"
extern RHUnk00452030 *g_unk0x6c07fc;

class RHEngine;
extern RHEngine *g_pEngine;

// FUNCTION: GAME 0x004a7840
bool RHElementBonus::IsFocusable(const SBGeoPoint2D &point, RHElementActorPC *actor, RHfocus focus) const
{
    if (!*((char *)this + 0x12) || !actor ||
        *(unsigned int *)((char *)g_pEngine + 0x4a00) > 1)
        return false;
    if (focus == 3 && *(void **)((char *)actor + 0x268) == 0)
    {
        RHUnk00452030 *quests = g_unk0x6c07fc;
        if ((FUN_004a7b00() &&
             *(int *)((char *)quests + 0x148) == *(int *)((char *)quests + 0x178)) ||
            m_b0 == 0x12)
            return false;
    }
    return RHElementObject::IsFocusable(point, actor, focus);
}

// FUNCTION: GAME 0x004a78c0
bool RHElementBonus::FUN_004b2420(void *actor) const
{
    if (m_b0 == 0xe)
    {
        if (g_unk0x6c07fc->Get(0) >= 0xa)
            return false;
    }
    return RHElementObject::FUN_004b2420(actor);
}
