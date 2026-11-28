#include "SBNullstr.h"
#include "RHSectorActorList.h"
#include "RHSequenceElementMovement.h"
#include <iterator>
#include <stddef.h>
#include "RHActorTranslation.h"

// STRING: GAME 0x006b757c
#define RH_MOVEMENT_FILE "P:\\Robin Hood\\RHSequenceElementMovement.cpp"

#define RH_MOVEMENT_ACCESS(value, size, line) \
    if (file.Access(&(value), size) < 0) \
    { \
        SBString *error = file.GetError(); \
        SBAssert(0, RH_MOVEMENT_FILE, line, "Serialize failed reason is %s", error->m_chars ? error->m_chars : ""); \
        return false; \
    }

void RHSequenceElementMovement::Emit(SBFile &file, bool pointers)
{
    Serialize(file, pointers);
    FUN_00588d40(0);
    FUN_005897e0();
}

#include "RHSequenceElementCalls.h"

struct RHMovementSequenceView
{
    void *vtable;
    unsigned char type;
    char m_05[0x0b];
    int command;
    char m_14[0x34];
    void *owner;
    RHMovementSequenceView *next;
};

#include "RHSequenceGenericCalls.h"

#include "RHSequenceMovementConstruction.h"
#include "RHUnk0051f0f0.h"

DECOMP_SIZE_ASSERT(RHUnk00588530, 0x9c)
DECOMP_SIZE_ASSERT(RHSequenceOrderList, 0x18)
DECOMP_STATIC_ASSERT(offsetof(RHUnk00584d60, m_orders) == 0x18)
DECOMP_STATIC_ASSERT(offsetof(RHSequenceOrderList, m_cursor) == 0x0c)
DECOMP_STATIC_ASSERT(offsetof(RHSequenceOrderList, m_dirty) == 0x10)
DECOMP_STATIC_ASSERT(offsetof(RHSequenceOrderList, m_index) == 0x14)

// FUNCTION: GAME 0x00588270
RHSequenceElementMovement::RHSequenceElementMovement()
{
    m_84 = 0;
    m_7c = 0;
    m_78 = 0;
    m_80 = 0;
    m_68 = 0;
    m_64 = 0;
    m_04 = 4;
    m_98 = 1.0f;
}

// FUNCTION: GAME 0x005882f0
void *RHSequenceElementMovement::FUN_00584d40(unsigned int flags)
{
    this->~RHSequenceElementMovement();
    if (flags & 1)
        operator delete(this);
    return this;
}

// FUNCTION: GAME 0x00588310
RHSequenceElementMovement::RHSequenceElementMovement(unsigned short level, int command, void *actor)
    : RHUnk00584d60(level, command, actor)
{
    m_84 = 0;
    m_7c = 0;
    m_78 = 0;
    m_80 = 0;
    m_68 = 0;
    m_64 = 0;
    m_98 = 1.0f;
    m_04 = 4;
}

// FUNCTION: GAME 0x005883a0
RHSequenceElementMovement::RHSequenceElementMovement(unsigned short priority, int command, void *element, int animation,
                             const SBGeoPoint2D &destination, void *target, float speed, unsigned long flags)
    : RHUnk00584d60(priority, command, element)
{
    m_84 = target;
    m_80 = 0;
    m_7c = 0;
    m_78 = 0;
    m_6c = destination;
    m_94 = animation;
    m_8c = speed;
    m_88 = flags;
    m_68 = 0;
    m_64 = 0;
    m_04 = 4;
    m_98 = 1.0f;
}

// FUNCTION: GAME 0x00588460
RHSequenceElementMovement::RHSequenceElementMovement(unsigned short level, int command, void *actor, int value94, RHUnk0051f0f0 *line, float value8c, int value88)
    : RHUnk00584d60(level, command, actor)
{
    m_94 = value94;
    m_8c = value8c;
    m_88 = value88;
    m_80 = line;
    m_7c = 0;
    m_78 = 0;
    m_84 = 0;
    line->Center(m_6c);
    m_88 = value88 | 0x80;
    m_68 = 0;
    m_64 = 0;
    m_98 = 1.0f;
    m_04 = 4;
}

// FUNCTION: GAME 0x00588530
RHSequenceElementMovement::RHSequenceElementMovement(unsigned short level, int command, void *actor, int style, void *target, float distance, unsigned long flags)
    : RHUnk00584d60(level, command, actor)
{
    m_94 = style;
    m_8c = distance;
    m_88 = flags;
    m_84 = target;
    m_78 = 0;
    m_80 = 0;
    m_7c = 0;
    m_68 = 0;
    m_64 = 0;
    m_98 = 1.0f;
    m_04 = 4;
}

// FUNCTION: GAME 0x005885e0
RHSequenceElementMovement::RHSequenceElementMovement(unsigned short level, int command, void *actor, int value94, const SBGeoPoint2D &point, void *value78, unsigned short value74, float value8c, int value88)
    : RHUnk00584d60(level, command, actor)
{
    m_94 = value94;
    m_74 = value74;
    m_8c = value8c;
    m_88 = value88;
    m_6c = point;
    m_80 = 0;
    m_84 = 0;
    m_78 = value78;
    m_7c = 0;
    m_68 = 0;
    m_64 = 0;
    m_98 = 1.0f;
    m_04 = 4;
}

// FUNCTION: GAME 0x005886b0
RHSequenceElementMovement::RHSequenceElementMovement(unsigned short level, int command, void *actor, void *value78, const SBGeoPoint2D &point, void *value84, float value8c, int value88)
    : RHUnk00584d60(level, command, actor)
{
    m_6c = point;
    m_8c = value8c;
    m_88 = value88;
    m_84 = value84;
    m_78 = value78;
    m_80 = 0;
    m_7c = 0;
    m_68 = 0;
    m_64 = 0;
    m_98 = 1.0f;
    m_04 = 4;
}

// FUNCTION: GAME 0x00588770
RHSequenceElementMovement::RHSequenceElementMovement(unsigned short level, int command, void *actor, const SBGeoPoint2D &point, void *value78, unsigned short value90, int value88)
    : RHUnk00584d60(level, command, actor)
{
    m_6c = point;
    m_90 = value90;
    m_88 = value88;
    m_78 = value78;
    m_84 = 0;
    m_80 = 0;
    m_7c = 0;
    m_68 = 0;
    m_64 = 0;
    m_98 = 1.0f;
    m_04 = 4;
}

// FUNCTION: GAME 0x00588830
RHSequenceElementMovement::RHSequenceElementMovement(unsigned short level, int command, void *actor, int style, int value)
    : RHUnk00584d60(level, command, actor)
{
    m_94 = style;
    m_88 = value;
    m_84 = 0;
    m_80 = 0;
    m_78 = 0;
    m_7c = 0;
    m_68 = 0;
    m_64 = 0;
    m_98 = 1.0f;
    m_04 = 4;
}

// FUNCTION: GAME 0x005888d0
RHSequenceElementMovement::~RHSequenceElementMovement()
{
    delete m_68;
}

struct RHMovementOrder
{
    char m_00[0x24];
    int action;
};

struct RHMovementOrderNode
{
    RHMovementOrderNode *next;
    RHMovementOrderNode *previous;
    RHMovementOrder *value;
};

struct RHMovementOrderIterator
{
    RHMovementOrderNode *node;
    RHMovementOrderIterator(RHMovementOrderNode *value) : node(value) {}
};

struct RHUnk005c9010Iterator;
void FUN_005c9010(RHUnk005c9010Iterator &, int, std::bidirectional_iterator_tag);

class RHMovementOrderList
{
public:
    RHMovementOrder *Value(int wanted)
    {
        int size = count;
        if (dirty)
        {
            if (wanted <= (size + 1) / 2)
            {
                current = RHMovementOrderIterator(head->next);
                std::bidirectional_iterator_tag category;
                FUN_005c9010((RHUnk005c9010Iterator &)current, wanted, category);
            }
            else
            {
                current = RHMovementOrderIterator(head);
                std::bidirectional_iterator_tag category;
                FUN_005c9010((RHUnk005c9010Iterator &)current, wanted - size, category);
            }
            dirty = false;
            index = wanted;
        }
        else if (wanted != index)
        {
            int previous = index;
            if (wanted < previous)
            {
                if (wanted < (previous + 1) / 2)
                {
                    current = RHMovementOrderIterator(head->next);
                    std::bidirectional_iterator_tag category;
                    FUN_005c9010((RHUnk005c9010Iterator &)current, wanted, category);
                }
                else
                {
                    std::bidirectional_iterator_tag category;
                    FUN_005c9010((RHUnk005c9010Iterator &)current, wanted - previous, category);
                }
            }
            else if (wanted < (previous + size) / 2)
            {
                std::bidirectional_iterator_tag category;
                FUN_005c9010((RHUnk005c9010Iterator &)current, wanted - previous, category);
            }
            else
            {
                current = RHMovementOrderIterator(head);
                int distance = wanted - size;
                for (; 0 < distance; --distance)
                    current.node = current.node->next;
                for (; distance < 0; ++distance)
                    current.node = current.node->previous;
            }
            index = wanted;
        }
        return current.node->value;
    }
    char m_00[4];
    RHMovementOrderNode *head;
    int count;
    RHMovementOrderIterator current;
    bool dirty;
    int index;
};

template<class T> T &RHMovementField(void *object, unsigned offset)
{
    return *(T *)((char *)object + offset);
}

#include "RHMovementPathFinderCalls.h"

#include "RHUnk005fc3b0.h"

class RHSpriteList
{
public:
    __forceinline void FUN_005c8e40(int index) { ((RHSectorActorList *)this)->Unk005c8e40(index); }
};

#include "RHSectorActorIterator.h"


// Parked: receiver/index registers and iterator/point argument scheduling differ.
// STUB: GAME 0x00588940
void RHUnk00588530::FUN_00588940()
{
    RHOrder *order = (RHOrder *)RHMovementField<RHMovementOrderNode *>(this, 0x1c)->next->value;
    SBGeoPoint2D position;
    RHUnk005fc3b0 direction;
    m_88 &= ~4;
    switch (order->m_24)
    {
    case 6:
        order->m_24 = 8;
        break;
    case 10:
        order->m_24 = 12;
        break;
    case 16:
        order->m_24 = 17;
        break;
    default:
        ((RHActorTranslationSequenceCalls *)this)->V0c(6, true);
        return;
    }
    order->FUN_0054e730();
    int remaining = RHMovementField<int>(this, 0x20);
    for (int i = remaining - 1; i > 0; --i)
    {
        RHMovementOrderList &orders = RHMovementField<RHMovementOrderList>(this, 0x18);
        ((RHSpriteList *)&orders)->FUN_005c8e40(i);
        delete (RHOrder *)orders.current.node->value;
        RHMovementOrderNode *node = (RHMovementOrderNode *)(RHSectorActorIter((RHSectorActorNode *)orders.current.node)++).m_p;
        node->previous->next = node->next;
        node->next->previous = node->previous;
        operator delete(node);
        --orders.count;
        orders.dirty = true;
    }
    void *owner = RHMovementField<void *>(this, 0x48);
    position = RHMovementField<SBGeoPoint2D>(RHMovementField<void *>(owner, 0x50), 0x24);
    direction.FUN_005fc430(RHMovementField<SBGeoPoint2D>(order, 0x14).Unk005fc110(position));
    float distance = direction.Unk005fc6a0(1.0f);
    if (distance > 10.0f)
    {
        direction.FUN_005fc4d0(10.0f / distance);
        m_6c = position.Unk005fc190(direction);
    }
}

// FUNCTION: GAME 0x00588b20
void RHUnk00588530::FUN_00588b20()
{
    if (RHMovementField<int>(this, 0x10) == 23)
    {
        RHMovementField<RHMovementPathFinderCalls *>(g_pEngine, 0x45b8)->FUN_00553100(RHMovementField<void *>(this, 0x48));
        g_pEngine->FUN_004d2b70(RHMovementField<void *>(this, 0x48));
        RHMovementField<int>(this, 0x10) = 20;
    }
}

// Parked: cached-cursor live ranges, count guards and switch layout differ.
// STUB: GAME 0x00588b60
void RHUnk00588530::FUN_00588b60()
{
    m_88 |= 0x8000;
    switch (m_94)
    {
    case 6:
    case 16:
    case 305:
        m_94 = 10;
        break;
    case 303:
        m_94 = 304;
        break;
    }
    RHMovementOrderList &orders = RHMovementField<RHMovementOrderList>(this, 0x18);
    if (RHMovementField<int>(this, 0x58) != 3 && (unsigned short)orders.count > 0)
    {
        int count = (unsigned short)orders.count;
        int i = 0;
        do
        {
            RHMovementOrder *order = orders.Value(i);
            switch (order->action)
            {
            case 5:
            case 6:
            case 8:
            case 15:
            case 16:
            case 17:
            case 305:
                order->action = 10;
                break;
            case 303:
                order->action = 304;
                break;
            }
        } while (++i, --count != 0);
    }
    ((RHSequenceElementCalls *)this)->RHSequenceElementCalls::FUN_00585c80();
}

// FUNCTION: GAME 0x00588d40
void RHSequenceElementMovement::FUN_00588d40(int value)
{
    m_94 = value;
    ((RHSequenceElementCalls *)this)->RHSequenceElementCalls::FUN_00585cc0(value);
}

// Parked: cached-cursor live ranges and count guards differ.
// STUB: GAME 0x00588d60
void RHUnk00588530::FUN_00588d60()
{
    m_88 &= ~0x8000;
    switch (m_94)
    {
    case 10:
        m_94 = 6;
        break;
    case 304:
        m_94 = 303;
        break;
    }
    RHMovementOrderList &orders = RHMovementField<RHMovementOrderList>(this, 0x18);
    if (RHMovementField<int>(this, 0x58) != 3 && (unsigned short)orders.count > 0)
    {
        int count = (unsigned short)orders.count;
        int i = 0;
        do
        {
            RHMovementOrder *order = orders.Value(i);
            switch (order->action)
            {
            case 10:
            case 12:
            case 51:
            case 84:
                order->action = 6;
                break;
            case 304:
                order->action = 303;
                break;
            }
        } while (++i, --count != 0);
    }
    ((RHSequenceElementCalls *)this)->RHSequenceElementCalls::FUN_00585d00();
}

// Parked: iterator-category lifetime and cursor assignment scheduling differ.
// STUB: GAME 0x00588f00
void RHUnk00588530::FUN_00588f00()
{
    if (m_94 == 16)
        m_94 = 6;
    if (RHMovementField<int>(this, 0x58) != 3)
    {
        unsigned count = RHMovementField<unsigned>(this, 0x20);
        if ((unsigned short)count > 0)
        {
            int i = 0;
            count &= 0xffff;
            do
            {
                RHMovementOrder *order = RHMovementField<RHMovementOrderList>(this, 0x18).Value(i);
                switch (order->action)
                {
                case 15:
                case 16:
                case 17:
                case 81:
                case 83:
                    order->action = 6;
                    break;
                }
            } while (++i, --count != 0);
        }
    }
    ((RHSequenceElementCalls *)this)->RHSequenceElementCalls::FUN_00585d40();
}

// Parked: cached-cursor live ranges and count guards differ.
// STUB: GAME 0x005890c0
void RHUnk00588530::FUN_005890c0()
{
    m_88 &= ~0x8000;
    if (m_94 == 6 || m_94 == 10)
        m_94 = 16;
    RHMovementOrderList &orders = RHMovementField<RHMovementOrderList>(this, 0x18);
    if (RHMovementField<int>(this, 0x58) != 3 && (unsigned short)orders.count > 0)
    {
        int count = (unsigned short)orders.count;
        int i = 0;
        do
        {
            RHMovementOrder *order = orders.Value(i);
            switch (order->action)
            {
            case 5:
            case 6:
            case 8:
            case 10:
            case 11:
            case 12:
            case 82:
                order->action = 16;
                break;
            }
        } while (++i, --count != 0);
    }
    ((RHSequenceElementCalls *)this)->RHSequenceElementCalls::FUN_00585e30();
}

// Parked: count/index widths and receiver/index register allocation differ.
// STUB: GAME 0x005892a0
void RHUnk00588530::FUN_005892a0(int replacement, int action, float distance, const SBGeoPoint2D &origin)
{
    if (distance == 0.0f)
        distance = 0.01f;
    SBGeoPoint2D previous(origin);
    RHUnk005fc3b0 direction;
    unsigned short count = (unsigned short)RHMovementField<unsigned>(this, 0x20);
    for (unsigned short i = 0; i < count; ++i)
    {
        RHMovementOrderList &orders = RHMovementField<RHMovementOrderList>(this, 0x18);
        ((RHSpriteList *)&orders)->FUN_005c8e40((unsigned short)i);
        RHOrder *order = (RHOrder *)orders.current.node->value;
        if (order->m_24 == action)
        {
            direction.FUN_005fc430(RHMovementField<SBGeoPoint2D>(order, 0x14).Unk005fc110(previous));
            float length = direction.Unk005fc6a0(1.0f);
            if (length < distance)
            {
                distance -= length;
                order->m_24 = replacement;
            }
            else
            {
                order = new RHOrder;
                order->m_24 = replacement;
                order->m_2a = 1;
                RHMovementField<SBGeoPoint2D>(order, 0x14) = previous;
                if (length != 0.0f)
                {
                    direction.FUN_005fc4d0(distance / length);
                    RHMovementField<SBGeoPoint2D>(order, 0x14).FUN_005fc1e0(direction);
                }
                InsertOrder(order, (unsigned short)i);
                break;
            }
        }
        SBGeoPoint2D &point = RHMovementField<SBGeoPoint2D>(order, 0x14);
        if (point.m_x != 0.0f || point.m_y != 0.0f)
            previous = point;
    }
}


// Parked: initial count scheduling and loop branches differ.
// STUB: GAME 0x00589490
void RHUnk00588530::FUN_00589490(int replacement, int action, float distance, const SBGeoPoint2D &origin)
{
    if (distance == 0.0f)
        distance = 0.01f;
    bool scaled = ((unsigned)m_88 >> 16) & 1;
    SBGeoPoint2D previous;
    RHUnk005fc3b0 direction;
    float length;
    distance += m_8c;
    RHMovementOrderList &orders = RHMovementField<RHMovementOrderList>(this, 0x18);
    for (int i = (orders.count & 0xffff) - 1; i >= 0; --i)
    {
        ((RHSpriteList *)&orders)->FUN_005c8e40(i);
        RHOrder *order = (RHOrder *)orders.current.node->value;
        if (order->m_24 != action)
            continue;
        order->m_24 = replacement;
        previous = RHMovementField<SBGeoPoint2D>(order, 0x14);
        int j;
        for (j = i - 1; j >= 0; --j)
        {
            ((RHSpriteList *)&orders)->FUN_005c8e40((unsigned short)j);
            order = (RHOrder *)orders.current.node->value;
            SBGeoPoint2D &point = RHMovementField<SBGeoPoint2D>(order, 0x14);
            if (point.m_x != 0.0f || point.m_y != 0.0f)
                goto foundPoint;
        }
        goto useOrigin;
        {
        foundPoint:
            direction.FUN_005fc430(RHMovementField<SBGeoPoint2D>(order, 0x14).Unk005fc110(previous));
            if (scaled)
                length = direction.Unk005fc6a0(0.57357645f);
            else
                length = direction.Unk005fc6a0(1.0f);
            float scaledLength = length;
            if (scaledLength * 1.01f < distance)
            {
                distance -= length;
                continue;
            }
            order = new RHOrder;
            order->m_24 = action;
            order->m_2a = 1;
            RHMovementField<SBGeoPoint2D>(order, 0x14) = previous;
            if (length != 0.0f)
            {
                direction.FUN_005fc4d0(distance / length);
                RHMovementField<SBGeoPoint2D>(order, 0x14).FUN_005fc1e0(direction);
            }
            RHMovementField<int>(order, 4) = 0;
            if (!(m_88 & 4) || !(m_88 & 0x400))
                order->m_30 = (RHElement *)m_84;
            InsertOrder(order, (unsigned short)i);
            break;
        }
        {
        useOrigin:
            direction.FUN_005fc430(origin.Unk005fc110(previous));
            if (scaled)
                length = direction.Unk005fc6a0(0.57357645f);
            else
                length = direction.Unk005fc6a0(1.0f);
            if (length < distance)
                break;
            order = new RHOrder;
            order->m_24 = action;
            order->m_2a = 1;
            RHMovementField<SBGeoPoint2D>(order, 0x14) = previous;
            if (length != 0.0f)
            {
                direction.FUN_005fc4d0(distance / length);
                RHMovementField<SBGeoPoint2D>(order, 0x14).FUN_005fc1e0(direction);
            }
            RHMovementField<int>(order, 4) = 0;
            if (!(m_88 & 4) || !(m_88 & 0x400))
                order->m_30 = (RHElement *)m_84;
            InsertOrder(order, (unsigned short)i);
            break;
        }
    }
}

// FUNCTION: GAME 0x005897e0
bool RHSequenceElementMovement::FUN_005897e0()
{
    RHMovementSequenceView *element = (RHMovementSequenceView *)this;
    if (element->next && element->owner == element->next->owner)
        return element->next->type == 4 || element->next->command == 0x53;
    return false;
}

// FUNCTION: GAME 0x00589810
RHUnk00588530 *RHUnk00588530::FUN_00589810()
{
    RHUnk00588530 *copy = new RHUnk00588530(RHMovementField<unsigned short>(this, 0x14), RHMovementField<int>(this, 0x10), RHMovementField<void *>(this, 0x48));
    ((RHSequenceElementCalls *)copy)->FUN_00585df0((RHSequenceElementCalls *)this);
    copy->m_94 = m_94;
    *(int *)&copy->m_8c = *(int *)&m_8c;
    copy->m_7c = m_7c;
    copy->m_84 = m_84;
    copy->m_80 = m_80;
    copy->m_78 = m_78;
    copy->m_64 = m_64;
    copy->m_6c = m_6c;
    copy->m_90 = m_90;
    copy->m_88 = m_88;
    copy->m_74 = m_74;
    copy->m_68 = m_68;
    m_68 = 0;
    return copy;
}

void RHUnk00588530::EmitMovement()
{
    FUN_00588940();
    FUN_005892a0(0, 0, 1.0f, m_6c);
    FUN_00589490(0, 0, 1.0f, m_6c);
    FUN_00588b20();
    FUN_00588b60();
    FUN_00588d60();
    FUN_00588f00();
    FUN_005890c0();
    FUN_00589810();
}

// FUNCTION: GAME 0x00589910
bool RHSequenceElementMovement::Serialize(SBFile &file, bool pointers)
{
    ((RHSequenceElement *)this)->FUN_00584ef0(file, pointers);
    RH_MOVEMENT_ACCESS(m_94, 4, 1308);
    RH_MOVEMENT_ACCESS(m_8c, 4, 1310);
    RH_MOVEMENT_ACCESS(m_90, 2, 1311);
    RH_MOVEMENT_ACCESS(m_88, 4, 1312);
    RH_MOVEMENT_ACCESS(m_74, 2, 1313);
    RH_MOVEMENT_ACCESS(m_98, 4, 1314);
    m_6c.Serialize(file);
    g_pEngine->SerializeElementPointer(file, *(RHElement **)(&m_84));
    RHUnkPathGeometry *grid = (RHUnkPathGeometry *)g_unk0x6c0a9c;
    grid->Unk004fc030(file, m_7c);
    ((RHFastFindGrid *)grid)->SerializeLinePointer(file, m_80);
    grid->Unk004fbec0(file, m_78);
    bool exists;
    if (!file.m_bLoading)
    {
        exists = m_68 != 0;
        RH_MOVEMENT_ACCESS(exists, 1, 1334);
        if (exists)
            m_68->Serialize(file, false);
    }
    else
    {
        RH_MOVEMENT_ACCESS(exists, 1, 1342);
        if (exists)
        {
            m_68 = new RHSequence;
            m_68->Serialize(file, false);
        }
        else
            m_68 = 0;
    }
    if (pointers)
        ((RHSequenceManager *)g_unk0x6c1040)->PreSerializePointer(file, &m_64, false);
    else if (file.m_bLoading)
        m_64 = 0;
    return true;
}

class RHMovementStateListener
{
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0c(int state, int value);
};

// FUNCTION: GAME 0x00589c00
void RHUnk00588530::FUN_00589c00(int state, int value)
{
    if (RHMovementField<int>(this, 0x58) == state)
        return;
    switch (state)
    {
    case 6:
        FUN_00588b20();
        if (m_64)
            ((RHMovementStateListener *)m_64)->V0c(6, 2);
        break;
    case 4:
        FUN_00588b20();
        if (RHMovementField<int>(this, 0x10) == 0x16)
            RHMovementField<int>(this, 0x10) = 0x14;
        break;
    }
    ((RHSequenceElementCalls *)this)->FUN_00585320(state, value);
}

// FUNCTION: GAME 0x00589c70
void RHUnk00588530::FUN_00589c70(int priority)
{
    if (RHMovementField<int>(this, 0x5c) >= priority && RHMovementField<int>(this, 0x58) == 2)
        FUN_00588940();
    ((RHSequenceElementCalls *)this)->FUN_00585450(priority);
}

template<bool inlineBegin>
static inline RHOrder *SeekMovementOrder(RHSequenceOrderList &orders, int wanted)
{
    typedef std::list<RHOrder *> List;
    typedef List::iterator Iterator;
    Iterator (List::*begin)() = &List::begin;
    void (__cdecl *advance)(Iterator &, int, std::bidirectional_iterator_tag) = &std::_Advance;
    int size = orders.size();
    if (orders.m_dirty)
    {
        if (wanted <= (size + 1) / 2)
        {
            std::bidirectional_iterator_tag category;
            orders.m_cursor = inlineBegin ? orders.InlineBegin() : (orders.*begin)();
            advance(orders.m_cursor, wanted, category);
        }
        else
        {
            std::bidirectional_iterator_tag category;
            orders.m_cursor = orders.end();
            advance(orders.m_cursor, wanted - size, category);
        }
        orders.m_dirty = false;
        orders.m_index = wanted;
    }
    else
    {
        int previous = orders.m_index;
        if (wanted != previous)
        {
            if (wanted < previous)
            {
                if (wanted < (previous + 1) / 2)
                {
                    std::bidirectional_iterator_tag category;
                    orders.m_cursor = (orders.*begin)();
                    advance(orders.m_cursor, wanted, category);
                }
                else
                {
                    std::bidirectional_iterator_tag category;
                    advance(orders.m_cursor, wanted - previous, category);
                }
            }
            else if (wanted < (previous + size) / 2)
            {
                std::bidirectional_iterator_tag category;
                advance(orders.m_cursor, wanted - previous, category);
            }
            else
            {
                std::bidirectional_iterator_tag category;
                orders.m_cursor = orders.end();
                advance(orders.m_cursor, wanted - size, category);
            }
            orders.m_index = wanted;
        }
    }
    return *orders.m_cursor;
}

// TEMPLATE: GAME 0x0046eb80 FOLDED
// ?begin@?$list@PAVRHOrder@@V?$allocator@PAVRHOrder@@@std@@@std@@QAE?AViterator@12@XZ

// TEMPLATE: GAME 0x005c9010 FOLDED
// ?_Advance@std@@YAXAAViterator@?$list@PAVRHOrder@@V?$allocator@PAVRHOrder@@@std@@@1@HUbidirectional_iterator_tag@1@@Z

void RHSequenceOrderList::GoTo(int wanted)
{
    int count = size();
    if (m_dirty)
    {
        if (wanted <= (count + 1) / 2)
        {
            m_cursor = begin();
            std::advance(m_cursor, wanted);
        }
        else
        {
            m_cursor = end();
            std::advance(m_cursor, wanted - count);
        }
        m_dirty = false;
        m_index = wanted;
    }
    else
    {
        int previous = m_index;
        if (wanted != previous)
        {
            if (wanted < previous)
            {
                if (wanted < (previous + 1) / 2)
                {
                    m_cursor = begin();
                    std::advance(m_cursor, wanted);
                }
                else
                    std::advance(m_cursor, wanted - previous);
            }
            else
            {
                if (wanted < (previous + count) / 2)
                    std::advance(m_cursor, wanted - previous);
                else
                {
                    m_cursor = end();
                    std::advance(m_cursor, wanted - count);
                }
            }
            m_index = wanted;
        }
    }
}

// STUB: GAME 0x00589ca0
void RHUnk00588530::FUN_00589ca0()
{
    unsigned count = m_orders.size();
    if (count <= 1)
        return;

    RHSequenceOrderList &orders = m_orders;
    orders.m_cursor = orders.InlineBegin();
    orders.m_dirty = false;
    orders.m_index = 0;
    RHOrder *previous = *orders.m_cursor;
    for (unsigned index = 1; index < count; ++index)
    {
        RHOrder *order = SeekMovementOrder<true>(orders, index);
        if (order->m_24 == previous->m_24 && order->m_14 == previous->m_14)
        {
            delete SeekMovementOrder<false>(orders, index);
            typedef RHSequenceOrderList::iterator Iterator;
            Iterator (std::list<RHOrder *>::*eraseOrder)(Iterator) = &std::list<RHOrder *>::erase;
            (orders.*eraseOrder)(orders.m_cursor);
            --index;
            --count;
            orders.m_dirty = true;
        }
        else
            previous = order;
    }
}
