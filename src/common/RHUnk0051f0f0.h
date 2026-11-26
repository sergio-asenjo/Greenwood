#ifndef RHUNK0051F0F0_H
#define RHUNK0051F0F0_H

#include "SBGeoSegment2D.h"

class SBDrawManager;
class SBGeoBoundingBox2D;

class __declspec(novtable) RHUnk0051f0f0 : public SBGeoSegment2D
{
public:
    RHUnk0051f0f0();
    virtual ~RHUnk0051f0f0(); // vtable+0x00
    void *FUN_0051f190(unsigned flags);
    virtual void Display(SBDrawManager *draw, SBGeoBoundingBox2D box, float scale, unsigned short color);
    void Center(SBGeoPoint2D &point) const
    {
        point.m_x = (Second().m_x + First().m_x) * 0.5f;
        point.m_y = (Second().m_y + First().m_y) * 0.5f;
    }
    void SetFlags(unsigned flags) { m_14 |= flags; }
    void SetEnabled(bool enabled) { m_18 = enabled; }
    void SetReverse(bool reverse)
    {
        if (reverse)
            m_14 |= 1;
        else
            m_14 &= ~1;
    }
    unsigned m_14;
    bool m_18;
    unsigned m_1c;
};

#endif
