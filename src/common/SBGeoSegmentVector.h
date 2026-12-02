#ifndef SBGEOSEGMENTVECTOR_H
#define SBGEOSEGMENTVECTOR_H

#include "Decomp.h"
#ifndef SBGEO_POINT2D_VIEW
#include "SBGeoPoint2D.h"
#endif
#include "SBGeoSegment2D.h"
#include <vector>

template<> inline void std::vector<SBGeoSegment2D>::_Destroy(iterator first, iterator last)
{
    for (; first != last; ++first)
        reinterpret_cast<RHMobileUnk0060a820 *>(first->m_00)->RHMobileUnk0060a820::~RHMobileUnk0060a820();
}

template<> inline std::vector<SBGeoSegment2D>::~vector()
{
    iterator last = _Last;
    for (iterator segment = _First; segment != last; ++segment)
        segment->SBGeoSegment2D::~SBGeoSegment2D();
    allocator.deallocate(_First, _End - _First);
    _First = 0;
    _Last = 0;
    _End = 0;
}

class SBGeoSegmentVector : public std::vector<SBGeoSegment2D>
{
public:
    SBGeoSegmentVector(const std::allocator<SBGeoSegment2D> &allocator = std::allocator<SBGeoSegment2D>())
        : std::vector<SBGeoSegment2D>(allocator)
    {
        typedef char FirstOffset[offsetof(SBGeoSegmentVector, _First) == 0x04 ? 1 : -1];
        typedef char LastOffset[offsetof(SBGeoSegmentVector, _Last) == 0x08 ? 1 : -1];
        typedef char EndOffset[offsetof(SBGeoSegmentVector, _End) == 0x0c ? 1 : -1];
    }
    static SBGeoSegment2D *Copy(SBGeoSegment2D *first, SBGeoSegment2D *last, SBGeoSegment2D *destination);
    void DestroyElements(SBGeoSegment2D *first, SBGeoSegment2D *last);
    SBGeoSegment2D *Erase(SBGeoSegment2D *first, SBGeoSegment2D *last);
};

inline SBGeoSegment2D *SBGeoSegmentVector::Copy(SBGeoSegment2D *first, SBGeoSegment2D *last, SBGeoSegment2D *destination)
{
    for (; first != last; ++first, ++destination)
        *destination = *first;
    return destination;
}

#endif
