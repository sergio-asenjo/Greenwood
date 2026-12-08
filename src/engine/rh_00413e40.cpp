#include "SBNullstr.h"
#include "RHEngine.h"
#include "RHArtificialIntelligenceCore.h"
#include "RHElementActorNPC.h"
#include "RHFastFindAmbushArray.h"
#include "RHFastFindGridCore.h"
#include "RHFastFindSeekArray.h"
#include "RHGate.h"
#include "RHSectorActorList.h"
#include "RHSectorBuilding.h"
#include "RHSpriteListStorage.h"
#include "RHUnk005223a0.h"
#include "RHUnk00613e90.h"
#include <stddef.h>
#include <string.h>

extern unsigned char g_unk0x006c06ca;
extern bool g_unk0x006c0754;
extern bool g_unk0x006c0788;
extern char g_consoleInvisible;
extern char g_consoleAttributes;
extern unsigned short g_unk0x006c078a;
extern unsigned short g_unk0x006c06c2;
extern RHAIConsiderationThreshold g_unk0x006c07b4;
extern bool g_unk0x006c0738;
extern bool g_unk0x006c06c0;
extern unsigned g_unk0x006c078c;
extern unsigned g_unk0x006c0780;

// GLOBAL: GAME 0x006c0690
char g_unk0x006c0690;
// GLOBAL: GAME 0x006c068b
char g_unk0x006c068b;

RHUnk00613e90 FUN_00414360(const RHMalignityPosition &position, bool mode);
SBGeoVector2D FUN_0040ec60(const RHMalignityPosition &first, SBGeoPoint2D second);

DECOMP_SIZE_ASSERT(RHUnk005223a0, 0x1c)
DECOMP_STATIC_ASSERT(offsetof(RHUnk005223a0, m_18) == 0x18)
DECOMP_STATIC_ASSERT(offsetof(RHSectorBuilding, m_occupants) == 0xf4)
DECOMP_STATIC_ASSERT(offsetof(RHUnk0057d490, m_gates) == 0x5c)

// TEMPLATE: GAME 0x004e6c10 FOLDED
// ?clear@?$list@PAVRHSectorBuilding@@V?$allocator@PAVRHSectorBuilding@@@std@@@std@@QAEXXZ

// TEMPLATE: GAME 0x0046eb80 FOLDED
// ?begin@?$list@PAVRHSectorBuilding@@V?$allocator@PAVRHSectorBuilding@@@std@@@std@@QAE?AViterator@12@XZ

// TEMPLATE: GAME 0x0046eb30 FOLDED
// ?erase@?$list@PAVRHSectorBuilding@@V?$allocator@PAVRHSectorBuilding@@@std@@@std@@QAE?AViterator@12@V312@@Z

static inline RHUnk005223a0Source RallyPointEntrance(const RHUnk0051a5e0 &gate)
{
    RHMalignityPosition entrance;
    entrance.x = gate.m_18.m_x;
    entrance.y = gate.m_18.m_y;
    entrance.layer = gate.m_14;
    entrance.area = gate.m_0c;
    RHUnk005223a0Source source;
    source.position = entrance;
    return source;
}

// STUB: GAME 0x00413e40
void FUN_00413e40()
{
    RHUnk00613e90 groundPoint;
    RHUnk00613e90 unusedVector1;
    RHUnk00613e90 unusedVector2;
    unsigned npcCount = (unsigned short)g_pEngine->m_npcs.size();
    RHElementActorNPC::FUN_00486940(0x64ff96, 0xc8ff, 0x50ff);
    g_unk0x006c06ca = 0;
    g_unk0x006c0754 = false;
    g_unk0x006c0788 = false;
    g_consoleInvisible = g_unk0x006c0690;
    SBListUnique<RHSectorBuilding *> &houses = RHArtificialIntelligence::mlistHouses;
    houses.Clear();
    g_unk0x6c0b9c->BeamDoorWaypointsIntoHouses();

    for (unsigned npcIndex = 0; npcIndex < npcCount; ++npcIndex)
    {
        RHElementActorNPC *npc = g_pEngine->m_npcs[(unsigned short)npcIndex];
        npc->Intelligence(npc->AIBaseOffsetsRef()[1])->V14();
    }

    char showAttributes = g_unk0x006c068b;
    g_unk0x006c078a = 0;
    g_unk0x006c06c2 = 0;
    g_unk0x006c07b4.weight = 0;
    g_unk0x006c07b4.value = 0;
    g_unk0x006c0738 = false;
    g_unk0x006c06c0 = false;
    g_unk0x006c078c = 0;
    g_unk0x006c0780 = 0;
    g_consoleAttributes = showAttributes;

    unsigned ambushCount = g_unk0x006c0718.size();
    for (unsigned ambushIndex = 0; ambushIndex < ambushCount; ++ambushIndex)
    {
        RHUnk00521550 *point = g_unk0x006c0718[ambushIndex];
        RHMalignityPosition position = *reinterpret_cast<RHMalignityPosition *>(&point->m_4);
        groundPoint = FUN_00414360(position, true);
        RHUnk00521550Part &projection = point->m_14;
        groundPoint.z += 32.0f;
        memcpy(&projection.m_0, &groundPoint.x, sizeof(groundPoint.x));
        point->m_34 = (unsigned short)ambushIndex;
        memcpy(&projection.m_4, &groundPoint.y, sizeof(groundPoint.y));
        memcpy(&projection.m_8, &groundPoint.z, sizeof(groundPoint.z));
    }

    while (static_cast<int>(houses.Count()) > 0)
    {
        houses.GoTo(0);
        RHSectorBuilding *house = *houses.m_current;
        typedef std::list<RHSectorBuilding *> HouseNodes;
        HouseNodes::iterator (HouseNodes::*firstHouse)() = &HouseNodes::begin;
        HouseNodes::iterator (HouseNodes::*eraseHouse)(HouseNodes::iterator) = &HouseNodes::erase;
        (houses.*eraseHouse)((houses.*firstHouse)());
        houses.m_dirty = true;

        RHSectorActorList &occupants = reinterpret_cast<RHSectorActorList &>(house->m_occupants);
        unsigned short occupantCount = occupants.m_count;
        unsigned short ordinal = 0;
        for (unsigned occupantIndex = 0; occupantIndex < occupantCount; ++occupantIndex)
        {
            occupants.Unk005c8e40((unsigned short)occupantIndex);
            if ((occupants.CurrentValue()->RHElement::m_04 & 0xf) == 4)
            {
                occupants.Unk005c8e40((unsigned short)occupantIndex);
                RHElementActorNPC *npc = static_cast<RHElementActorNPC *>(occupants.CurrentValue());
                RHArtificialIntelligence *ai = npc->Intelligence(npc->AIBaseOffsetsRef()[1]);
                *reinterpret_cast<unsigned short *>(&ai->m_1c5[1]) = ordinal++;
            }
        }

        RHMotionAreaList<void *> &gates = house->m_gates;
        unsigned gateCount = gates.size();
        if ((unsigned short)gateCount > 0)
        {
            unsigned gateIndex = 0;
            unsigned remaining = (unsigned short)gateCount;
            do
            {
                gates.GoTo(gateIndex);
                RHUnk0051a5e0 *gate = static_cast<RHUnk0051a5e0 *>(gates.Current());
                RHUnk005223a0 *point = new RHUnk005223a0(RallyPointEntrance(*gate), 100);
                point->m_18 = gate;
                ++gateIndex;
            } while (--remaining != 0);
        }
    }

    unsigned seekCount = g_unk0x006c06f0.size();
    if ((unsigned short)seekCount != 0)
    {
        unsigned seekIndex = 0;
        unsigned seekRemaining = (unsigned short)seekCount;
        do
        {
            RHSeekPoint *seek = g_unk0x006c06f0[seekIndex];
            RHFastFindPointerArray &gates = g_unk0x6c0a9c->m_gates;
            unsigned short gateCount = gates.size();
            for (unsigned short gateIndex = 0; gateIndex < gateCount; ++gateIndex)
            {
                RHUnk0051a5e0 *entry = static_cast<RHUnk0051a5e0 *>(gates.begin()[gateIndex]);
                if (entry->m_kind != 1)
                    continue;
                RHUnk0051aa00 *gate = static_cast<RHUnk0051aa00 *>(entry);
                RHMalignityPosition source;
                RHMalignityUnk00414330 *seekPosition = reinterpret_cast<RHMalignityUnk00414330 *>(seek);
                if (gate->m_88 == 1 &&
                    FUN_0040ec60(*static_cast<RHMalignityPosition *>(seekPosition->FUN_00414330(&source)),
                                 gate->FUN_00414320()).FUN_005fc700(1.0f) <= 5.0f)
                {
                    RHMalignityPosition destination;
                    destination.x = gate->m_20.m_x;
                    destination.y = gate->m_20.m_y;
                    destination.layer = gate->m_16;
                    destination.area = gate->m_10;
                    seek->m_position = destination;
                    break;
                }
            }
            ++seekIndex;
        } while (--seekRemaining != 0);
    }
}
