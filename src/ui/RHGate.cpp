#include "SBNullstr.h"
#include "RHFastFindGrid.h"
#include "RHMalignityActorCalls.h"

#include "RHElementActorPC.h"

#include "RHSectorGateCalls.h"

#include "RHSectorLift.h"
#include "RHSectorDoorCore.h"
#include "RHSectorBuilding.h"
#include <stddef.h>

DECOMP_SIZE_ASSERT(RHUnk0057ed80, 0x5c)
DECOMP_STATIC_ASSERT(offsetof(RHUnk0057ed80, m_gate) == 0x58)
DECOMP_STATIC_ASSERT(offsetof(RHUnk0051aa00, m_ac) == 0xac)
DECOMP_STATIC_ASSERT(offsetof(RHFastFindGrid, m_sectors) == 0x4060)
DECOMP_STATIC_ASSERT(offsetof(RHFastFindGrid, m_layerCount) == 0x3e9c)
DECOMP_STATIC_ASSERT(offsetof(RHFastFindGrid, m_4184) == 0x4184)

// GLOBAL: GAME 0x006c0b68
RHFastFindCursorList g_gateLinks;

// TEMPLATE: GAME 0x00424410 FOLDED
// ?insert@?$list@PAURHGateLink@@V?$allocator@PAURHGateLink@@@std@@@std@@QAE?AViterator@12@V312@ABQAURHGateLink@@@Z

// TEMPLATE: GAME 0x0046eb30 FOLDED
// ?erase@?$list@PAURHGateLink@@V?$allocator@PAURHGateLink@@@std@@@std@@QAE?AViterator@12@V312@@Z

// TEMPLATE: GAME 0x0057c9c0 FOLDED
// ??Eiterator@?$list@PAURHGateLink@@V?$allocator@PAURHGateLink@@@std@@@std@@QAE?AV012@H@Z

// FUNCTION: GAME 0x0051a690
void RHUnk0051a5e0::Link(RHUnk0051a5e0 *other)
{
    RHGateLink *link = 0;
    if (m_10 == other->FirstSector())
    {
        link = new RHGateLink;
        g_gateLinks.InsertLast(link);
        m_2c.InsertLast(link);
        other->m_2c.Append(link);
        link->distance = ((RHUnk005fc3b0 &)m_20.Unk005fc110(other->m_20)).Unk005fc6a0(1.0f);
        link->sector = m_10;
        link->second = this;
        link->first = other;
    }
    if (m_10 == other->SecondSector())
    {
        link = new RHGateLink;
        g_gateLinks.InsertLast(link);
        m_2c.InsertLast(link);
        other->m_50.InsertValue(link);
        link->distance = ((RHUnk005fc3b0 &)m_20.Unk005fc110(other->m_18)).Unk005fc6a0(1.0f);
        link->sector = m_10;
        link->second = this;
        link->first = other;
    }
    if (m_0c == other->FirstSector())
    {
        link = new RHGateLink;
        g_gateLinks.InsertLast(link);
        m_50.InsertLast(link);
        other->m_2c.Append(link);
        link->distance = ((RHUnk005fc3b0 &)m_18.Unk005fc110(other->m_20)).Unk005fc6a0(1.0f);
        link->sector = m_0c;
        link->second = this;
        link->first = other;
    }
    if (m_0c == other->SecondSector())
    {
        link = new RHGateLink;
        g_gateLinks.InsertLast(link);
        m_50.InsertLast(link);
        other->m_50.InsertValue(link);
        link->distance = ((RHUnk005fc3b0 &)m_18.Unk005fc110(other->m_18)).Unk005fc6a0(1.0f);
        link->sector = m_0c;
        link->second = this;
        link->first = other;
    }
}

// SYNTHETIC: GAME 0x0051aa90
// RHUnk0051a5e0::~RHUnk0051a5e0

// Parked: permission-call cross-jumping and common return block placement differ.
// STUB: GAME 0x0051abe0
bool RHUnk0051aa00::FUN_0051abe0(bool first, RHElementActor *actor, bool, bool, bool force)
{
    if (!force && m_88 == 8)
        goto fail;
    if (m_8c[0] && m_b4[0] && (*(unsigned *)((char *)actor + 4) & 0xf) == 0xc)
        return ((RHSectorGateCalls *)this)->FUN_0057deb0(actor, first);
    if (!*((char *)this + 8))
        goto fail;
    switch (m_88)
    {
    case 1:
    {
        unsigned flags;
        flags = *(unsigned *)((char *)actor + 4);
        if ((flags & 0xf) == 0xc)
        {
            if (m_8c[0])
            {
                if (!static_cast<RHElementActorPC *>(actor)->HasContextualAction(0x1c))
                    goto fail;
                return *(bool *)&m_8c[3];
            }
            break;
        }
        if ((flags & 0xf) != 4)
            goto fail;
        if (first && *(int *)((char *)m_10 + 0xfc) >= *(unsigned short *)((char *)m_10 + 0xf0))
            goto fail;
        flags &= 0x1f;
        if (flags == 4)
            return (unsigned int)!m_8c[2];
        if (flags != 0x14 || ((RHMalignityActorCalls *)actor)->Vf4())
            goto fail;
        return (unsigned int)!m_8c[1];
    }
    case 2:
    {
        unsigned flags = *(unsigned *)((char *)actor + 4);
        if ((flags & 0xf) == 0xc)
        {
            if (m_8c[0])
            {
                if (!static_cast<RHElementActorPC *>(actor)->HasContextualAction(0x1c))
                    goto fail;
                return *(bool *)&m_8c[3];
            }
            break;
        }
        if ((flags & 0xf) != 4)
            goto fail;
        if (first && *(int *)((char *)m_10 + 0xfc) >= *(unsigned short *)((char *)m_10 + 0xf0))
            goto fail;
        flags &= 0x1f;
        if (flags == 4)
            goto fail;
        if (flags != 0x14 || ((RHMalignityActorCalls *)actor)->Vf4())
            goto fail;
        return (unsigned int)!m_8c[1];
    }
    case 0:
    case 3:
    case 7:
    case 8:
    {
        unsigned flags = *(unsigned *)((char *)actor + 4);
        if (flags == 0x103)
            return (unsigned int)!m_8c[2];
        if ((flags & 0xf) == 0xc)
        {
            if (m_8c[0])
            {
                if (!static_cast<RHElementActorPC *>(actor)->HasContextualAction(0x1c))
                    goto fail;
                return *(bool *)&m_8c[3];
            }
            break;
        }
        if ((flags & 0xf) == 4)
        {
            if ((flags & 0x1f) == 4)
                return (unsigned int)!m_8c[2];
            if ((flags & 0x1f) == 0x14)
                return (unsigned int)!m_8c[1];
        }
        if ((flags & 7) == 0 && *(int *)((char *)actor + 0x1d0) == 7)
            return (unsigned int)!m_8c[2];
        goto fail;
    }
    case 4:
    case 5:
    case 6:
        if ((*(unsigned *)((char *)actor + 4) & 7) == 4 && ((RHMalignityActorCalls *)actor)->Vf4())
            goto fail;
        return ((RHSectorLift *)m_10)->FUN_0057de30(actor);
    default:
        break;
    }
    return true;
fail:
    return false;
}

// FUNCTION: GAME 0x0051ae30
bool RHUnk0051aa00::Serialize(SBFile &file)
{
    // STRING: GAME 0x006b05fc
    RHSerializeName(file, "RHDoor");

    if (file.Access(&m_8c[0], 1) < 0)
    {
        SBString *err = file.GetError();
        const char *reason = err->m_chars ? err->m_chars : "";
        SBAssert(0,
                 // STRING: GAME 0x006b05e0
                 "P:\\Robin Hood\\RHGate.cpp",
                 413, "Serialize failed reason is %s", reason);
        return false;
    }

    if (file.Access(&m_8c[1], 1) < 0)
    {
        SBString *err = file.GetError();
        const char *reason = err->m_chars ? err->m_chars : "";
        SBAssert(0, "P:\\Robin Hood\\RHGate.cpp", 414, "Serialize failed reason is %s", reason);
        return false;
    }

    if (file.Access(&m_8c[2], 1) < 0)
    {
        SBString *err = file.GetError();
        const char *reason = err->m_chars ? err->m_chars : "";
        SBAssert(0, "P:\\Robin Hood\\RHGate.cpp", 415, "Serialize failed reason is %s", reason);
        return false;
    }

    if (file.Access(&m_8c[3], 1) < 0)
    {
        SBString *err = file.GetError();
        const char *reason = err->m_chars ? err->m_chars : "";
        SBAssert(0, "P:\\Robin Hood\\RHGate.cpp", 416, "Serialize failed reason is %s", reason);
        return false;
    }

    if (file.Access(&m_b4[0], 1) < 0)
    {
        SBString *err = file.GetError();
        const char *reason = err->m_chars ? err->m_chars : "";
        SBAssert(0, "P:\\Robin Hood\\RHGate.cpp", 418, "Serialize failed reason is %s", reason);
        return false;
    }

    if (file.Access(&m_b4[2], 2) < 0)
    {
        SBString *err = file.GetError();
        const char *reason = err->m_chars ? err->m_chars : "";
        SBAssert(0, "P:\\Robin Hood\\RHGate.cpp", 419, "Serialize failed reason is %s", reason);
        return false;
    }

    if (file.Access(&m_b4[4], 2) < 0)
    {
        SBString *err = file.GetError();
        const char *reason = err->m_chars ? err->m_chars : "";
        SBAssert(0, "P:\\Robin Hood\\RHGate.cpp", 420, "Serialize failed reason is %s", reason);
        return false;
    }

    return true;
}

// FUNCTION: GAME 0x0051b110
void RHUnk0051aa00::AdaptPoints()
{
    switch (m_88)
    {
    case 2:
    {
        const SBGeoPoint2D &anchor = m_94;
        SBGeoPoint2D &endpoint = m_20;
        SBGeoVector2D direction(endpoint.Unk005fc110(anchor));
        direction.FUN_005fc7c0(1.0f);
        direction.FUN_005fc4d0(60.0f);
        endpoint = anchor;
        endpoint.FUN_005fc1e0(direction);
        return;
    }
    case 4:
    {
        const RHSectorLift *lift = static_cast<const RHSectorLift *>(m_10);
        if (lift->m_f0 != 3)
            return;
        const SBGeoPoint2D &anchor = m_94;
        SBGeoPoint2D &endpoint = m_20;
        SBGeoVector2D direction(endpoint.Unk005fc110(anchor));
        direction.FUN_005fc7c0(1.0f);
        direction.FUN_005fc4d0(60.0f);
        endpoint = anchor;
        endpoint.FUN_005fc1e0(direction);
        return;
    }
    case 6:
    {
        const RHSectorLift *lift = static_cast<const RHSectorLift *>(m_10);
        if (lift->m_f0 != 3)
            return;
        const SBGeoPoint2D &anchor = m_94;
        SBGeoPoint2D &endpoint = m_20;
        SBGeoVector2D direction(endpoint.Unk005fc110(anchor));
        direction.FUN_005fc7c0(1.0f);
        direction.FUN_005fc4d0(65.0f);
        endpoint = anchor;
        endpoint.FUN_005fc1e0(direction);
        return;
    }
    default:
        return;
    }
}

// STUB: GAME 0x0051b2a0
void RHUnk0051aa00::Unk0051b2a0(SBFile &file, RHSectorBuilding *building)
{
    RHFastFindGrid *grid = g_unk0x6c0a9c;
    unsigned char type;
    short x;
    short y;
    unsigned short sector;
    unsigned short layer;
    file.Access(&type, sizeof(type));
    unsigned doorType = type;
    m_88 = doorType;
    file.Access(&m_08, sizeof(m_08));
    file.Access(&m_8c[0], 1);
    file.Access(&m_8c[3], 1);
    file.Access(&m_8c[1], 1);
    file.Access(&m_8c[2], 1);
    file.Access(&m_8c[4], 1);
    file.Access(&m_8c[7], 1);
    file.Access(&m_8c[5], 1);
    file.Access(&m_8c[6], 1);
    m_ac = new RHUnk0057ed80;
    m_ac->Unk0057cd60(file, false);
    file.Access(&x, 2);
    file.Access(&y, 2);
    file.Access(&sector, 2);
    file.Access(&layer, 2);
    unsigned short highestLayer = layer;
    SBGeoPoint2D &firstPoint = m_18;
    firstPoint.Set(x, y);
    m_14 = highestLayer;
    RHUnk0057d490 *firstSector = static_cast<RHUnk0057d490 *>(grid->m_sectors[sector]);
    m_0c = firstSector;
    firstSector->FUN_0057d760(this, true);
    file.Access(&x, 2);
    file.Access(&y, 2);
    m_94.Set(x, y);
    file.Access(&x, 2);
    file.Access(&y, 2);
    file.Access(&sector, 2);
    file.Access(&layer, 2);
    if (layer > highestLayer && layer != g_unk0x6c0a9c->LayerCount())
        highestLayer = layer;
    SBGeoPoint2D &secondPoint = m_20;
    secondPoint.Set(x, y);
    RHSector *secondSector = building;
    if (!secondSector)
    {
        m_16 = layer;
        secondSector = grid->m_sectors[sector];
    }
    else
    {
        unsigned short lastLayer = grid->LayerCount();
        --lastLayer;
        m_16 = (short)lastLayer;
    }
    m_10 = secondSector;
    static_cast<RHUnk0057d490 *>(secondSector)->FUN_0057d760(this, false);
    if (m_ac->Unk0060ce80())
    {
        RHUnk0057ed80 &polygon = *m_ac;
        polygon.m_gate = this;
        grid->FUN_004e8bd0(m_ac, highestLayer, true);
    }
    else
    {
        delete m_ac;
        m_ac = 0;
    }
    switch (type)
    {
    case 2:
    case 7:
        m_a0 = 0x25;
        m_9c = 6;
        m_a4 = 0x24;
        m_a8 = 6;
        break;
    case 0:
    case 1:
    case 3:
        m_9c = 6;
        m_a0 = 6;
        m_a4 = 6;
        m_a8 = 6;
        break;
    }
    AdaptPoints();
    *(float *)m_28 = secondPoint.Unk005fc110(firstPoint).Unk005fc6a0(1.0f);
    if (type > 0 && type <= 2)
        *(float *)m_28 += 100.0f;
    else
        *(float *)m_28 += 50.0f;
}

// FUNCTION: GAME 0x0051b6e0
RHUnk0051b6e0::RHUnk0051b6e0(RHUnk0051e1e0 *first, RHUnk0051e1e0 *second)
{
    m_kind = 2;
    m_08 = 1;
    m_88 = first;
    m_8c = second;
    m_20 = *(SBGeoPoint2D *)((char *)first + 4);
    {
        SBGeoVector2D direction(*(SBGeoVector2D *)((char *)first + 0xc));
        m_20.FUN_005fc1e0(direction);
    }
    m_20.m_x *= 0.5f;
    m_20.m_y *= 0.5f;
    m_18 = *(SBGeoPoint2D *)((char *)second + 4);
    {
        SBGeoVector2D direction(*(SBGeoVector2D *)((char *)second + 0xc));
        m_18.FUN_005fc1e0(direction);
    }
    m_18.m_x *= 0.5f;
    m_18.m_y *= 0.5f;
    m_10 = (RHSector *)first->Owner();
    m_0c = (RHSector *)second->Owner();
    ((RHUnk0057d490 *)m_10)->FUN_0057d760(this, false);
    ((RHUnk0057d490 *)m_0c)->FUN_0057d760(this, true);
    m_16 = first->GetLayer();
    m_14 = second->GetLayer();
    *(float *)m_28 = ((RHUnk005fc3b0 &)m_20.Unk005fc110(m_18)).Unk005fc6a0(1.0f) + 200.0f;
}
