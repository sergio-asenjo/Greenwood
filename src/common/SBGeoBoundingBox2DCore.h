#ifndef SB_GEO_BOUNDING_BOX_2D_CORE_H
#define SB_GEO_BOUNDING_BOX_2D_CORE_H
#define SBGEO_BOUNDINGBOX2D_VIEW

#ifndef SBGEO_POINT2D_VIEW
#include "SBGeoPoint2D.h"
#endif

class SBGeoVector2D;
class SBGeoSegment2D;
class SBGeoPolyLine2DList;
class RHUnk0060bd40;
class RHMobileUnk006100e0;
class RHMobileUnk00611360;
class RHUnkSectorPoints;
class RHUnk0060fbf0;
class SBFile;
SBGeoPoint2D operator+(const SBGeoPoint2D &, const SBGeoVector2D &);

// SIZE 0x14
class SBGeoBoundingBox2D
{
public:
    SBGeoPoint2D m_p0;
    SBGeoPoint2D m_p1;
    bool m_flag;

    SBGeoBoundingBox2D();
    SBGeoBoundingBox2D(float, float, float, float);
    SBGeoBoundingBox2D(const SBGeoPoint2D &);
    SBGeoBoundingBox2D(const SBGeoSegment2D &);
    SBGeoBoundingBox2D(const SBGeoBoundingBox2D &);
    SBGeoBoundingBox2D(const SBGeoPoint2D &, const SBGeoPoint2D &);
    ~SBGeoBoundingBox2D() {}
    void Destroy();
    SBGeoBoundingBox2D &operator=(const SBGeoBoundingBox2D &);
    void FUN_00607990(const SBGeoBoundingBox2D &other);
    SBGeoBoundingBox2D &FUN_00607da0(const SBGeoBoundingBox2D &other);
    bool FUN_006082a0(const void *value) const;
    int FUN_00608f10(const void *value) const;
    SBGeoBoundingBox2D &Translate(const SBGeoPoint2D &offset);
    SBGeoBoundingBox2D operator-(const SBGeoVector2D &) const;
    void Copy(const SBGeoBoundingBox2D &);
    SBGeoBoundingBox2D FUN_006090d0(const SBGeoVector2D &) const;
    SBGeoBoundingBox2D FUN_006092c0(const SBGeoBoundingBox2D &) const;
    RHUnk0060fbf0 FUN_006093f0(const RHMobileUnk006100e0 &) const;
    RHUnk0060fbf0 FUN_00609440(const RHMobileUnk006100e0 &, double, double) const;
    void ClipAttached(const RHUnk0060bd40 &input, RHUnk0060bd40 &output) const;
    void FUN_00607d90();
    void Unk00607dc0(const SBGeoPoint2D &);
    void FUN_00607e30(const SBGeoSegment2D &);
    void FUN_00607e50(SBGeoPolyLine2DList *list);
    void FUN_00607e90(const SBGeoBoundingBox2D &);
    bool FUN_00607f00(const RHMobileUnk006100e0 &) const;
    bool FUN_00608040(const RHMobileUnk006100e0 &) const;
    bool FUN_00608180(const RHMobileUnk006100e0 &) const;
    bool FUN_006083b0(const SBGeoPoint2D &) const;
    SBGeoPoint2D FUN_00608f40() const;
    bool FUN_00608400(const SBGeoPoint2D &) const;
    bool FUN_006084a0(const SBGeoBoundingBox2D &) const;
    bool FUN_006085a0(const SBGeoPoint2D &) const;
    bool FUN_00608650(const SBGeoSegment2D &) const;
    bool FUN_00608730(const RHMobileUnk006100e0 &) const;
    bool FUN_00608800(const RHMobileUnk006100e0 &) const;
    bool FUN_00608c70(const RHMobileUnk00611360 &) const;
    bool FUN_00608d60(const RHUnkSectorPoints &) const;
    SBGeoBoundingBox2D &operator-=(const SBGeoVector2D &);
    SBGeoBoundingBox2D FUN_00417a20();
    SBGeoBoundingBox2D &FUN_006091d0(float scale);
    int FUN_00609050(const SBGeoPoint2D &, const SBGeoPoint2D &);
    bool Unk00608f30() const;
    bool FUN_006090a0() const;
    int FUN_00609170(const SBGeoBoundingBox2D &) const;
    bool Serialize(SBFile &);
    float Value0() const { return m_p0.m_x; }
    float Value4() const { return m_p0.m_y; }
    float Value8() const { return m_p1.m_x; }
    float ValueC() const { return m_p1.m_y; }
    float Width() const { return m_p1.m_x - m_p0.m_x; }
    float Height() const { return m_p1.m_y - m_p0.m_y; }
    float &FirstX() { m_flag = true; return m_p0.m_x; }
    float &FirstY() { m_flag = true; return m_p0.m_y; }
    const SBGeoPoint2D &Min() const { return m_p0; }
    const SBGeoPoint2D &Max() const { return m_p1; }
    void SetMin(const SBGeoPoint2D &value) { m_flag = true; m_p0 = value; }
    void SetMax(const SBGeoPoint2D &value) { m_flag = true; m_p1 = value; }
    void SetSize(const SBGeoVector2D &value) { m_flag = true; m_p1 = ::operator+(m_p0, value); }
    void SetValue0(float value) { m_flag = true; m_p0.m_x = value; }
    void SetValue4(float value) { m_p0.m_y = value; m_flag = true; }
    void SetValue8(float value) { m_flag = true; m_p1.m_x = value; }
    void SetValueC(float value) { m_flag = true; m_p1.m_y = value; }
    void SetBounds(float left, float top, float right, float bottom)
    {
        m_p0.m_x = left;
        m_p0.m_y = top;
        m_p1.m_x = right;
        m_p1.m_y = bottom;
        m_flag = true;
    }
};

#endif
