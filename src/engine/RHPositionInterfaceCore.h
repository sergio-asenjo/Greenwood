#ifndef RHPOSITIONINTERFACECORE_H
#define RHPOSITIONINTERFACECORE_H

#include "SB.h"

#include "SBGeoPoint2D.h"
#ifndef SBGEO_VECTOR2D_VIEW
#include "SBGeoVector2D.h"
#endif
#include "RHMobileUnk00607da0.h"
#include "RHUnk00613e90.h"
#include "RHPlaneCalls.h"
class RHUnk005a3450;
class RHElement;
class RHElementActor;
class RHUnk00520ae0;
class RHMobileUnk0051fd10;
template<class T> class SBList;
struct RHUnk00571160Position;
#include <math.h>

#ifndef SBGEO_BOUNDINGBOX2D_VIEW
#include "SBGeoBoundingBox2DCore.h"
#endif

class RHPositionInterface
{
public:
    void AssignBox(const SBGeoBoundingBox2D &box);
    void SetPathFinderIndex(unsigned short index) { m_90 = index; }
    void SetAlternatePathFinderIndex(unsigned short index) { m_92 = index; }
    void AssignOffset(const SBGeoVector2D &offset);
    bool Turn();
    bool TurnFast();
    bool TurnSlow(unsigned char delay);
    bool TurnAntiVibration();
    bool Serialize(SBFile &file);
    void Emit(SBFile &file);
    void FUN_00462970(int action);
    RHPositionInterface(unsigned long owner);
    ~RHPositionInterface();
    void ComputePositionMap();
    void ComputePositionSprite();
    void ComputePosition3D();
    SBGeoBoundingBox2D *Unk0055fa10(int value);
    SBGeoVector2D FUN_004a4a10();
    bool UpdatePositionAntiCollision(RHElementActor *actor, float distance, bool &blockedByMobile, bool reverse);
    bool IsBlockedByMobile(const SBGeoPoint2D &origin, const SBGeoPoint2D &destination, SBList<RHElement *> *mobiles);
    void SortRepulsiveObjects(const SBGeoPoint2D &destination, SBList<RHUnk00520ae0 *> points,
                              SBList<float> pointDistances, SBList<RHMobileUnk0051fd10 *> lines, SBList<float> lineDistances);
    const SBGeoBoundingBox2D &GetMoveBoxMap() const;
    void GetPosition(RHUnk00571160Position &position) const;
    void *Current() { return Unk0055fa10(*(volatile int *)&m_88); }
    SBGeoBoundingBox2D &Box() { return *(SBGeoBoundingBox2D *)Unk0055fa10(m_88); }
    void UpdateBox();
    void SetPoint(const SBGeoPoint2D &point);
    void SetSpritePosition(const SBGeoPoint2D &point)
    {
        m_18.m_x = (float)floor(point.m_x);
        m_18.m_y = (float)floor(point.m_y);
        m_4 = 4;
    }
    static void Floor(float &value) { value = (float)floor(value); }
    static RHUnk00613e90 Scaled(float scale, const RHUnk00613e90 &vector)
    {
        RHUnk00613e90 result;
        result.x = scale * vector.x;
        result.y = scale * vector.y;
        result.z = scale * vector.z;
        return result;
    }
    static RHUnk00613e90 Divided(const RHUnk00613e90 &vector, unsigned short divisor)
    {
        float inverse = 1.0f / divisor;
        RHUnk00613e90 result;
        result.x = vector.x * inverse;
        result.y = vector.y * inverse;
        double reciprocal = inverse;
        result.z = reciprocal * vector.z;
        return result;
    }
    static void SetVector(RHUnk00613e90 &vector, float x, float y, float z)
    {
        vector.x = x;
        vector.y = y;
        vector.z = z;
    }
    static void SetPoint(SBGeoPoint2D &point, float x, float y);
    bool Is3DValid() const { return m_4 & 1; }
    bool IsMapValid() const { return (m_4 >> 1) & 1; }
    bool IsSpriteValid() const { return (m_4 >> 2) & 1; }
    void MapFrom3D();
    void SpriteFromMap();
    bool IncrementMapValid() const { return m_8 & 1; }
    bool Increment3DValid() const { return (m_8 >> 1) & 1; }
    void SetHeading(unsigned short heading) { m_d6 = heading & 15; }
    void SetHeadingInstantly(unsigned short heading) { m_d4 = heading; m_d6 = heading; }
    void SetInitialHeading(unsigned short heading)
    {
        m_d4 = heading & 15;
        m_d6 = m_d4;
    }
    unsigned short Layer() const { return m_da; }
    void SetLayer(unsigned short layer) { m_da = layer; }
    void SetMaterial(int material) { m_f8 = material; }
    void StorePrevious3DPosition(const RHUnk00613e90 &position) { m_28 = position; }
    void Set3DPosition(const RHUnk00613e90 &position)
    {
        m_c = position;
        m_4 = 1;
    }
    void StorePreviousMapPosition(const SBGeoPoint2D &point) { m_3c = point; }
    void SetArea(void *area) { m_dc = area; }
    void SetObstacleAndMaterial(RHUnk005a3450 *obstacle);
    void SetProjection(RHUnk005a3450 *obstacle);
    void SetValidity(unsigned validity) { m_4 = validity; }
    void SetFlagFd() { m_fd = 1; }
    void ResetTarget(const SBGeoPoint2D &point)
    {
        m_44 = point;
        m_8 = 0;
    }
    void Increment3DFromMap();
    void Position3DFromMap();

    unsigned long m_0; // +0x00
    unsigned m_4; // +0x04
    unsigned m_8; // +0x08
    RHUnk00613e90 m_c; // +0x0c
    SBGeoPoint2D m_18; // +0x18
    SBGeoPoint2D m_20; // +0x20
    RHUnk00613e90 m_28; // +0x28
    SBGeoPoint2D m_34; // +0x34
    SBGeoPoint2D m_3c; // +0x3c
    SBGeoPoint2D m_44; // +0x44
    SBGeoPoint2D m_4c; // +0x4c
    RHUnk00613e90 m_54; // +0x54
    RHUnk00613e90 m_60; // +0x60
    SBGeoVector2D m_6c; // +0x6c
    char m_74; // +0x74
    char m_pad75[3];
    int m_78; // +0x78
    char m_7c; // +0x7c
    char m_pad7d[3];
    SBGeoVector2D m_80; // +0x80
    int m_88; // +0x88
    int m_8c; // +0x8c
    unsigned short m_90; // +0x90
    unsigned short m_92; // +0x92
    SBGeoBoundingBox2D m_94; // +0x94
    SBGeoBoundingBox2D m_a8; // +0xa8
    char m_bc; // +0xbc
    char m_padbd[3];
    SBGeoBoundingBox2D m_c0; // +0xc0
    unsigned short m_d4; // +0xd4
    unsigned short m_d6; // +0xd6
    char m_d8; // +0xd8
    char m_d9; // +0xd9
    unsigned short m_da; // +0xda
    void *m_dc; // +0xdc
    unsigned short m_e0; // +0xe0
    char m_pade2[2];
    void *m_e4; // +0xe4
    void *m_e8; // +0xe8
    RHUnk005df860 *m_ec; // +0xec
    void *m_f0; // +0xf0
    char m_f4; // +0xf4
    char m_padf5[3];
    int m_f8; // +0xf8
    char m_fc; // +0xfc
    char m_fd; // +0xfd
    char m_fe; // +0xfe
    char m_padff;
    unsigned short m_100; // +0x100
    char m_pad102[2];
    SBGeoBoundingBox2D m_104; // +0x104
    float m_118; // +0x118
    float m_11c; // +0x11c
    RHElement *m_120; // +0x120
    char m_124; // +0x124
    char m_pad125[3];
    SBGeoVector2D m_128; // +0x128
    RHElement *m_130; // +0x130
    RHUnk00613e90 m_134; // +0x134
};

#endif
