#include "SBNullstr.h"
#include "RHPathFinder.h"
#include "SBGeoSegment2D.h"
#include "SBGeoSegmentVector.h"
#include "RHGameInputSegment.h"
#include "RHFastFindCell.h"
#include "RHUnk0051f0f0.h"
#include "SBList.h"
#include <stddef.h>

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
    SBGeoSegment2D *end = m_last;
    SBGeoSegment2D *next = first;
    for (; last != end; ++last, ++next)
        *next = *last;
    end = m_last;
    for (SBGeoSegment2D *entry = next; entry != end; ++entry)
        ((RHGameInputSegment *)entry)->FUN_004611c0();
    m_last = next;
    return first;
}

void RHPathFinder::FUN_005596d0(const SBGeoBoundingBox2D &, float, unsigned short) {}
void RHPathFinder::FUN_00559e00(const SBGeoBoundingBox2D &, float, unsigned short) {}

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
void RHPathFinder::FUN_00555a10(unsigned short, unsigned short, unsigned long, RHPathSectorStateList &) {}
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

bool FUN_00556990(SBGeoPoint2D, SBGeoPoint2D) { return false; }
void FUN_00553e60(const SBGeoPoint2D &, const SBGeoPoint2D &) {}
RHPathSearchNode *FUN_00556490(const SBGeoPoint2D &) { return 0; }
unsigned char FUN_00554b80(RHPathSearchNode *, unsigned char, RHPathPointList &) { return 0; }
