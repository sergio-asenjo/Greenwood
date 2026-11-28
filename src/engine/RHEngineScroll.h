#ifndef RHENGINESCROLL_H
#define RHENGINESCROLL_H

#include "SBGeoVector2D.h"

class RHUnk004bf6d0
{
public:
    ~RHUnk004bf6d0();
    bool m_reverseX;
    bool m_reverseY;
    unsigned short m_stepX;
    unsigned short m_stepY;
    unsigned long m_zoomSurfaces[2];
    bool m_10;
    bool m_11;
    bool m_12;
    bool m_13;
    unsigned short m_step;
    unsigned short m_stepCount;
    float m_offsetsX[32];
    float m_offsetsY[32];
    unsigned short m_zoomIndex;
    float m_zoomLevels[3];
    SBGeoVector2D m_128;
    SBGeoVector2D m_130;
    SBGeoVector2D m_138;
};

#endif
