#ifndef RHVIEWPARAMETERS_H
#define RHVIEWPARAMETERS_H

#ifndef SBGEO_POINT2D_VIEW
#include "SBGeoPoint2D.h"
#endif
#include "SBGeoVector2D.h"

class RHElement;

class RHviewParameters
{
public:
    char m_00;
    char m_01[3];
    int m_alert;
    char m_viewStatus;
    char m_09;
    unsigned short m_0a;
    float m_turnLimit;
    float m_10;
    char m_14[4];
    float m_turnStep;
    float m_turnAngle;
    float m_20;
    float m_24;
    char m_28[0x20];
    SBGeoVector2D m_48;
    SBGeoVector2D m_50;
    SBGeoVector2D m_58;
    SBGeoPoint2D m_60;
    RHElement *m_target;
    unsigned short m_baseRange;
    unsigned short m_currentRange;
    unsigned short m_70;
    unsigned short m_rangeDecay;
    float m_rangeScale;
    unsigned short m_78;
    char m_7a[2];
    float m_rangePhase1;
    float m_rangePhase2;
    float m_anglePhase1;
    float m_anglePhase2;
    char m_8c[4];
};

DECOMP_SIZE_ASSERT(RHviewParameters, 0x90)

#endif
