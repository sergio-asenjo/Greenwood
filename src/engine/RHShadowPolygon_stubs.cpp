#include "SBNullstr.h"
#include "RHShadowPolygon.h"
#include "RHUnk005a3450.h"
#include <stddef.h>

DECOMP_STATIC_ASSERT(offsetof(RHUnk005a3450, m_layer) == 0x15a)
DECOMP_SIZE_ASSERT(SBDrawViewport, 0x18)
DECOMP_STATIC_ASSERT(offsetof(SBDrawViewport, m_pitch) == 0x08)
DECOMP_STATIC_ASSERT(offsetof(SBDrawViewport, m_pixels) == 0x10)
DECOMP_SIZE_ASSERT(RHShadowAlphaIterator, 0x24)

void RHShadowPolygon::FUN_00590c90(RHUnk00597a70 *) {}
void RHShadowPolygon::FUN_00592080(RHUnk00597a70 *) {}

namespace
{
    RHShadowEvent *PopSliceEvent(RHShadowPolygonList &events)
    {
        if (events.m_list.m_count <= 0)
            return 0;
        RHUnk005c9010Iterator first(events.m_list.m_head->m_next);
        RHShadowEvent *event = reinterpret_cast<RHShadowEvent *>(*first);
        RHUnk005c9010Node *node = first.FUN_0057c9c0(0).m_node;
        node->m_prev->m_next = node->m_next;
        node->m_next->m_prev = node->m_prev;
        operator delete(node);
        events.m_dirty = true;
        --events.m_list.m_count;
        return event;
    }

    RHShadowIterator *ReadSliceEdge(RHShadowPolygonFindList &edges, unsigned short &index,
        unsigned short &remaining, bool &inside, unsigned short *coverage, bool cached)
    {
        if (cached)
            edges.LocateCached(index++);
        else
            edges.FUN_005c8e40(index++);
        --remaining;
        RHShadowIterator *edge = edges.m_current.m_node->m_iterator;
        const int change = edge->m_0 ? -1 : 1;
        if (edge->m_1)
        {
            inside = !inside;
            coverage[0] += change;
            coverage[1] += change;
        }
        else
            coverage[edge->m_2 != 0] += change;
        return edge;
    }

    bool EarlierSliceEdge(const RHShadowIterator *edge, const RHShadowIterator *previous)
    {
        return edge->m_14 < previous->m_14 || (edge->m_14 == previous->m_14
            && ((previous->m_2 && !edge->m_2) || edge->m_18 < previous->m_18));
    }
}

// STUB: GAME 0x005934b0
void RHShadowPolygon::FUN_005934b0(RHUnk00597a70 *)
{
    const RHUnk005a3450 *obstacle = reinterpret_cast<const RHUnk005a3450 *>(m_11c.m_14->m_0);
    const unsigned short layer = obstacle ? obstacle->m_layer : 0;
    SBDrawViewport &destination = reinterpret_cast<SBDrawViewport &>(m_8);
    SBDrawViewport &source = reinterpret_cast<SBDrawViewport &>(m_2c);
    RHShadowEvent *event = PopSliceEvent(m_1e0);
    int x = m_17c;
    do
    {
        while (event && event->m_10 <= x)
        {
            if (event->m_4 == 0)
            {
                RHUnk00597a70 *item = reinterpret_cast<RHUnk00597a70 *>(event->m_c);
                if (event->m_8 == 3)
                    FUN_00594800(item);
                else if (event->m_8 == 4)
                    FUN_005949e0(item);
                else if (event->m_8 == 5)
                    FUN_00594b40(item);
            }
            else if (event->m_4 == 1)
            {
                unsigned short &coverage = event->m_limit ? m_18e : m_18c;
                coverage += event->m_8 == 3 ? 1 : -1;
            }
            else if (event->m_4 == 2)
                (event->m_8 == 3 ? m_204 : m_208) = event->m_c;
            event = PopSliceEvent(m_1e0);
        }

        unsigned short coverage[2] = { m_18c, m_18e };
        unsigned short remaining = (unsigned short)m_1bc.m_list.m_count;
        unsigned short index = 0;
        bool inside = false;
        bool startAtEdge = true;
        bool locked = false;
        int previousEnd = m_184 - 1;
        int alphaY = 0;
        int alphaStep = 0;
        RHShadowIterator *edge = 0;
        while (remaining)
        {
            if (startAtEdge || !inside)
                edge = ReadSliceEdge(m_1bc, index, remaining, inside, coverage, false);
            for (unsigned shade = 0; shade != 2 && inside; ++shade)
            {
                if (coverage[shade] != 0)
                    continue;
                int first = startAtEdge ? edge->m_14 >> 16 : previousEnd + 1;
                if (startAtEdge && first == previousEnd)
                    ++first;
                do
                {
                    edge = ReadSliceEdge(m_1bc, index, remaining, inside, coverage, shade != 0);
                } while (inside && coverage[shade] == 0);
                startAtEdge = coverage[1 - shade] != 0;
                previousEnd = edge->m_14 >> 16;
                if (first > previousEnd)
                    continue;
                if (!locked)
                {
                    if (!m_4->FUN_005e5a00(m_28, destination, 0))
                        return;
                    m_24 = destination.m_pitch >> 1;
                    m_20 = reinterpret_cast<int>(destination.m_pixels);
                    if (!m_4->FUN_005e5a00(m_4c, source, 0))
                    {
                        m_4->FUN_005e5ea0(destination);
                        return;
                    }
                    m_48 = source.m_pitch >> 1;
                    m_44 = reinterpret_cast<int>(source.m_pixels);
                    locked = true;
                    alphaY = m_204->m_14 >> 16;
                    const int height = (m_208->m_14 >> 16) - alphaY;
                    alphaStep = height ? (static_cast<RHShadowAlphaIterator *>(m_208)->m_1c
                        - static_cast<RHShadowAlphaIterator *>(m_204)->m_1c) / height : 0;
                }
                int alpha = static_cast<RHShadowAlphaIterator *>(m_204)->m_1c;
                if (first > alphaY)
                    alpha += (first - alphaY) * alphaStep;
                const unsigned short red = m_c2, green = m_c4, blue = m_c6;
                if (shade)
                {
                    m_c2 >>= 1;
                    m_c4 >>= 1;
                    m_c6 >>= 1;
                }
                (this->*m_210)(layer, x, first, previousEnd, alpha, alphaStep);
                if (shade)
                {
                    m_c2 = red;
                    m_c4 = green;
                    m_c6 = blue;
                }
            }
        }
        if (locked)
        {
            m_4->FUN_005e5ea0(destination);
            m_4->FUN_005e5ea0(source);
        }

        const unsigned short count = (unsigned short)m_1bc.m_list.m_count;
        if (count)
        {
            RHShadowIterator *previous = m_1bc.m_list.m_head->m_next->m_iterator;
            previous->m_14 += previous->m_18;
            bool needsResort = false;
            for (unsigned short i = 1; i < count; ++i)
            {
                RHShadowIterator *next = reinterpret_cast<RHShadowIterator *>(m_1bc.GetAt(i));
                next->m_14 += next->m_18;
                if (EarlierSliceEdge(next, previous))
                {
                    m_1bc.SwapWithNext(i - 1);
                    if (i > 1 && EarlierSliceEdge(next, reinterpret_cast<RHShadowIterator *>(m_1bc.GetAt(i - 2))))
                        needsResort = true;
                }
                else
                    previous = next;
            }
            for (unsigned short end = count - 1; needsResort && end; --end)
            {
                needsResort = false;
                previous = reinterpret_cast<RHShadowIterator *>(m_1bc.GetAt(0));
                for (unsigned short i = 1; i <= end; ++i)
                {
                    RHShadowIterator *next = reinterpret_cast<RHShadowIterator *>(m_1bc.GetAt(i));
                    if (EarlierSliceEdge(next, previous))
                    {
                        m_1bc.SwapWithNext(i - 1);
                        needsResort = true;
                    }
                    else
                        previous = next;
                }
            }
        }
        if (++x > m_180)
            break;
        m_204->m_14 += m_204->m_18;
        static_cast<RHShadowAlphaIterator *>(m_204)->m_1c += static_cast<RHShadowAlphaIterator *>(m_204)->m_20;
        m_208->m_14 += m_208->m_18;
        static_cast<RHShadowAlphaIterator *>(m_208)->m_1c += static_cast<RHShadowAlphaIterator *>(m_208)->m_20;
    } while (true);
}

void RHShadowPolygon::FUN_005959e0() {}

RHUnk005c9010Iterator RHUnk0058e7f0List::FUN_0044e8b0(RHUnk005c9010Iterator, RHUnk005c9010Iterator last) { return last; }

// TEMPLATE: GAME 0x0044e8b0 FOLDED
// ?FUN_0044e8b0@RHShadowUnk0044e8b0@@QAE?AURHScriptIter@@U2@0@Z
RHScriptIter RHShadowUnk0044e8b0::FUN_0044e8b0(RHScriptIter first, RHScriptIter last)
{
    RHScriptNode *node = first.node;
    while (node != last.node)
    {
        RHScriptNode *erased = node;
        node = node->next;
        erased->prev->next = erased->next;
        erased->next->prev = erased->prev;
        operator delete(erased);
        --*(unsigned *)((char *)this + 8);
    }
    return RHScriptIter(node);
}


// TEMPLATE: GAME 0x0046eb30 FOLDED
// ?FUN_0046eb30@RHUnk0058e7f0List@@QAE?AURHUnk005c9010Iterator@@U2@@Z
RHUnk005c9010Iterator RHUnk0058e7f0List::FUN_0046eb30(RHUnk005c9010Iterator position)
{
    RHUnk005c9010Iterator erased = position;
    position.m_node = position.m_node->m_next;
    RHUnk005c9010Node *node = erased.m_node;
    node->m_prev->m_next = node->m_next;
    node->m_next->m_prev = node->m_prev;
    operator delete(node);
    --m_count;
    return position;
}

// TEMPLATE: GAME 0x0046eb30 FOLDED
// ?FUN_0046eb30@RHUnk0058e7f0List@@QAE?AURHUnk005c9010Iterator@@VRHSectorActorIter@@@Z
RHUnk005c9010Iterator RHUnk0058e7f0List::FUN_0046eb30(RHSectorActorIter position)
{
    RHSectorActorIter erased = position;
    position.m_p = position.m_p->m_next;
    RHSectorActorNode *node = erased.m_p;
    node->m_prev->m_next = node->m_next;
    node->m_next->m_prev = node->m_prev;
    operator delete(node);
    --m_count;
    return RHUnk005c9010Iterator((RHUnk005c9010Node *)position.m_p);
}

RHUnk005c9010Iterator RHUnk0058e7f0List::FUN_0046eb80() { return RHUnk005c9010Iterator(m_head->m_next); }

// TEMPLATE: GAME 0x00424410 FOLDED
// ?FUN_00424410@RHUnk0058e7f0List@@QAE?AURHUnk005c9010Iterator@@U2@ABQAVRHUnk00597a70@@@Z
RHUnk005c9010Iterator RHUnk0058e7f0List::FUN_00424410(RHUnk005c9010Iterator position, RHUnk00597a70 *const &value)
{
    RHUnk005c9010Node *next = position.m_node;
    RHUnk005c9010Node *previous = next->m_prev;
    RHUnk005c9010Node *node = (RHUnk005c9010Node *)operator new(sizeof(RHUnk005c9010Node));
    node->m_next = next ? next : node;
    node->m_prev = previous ? previous : node;
    next->m_prev = node;
    node->m_prev->m_next = node;
    new (&node->m_data) RHUnk00597a70 *(value);
    ++m_count;
    return RHUnk005c9010Iterator(node);
}

RHUnk005c9010Iterator RHUnk005c9010Iterator::FUN_0057c9c0(int)
{
    RHUnk005c9010Iterator previous = *this;
    ++*this;
    return previous;
}
void RHShadowUnk0060c260::FUN_0060c260(const SBGeoPoint2D &) {}
void RHShadowUnk0060c260::FUN_0060c280() {}
const SBGeoPoint2D &RHShadowUnk0060c260::FUN_0060c2b0(unsigned short) { return *(const SBGeoPoint2D *)m_0; }
void RHShadowProjection::GoTo(int wanted)
{
    int count = m_list.m_count;
    if (m_dirty)
    {
        if (wanted <= (count + 1) / 2)
        {
            m_current = m_list.m_head->m_next;
            Advance(wanted);
        }
        else
        {
            m_current = m_list.m_head;
            Advance(wanted - count);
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
                    m_current = m_list.m_head->m_next;
                    Advance(wanted);
                }
                else
                    Advance(wanted - previous);
            }
            else if (wanted < (previous + count) / 2)
                Advance(wanted - previous);
            else
            {
                m_current = m_list.m_head;
                Advance(wanted - count);
            }
            m_index = wanted;
        }
    }
}

void RHShadowProjectionList::GoTo(int wanted)
{
    int count = m_list.m_count;
    if (m_dirty)
    {
        if (wanted <= (count + 1) / 2)
        {
            m_current = m_list.m_head->m_next;
            std::advance(m_current, wanted);
        }
        else
        {
            m_current = m_list.m_head;
            std::advance(m_current, wanted - count);
        }
        m_dirty = false;
        m_index = wanted;
    }
    else if (wanted != m_index)
    {
        int previous = m_index;
        if (wanted < previous)
        {
            if (wanted < (previous + 1) / 2)
            {
                m_current = m_list.m_head->m_next;
                std::advance(m_current, wanted);
            }
            else
                std::advance(m_current, wanted - previous);
        }
        else if (wanted < (previous + count) / 2)
            std::advance(m_current, wanted - previous);
        else
        {
            m_current = m_list.m_head;
            std::advance(m_current, wanted - count);
        }
        m_index = wanted;
    }
}
// TEMPLATE: GAME 0x0059fb00 FOLDED
// ?FUN_0059fb00@@YAXPAPAVRHShadowProjection@@ABQAV1@@Z
void FUN_0059fb00(RHShadowProjection **destination, RHShadowProjection *const &value)
{
    if (destination)
        *destination = value;
}
// FUNCTION: GAME 0x004243e0
RHShadowPointNode *RHShadowPointNodeList::FUN_004243e0(RHShadowPointNode *next, RHShadowPointNode *previous)
{
    RHShadowPointNode *node = (RHShadowPointNode *)operator new(sizeof(RHShadowPointNode));
    node->m_next = next ? next : node;
    node->m_prev = previous ? previous : node;
    return node;
}

// TEMPLATE: GAME 0x0059fb00 FOLDED
// ?_Construct@std@@YAXPAPAVRHPCDescription@@ABQAV2@@Z

// TEMPLATE: GAME 0x0059fb00 FOLDED
// ?_Construct@std@@YAXPAHABH@Z

// TEMPLATE: GAME 0x0059fb00 FOLDED
// ?_Construct@std@@YAXPAPAVRHReceiverInterface@@ABQAV2@@Z

// TEMPLATE: GAME 0x0059fb00 FOLDED
// ?_Construct@std@@YAXPAPAVRHUnk0051aa00@@ABQAV2@@Z

// TEMPLATE: GAME 0x0059fb00 FOLDED
// ?_Construct@std@@YAXPAPAVRHMission@@ABQAV2@@Z

// TEMPLATE: GAME 0x0059fb00 FOLDED
// ?_Construct@std@@YAXPAPAVRHPlayerProfile@@ABQAV2@@Z

// TEMPLATE: GAME 0x0059fb00 FOLDED
// ?_Construct@std@@YAXPAPAVRHSaveGame@@ABQAV2@@Z

// TEMPLATE: GAME 0x0059fb00 FOLDED
// ?_Construct@std@@YAXPAUValue@RHUnk005074d0@@ABU23@@Z

// TEMPLATE: GAME 0x0059fb00 FOLDED
// ?FUN_0059fb00@@YAXPAPAVRHUnk00597a70@@ABQAV1@@Z
void FUN_0059fb00(RHUnk00597a70 **destination, RHUnk00597a70 *const &value)
{
    if (destination)
        *destination = value;
}
// FUNCTION: GAME 0x0059fb20
void FUN_0059fb20(RHUnk00613e90 *destination, const RHUnk00613e90 &value)
{
    if (destination)
        *destination = value;
}

// TEMPLATE: GAME 0x005c9010 FOLDED
// ?FUN_005c9010@@YAXAAURHUnk005c9010Iterator@@HUbidirectional_iterator_tag@std@@@Z
void FUN_005c9010(RHUnk005c9010Iterator &current, int distance, std::bidirectional_iterator_tag category)
{
    std::_Advance((RHProfilePointerList::iterator &)current, distance, category);
}

// TEMPLATE: GAME 0x005c9010 FOLDED
// ?RHAdvanceProfileCursor@@YAXAAViterator@?$list@PAVRHPlayerProfile@@V?$allocator@PAVRHPlayerProfile@@@std@@@std@@HUbidirectional_iterator_tag@3@@Z
void RHAdvanceProfileCursor(RHProfilePointerList::iterator &current, int distance,
                            std::bidirectional_iterator_tag category)
{
    std::_Advance(current, distance, category);
}
