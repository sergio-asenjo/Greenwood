#include "SBNullstr.h"
#include "RHShadowPolygon.h"
#include "RHUnk005a3450.h"
#include <stddef.h>

DECOMP_STATIC_ASSERT(offsetof(RHUnk005a3450, m_layer) == 0x15a)
DECOMP_SIZE_ASSERT(SBDrawViewport, 0x18)
DECOMP_STATIC_ASSERT(offsetof(SBDrawViewport, m_pitch) == 0x08)
DECOMP_STATIC_ASSERT(offsetof(SBDrawViewport, m_pixels) == 0x10)
DECOMP_SIZE_ASSERT(RHShadowAlphaIterator, 0x24)

namespace
{
    enum SliceScale { SliceNormal, SliceHalf, SliceDouble };

    __forceinline RHShadowEvent *PopSliceEvent(RHShadowPolygonList &events)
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

    __forceinline RHShadowIterator *ReadSliceEdge(RHShadowPolygonFindList &edges, unsigned short &index,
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

    inline bool EarlierSliceEdge(const RHShadowIterator *edge, const RHShadowIterator *previous, bool doubleScale)
    {
        return edge->m_14 < previous->m_14 || (edge->m_14 == previous->m_14
            && ((previous->m_2 && !edge->m_2) || ((doubleScale || edge->m_2 == previous->m_2)
                && edge->m_18 < previous->m_18)));
    }
}

// STUB: GAME 0x00590c90
void RHShadowPolygon::DisplaySlice(RHUnk00597a70 *)
{
    const SliceScale scale = SliceNormal;
#include "RHShadowSliceColumns.inl"
}

// STUB: GAME 0x00592080
void RHShadowPolygon::DisplaySliceHalf(RHUnk00597a70 *)
{
    const SliceScale scale = SliceHalf;
#include "RHShadowSliceColumns.inl"
}

// STUB: GAME 0x005934b0
void RHShadowPolygon::FUN_005934b0(RHUnk00597a70 *)
{
    const SliceScale scale = SliceDouble;
#include "RHShadowSliceColumns.inl"
}

DECOMP_SIZE_ASSERT(RHShadowEdge, 4)
DECOMP_STATIC_ASSERT(offsetof(RHShadowEdge, upper) == 2)
DECOMP_SIZE_ASSERT(RHSpriteListNode, 0x0c)
DECOMP_STATIC_ASSERT(offsetof(RHSpriteListNode, edge) == 8)
DECOMP_SIZE_ASSERT(RHShadowEdgeList, 0x24)
DECOMP_STATIC_ASSERT(offsetof(RHShadowEdgeList, dirty) == 0x10)
DECOMP_STATIC_ASSERT(offsetof(RHUnk005977e0, m_upperFacing) == 8)
DECOMP_STATIC_ASSERT(offsetof(RHUnk005977e0, m_lowerFacing) == 9)
DECOMP_STATIC_ASSERT(offsetof(RHUnk005977e0, m_10) == 0x10)

static void MergeWrappedBoundary(RHShadowEdgeList &boundary, const RHShadowEdgeList &prefix)
{
    unsigned short count = (unsigned short)prefix.size();
    int half = count / 2;
    RHSpriteListNode *middle = prefix.head->next;
    for (int i = 0; i < half; ++i)
        middle = middle->next;
    RHSpriteListNode *front = middle;
    for (int left = half; left > 0; --left)
    {
        front = front->previous;
        boundary.Insert(true, front->edge);
    }
    for (int right = half; right < count; ++right)
    {
        boundary.Insert(false, middle->edge);
        middle = middle->next;
    }
}

template<bool UpperFacing, bool LowerFacing>
static __forceinline void AddBoundaryEdge(RHUnk005977e0 &area, RHShadowEdgeList *&boundary,
    RHShadowEdgeList *&prefix, RHShadowEdge &edge, unsigned short index, unsigned short previousIndex,
    bool side, bool previousSide)
{
    if (UpperFacing != LowerFacing)
    {
        if (side != previousSide)
            boundary->Insert(!UpperFacing, edge.Set(previousIndex, side));
        boundary->Insert(!UpperFacing, edge.Set(index, side));
    }
    else if (side)
    {
        if (!previousSide)
        {
            boundary = area.AddBoundary();
            boundary->Insert(false, edge.Set(index, !UpperFacing));
            boundary->Insert(false, edge.Set(previousIndex, !UpperFacing));
            boundary->Insert(false, edge.Set(previousIndex, UpperFacing));
            boundary->Insert(false, edge.Set(index, UpperFacing));
        }
        else
        {
            if (!boundary)
                prefix = boundary = new RHShadowEdgeList;
            boundary->Insert(!UpperFacing, edge.Set(index, true));
            boundary->Insert(UpperFacing, edge.Set(index, false));
        }
    }
}

template<bool UpperFacing, bool LowerFacing>
static __forceinline void BuildObstacleBoundaries(RHUnk005977e0 &area, RHFastFindSightList &vertices,
    unsigned short count, const SBGeoPoint2D &eye, SBGeoPoint2D &previous, SBGeoPoint2D &point, RHShadowEdge &edge)
{
    RHShadowEdgeList *boundary = UpperFacing != LowerFacing ? area.AddBoundary() : 0;
    RHShadowEdgeList *prefix = 0;
    bool firstPositive = point.Unk005fc110(previous).FUN_005fc680(point.Unk005fc110(eye), 1.0f) > 0.0f;
    bool firstSide = firstPositive != UpperFacing;
    bool previousSide = firstSide;
    previous = point;
    for (unsigned short index = 1; index < count; ++index)
    {
        const RHFastFindSightVertex &vertex = vertices.At(index);
        point.Set(vertex.x, vertex.y);
        float cross = point.Unk005fc110(previous).FUN_005fc680(point.Unk005fc110(eye), 1.0f);
        bool side = UpperFacing && LowerFacing ? cross < 0.0f : (cross > 0.0f) != UpperFacing;
        AddBoundaryEdge<UpperFacing, LowerFacing>(area, boundary, prefix, edge, index, index - 1, side, previousSide);
        previousSide = side;
        previous = point;
    }
    vertices.GoTo(0);
    AddBoundaryEdge<UpperFacing, LowerFacing>(area, boundary, prefix, edge, 0, count - 1, firstSide, previousSide);
    if (UpperFacing == LowerFacing && prefix)
    {
        if (prefix != boundary)
            MergeWrappedBoundary(*boundary, *prefix);
        RHShadowEdgeList::Destroy(prefix);
    }
}

// STUB: GAME 0x005959e0
void RHShadowPolygon::BuildBoundaries()
{
    SBGeoPoint2D previous;
    SBGeoPoint2D point;
    RHShadowEdge edge;
    unsigned short areas = (unsigned short)m_158.m_list.size();
    for (unsigned short item = 0; item < areas; ++item)
    {
        RHUnk005977e0 *area = (RHUnk005977e0 *)m_158.GetAt(item);
        RHFastFindSightList &vertices = ((RHUnk005a3450 *)area->m_0)->m_vertices;
        unsigned short count = (unsigned short)vertices.size();
        if (!count)
            continue;
        const RHFastFindSightVertex &last = vertices.At(count - 1);
        previous.Set(last.x, last.y);
        const RHFastFindSightVertex &first = vertices.At(0);
        point.Set(first.x, first.y);

        if (area->m_upperFacing)
        {
            if (area->m_lowerFacing)
                BuildObstacleBoundaries<true, true>(*area, vertices, count, m_b0, previous, point, edge);
            else
                BuildObstacleBoundaries<true, false>(*area, vertices, count, m_b0, previous, point, edge);
        }
        else if (area->m_lowerFacing)
            BuildObstacleBoundaries<false, true>(*area, vertices, count, m_b0, previous, point, edge);
        else
            BuildObstacleBoundaries<false, false>(*area, vertices, count, m_b0, previous, point, edge);
    }
}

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
