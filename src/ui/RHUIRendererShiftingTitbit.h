#ifndef RHUIRENDERERSHIFTINGTITBIT_H
#define RHUIRENDERERSHIFTINGTITBIT_H

#include "SB.h"
#include "SBUIRenderer.h"

class SBGeoVector2D;

#include "SBGeoPoint2D.h"

class SBGeoVector2D : public SBGeoPoint2D
{
public:
    SBGeoVector2D();
    SBGeoVector2D(float, float);
    SBGeoVector2D(const SBGeoPoint2D &);
    ~SBGeoVector2D() {}
    SBGeoVector2D operator-() const;
    SBGeoVector2D(const SBGeoVector2D &other);
    SBGeoVector2D &operator=(const SBGeoVector2D &other);
};

SBGeoVector2D operator*(float, const SBGeoVector2D &);

#include "SBGeoBoundingBox2DCore.h"

class SBResourceManager
{
public:
    bool GetSurfaceForResource(long, unsigned, unsigned &);
    bool FUN_006006f0(long id, SBGeoVector2D &value)
    {
        return ((RHMapResources *)this)->FUN_006006f0(id, (RHUnk005fc3b0 &)value);
    }
};

#include "RHUnk00600820.h"

#include "SBDrawManagerCore.h"

extern SBDrawManager *g_unk0x6c11d0;

#include "RHUIRendererShiftingTitbitClass.h"

#define TitbitResource (*(SBResourceManager **)((char *)this + 0x04))
#define TitbitBox (*(SBGeoBoundingBox2D *)((char *)this + 0x08))
#define TitbitBlitArg (*(unsigned long *)((char *)this + 0x20))
#define TitbitWord4c (*(unsigned short *)((char *)this + 0x4c))
#define TitbitWord4e (*(unsigned short *)((char *)this + 0x4e))
#define TitbitWord50 (*(unsigned short *)((char *)this + 0x50))

#endif
