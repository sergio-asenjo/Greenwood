#ifndef RHSECTORPOLYGONCORE_H
#define RHSECTORPOLYGONCORE_H

#include "RHMobileUnk00611360.h"

class SBGeoBoundingBox2D;
class SBGeoPoint2D;

class RHUnkSectorPoints : public RHMobileUnk00611360
{
public:
    RHUnkSectorPoints();
    float FUN_0060cab0(const SBGeoPoint2D &point, float scale);
    unsigned int Unk0060ce80();
    SBGeoPoint2D &Unk0060cef0(unsigned int index);
    void Unk0060ced0(const SBGeoPoint2D &point, unsigned int index);
    void FUN_0060ce90(const SBGeoPoint2D &point, unsigned int index);
    void FUN_0060ceb0(const SBGeoPoint2D &point);
    unsigned short FUN_0060c2e0();
    bool FUN_0060c650(const SBGeoBoundingBox2D &box) const;
    bool FUN_0060c660(const SBGeoPoint2D &point) const;
    unsigned FUN_0060ce80() const { return const_cast<RHUnkSectorPoints *>(this)->Unk0060ce80(); }
    const SBGeoPoint2D &FUN_0060cef0(unsigned index) const { return const_cast<RHUnkSectorPoints *>(this)->Unk0060cef0(index); }
    unsigned short m_24;
    unsigned short m_26;
    bool m_28;
    bool m_29;
};

#endif
