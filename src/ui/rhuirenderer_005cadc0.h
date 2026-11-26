#ifndef RHUIRENDERER_005CADC0_H
#define RHUIRENDERER_005CADC0_H

#include "Decomp.h"
#include <string>
#include "RHMenuScreenView.h"

#ifndef SBGEO_POINT2D_VIEW
#define SBGEO_POINT2D_VIEW
class SBGeoPoint2D
{
public:
    SBGeoPoint2D(float x, float y);
    ~SBGeoPoint2D();
    float m_x; // 0x00
    float m_y; // 0x04
};
#endif

#ifndef SBGEO_BOUNDINGBOX2D_VIEW
#include "SBGeoBoundingBox2DCore.h"
#endif

// SIZE 0x14
#include "RHMapBox.h"

#include "RHPortraitRenderer005cadc0.h"

#include "SBUIListboxFont.h"

// SIZE 0x30
#include "SBUIInputFieldDraw.h"

typedef RHMenuScreenView RHPortraitTextResourceCalls;

#include "RHPortraitRenderer0060dab0.h"
typedef RHPortraitRenderer0060dab0 SBUIUnk0060dae0;

#endif
