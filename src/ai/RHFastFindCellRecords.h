#ifndef RHFASTFINDCELLRECORDS_H
#define RHFASTFINDCELLRECORDS_H

#include "RHUnkMaskObstacleTable.h"
#include "SBResourceManager.h"

class RHSector;

class RHFastFindCellSectors : public SBArray<unsigned long>
{
public:
    void InsertSectors(unsigned long *position, unsigned count, RHSector *const &sector);
    void InsertLast(RHSector *const &sector)
    {
        InsertSectors(end(), 1, sector);
        m_changed = true;
    }
};

class RHUnk004fda20
{
public:
    RHUnk004fda20();
    SBArray<unsigned long> m_00;
    SBArray<unsigned long> m_20;
    RHFastFindCellSectors m_40;
    RHFastFindSlotArray<RHUnk005a3450> m_60;
    SBResourceSurfaceArray m_80;
    ~RHUnk004fda20();
    RHUnk004fda20 &operator=(const RHUnk004fda20 &other);
};

template<> class SBArray<RHUnk004fda20>;

#endif
