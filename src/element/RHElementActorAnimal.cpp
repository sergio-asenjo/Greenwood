#include "RHElementActorAnimal.h"
#include "RHSeekPoint.h"
#include "RHSequenceConstructionCalls.h"
#include "RHSequenceManager.h"
#include "RHFastFindGridCore.h"
#include <stdlib.h>

DECOMP_SIZE_ASSERT(SBGeoPoint2D, 0x08)
DECOMP_SIZE_ASSERT(RHUnk005fc3b0, 0x08)
DECOMP_SIZE_ASSERT(SBGeoBoundingBox2D, 0x14)
DECOMP_SIZE_ASSERT(RHAnimalNoisePosition, 0x10)
DECOMP_SIZE_ASSERT(RHAnimalSprite, 0xe4)
DECOMP_SIZE_ASSERT(RHElementActorAnimal, 0x220)

// GLOBAL: GAME 0x006ae2e4
unsigned short RHElementActorAnimal::marrWalkDistance[9] = {20, 80, 60, 5, 20, 10, 60, 10, 80};
// GLOBAL: GAME 0x006ae2f8
unsigned short RHElementActorAnimal::marrWaitTime[9] = {50, 20, 50, 10, 20, 10, 80, 10, 50};
// GLOBAL: GAME 0x006ae30c
unsigned short RHElementActorAnimal::marrMaxTurnAngle[9] = {2, 4, 1, 8, 3, 7, 1, 6, 2};
// GLOBAL: GAME 0x006ae320
unsigned short RHElementActorAnimal::marrRunProbability[9] = {5, 40, 5, 0, 30, 20, 10, 50, 30};
// GLOBAL: GAME 0x006ae334
unsigned short RHElementActorAnimal::marrTerritoryEdgeLength[9] = {0xffff, 0xffff, 200, 80, 50, 0xffff, 50, 0xffff, 0xffff};
// GLOBAL: GAME 0x006ae348
unsigned short RHElementActorAnimal::marrStartleBoxEdgeLength[9] = {0, 20, 0, 30, 0, 50, 0, 0, 0};
// GLOBAL: GAME 0x006ae35c
unsigned short RHElementActorAnimal::marrRestlessBoxEdgeLength[9] = {0, 200, 0, 200, 50, 50, 0, 0, 0};

// FUNCTION: GAME 0x0046ec50
void RHElementActorAnimal::Think(RHanimalStimulusType stimulus)
{
    if (m_1c5)
        return;
    switch (m_1d4)
    {
    case 0:
        switch (stimulus)
        {
        case 5:
            GetRestless();
            break;
        case 1:
            ThisIsYourNewHome();
            break;
        case 3:
            WalkSomewhere();
            break;
        case 4:
            Startle();
            break;
        }
        break;
    case 1:
        switch (stimulus)
        {
        case 0:
            if (m_21c)
                WalkSomewhere();
            else
                m_1d4 = 0;
            break;
        case 1:
            ThisIsYourNewHome();
            break;
        case 3:
            WalkSomewhere();
            break;
        case 4:
            Startle();
            break;
        case 5:
            GetRestless();
            break;
        }
        break;
    case 2:
        switch (stimulus)
        {
        case 0:
            m_1d4 = 0;
            break;
        case 1:
            ThisIsYourNewHome();
            break;
        case 4:
            Startle();
            break;
        case 5:
            GetRestless();
            break;
        }
        break;
    case 3:
        switch (stimulus)
        {
        case 0:
            m_1d4 = 0;
            break;
        case 1:
            ThisIsYourNewHome();
            break;
        case 4:
            Startle();
            break;
        case 5:
            GetRestless();
            break;
        }
        break;
    case 4:
    case 5:
        switch (stimulus)
        {
        case 0:
            if (m_1d0 != 0 && m_1d0 != 7)
                Flee(false);
            else
                m_1d4 = 0;
            break;
        case 1:
            ThisIsYourNewHome();
            break;
        case 6:
            m_1d4 = 5;
            Flee(false);
            break;
        }
        break;
    }
    if (m_1bc != m_1d4)
        m_1b8 = 0;
}

// FUNCTION: GAME 0x0046edd0
bool RHElementActorAnimal::GoTo(const SBGeoPoint2D &destination, unsigned short flags)
{
    if (destination.m_x > 0.0f && g_pEngine->m_4730 > destination.m_x &&
        destination.m_y > 0.0f && g_pEngine->m_4734 > destination.m_y)
    {
        if (flags & 0x10)
        {
            RHPositionInterface *position = m_50->Position();
            void *box = position->Unk0055fa10(position->m_88);
            if (!g_unk0x6c0a9c->Unk004f9170(m_50->m_24, destination, m_50->m_de, box))
                return false;
        }
        int animation;
        if (!(flags & 8) && (flags & 1) &&
            ((RHAnimalConversion *)((RHUnk005b5e00 *)m_50)->Unk())->m_4->m_14 != 0xffff)
            animation = 10;
        else
            animation = 6;
        m_5c->Unk0058a940("", 0, new RHUnk00588530(1, 0x14, this, animation, destination, 0, 0.0f, 0));
        return true;
    }
    return false;
}

// FUNCTION: GAME 0x0046ef30
void RHElementActorAnimal::WalkSomewhere()
{
    RHUnk005fc3b0 direction;
    unsigned short species = m_1d0;
    if (!m_1e0.FUN_00608400(m_50->m_24))
    {
        GoTo(m_1e0.FUN_00608f40(), 0);
        m_1d4 = 2;
        m_1da = rand() % marrWaitTime[species];
    }
    else
    {
        unsigned char turn = (unsigned char)marrMaxTurnAngle[species] + (unsigned char)m_1dc;
        char delta = rand() % (turn * 2 + 1) - turn;
        unsigned short heading = m_50->m_d8;
        unsigned char sector = (heading + delta) & 0xf;
        unsigned short walk = marrWalkDistance[species];
        unsigned short distance = rand() % walk + walk / 5;
        unsigned short flags;
        if (!m_21c && rand() % 100 >= marrRunProbability[species])
        {
            flags = 0x14;
        }
        else
        {
            flags = 0x15;
            distance += walk;
        }
        direction.Unk005fcd40(sector, 1.0f);
        direction.FUN_005fc4d0(distance);
        if (GoTo(m_50->m_24.Unk005fc190(direction), flags))
        {
            if (m_1d4 == 0)
            {
                m_1d4 = 2;
                m_1da = rand() % marrWaitTime[species];
            }
            else
                m_1dc = 0;
        }
        else if (m_1dc < 8)
        {
            m_1da = 0;
            m_1dc++;
        }
    }
}

// FUNCTION: GAME 0x0046f160
void RHElementActorAnimal::Startle()
{
    RHUnk005fc3b0 direction;
    switch (m_1d0)
    {
    case 1:
    case 3:
    case 5:
        direction.FUN_005fc430(m_50->m_24.Unk005fc110(m_1c8));
        if (direction.m_x != 0.0f || direction.m_y != 0.0f)
        {
            direction.FUN_005fc7c0(1.0f);
            direction.FUN_005fc4d0(marrWalkDistance[m_1d0]);
            GoTo(m_50->m_24.Unk005fc190(direction), 0x15);
            m_1d4 = 3;
        }
        break;
    }
}

// FUNCTION: GAME 0x0046f290
void RHElementActorAnimal::GetRestless()
{
    bool noise;
    float radius;
    SBGeoPoint2D point;
    point = m_50->m_24;
    RHAnimalNoisePosition position;
    position.m_x = point.m_x;
    position.m_y = point.m_y;
    int value = m_50->m_e0;
    position.m_8 = value;
    unsigned short level = m_50->m_de;
    position.m_c = level;
    int species = m_1d0;
    switch (species)
    {
    case 5:
        radius = m_50->m_18;
        RHElementActorNPC::Noise(5, position, radius, 0);
        noise = true;
        break;
    case 3:
        radius = m_50->m_18;
        RHElementActorNPC::Noise(6, position, radius, 0);
        noise = true;
        break;
    case 1:
        radius = m_50->m_18;
        RHElementActorNPC::Noise(4, position, radius, 0);
        noise = true;
        break;
    case 0:
    case 2:
    case 4:
    case 6:
    case 7:
        noise = false;
        break;
    }
    if (noise)
    {
        m_1d4 = 1;
        Think((RHanimalStimulusType)0);
    }
}

static inline void RHAnimalTurnToFlee(RHUnk005fc3b0 &direction)
{
    unsigned char heading = direction.FUN_005fcc50(1.0f);
    direction.Unk005fcd40((heading + 15 + rand() % 3) % 15, 1.0f);
    direction.FUN_005fc4d0(50 + rand() % 50);
}

static inline float RHAnimalRandomStopDistance(const SBGeoVector2D &separation)
{
    unsigned short range = (unsigned short)(separation.FUN_005fc700(1.0f) * 0.5f + 1.0f);
    return (float)(rand() % range);
}

// STUB: GAME 0x0046f3c0
void RHElementActorAnimal::Flee(bool useNearestSeekPoint)
{
    SBGeoPoint2D origin;
    RHUnk00613e90 firstPoint, secondPoint;
    RHUnk005fc3b0 direction;
    SBGeoVector2D otherDirection;
    RHElementActor *actor = reinterpret_cast<RHElementActor *>(this);
    if (!actor->m_12)
        return;

    RHSequence *sequence;
    switch (m_1d0)
    {
    case 0:
    {
        RHSeekPoint *seek;
        if (useNearestSeekPoint)
            seek = static_cast<RHSeekPoint *>(GetNearestSeekPoint(50));
        else
            seek = static_cast<RHSeekPoint *>(actor->FUN_0046d750(m_1c8, (rand() + 50) & 1000));
        m_1c4 = true;
        unsigned short level = 1;
        sequence = new RHSequence;
        m_1d4 = 5;
        (new RHUnk00584d60(level++, 0x91, this))->AppendToSequence(sequence);
        if (seek)
        {
            if (!sequence->FUN_00582640(level, this, 10, m_50->m_24, m_50->Position()->m_dc, m_50->m_de,
                    SBGeoPoint2D(seek->Position().x, seek->Position().y), seek->Position().area,
                    seek->Position().layer, 0, RHAnimalRandomStopDistance(m_1c8.Unk005fc110(m_50->m_24)),
                    0, 1.0f))
            {
                delete sequence;
                return;
            }
        }
        else
        {
            bool allowed;
            unsigned short attempts = 0;
            do
            {
                RHAnimalTurnToFlee(direction);
                RHPositionInterface *position = m_50->Position();
                void *box = position->Unk0055fa10(position->m_88);
                allowed = g_unk0x6c0a9c->Unk004f9170(origin, origin.Unk005fc190(direction), m_50->m_de, box);
                ++attempts;
            } while (!allowed && attempts < 20);
            if (allowed)
            {
                RHSequenceElementMovement *move = new RHSequenceElementMovement(level++, 0x14, this, 10,
                    origin.Unk005fc190(direction), 0, 0.0f, 1);
                move->AppendToSequence(sequence);
            }
        }
        break;
    }
    default:
        if (useNearestSeekPoint)
        {
            RHSeekPoint *seek = static_cast<RHSeekPoint *>(GetNearestSeekPoint(50));
            m_1c4 = true;
            m_1d4 = 5;
            if (!seek)
                return;
            unsigned short level = 1;
            sequence = new RHSequence;
            if (!sequence->FUN_00582640(level, this, 10, m_50->m_24, m_50->Position()->m_dc, m_50->m_de,
                    SBGeoPoint2D(seek->Position().x, seek->Position().y), seek->Position().area,
                    seek->Position().layer, 0, 0.0f, 0, 1.0f))
            {
                delete sequence;
                return;
            }
            break;
        }
        origin = m_50->m_24;
        direction.FUN_005fc430(origin.Unk005fc110(m_1c8));
        m_1d4 = 5;
        if (direction.FUN_005fc700(1.0f) <= m_fleeDistance)
        {
            bool moved;
            unsigned short attempts = 0;
            do
            {
                RHAnimalTurnToFlee(direction);
                moved = GoTo(origin.Unk005fc190(direction), 0x15);
                ++attempts;
            } while (!moved && attempts < 20);
        }
        return;
    }
    RHSequenceManager::Instance()->Launch("", 0, sequence);
}

#include "RHSeqList.h"
#include "RHScriptListCore.h"
#include "RHActorGridCalls.h"

#include "RHArtificialIntelligenceCore.h"
#define g_unk0x006c06f0 RHArtificialIntelligence::marraySeekPoints

struct RHAnimalSeekPosition
{
    float x;
    float y;
    void *area;
    unsigned layer;
};

inline RHAnimalSeekPosition RHAnimalSeekPositionAt(void *point)
{
    return *(RHAnimalSeekPosition *)((char *)point + 4);
}

inline void RHAnimalSetSeekPoint(SBGeoPoint2D &point, float x, float y)
{
    point.m_x = x;
    point.m_y = y;
}

class RHAnimalSeekList : public RHSeqList
{
public:
    RHAnimalSeekList(const char &allocator) : RHSeqList(allocator) { m_valid = true; }
    ~RHAnimalSeekList()
    {
        RHSeqNode *head = m_head;
        RHSeqNode *node = head->m_next;
        while (node != head)
        {
            RHSeqNode *removed = node;
            node = node->m_next;
            removed->m_prev->m_next = removed->m_next;
            removed->m_next->m_prev = removed->m_prev;
            operator delete(removed);
            --m_count;
        }
        head = m_head;
        node = head->m_next;
        while (node != head)
        {
            RHSeqNode *removed = node;
            node = node->m_next;
            ((RHUnk0046eb30 *)this)->erase(RHScriptIter((RHScriptNode *)removed));
        }
        operator delete(m_head);
        m_head = 0;
        m_count = 0;
    }
};

// STUB: GAME 0x0046faf0
void *RHElementActorAnimal::GetNearestSeekPoint(unsigned short radius)
{
    SBGeoPoint2D point;
    char allocator;
    RHAnimalSeekList sectors(allocator);
    SBGeoPoint2D origin;
    RHActorGridCalls *grid = (RHActorGridCalls *)g_unk0x6c0a9c;
    void *result = 0;
    float nearest = 65535.0f;
    origin = m_50->m_24;
    origin.m_x += rand() % (radius * 2) - radius;
    origin.m_y += rand() % (radius * 2) - radius;
    void **first = *(void ***)((char *)&g_unk0x006c06f0 + 4);
    unsigned short count = first ? *(void ***)((char *)&g_unk0x006c06f0 + 8) - first : 0;
    for (unsigned index = 0; index < count; ++index)
    {
        void *seek = (*(void ***)((char *)&g_unk0x006c06f0 + 4))[index];
        RHAnimalSetSeekPoint(point, RHAnimalSeekPositionAt(seek).x, RHAnimalSeekPositionAt(seek).y);
        float distance = origin.Unk005fc110(point).FUN_005fc700(1.0f);
        if (distance < nearest &&
            ((void *)m_50->m_e0 == RHAnimalSeekPositionAt(seek).area ||
             grid->FUN_004f9a80(&sectors, (RHElementActor *)this, m_50->m_24,
                 (void *)m_50->m_e0, m_50->m_de, point,
                 RHAnimalSeekPositionAt(seek).area, RHAnimalSeekPositionAt(seek).layer, 0)))
        {
            nearest = distance;
            result = seek;
        }
    }
    return result;
}

// FUNCTION: GAME 0x0046fe00
void RHElementActorAnimal::ThisIsYourNewHome()
{
    RHUnk005fc3b0 half;
    float length = (unsigned short)(marrTerritoryEdgeLength[m_1d0] >> 1);
    half.FUN_005fc430(SBGeoVector2D(length, length));
    ((RHMobileUnk00607da0 *)&m_1e0)->FUN_00607da0((const RHMobileUnk00607da0 &)SBGeoBoundingBox2D(m_50->m_24.FUN_005fc200(half), m_50->m_24.Unk005fc190(half)));
}
