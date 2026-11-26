#ifndef RHMASK_H
#define RHMASK_H

#include <memory>
#include "SB.h"
#include "SBGeoPoint2D.h"
#include "SBGeoVector2D.h"
#include "SBGeoBoundingBox2DCore.h"
#include "RHUnk00613e90.h"

#include "RHUnk005df9e0.h"

#include "RHSectorPolygonCore.h"

class RHMaskObstacle
{
public:
    char m_00[0x24];
    SBGeoBoundingBox2D m_24; // +0x24
    char m_38[0x44];
    RHUnkSectorPoints m_7c; // +0x7c
    RHShadowUnk005df9e0 m_a8; // +0xa8
    RHShadowUnk005df9e0 m_100; // +0x100
};

#include "RHUnkMaskObstacleTable.h"

#include "RHFastFindGridCore.h"

class RHMask
{
public:
    RHMask();
    ~RHMask();
    void InitializeFromProtoStream(SBFile &, RHFastFindGrid *);
    void Emit(SBFile &, RHFastFindGrid *);
    bool IsAppliedToPointCharacter(const SBGeoPoint2D &point) const;
    bool IsAppliedToPointProjectile(const SBGeoPoint2D &point) const;
    bool IsAppliedToPoint(const RHUnk00613e90 &point, bool flag) const;
    unsigned char FUN_00524800(unsigned long index);

    bool m_00; // +0x00
    unsigned long m_flags; // +0x04
    SBGeoBoundingBox2D m_box; // +0x08
    float m_1c; // +0x1c
    unsigned short m_size; // +0x20
    unsigned char *m_data; // +0x24
    RHMobileUnk00611360 m_points28; // +0x28
    RHMobileUnk00611360 m_points4c; // +0x4c
    SBArray<RHUnk005a3450 *> m_obstacles; // +0x70
};

#endif
