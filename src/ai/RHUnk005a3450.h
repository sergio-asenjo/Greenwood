#ifndef RHUNK005A3450_H
#define RHUNK005A3450_H

#include "sb3dstuff.h"
#include "RHPlaneCalls.h"
#include "RHUnkSectorPoints.h"
#include "RHFastFindSightStorage.h"
#include "SBList.h"
#ifndef SBGEO_BOUNDINGBOX2D_VIEW
#include "SBGeoBoundingBox2DCore.h"
#endif

struct RHFastFindPointerArray;
class SBDrawManager;
class RHUnk0057ee40;
class RHElementActorNPC;

float FUN_005a5ce0(RHElementActorNPC *observer);
void FUN_005a5d10(RHElementActorNPC *observer, float radius);

class RHUnk005a3450
{
public:
    RHUnk005a3450();
    RHUnk005a3450(int type);
    ~RHUnk005a3450();
    int Unk005a3810(SBFile &file, const RHFastFindPointerArray &materials);
    void FUN_005a5060(SBDrawManager *draw, unsigned long surface, const SBGeoBoundingBox2D &box,
                      float scale, unsigned short color);
    void *Unk005a5780();
    void FUN_005a5c50();
    float FUN_005a5c60(RHElementActorNPC *observer);
    void FUN_005a5ca0(RHElementActorNPC *observer, float radius);
    unsigned short ProjectionFlag() { return m_flags >> 2; }
    unsigned short Flags() const { return (unsigned short)(m_flags >> 2); }
    bool Inside(const SBGeoPoint2D &point) const { return m_otherBounds.FUN_00608400(point); }
    RHUnk005df860 &FirstPlane() { return m_firstPlane; }
    RHUnk005df860 &SecondPlane() { return m_secondPlane; }
    SBGeoBoundingBox2D &Bounds() { return m_bounds; }
    SBGeoBoundingBox2D &OtherBounds() { return m_otherBounds; }
    void SetLayer(unsigned short layer) { m_layer = layer; }
    void SetSector(unsigned short sector) { m_sector = sector; }
    unsigned long m_flags;
    unsigned long m_id;
    bool m_enabled;
    char m_09[3];
    RHUnk005dfd00 m_box;
    SBGeoBoundingBox2D m_bounds;
    SBGeoBoundingBox2D m_otherBounds;
    RHFastFindSightList m_vertices;
    RHUnkSectorPoints m_polygon;
    RHUnk005df860 m_firstPlane;
    RHUnk005df860 m_secondPlane;
    char m_158[2];
    unsigned short m_layer;
    unsigned short m_sector;
    char m_15e[2];
    float m_160;
    float m_164;
    int m_defaultMaterial;
    char m_16c[4];
    SBList<RHUnk0057ee40 *> m_materials;
    void *m_motionArea;
    RHElementActorNPC *m_viewObserver;
    float m_viewRadius;
    unsigned m_viewFrame;
    char m_1a4[2];
    bool m_active;
    char m_1a7;
};

#endif
