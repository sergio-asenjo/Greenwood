#ifndef RHSECTORCORE_H
#define RHSECTORCORE_H

#include "Decomp.h"
#include "RHElementAreaShape.h"
#ifndef SBGEO_BOUNDINGBOX2D_VIEW
#include "SBGeoBoundingBox2DCore.h"
#endif

class SBFile;
class SBDrawManager;

// VTABLE: GAME 0x00679bf4
// SIZE 0x58
class RHSector : public RHUnkSectorPoints
{
public:
    RHSector();
    RHSector(int type);
    short Index() const { return m_38; }
    unsigned short LiftFlag() const { return (unsigned)m_30 >> 9; }
    unsigned short HeightFlag() const { return (unsigned)m_30 >> 14; }
    unsigned short SectorFlag() const { return (unsigned)m_30 >> 1; }
    unsigned short BaseFlag() const { return (unsigned)m_30; }
    const SBGeoBoundingBox2D &Bounds() const { return m_3c; }
    virtual ~RHSector();
    virtual int Unk0057cd60(SBFile &file, bool mode);
    virtual void FUN_0057d390(void *draw, unsigned long surface, const SBGeoBoundingBox2D &box, float scale, unsigned short layer);
    virtual bool Serialize(SBFile &file);
    void DisplayAlpha(unsigned long color, unsigned long alpha, bool mode);
    void FUN_0057cee0(SBDrawManager *draw, unsigned long surface, const SBGeoBoundingBox2D &box, float scale, unsigned short color);
    int m_30;
    bool m_34;
    unsigned short m_36;
    unsigned short m_38;
    SBGeoBoundingBox2D m_3c;
    undefined m_50[4];
    unsigned long m_54;
};

#endif
