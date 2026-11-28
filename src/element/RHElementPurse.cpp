// RHElementPurse.cpp — translation unit with __FILE__ evidence at 0x004b9830
// ("P:\Robin Hood\RHElementPurse.cpp", symbols/functions-by-file.tsv).
//
// BINDING (0x004b9830 -> RHElementPurse::Serialize(SBFile&)):
//   - TU:        rhelementpurse.cpp (embedded __FILE__ string 0x006aed9c).
//   - Class:     RHElementPurse (symbols/oracle-correlation.tsv:
//                rhelementpurse -> class RHElementPurse, 14 methods).
//   - Method:    RHElementPurse::Serialize(SBFile&) — the Mac oracle's
//                rhelementpurse.cpp has exactly one such method
//                (symbols/mac-functions-by-file.tsv: 0x000d8ca4 Serialize).
//   - Signals:
//       * the function's first act writes the tag "RHElementPurse" (string
//         0x006aedc0) via 0x005e1b70 — the name matches the TU's class;
//       * SBFile::Access 0x005f52b0 on this+0x168 (size 2) with the
//         "Serialize failed reason is %s" assert pattern (format 0x006a7390,
//         empty fallback 0x006773d0) — the exact serializer idiom seen in
//         RHSword::SerializePointer;
//       * the tail is a direct call to 0x004b7500 with `this` unchanged, and
//         0x004b7500 is the rhelementprojectile.cpp function that first writes
//         the tag "RHElementProjectile" (string 0x006aed88) — i.e. the base
//         RHElementProjectile::Serialize is invoked last on the same object.
//
// The `// STRING:` markers pin the literals to their original Game.exe
// addresses: the original is a fixed-base EXE, so its absolute string pointers
// carry no relocation records and reccmp cannot discover them by scanning.
// ("" 0x006773d0 and the format 0x006a7390 are annotated once, in
// src/RHSword.cpp; references here resolve to the same pooled entities. The
// base's tag 0x006aed88 / __FILE__ belong to rhelementprojectile.cpp and are
// deliberately not annotated here.)

#include "SBNullstr.h"
#include "RHElementPurse.h"
#include "RHEngineWidenedCalls.h"
#include "RHSpriteCore.h"
#include "RHSpriteCore.h"
#include "RHEngineSerializationCalls.h"
#include "RHEngine.h"
#include "RHSoundCore.h"
#include <list>
#include <algorithm>

class RHEngine;
extern RHEngine *g_pEngine;
#include "RHSoundInstance.h"

DECOMP_SIZE_ASSERT(RHElementPurse, 0x16c)

// SYNTHETIC: GAME 0x0049d390
// RHElementPurse::~RHElementPurse

// FUNCTION: GAME 0x004b90f0
RHElementPurse::RHElementPurse(void *victim) : RHElementProjectile(4, victim), m_unk168(0)
{
    m_b0 = 7;
}

// SYNTHETIC: GAME 0x004b9180
// RHElementPurse::`scalar deleting destructor'

// FUNCTION: GAME 0x004b9200
int RHElementPurse::FUN_004b8da0() const
{
    return 506;
}

// FUNCTION: GAME 0x004b9210
unsigned RHElementPurse::V68()
{
    return 7;
}

// FUNCTION: GAME 0x004b97c0
char RHElementPurse::FUN_004b9f40()
{
    if (*((char *)this + 0x132)) {
        char result = RHElementProjectile::FUN_004b9f40();
        (*(RHEngineWidenedCalls **)((char *)this + 0x50))->FUN_005b7f60(3);
        return result;
    }
    RHSprite *sprite = *(RHSprite **)((char *)this + 0x50);
    if (*(unsigned *)((char *)sprite + 0x1dc) != 0xc5 && *(unsigned *)((char *)this + 0xb4) != 0xc5) {
        *(unsigned *)((char *)this + 0xb4) = 0xc5;
        sprite->FUN_005bd450();
        m_50->FUN_005b76e0(0xc5, 0);
    }
    (*(RHEngineWidenedCalls **)((char *)this + 0x50))->FUN_005b7f60(8);
    return true;
}

// FUNCTION: GAME 0x004b9830
bool RHElementPurse::Serialize(SBFile &file)
{
    // STRING: GAME 0x6aedc0
    RHSerializeName(file, "RHElementPurse");

    if (file.Access(&m_unk168, 2) < 0)
    {
        SBString *err = file.GetError();
        const char *reason = err->m_chars ? err->m_chars : "";
        SBAssert(0,
                 // STRING: GAME 0x6aed9c
                 "P:\\Robin Hood\\RHElementPurse.cpp",
                 240,
                 "Serialize failed reason is %s",
                 reason);
        return false;
    }

    return ((RHElementProjectile *)this)->RHElementProjectile::Serialize(file);
}

// FUNCTION: GAME 0x004b98a0
unsigned short RHElementPurse::FUN_004b98a0()
{
    std::list<RHElementCoin *> &coins = *(std::list<RHElementCoin *> *)((char *)this + 0x15c);
    unsigned short amount = 0;
    for (std::list<RHElementCoin *>::iterator coin = coins.begin(); coin != coins.end(); ++coin) {
        if (*((char *)*coin + 0x12)) {
            amount += 10;
            g_pEngine->RemoveElement((RHElement *)*coin, false, true);
        }
    }
    coins.clear();
    return amount;
}

struct RHPurseCoinNode
{
    RHPurseCoinNode *next;
    RHPurseCoinNode *prev;
    RHElementCoin *data;
};

struct RHPurseCoinList
{
    char allocator;
    RHPurseCoinNode *head;
    unsigned count;
};

// FUNCTION: GAME 0x004b9920
void RHElementPurse::AddChild(RHElementCoin *coin)
{
    std::list<RHElementCoin *> &coins = *(std::list<RHElementCoin *> *)((char *)this + 0x15c);
    if (std::find(coins.begin(), coins.end(), coin) == coins.end())
    {
        RHPurseCoinList &list = *(RHPurseCoinList *)((char *)this + 0x15c);
        RHPurseCoinNode *next = list.head;
        RHPurseCoinNode *previous = next->prev;
        RHPurseCoinNode *node = (RHPurseCoinNode *)::operator new(sizeof(RHPurseCoinNode));
        node->next = next ? next : node;
        node->prev = previous ? previous : node;
        next->prev = node;
        node->prev->next = node;
        new (&node->data) RHElementCoin *(coin);
        ++list.count;
    }
}

// FUNCTION: GAME 0x004b9990
void RHElementPurse::FUN_004b9990()
{
    char *sprite = *(char **)((char *)this + 0x50);
    int sound;
    switch (*(unsigned *)(sprite + 0xfc)) {
    case 0:
        sound = 0x1e1;
        break;
    case 1:
        sound = 0x1f4;
        break;
    case 2:
        sound = 0x1ed;
        break;
    case 7:
        sound = 0x1e7;
        break;
    default:
        sound = 0x1da;
        break;
    }
    ((RHSound *)g_unk0x006c1070)->FUN_005a8070(sound, *(const SBGeoPoint2D *)(sprite + 0x24), 9);
}

// Force emission: RHSword-style serializers are pulled in only when
// referenced; this non-inlinable out-of-line call keeps Serialize in the build.
void RHElementPurse::Emit(SBFile &file)
{
    FUN_004b8da0();
    V68();
    FUN_004b9f40();
    FUN_004b98a0();
    AddChild(0);
    FUN_004b9990();
    RHElementPurse::Serialize(file);
}

#include "RHElementCoin.h"
#include "RHElementActorNPC.h"
#include "RHFastFindGridCore.h"
#include "RHProjectileVector.h"

RHMalignityPosition FUN_0040ece0(const RHMalignityPosition &position, SBGeoPoint2D point);

// STUB: GAME 0x004b9220
void RHElementPurse::FUN_004b8230()
{
    SBGeoPoint2D origin;
    RHUnk00613e90 launchPoint;
    SBGeoPoint2D candidate;
    RHUnk00613e90 landingPoint;
    RHProjectileVector velocity;
    RHUnk005fc3b0 offset;
    SBGeoBoundingBox2D footprint;
    SBGeoBoundingBox2D translated;
    SBGeoPoint2D center;

    launchPoint = m_50->m_c;
    origin = m_50->m_20;
    RHUnk00571160Position position;
    m_50->GetPosition(position);
    footprint.FUN_00607da0(static_cast<RHElement *>(m_12c)->m_50->Box());
    translated.FUN_00607da0(footprint.FUN_006090d0(SBGeoVector2D(origin)));
    if (position.layer >= 0 && g_unk0x6c0a9c->FUN_004f5890(translated, position.layer)) {
        center = translated.FUN_00608f40();
        position.x = center.m_x;
        position.y = center.m_y;
    }
    RHAnimalNoisePosition noise = {position.x, position.y, reinterpret_cast<int>(position.area), position.layer};
    RHElementActorNPC::Noise(9, noise, m_50->m_c.z, 0);
    RHMalignityPosition launch = {position.x, position.y, position.area, position.layer};

    for (int remaining = 5; remaining != 0; --remaining) {
        RHElementCoin *coin = new RHElementCoin(0);
        coin->Create(true);
        coin->SetQuantity(1);
        RHMalignityPosition landing = launch;
        for (unsigned short attempt = 0; attempt < 7; ++attempt) {
            offset.Unk005fcd40(rand() & 15, 0.57357645f);
            offset.FUN_005fc4d0((float)((rand() & 31) + 10));
            candidate = origin.Unk005fc190(offset);
            if (m_50->m_da != 0xffff &&
                g_unk0x6c0a9c->Unk004f9170(center, candidate, m_50->m_da, &footprint)) {
                landing = FUN_0040ece0(launch, offset);
                break;
            }
        }
        RHUnk00571160Position gridPoint = {landing.x, landing.y, landing.area, static_cast<short>(landing.layer)};
        landingPoint = g_unk0x6c0a9c->PositionToPoint3D(gridPoint);
        velocity = ComputeInitialThrowVelocity(RHProjectileVector(landingPoint.FUN_005df550(launchPoint)),
                                               3.0f, 0.1f, 0, 0);
        coin->ComputeTrajectory(launchPoint, velocity);
        coin->m_50->m_e0 = landing.layer;
        coin->m_50->m_e4 = landing.area;
        coin->FUN_004b9f40();
        coin->impactPosition = launch;
        coin->m_sourcePurse = this;
        g_pEngine->AddElement(coin, false, true);
        m_coins.push_back(coin);
    }
    m_unk168 -= 5;
    FUN_004b9990();
    m_12 = 0;
}
