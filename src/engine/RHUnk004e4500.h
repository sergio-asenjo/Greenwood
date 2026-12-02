#ifndef RH_UNK_004E4500_H
#define RH_UNK_004E4500_H

#include "SBGeoSegmentVector.h"

// SIZE 0x2c
class RHUnk004e4500
{
public:
    RHUnk004e4500();
    ~RHUnk004e4500();
    void Append(const SBGeoSegment2D &segment)
    {
        m_segments.push_back(segment);
        m_dirty = true;
    }
    std::vector<SBGeoSegment2D> m_segments; // 0x00
    undefined4 m_10; // 0x10
    bool m_dirty; // 0x14
    undefined m_15[7]; // 0x15
    SBGeoSegment2D m_1c; // 0x1c
};

DECOMP_SIZE_ASSERT(RHUnk004e4500, 0x2c)

// TEMPLATE: GAME 0x004e62b0
// ?insert@?$vector@VSBGeoSegment2D@@V?$allocator@VSBGeoSegment2D@@@std@@@std@@QAEXPAVSBGeoSegment2D@@IABV3@@Z

// FUNCTION: GAME 0x004e4500
inline RHUnk004e4500::RHUnk004e4500()
    : m_dirty(true), m_1c(SBGeoPoint2D(0.0f, 0.0f), SBGeoPoint2D(0.0f, 0.0f))
{
}

#endif
