// Stub definitions for the external symbols RHScript.cpp calls.
//
// These are NOT decompiled implementations; they only give the linker a local
// target so the call in RHScript::IsActorCharacter is a direct `call rel32`
// (matching the original shape) instead of an unresolved external. They live in
// a separate translation unit so VC6 cannot inline them into the matched
// function.
//
// SBAssert is already defined once, in RHSword_stubs.cpp; this TU just declares
// it (include/SB.h).

#include "SBNullstr.h"
#include "RHScript.h"
#include "RHRepulsivePoint.h"
#include "RHPathCore.h"
#include "RHCampaignCore.h"
#include "RHHikingGuideStorage.h"

DECOMP_SIZE_ASSERT(RHUnk0044e2e0, 0x24)


// FUNCTION: GAME 0x0044e190
void RHUnk0046eb30::Unk0044e190(int wanted)
{
    bool dirty = valid;
    int size = count;
    if (dirty)
    {
        if (wanted <= (size + 1) / 2)
        {
            SetCurrent(InlineBegin());
            std::bidirectional_iterator_tag category;
            RHAdvanceProfileCursor((RHProfilePointerList::iterator &)cursor, wanted, category);
        }
        else
        {
            SetCurrent(InlineEnd());
            std::bidirectional_iterator_tag category;
            RHAdvanceProfileCursor((RHProfilePointerList::iterator &)cursor, wanted - size, category);
        }
        valid = false;
        index = wanted;
    }
    else
    {
        int previous = index;
        if (wanted != previous)
        {
            if (wanted < previous)
            {
                if (wanted < (previous + 1) / 2)
                {
                    SetCurrent(InlineBegin());
                    std::bidirectional_iterator_tag category;
                    RHAdvanceProfileCursor((RHProfilePointerList::iterator &)cursor, wanted, category);
                }
                else
                {
                    std::bidirectional_iterator_tag category;
                    RHAdvanceProfileCursor((RHProfilePointerList::iterator &)cursor, wanted - previous, category);
                }
            }
            else
            {
                if (wanted < (previous + size) / 2)
                    std::advance((std::list<void *>::iterator &)cursor, wanted - previous);
                else
                {
                    SetCurrent(InlineEnd());
                    std::advance((std::list<void *>::iterator &)cursor, wanted - size);
                }
            }
            index = wanted;
        }
    }
    ((std::list<void *> *)this)->erase((std::list<void *>::iterator &)cursor);
    valid = true;
}

// FUNCTION: GAME 0x0044e2e0
void RHUnk0044e2e0::Unk(const unsigned long &value)
{
    searchValue = value;
    m_18 = true;
    int count = size();
    current = begin();
    int position = 0;
    for (; position < count; ++position, ++current)
        if (*current == searchValue)
            break;
    if (position < count)
    {
        searchIndex = position;
        dirty = false;
        index = position;
    }
    else
    {
        dirty = true;
        searchIndex = -1;
    }
    if (searchIndex == -1)
    {
        push_back(value);
        dirty = true;
    }
}

// TEMPLATE: GAME 0x0044e8b0 FOLDED
// ?EraseRange@RHUnk0046eb30@@QAE?AURHScriptIter@@U2@0@Z
RHScriptIter RHUnk0046eb30::EraseRange(RHScriptIter first, RHScriptIter last)
{
    RHScriptNode *node = first.node;
    while (node != last.node)
    {
        RHScriptNode *erased = node;
        node = node->next;
        erased->prev->next = erased->next;
        erased->next->prev = erased->prev;
        operator delete(erased);
        --count;
    }
    return RHScriptIter(node);
}

// FUNCTION: GAME 0x0044eab0
void RHUnk0046eb30::Unk0044eab0(RHUnk0046eb30 &source)
{
    int size = source.count;
    for (int index = 0; index < size; ++index)
        ((std::list<void *> *)this)->push_back(source.Get(index));
    valid = true;
}

// FUNCTION: GAME 0x0051d0e0
unsigned short RHHikingGuide::GetHikingPathIndex(RHUnk0051d2c0 *path)
{
    RHUnk0051d2c0 **first = m_04.First();
    unsigned short count = first == 0 ? 0 : m_04.end() - first;
    for (unsigned short i = 0; i < count; ++i)
        if (m_04[i] == path)
            return i;
    return 0xffff;
}

// FUNCTION: GAME 0x005fc030
SBGeoPoint2D::SBGeoPoint2D()
{
    m_x = 0.0f;
    m_y = 0.0f;
}

// FUNCTION: GAME 0x005fc060
SBGeoPoint2D::SBGeoPoint2D(float x, float y)
{
    m_x = x;
    m_y = y;
}

#include "RHScriptActorArray.h"

// FUNCTION: GAME 0x005709c0
bool RHUnk005709c0(void *actor)
{
    if (actor == 0)
        return false;
    g_unk0x6c0f30.dirty = false;
    g_unk0x6c0f30.value = actor;
    int count = g_unk0x6c0f30.First() == 0 ? 0 : g_unk0x6c0f30.Last() - g_unk0x6c0f30.First();
    g_unk0x6c0f30.found = true;
    g_unk0x6c0f30.current = g_unk0x6c0f30.First();
    int index = 0;
    for (; index < count; ++index, ++g_unk0x6c0f30.current) {
        if (*g_unk0x6c0f30.current == actor)
            break;
    }
    if (index >= count)
        index = -1;
    g_unk0x6c0f30.index = index;
    return index != -1;
}

// Target 0x004b9f30 — __thiscall getter, no stack args, plain `ret`: returns
// the dword at [this+0x164] (see include/RHScript.h). PROVISIONAL identity:
// named by address only. Defined once here so the tail jump in
// RHScript::GetScrollStatus resolves to a local entity.
// FUNCTION: GAME 0x004b9f30
int RHUnk004b9f30::Get()
{
    return *(int *)((char *)this + 0x164);
}

// Target 0x00452030 — __thiscall, one stack arg, plain `ret 4`: a 6-byte index
// getter reading [this + index*4 + 0x94] (see include/RHScript.h). PROVISIONAL
// identity: named by address only. Defined once here so the call in
// RHScript::GetCustomCampaignValue resolves to a local entity.







// FUNCTION: GAME 0x00522470
RHUnk00522470::RHUnk00522470()
{
    ((RHUnk005209d0 *)this)->RHUnk005209d0::RHUnk005209d0();
    *(unsigned *)this = 0x67913c;
    *(bool *)((char *)this + 0x14) = false;
    *(int *)((char *)this + 0x18) = 0;
    *(int *)((char *)this + 0xc) = 0x40;
}

// Parked: 0x005224c0, 50.00%; ILT tail jump and coupled callers.
RHUnk00522470::~RHUnk00522470()
{
    *(unsigned *)this = 0x67913c;
    ((RHUnk005209d0 *)this)->RHUnk005209d0::~RHUnk005209d0();
}




// FUNCTION: GAME 0x00584d30
float RHSequenceElement::GetSpeedFactor() const
{
    return 1.0f;
}
RHMessenger *__stdcall RHUnk00546050(RHUnk5490f0 *message) { (void)message; return 0; }
// TEMPLATE: GAME 0x00585e90 FOLDED
// ??1RHUnk00585ea0@@QAE@XZ
RHUnk00585ea0::~RHUnk00585ea0() {}
RHScriptIter RHUnk0046eb30::begin() { return RHScriptIter(head->next); }
#include <new>

struct RHScriptPositionNode
{
    RHScriptNode *next;
    RHScriptNode *prev;
    RHUnk00571160Position value;
};

DECOMP_SIZE_ASSERT(RHScriptPositionNode, 0x18)

// TEMPLATE: GAME 0x0057c950 FOLDED
// ?Unk0057c950@RHUnk0046eb30@@QAE?AURHScriptIter@@U2@ABURHUnk00571160Position@@@Z

RHScriptIter RHUnk0046eb30::Unk0057c950(RHScriptIter position, const RHUnk00571160Position &value)
{
    RHScriptNode *previous = position.node->prev;
    RHScriptPositionNode *node = (RHScriptPositionNode *)operator new(sizeof(RHScriptPositionNode));
    node->next = position.node ? position.node : (RHScriptNode *)node;
    node->prev = previous ? previous : (RHScriptNode *)node;
    position.node->prev = (RHScriptNode *)node;
    node->prev->next = (RHScriptNode *)node;
    new ((void *)&node->value) RHUnk00571160Position(value);
    ++count;
    return RHScriptIter((RHScriptNode *)node);
}
// FUNCTION: GAME 0x005b5de0
void *RHUnk005b5e00::FUN_005b5de0()
{
    if (*(bool *)((char *)this + 0x194))
        return *(void **)((char *)this + 0x158);
    return *(void **)((char *)this + 0x154);
}
// TEMPLATE: GAME 0x00585e90 FOLDED
// ??1RHUnk005861c0@@QAE@XZ
RHUnk005861c0::~RHUnk005861c0() {}
RHUnk005883a0::RHUnk005883a0(unsigned short, int, void *, int, const SBGeoPoint2D &, int, int, int) {}
RHUnk005883a0::~RHUnk005883a0() {}
void RHScriptRecordWorld::Unk004fc8f0(SBGeoPoint2D &, SBGeoPoint2D &, const SBGeoPoint2D *, unsigned short) {}
RHUnk00613e90 RHScriptRecordWorld::Unk004fbdd0(const RHUnk00571160Position &) { return RHUnk00613e90(); }
void RHScriptBatchCalls::Unk0054cfa0(void *) {}

RHScriptActionCursor RHScriptActionCursor::operator++(int)
{
    RHScriptActionCursor previous = *this;
    node = node->next;
    return previous;
}

void RHScriptBatchCalls::FUN_00549090() {}

// FUNCTION: GAME 0x00550fa0
void RHPath::FUN_00550fa0(void *value)
{
    m_8 = g_unk0x6c0b9c->GetHikingPathIndex(static_cast<RHUnk0051d2c0 *>(value));
    m_4 = (RHPathArray *)value;
    if (value)
    {
        m_0 = 0;
        m_2 = 1;
    }
}
RHUnkSequenceOrder::~RHUnkSequenceOrder() {}
