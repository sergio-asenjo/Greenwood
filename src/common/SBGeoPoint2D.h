#ifndef SB_GEO_POINT_2D_H
#define SB_GEO_POINT_2D_H

#define SBGEO_POINT2D_VIEW

#include "Decomp.h"

class SBFile;
class SBGeoVector2D;

// SIZE 0x08
class SBGeoPoint2D
{
public:
    SBGeoPoint2D();
    SBGeoPoint2D(float x, float y);
    SBGeoPoint2D(const SBGeoPoint2D &other);
    ~SBGeoPoint2D();
    void Destroy() throw();
    void *FUN_0044e990(unsigned flags);
    SBGeoPoint2D &operator=(const SBGeoPoint2D &other);
    SBGeoPoint2D &FUN_005fc1e0(const SBGeoPoint2D &other);
    bool operator==(const SBGeoPoint2D &other) const;
    SBGeoPoint2D operator+(const SBGeoVector2D &value) const;
    SBGeoVector2D Unk005fc110(const SBGeoPoint2D &other) const;
    SBGeoPoint2D Unk005fc190(const SBGeoPoint2D &other) const;
    float Unk005fc6d0(float scale) const;
    bool FUN_005fc0e0(const SBGeoPoint2D &other) const;
    float FUN_005fc700(float scale) const;
    float FUN_005fca90(const SBGeoPoint2D &other, float scale) const;
    SBGeoPoint2D FUN_005fc200(const SBGeoPoint2D &other) const;
    SBGeoPoint2D &FUN_005fc250(const SBGeoPoint2D &other);
    void FUN_005fc270();
    bool Serialize(SBFile &file);
    void FUN_005fc330();
    void FUN_005fc390(const SBGeoPoint2D &other) throw();
    void Emit(SBFile &file);
    float GetX() const { return m_x; }
    float GetY() const { return m_y; }
    float X() const { return m_x; }
    float Y() const { return m_y; }
    void Set(short x, short y)
    {
        m_x = (float)x;
        m_y = (float)y;
    }
    void Set(float x, float y)
    {
        m_x = x;
        m_y = y;
    }

    float m_x; // 0x00
    float m_y; // 0x04
};

#endif
