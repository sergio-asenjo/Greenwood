#include "SBNullstr.h"
#include "RHPathFinder.h"
#include "SBGeoSegment2D.h"
#include "SBGeoSegmentVector.h"
#include "RHGameInputSegment.h"
#include "RHFastFindCell.h"
#include "RHUnk0051f0f0.h"
#include "SBList.h"
#include "RHPathGraph.h"
#include "RHMobileVectorArray.h"
#include "SBGeoIntersection2D.h"
#include "SBListTraversal.h"
#include "SBDrawManagerCore.h"
#include "RHSpriteListStorage.h"
#include "RHGeoStaticStorage.h"
#include "RHUnk0042fde0.h"
#include <stddef.h>
#include <string.h>

// FUNCTION: GAME 0x004e6ba0
void SBGeoSegmentVector::DestroyElements(SBGeoSegment2D *first, SBGeoSegment2D *last)
{
    for (; first != last; ++first)
        ((RHGameInputSegment *)first)->FUN_004611c0();
}

// TEMPLATE: GAME 0x0055b9f0
// ?Copy@SBGeoSegmentVector@@SAPAVSBGeoSegment2D@@PAV2@00@Z

// FUNCTION: GAME 0x0055b970
SBGeoSegment2D *SBGeoSegmentVector::Erase(SBGeoSegment2D *first, SBGeoSegment2D *last)
{
    SBGeoSegment2D *end = _Last;
    SBGeoSegment2D *next = first;
    for (; last != end; ++last, ++next)
        *next = *last;
    end = _Last;
    for (SBGeoSegment2D *entry = next; entry != end; ++entry)
        ((RHGameInputSegment *)entry)->FUN_004611c0();
    _Last = next;
    return first;
}

static inline void RHBoundingBoxAssignCenter(SBGeoVector2D &center, const SBGeoPoint2D &sum)
{
    SBGeoVector2D copy(sum);
    center = copy;
}

// FUNCTION: GAME 0x00608f40
SBGeoPoint2D SBGeoBoundingBox2D::FUN_00608f40() const
{
    RHUnk005fc3b0 center;
    RHBoundingBoxAssignCenter(center, SBGeoVector2D(m_p0).Unk005fc190(SBGeoVector2D(m_p1)));
    center.FUN_005fc5b0(2.0f);
    return SBGeoPoint2D(center);
}
RHUnkIter RHPathRequestList::FUN_0046eb80() { return RHUnkIter(_Head->_Next); }

extern unsigned short g_unk0x006c0dc0;

typedef SBListUnique<RHUnk0051f0f0 *> RHPathClearanceLines;
DECOMP_SIZE_ASSERT(RHPathClearanceLines, 0x24)
DECOMP_SIZE_ASSERT(RHFastFindCell, 0x28)
DECOMP_STATIC_ASSERT(offsetof(RHFastFindGrid, m_width) == 0x3e98)
DECOMP_STATIC_ASSERT(offsetof(RHFastFindGrid, m_height) == 0x3e9a)
DECOMP_STATIC_ASSERT(offsetof(RHFastFindGrid, m_cells) == 0x403c)
DECOMP_STATIC_ASSERT(offsetof(RHFastFindCell, m_lineCount) == 0x08)
DECOMP_STATIC_ASSERT(offsetof(RHFastFindCell, m_lines) == 0x0c)
DECOMP_STATIC_ASSERT(offsetof(RHUnk0051f0f0, m_14) == 0x14)
DECOMP_STATIC_ASSERT(offsetof(RHUnk0051f0f0, m_18) == 0x18)

// STUB: GAME 0x00558210
bool FUN_00558210(const SBGeoPoint2D &point)
{
    RHPathClearanceLines lines((std::allocator<RHUnk0051f0f0 *>()));
    SBGeoBoundingBox2D box;
    RHUnk005fc3b0 extent;
    extent.Set(RHPathFinder::mCurrentHalfDiagonal.m_x - 1.0f,
               RHPathFinder::mCurrentHalfDiagonal.m_y - 1.0f);
    box.Unk00607dc0(point.Unk005fc190(extent));
    box.Unk00607dc0(point.Unk005fc190(-extent));

    const short firstX = (short)(long)box.m_p0.m_x >> 6;
    const short firstY = (short)(long)box.m_p0.m_y >> 6;
    const short lastX = (short)(long)box.m_p1.m_x >> 6;
    const short lastY = (short)(long)box.m_p1.m_y >> 6;
    const RHFastFindGrid &grid = *g_pathObstacleGrid;
    if (firstX < 0 || firstY < 0 || lastX >= grid.m_width || lastY >= grid.m_height)
        return false;

    unsigned long cell = ((unsigned long)grid.m_height * g_unk0x006c0dc0 + firstY) * grid.m_width + firstX;
    const int rowSkip = grid.m_width - lastX + firstX - 1;
    for (unsigned y = firstY; y <= (unsigned short)lastY; ++y)
    {
        for (unsigned x = firstX; x <= (unsigned short)lastX; ++x, ++cell)
        {
            const RHFastFindCell &entry = grid.m_cells[cell];
            for (unsigned i = 0; i < entry.m_lineCount; ++i)
            {
                RHUnk0051f0f0 *line = static_cast<RHUnk0051f0f0 *>(entry.m_lines[i]);
                if ((line->m_14 & 2) && line->m_18 && lines.FindForward(line) == -1)
                    lines.InsertLast(line);
            }
        }
        cell += rowSkip;
    }

    RHPathClearanceLines::iterator line = lines.begin();
    for (unsigned short remaining = (unsigned short)lines.Count(); remaining != 0; --remaining)
    {
        if ((*line)->FUN_0060ad50(box))
            ++line;
        else
            line = lines.erase(line);
    }
    return lines.empty();
}

extern RHPathGraphArea *g_unk0x006c0d9c;
extern unsigned short g_unk0x006c0d56;
extern unsigned short g_unk0x006c0ca4;
extern float g_pathShortestDistance;
void FUN_00554360(RHUnk005594f0 *node);

// FUNCTION: GAME 0x00553e60
void RHPathFinder::LinkSource(SBGeoPoint2D &first, SBGeoPoint2D &last)
{
    SBGeoBoundingBox2D bounds;
    SBGeoVector2D direction = last.Unk005fc110(first);
    SBGeoVector2D margin(400.0f, 400.0f);
    if (direction.m_x > 0.0f)
    {
        if (direction.m_y > 0.0f)
            bounds.FUN_00609050(first.FUN_005fc200(margin), last.Unk005fc190(margin));
        else
            bounds.FUN_00609050(SBGeoPoint2D(first.m_x, last.m_y).FUN_005fc200(margin),
                SBGeoPoint2D(last.m_x, first.m_y).Unk005fc190(margin));
    }
    else if (direction.m_y > 0.0f)
        bounds.FUN_00609050(SBGeoPoint2D(last.m_x, first.m_y).FUN_005fc200(margin),
            SBGeoPoint2D(first.m_x, last.m_y).Unk005fc190(margin));
    else
        bounds.FUN_00609050(last.FUN_005fc200(margin), first.Unk005fc190(margin));

    unsigned short groups = (unsigned short)g_unk0x006c0d9c->size();
    for (unsigned short group = 0; group < groups; ++group)
    {
        RHPathGraphNodes &nodes = *(*g_unk0x006c0d9c)[group];
        unsigned short count = (unsigned short)nodes.size();
        for (unsigned short index = 0; index < count; ++index)
        {
            RHUnk005594f0 &node = *nodes.At(index);
            unsigned char places = node.m_7c[g_unk0x006c0d56];
            if (!places)
                continue;
            unsigned char place = 1;
            unsigned char reachable = 0;
            if (!bounds.FUN_00608400(node.m_0) || !FUN_00557f90(first, &node) || !FUN_00557e70(first, node.m_0))
                continue;
            do
            {
                if ((places & place) &&
                    (FUN_00553a10(first, node.m_0, place, mCurrentHalfDiagonal, true) ||
                     FUN_00553a10(first, node.m_0, place, mCurrentHalfDiagonal, false)) &&
                    IsReachableGrid(first, FUN_00553d20(node.m_0, place, mCurrentHalfDiagonal)))
                    reachable |= place;
                place <<= 1;
            } while (place < 16);
            if (reachable)
            {
                node.m_1d = reachable;
                node.m_c = node.m_0.Unk005fc110(first).Unk005fc6a0(1.0f);
                node.m_10 = EstimateDistance(node.m_0, last);
                node.m_14 = node.m_c + node.m_10;
                node.m_18 = 0;
                node.m_8 = 1;
                FUN_00554360(&node);
            }
        }
    }
}

static inline unsigned char PreviousDockingPlaces(RHUnk005595e0 &config, unsigned char selected)
{
    unsigned char result = 0;
    unsigned count = (unsigned short)config.m_28.size();
    for (int index = 0; count != 0; ++index, --count)
    {
        if (reinterpret_cast<const unsigned char &>(config.m_28.At(index)) == selected)
            result |= reinterpret_cast<const unsigned char &>(config.m_4.At(index));
    }
    return result;
}

static inline void AppendDockingPlaces(RHPathPointList &path, RHUnk005594f0 &node,
    unsigned char start, unsigned char selected, bool clockwise)
{
    for (; start != selected; start = RHPathFinder::FUN_005568f0(start, clockwise))
        path.FUN_00610a00(RHPathFinder::FUN_00553d20(node.m_0, start, RHPathFinder::mCurrentHalfDiagonal));
    path.FUN_00610a00(RHPathFinder::FUN_00553d20(node.m_0, selected, RHPathFinder::mCurrentHalfDiagonal));
}

// STUB: GAME 0x00554b80
unsigned char RHPathFinder::PassAroundNode(RHUnk005595b0 *link, unsigned char places, RHPathPointList &path)
{
    if (!places)
        return 0;
    RHUnk005594f0 &node = *link->m_0;
    RHUnk005595e0 &config = *link->m_10.At(g_unk0x006c0d56).configuration;
    unsigned char selected = config.m_1;
    unsigned char common = selected & places;
    if (common && FUN_00556920(common) == 1)
    {
        path.FUN_00610a00(FUN_00553d20(node.m_0, common, mCurrentHalfDiagonal));
        return PreviousDockingPlaces(config, common);
    }
    if (FUN_00556920(places) == 1)
    {
        unsigned char forward = places;
        unsigned char backward = places;
        bool tryForward = true;
        bool tryBackward = true;
        bool clockwise = false;
        bool found = false;
        do
        {
            if (tryForward)
            {
                forward = FUN_005568f0(forward, true);
                if (!(node.m_7c[g_unk0x006c0d56] & forward))
                    tryForward = false;
                else if (config.m_1 & forward)
                {
                    selected = forward;
                    clockwise = true;
                    found = true;
                }
            }
            if (tryBackward)
            {
                backward = FUN_005568f0(backward, false);
                if (!(node.m_7c[g_unk0x006c0d56] & backward))
                    tryBackward = false;
                else if (config.m_1 & backward)
                {
                    selected = backward;
                    clockwise = false;
                    break;
                }
            }
        } while (!found);
        AppendDockingPlaces(path, node, places, selected, clockwise);
        return PreviousDockingPlaces(config, selected);
    }
    {
        unsigned char start = places;
        unsigned char shortest = 5;
        unsigned char count = FUN_00556920(places);
        bool clockwise = false;
        unsigned char candidate = 1;
        for (; count != 0; --count, candidate <<= 1)
        {
            while (!(places & candidate))
                candidate <<= 1;
            unsigned char forward = candidate;
            unsigned char backward = candidate;
            unsigned char forwardDistance = 0;
            unsigned char backwardDistance = 0;
            bool tryForward = true;
            bool tryBackward = true;
            bool found = false;
            do
            {
                if (tryForward)
                {
                    forward = FUN_005568f0(forward, true);
                    if (!(node.m_7c[g_unk0x006c0d56] & forward))
                        tryForward = false;
                    else if (config.m_1 & forward)
                    {
                        found = true;
                        if (forwardDistance < shortest)
                        {
                            shortest = forwardDistance;
                            start = candidate;
                            selected = forward;
                            clockwise = true;
                        }
                    }
                    else
                        ++forwardDistance;
                }
                if (tryBackward)
                {
                    backward = FUN_005568f0(backward, false);
                    if (!(node.m_7c[g_unk0x006c0d56] & backward))
                        tryBackward = false;
                    else if (config.m_1 & backward)
                    {
                        if (backwardDistance < shortest)
                        {
                            shortest = backwardDistance;
                            start = candidate;
                            selected = backward;
                            clockwise = false;
                        }
                        break;
                    }
                    else
                        ++backwardDistance;
                }
            } while (!found);
        }
        AppendDockingPlaces(path, node, start, selected, clockwise);
        return PreviousDockingPlaces(config, selected);
    }
}

// STUB: GAME 0x00556490
RHUnk005594f0 *RHPathFinder::FindPathNodes(SBGeoPoint2D &destination)
{
    RHUnk005594f0 *best = 0;
    unsigned short attempts = g_unk0x006c0ca4;
    while (mListOpenNodes.count > 0)
    {
        if (g_pathThreadDone)
            return 0;
        RHTitbitList &open = reinterpret_cast<RHTitbitList &>(mListOpenNodes);
        open.At(0);
        RHUnk005594f0 *node = reinterpret_cast<RHUnk005594f0 *>(mListOpenNodes.current.node->value);
        open.At(0);
        RHSpriteListNode *removed = mListOpenNodes.current.node;
        removed->previous->next = removed->next;
        removed->next->previous = removed->previous;
        operator delete(removed);
        --mListOpenNodes.count;
        mListOpenNodes.dirty = true;

        unsigned char places = node->m_7c[g_unk0x006c0d56];
        unsigned char reachable = 0;
        unsigned char place = 1;
        if (FUN_00557e70(destination, node->m_0))
        {
            do
            {
                if ((places & place) &&
                    (FUN_00553a10(destination, node->m_0, place, mCurrentHalfDiagonal, true) ||
                     FUN_00553a10(destination, node->m_0, place, mCurrentHalfDiagonal, false)) &&
                    places != 5 && places != 10 &&
                    IsReachableGrid(destination, FUN_00553d20(node->m_0, place, mCurrentHalfDiagonal)))
                    reachable |= place;
                place <<= 1;
            } while (place < 16);
            if (reachable)
            {
                if (g_pathShortestDistance > node->m_14)
                {
                    g_pathShortestDistance = node->m_14;
                    --attempts;
                    node->m_1c = reachable;
                    best = node;
                }
                if (!attempts)
                    return best;
            }
        }

        unsigned short count = (unsigned short)node->m_20.size();
        for (unsigned short index = 0; index < count; ++index)
        {
            node->m_20.SeekForRemoval(index, false);
            RHUnk005595b0 *link = (*node->m_20.m_current).link;
            RHUnk005594f0 *neighbor = link->m_0;
            link->m_10.SeekForRemoval(g_unk0x006c0d56, false);
            if (!(*link->m_10.m_current).configuration || places == 5 || places == 10)
                continue;
            float cost = link->m_8 + node->m_c;
            if (cost < neighbor->m_c && cost < g_pathShortestDistance)
            {
                neighbor->m_18 = link;
                neighbor->m_c = cost;
                if (!neighbor->m_8)
                    neighbor->m_10 = EstimateDistance(neighbor->m_0, destination);
                neighbor->m_8 = 1;
                neighbor->m_14 = cost + neighbor->m_10;
                FUN_00554360(neighbor);
            }
        }
    }
    return best;
}

static __forceinline SBGeoPoint2D &PathCorner(SBGeoPoint2D &point, const SBGeoPoint2D &center, float dx, float dy)
{
    point = center;
    point.m_x += dx;
    point.m_y += dy;
    return point;
}

extern float g_unk0x00677680;

// STUB: GAME 0x00556990
bool RHPathFinder::IsReachableGrid(SBGeoPoint2D first, SBGeoPoint2D last)
{
    SBGeoPoint2D point;
    SBGeoSegment2D center(SBGeoPoint2D(0, 0), SBGeoPoint2D(0, 0));
    SBGeoSegment2D sideA(SBGeoPoint2D(0, 0), SBGeoPoint2D(0, 0));
    SBGeoSegment2D sideB(SBGeoPoint2D(0, 0), SBGeoPoint2D(0, 0));
    SBGeoVector2D direction, alongA, alongB, acrossEnd, acrossStart;
    SBGeoBoundingBox2D bounds;
    SBGeoVector2D extent;
    RHPathClearanceLines lines((std::allocator<RHUnk0051f0f0 *>()));
    SBGeoVector2D cellSize(64.0f, 64.0f);
    SBGeoBoundingBox2D cellBounds;
    direction = last.Unk005fc110(first);
    center.SetEnds(first, last);
    extent.Set(mCurrentHalfDiagonal.m_x - 1.0f, mCurrentHalfDiagonal.m_y - 1.0f);
    float x = extent.m_x;
    float y = extent.m_y;
    if (direction.m_x == 0.0f)
    {
        if (direction.m_y > 0.0f)
        {
            bounds.Unk00607dc0(PathCorner(point, first, -x, -y));
            sideB.Second() = point;
            sideA.First() = PathCorner(point, first, x, -y);
            bounds.Unk00607dc0(PathCorner(point, last, x, y));
            sideA.Second() = point;
            sideB.First() = PathCorner(point, last, -x, y);
        }
        else if (direction.m_y == 0.0f)
            return true;
        else
        {
            sideA.First() = PathCorner(point, first, -x, y);
            bounds.Unk00607dc0(PathCorner(point, first, x, y));
            sideB.Second() = point;
            sideB.First() = PathCorner(point, last, x, -y);
            sideA.Second() = PathCorner(point, last, -x, -y);
            bounds.Unk00607dc0(point);
        }
    }
    else
    {
        if (direction.m_x < 0.0f)
        {
            point = first;
            first = last;
            last = point;
            direction = -direction;
        }
        if (direction.m_y > 0.0f)
        {
            sideB.Second() = PathCorner(point, first, -x, y);
            bounds.Unk00607dc0(PathCorner(point, first, -x, -y));
            sideA.First() = PathCorner(point, first, x, -y);
            sideA.Second() = PathCorner(point, last, x, -y);
            bounds.Unk00607dc0(PathCorner(point, last, x, y));
            sideB.First() = PathCorner(point, last, -x, y);
        }
        if (direction.m_y < 0.0f)
        {
            sideB.Second() = PathCorner(point, first, x, y);
            bounds.Unk00607dc0(PathCorner(point, first, -x, y));
            sideA.First() = PathCorner(point, first, -x, -y);
            sideA.Second() = PathCorner(point, last, -x, -y);
            bounds.Unk00607dc0(PathCorner(point, last, x, -y));
            sideB.First() = PathCorner(point, last, x, y);
        }
        if (direction.m_y == 0.0f)
        {
            point = first;
            point.m_x -= x + 1.0f;
            point.m_y += y;
            sideB.Second() = point;
            point = first;
            point.m_x -= x + 1.0f;
            point.m_y -= y;
            sideA.First() = point;
            bounds.Unk00607dc0(point);
            point = last;
            point.m_x += x - 1.0f;
            point.m_y -= y;
            sideA.Second() = point;
            point = last;
            point.m_x += x - 1.0f;
            point.m_y += y;
            sideB.First() = point;
            bounds.Unk00607dc0(point);
        }
    }

    short firstX = (short)(long)(bounds.m_p0.m_x * g_unk0x00677680);
    short firstY = (short)(long)(bounds.m_p0.m_y * g_unk0x00677680);
    short lastX = (short)(long)(bounds.m_p1.m_x * g_unk0x00677680);
    short lastY = (short)(long)(bounds.m_p1.m_y * g_unk0x00677680);
    unsigned cell = ((unsigned)g_pathObstacleGrid->m_height * g_unk0x006c0dc0 + firstY)
        * g_pathObstacleGrid->m_width + firstX;
    int skip = g_pathObstacleGrid->m_width - lastX + firstX - 1;
    for (unsigned row = (unsigned short)firstY; row <= (unsigned short)lastY; ++row)
    {
        for (unsigned col = (unsigned short)firstX; col <= (unsigned short)lastX; ++col, ++cell)
        {
            point.Set((float)(col << 6), (float)(row << 6));
            cellBounds.FUN_00609050(point, point.Unk005fc190(RHFastFindGridStaticStorage::mvGridsetDiagonal));
            if (cellBounds.FUN_00608650(sideA) || cellBounds.FUN_00608650(sideB))
            {
                const RHFastFindCell &entry = g_pathObstacleGrid->m_cells[cell];
                for (unsigned index = 0; index < entry.m_lineCount; ++index)
                {
                    RHUnk0051f0f0 *line = static_cast<RHUnk0051f0f0 *>(entry.m_lines[index]);
                    if ((line->m_14 & 2) && line->m_18 && lines.FindForward(line) == -1)
                        lines.InsertLast(line);
                }
            }
        }
        cell += skip;
    }

    unsigned short count = lines.size();
    if (!count)
        return true;
    alongA = reinterpret_cast<const RHUnk0042fde0 &>(sideA).FUN_0042fde0();
    alongB = reinterpret_cast<const RHUnk0042fde0 &>(sideB).FUN_0042fde0();
    acrossEnd = sideB.First().Unk005fc110(sideA.Second());
    acrossStart = sideA.First().Unk005fc110(sideB.Second());
    for (unsigned short i = 0; i < count; ++i)
    {
        lines.GoToForTraversal(i);
        RHUnk0051f0f0 *line = *lines.m_current;
        if (line->IsIntersecting(sideA) || line->IsIntersecting(sideB))
            return false;
    }
    for (unsigned short j = 0; j < count; ++j)
    {
        lines.GoToForTraversal(j);
        point = (*lines.m_current)->First();
        if (alongA.FUN_005fc680(point.Unk005fc110(sideA.First()), 1.0f) > 0.0f &&
            alongB.FUN_005fc680(point.Unk005fc110(sideB.First()), 1.0f) > 0.0f &&
            acrossEnd.FUN_005fc680(point.Unk005fc110(sideA.Second()), 1.0f) > 0.0f &&
            acrossStart.FUN_005fc680(point.Unk005fc110(sideB.Second()), 1.0f) > 0.0f)
            return false;
    }
    return true;
}

extern SBDrawManager *g_unk0x6c11d0;
SBGeoVector2D FUN_005fc580(const SBGeoVector2D &vector, float scale);

template<> void SBList<bool>::GoTo(int index)
{
    GoToForTraversal(index);
}

static inline void DrawPathSegment(SBDrawManager *draw, const SBGeoBoundingBox2D &bounds,
    const SBGeoVector2D &origin, float scale, unsigned short color, const SBGeoSegment2D &segment,
    RHUnk0060fbf0 &intersection, SBGeoSegment2D &clipped)
{
    if (!bounds.FUN_00608650(segment))
        return;
    intersection.FUN_0060fca0(bounds.FUN_006093f0(segment.Line()));
    if (intersection.FUN_0063b9a0() == 4)
    {
        clipped = *static_cast<const SBGeoSegment2D *>(intersection.FUN_0053bf20());
        draw->FUN_005ecbd0(0, FUN_005fc580(clipped.First().FUN_005fc200(origin), scale),
            FUN_005fc580(clipped.Second().FUN_005fc200(origin), scale), color);
    }
}

// STUB: GAME 0x005596d0
void RHPathFinder::FUN_005596d0(const SBGeoBoundingBox2D &bounds, float scale, unsigned short layer)
{
    SBGeoVector2D origin;
    SBGeoBoundingBox2D box;
    SBGeoPoint2D first, second;
    SBGeoVector2D halfDiagonal;
    SBGeoSegment2D segment(SBGeoPoint2D(0, 0), SBGeoPoint2D(0, 0));
    SBGeoSegment2D clipped(SBGeoPoint2D(0, 0), SBGeoPoint2D(0, 0));
    RHUnk0060fbf0 intersection;
    SBDrawManager *draw = g_unk0x6c11d0;
    origin = bounds.Min();
    halfDiagonal = mListHalfDiagonals[layer];
    unsigned short layerCount = mListPathGraphLayers.size();
    for (unsigned short graph = 0; graph < layerCount; ++graph)
    {
        RHPathGraphLayer &areas = *mListPathGraphLayers[graph];
        unsigned short areaCount = areas.size();
        for (unsigned short area = 0; area < areaCount; ++area)
        {
            RHPathGraphArea &groups = *areas[area];
            unsigned short groupCount = groups.size();
            for (unsigned short group = 0; group < groupCount; ++group)
            {
                RHPathGraphNodes &nodes = *groups[group];
                unsigned short nodeCount = nodes.size();
                for (unsigned short nodeIndex = 0; nodeIndex < nodeCount; ++nodeIndex)
                {
                    RHUnk005594f0 &node = *nodes.At(nodeIndex);
                    unsigned short linkCount = node.m_20.size();
                    for (unsigned short linkIndex = 0; linkIndex < linkCount; ++linkIndex)
                    {
                        RHUnk005595e0 *config = node.m_20.At(linkIndex).link->m_10.At(layer).configuration;
                        unsigned long state = node.m_20.At(linkIndex).link->requiredState;
                        unsigned short color = state ? 0xfa00 : 0x4bba;
                        if (!config)
                            continue;
                        unsigned short placeCount = config->m_4.size();
                        for (unsigned short place = 0; place < placeCount; ++place)
                        {
                            const unsigned char &from = reinterpret_cast<const unsigned char &>(config->m_4.At(place));
                            first = FUN_00553d20(node.m_0, from, halfDiagonal);
                            const unsigned char &to = reinterpret_cast<const unsigned char &>(config->m_28.At(place));
                            second = FUN_00553d20(node.m_20.At(linkIndex).link->m_0->m_0, to, halfDiagonal);
                            segment.SetEnds(first, second);
                            DrawPathSegment(draw, bounds, origin, scale, color, segment, intersection, clipped);
                        }
                    }
                }
            }
        }
    }
}

// FUNCTION: GAME 0x00559e00
void RHPathFinder::FUN_00559e00(const SBGeoBoundingBox2D &bounds, float scale, unsigned short layer)
{
    SBGeoVector2D origin;
    SBGeoPoint2D point;
    SBGeoBoundingBox2D box;
    SBGeoSegment2D segment(SBGeoPoint2D(0, 0), SBGeoPoint2D(0, 0));
    SBGeoSegment2D clipped(SBGeoPoint2D(0, 0), SBGeoPoint2D(0, 0));
    RHUnk0060fbf0 intersection;
    SBDrawManager *draw = g_unk0x6c11d0;
    origin = bounds.Min();
    unsigned short layerCount = mListPathGraphLayers.size();
    for (unsigned short graph = 0; graph < layerCount; ++graph)
    {
        RHPathGraphLayer &areas = **(mListPathGraphLayers.begin() + graph);
        unsigned short areaCount = areas.size();
        for (unsigned short area = 0; area < areaCount; ++area)
        {
            RHPathGraphArea &groups = *areas[area];
            unsigned short groupCount = groups.size();
            for (unsigned short group = 0; group < groupCount; ++group)
            {
                RHPathGraphNodes &nodes = *groups[group];
                unsigned short nodeCount = nodes.size();
                for (unsigned short nodeIndex = 0; nodeIndex < nodeCount; ++nodeIndex)
                {
                    RHUnk005594f0 &node = *nodes.At(nodeIndex);
                    if (!bounds.FUN_00608400(node.m_0))
                        continue;
                    if (node.m_7c[layer] & 1)
                    {
                        segment.SetEnds(node.m_0, node.m_0.Unk005fc190(SBGeoVector2D(-10, -10)));
                        DrawPathSegment(draw, bounds, origin, scale, 0xffff, segment, intersection, clipped);
                    }
                    if (node.m_7c[layer] & 2)
                    {
                        segment.SetEnds(node.m_0, node.m_0.Unk005fc190(SBGeoVector2D(10, -10)));
                        DrawPathSegment(draw, bounds, origin, scale, 0xffff, segment, intersection, clipped);
                    }
                    if (node.m_7c[layer] & 8)
                    {
                        segment.SetEnds(node.m_0, node.m_0.Unk005fc190(SBGeoVector2D(-10, 10)));
                        DrawPathSegment(draw, bounds, origin, scale, 0xffff, segment, intersection, clipped);
                    }
                    if (node.m_7c[layer] & 4)
                    {
                        segment.SetEnds(node.m_0, node.m_0.Unk005fc190(SBGeoVector2D(10, 10)));
                        DrawPathSegment(draw, bounds, origin, scale, 0xffff, segment, intersection, clipped);
                    }
                }
            }
        }
    }
}
