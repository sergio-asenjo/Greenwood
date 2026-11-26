#ifndef RHMOBILEUNK00611360_H
#define RHMOBILEUNK00611360_H

#include "Decomp.h"
#include <list>
#include <vector>
#include "SBArray.h"
#include "SBGeoPoint2D.h"

struct RHUnk005c9010Iterator;
void FUN_005c9010(RHUnk005c9010Iterator &, int, std::bidirectional_iterator_tag);

#include "RHUnk0053bf20.h"

#include "SBGeoSegment2D.h"

#include "SBGeoPolyLine2DList.h"

class RHMobileUnk00611360;

template<> inline SBArray<SBGeoPoint2D>::~SBArray() { Destroy(); }

// SIZE 0x24
class RHMobileUnk00611360
{
public:
    RHMobileUnk00611360();
    RHMobileUnk00611360(const RHMobileUnk00611360 &other);
    void FUN_00610e20(const RHMobileUnk00611360 &other);
    unsigned long FUN_00610f30() const;
    void FUN_00610f50(const SBGeoPoint2D &point, unsigned long index);
    void FUN_00611100(const SBGeoPoint2D &point);
    SBGeoPoint2D &FUN_006112c0(unsigned int index);
    void FUN_006112a0(const SBGeoPoint2D &point, unsigned int index);
    void FUN_00611360(const SBGeoPoint2D &value);
    unsigned short Size() const { return (unsigned short)m_points.size(); }
    SBGeoSegment2D FUN_006112d0(unsigned long index) const;
    SBArray<SBGeoPoint2D> m_points;
};

#endif
