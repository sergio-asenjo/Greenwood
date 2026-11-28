#ifndef SBGEOVECTOR2D_H
#define SBGEOVECTOR2D_H
#define SBGEO_VECTOR2D_VIEW

#ifndef SBGEO_POINT2D_VIEW
#include "SBGeoPoint2D.h"
#endif

// SIZE 0x08
class SBGeoVector2D : public SBGeoPoint2D
{
public:
    SBGeoVector2D();
    SBGeoVector2D(float, float);
    SBGeoVector2D(const SBGeoPoint2D &);
    SBGeoVector2D(const SBGeoPoint2D &first, const SBGeoPoint2D &second);
    SBGeoVector2D(const SBGeoVector2D &other);
    ~SBGeoVector2D() {}
    void Destroy() throw();
    SBGeoVector2D &operator=(const SBGeoVector2D &other);
    SBGeoVector2D &FUN_005fc4d0(float factor);
    SBGeoVector2D operator-() const;
    SBGeoVector2D FUN_005fc5d0(float value);
    float FUN_005fc660(const SBGeoPoint2D &) const;
    float Unk005fc6a0(float scale) const;
    float FUN_005fc680(const SBGeoVector2D &other, float scale) const;
    float FUN_005fc780(float divisor) const;
    void FUN_005fc7c0(float scale);
    unsigned char FUN_005fcc50(float scale) const;
    SBGeoVector2D GetNormalized(float scale) const;
    void Normal(bool direction, float scale);
    bool IsBetween(unsigned char first, unsigned char last) const;
};
SBGeoVector2D operator*(float, const SBGeoVector2D &);

#endif
