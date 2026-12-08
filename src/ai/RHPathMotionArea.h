#ifndef RH_PATH_MOTION_AREA_H
#define RH_PATH_MOTION_AREA_H

#include "RHMotionAreaList.h"
#include "SBArray.h"
#include "SBGeoSegmentVector.h"

class RHSector;
class RHUnk0057d490;

class RHPathMotionOutline : public SBGeoSegmentVector
{
public:
    RHPathMotionOutline();
    ~RHPathMotionOutline()
    {
        SBGeoSegment2D *(*copy)(SBGeoSegment2D *, SBGeoSegment2D *, SBGeoSegment2D *) = Copy;
        SBGeoSegment2D *next = copy(end(), end(), begin());
        DestroyElements(next, end());
        _Last = next;
    }
    void Append(const SBGeoSegment2D &segment)
    {
        insert(end(), 1, segment);
        m_dirty = true;
    }
    void RemoveAll()
    {
        typedef SBGeoSegment2D *(SBGeoSegmentVector::*Erase)(SBGeoSegment2D *, SBGeoSegment2D *);
        Erase erase = &SBGeoSegmentVector::Erase;
        (this->*erase)(begin(), end());
        m_dirty = true;
    }
    unsigned Size() const
    {
        if (_First == 0)
            return 0;
        return _Last - _First;
    }
    SBGeoSegment2D *m_current;
    bool m_dirty;
    int m_index;
    SBGeoSegment2D m_value;
};

struct RHmotionArea
{
    RHmotionArea() {}
    explicit RHmotionArea(const std::allocator<RHSector *> &allocator) : m_subsectors(allocator) {}
    ~RHmotionArea();

    RHMotionAreaList<RHSector *> m_subsectors;
    RHUnk0057d490 *m_sector;
    RHPathMotionOutline m_outline;
};

typedef SBArray<RHmotionArea *> RHPathMotionLayer;
typedef SBArray<RHPathMotionLayer *> RHPathMotionLayers;

extern RHPathMotionLayers *g_unk0x006c0da0;
extern RHPathMotionLayers *g_unk0x006c0dac;

DECOMP_SIZE_ASSERT(RHmotionArea, 0x54)
DECOMP_SIZE_ASSERT(RHPathMotionOutline, 0x2c)
DECOMP_STATIC_ASSERT(offsetof(RHPathMotionOutline, m_dirty) == 0x14)
DECOMP_STATIC_ASSERT(offsetof(RHPathMotionOutline, m_value) == 0x1c)
DECOMP_STATIC_ASSERT(offsetof(RHmotionArea, m_sector) == 0x24)
DECOMP_STATIC_ASSERT(offsetof(RHmotionArea, m_outline) == 0x28)
DECOMP_SIZE_ASSERT(RHPathMotionLayer, 0x20)
DECOMP_SIZE_ASSERT(RHPathMotionLayers, 0x20)

#endif
