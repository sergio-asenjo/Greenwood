#ifndef RHFASTFINDRECORDS_H
#define RHFASTFINDRECORDS_H

#include "RHFastFindGrid.h"
#include "SBResourceManager.h"
#include "RHUnkMaskObstacleTable.h"
#include "RHFastFindCellRecords.h"

// SIZE 0xc0
class RHFastFindAssignmentC0
{
public:
    RHFastFindAssignmentC0 &FUN_004fec70(const RHFastFindAssignmentC0 &source);
    RHFastFindPointerArray m_arrays[6];
};

// SIZE 0xa0
class RHFastFindAssignmentA0
{
public:
    RHFastFindAssignmentA0 &FUN_004fedb0(const RHFastFindAssignmentA0 &source);
    RHFastFindPointerArray m_arrays[5];
};

#include "RHFastFindRangeArray.h"

// SIZE 0xc0
class RHFastFindRecordC0
{
public:
    RHFastFindRangeArray m_00;
    RHFastFindRangeArray m_20;
    SBResourceSurfaceArray m_40;
    SBResourceSurfaceArray m_60;
    SBResourceSurfaceArray m_80;
    SBResourceSurfaceArray m_a0;
};

inline RHUnk004fd7f0 &RHUnk004fd7f0::operator=(const RHUnk004fd7f0 &other)
{
    ((RHFastFindAssignmentC0 *)this)->FUN_004fec70((const RHFastFindAssignmentC0 &)other);
    return *this;
}

inline RHUnk004fda20 &RHUnk004fda20::operator=(const RHUnk004fda20 &other)
{
    ((RHFastFindAssignmentA0 *)this)->FUN_004fedb0((const RHFastFindAssignmentA0 &)other);
    return *this;
}

#endif
