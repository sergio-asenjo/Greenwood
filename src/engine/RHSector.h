#ifndef RHSECTOR_H
#define RHSECTOR_H

#include "SB.h"
#include "Decomp.h"
#include <string.h>
#include <vector>
#include <string>

void RHSerializeName(SBFile &file, const char *name);
class RHMissionArrayStorage;
class SBGeoBoundingBox2D;
class SBGeoVector2D;

#ifndef SBGEO_POINT2D_VIEW
#include "SBGeoPoint2D.h"
#endif

#include "RHSectorCore.h"

#include "RHSectorArchery.h"

#include "RHUnkSectorGlobal.h"

#include "RHArcheryPoint.h"

// SIZE 0x2c
#include "RHUnkSectorPoints.h"
#include "RHUnk00613e90.h"

#include "RHUnkSectorScript.h"

extern char g_unk0x6c0691;

class RHElementActor;

#include "RHSectorBuilding.h"
#include "RHSectorActorList.h"

#include "RHSectorScript.h"

extern RHElementActor *g_unk0x6c100c;

#include "RHSectorGateCalls.h"

#include "RHSectorLift.h"

class RHUnk005f5440
{
public:
    int Unk();
};

// VTABLE: GAME 0x00679c24
// SIZE 0x5c
class RHUnk0057d440 : public RHSector
{
public:
    RHUnk0057d440();
    virtual ~RHUnk0057d440();
    RHSectorLift *m_58; // [0x58]
};

#include "RHSectorObstacle.h"

// VTABLE: GAME 0x00679c14
// SIZE 0x5c
class RHUnk0057d3f0 : public RHSector
{
public:
    RHUnk0057d3f0();
    virtual ~RHUnk0057d3f0();
    void *m_58;
};

#include "RHSectorDoorCore.h"

#include "RHUnk0057ee90.h"

#include "RHGate.h"

class RHSectorLiftArray : public std::vector<RHUnk0051aa00 *>
{
public:
    // [0x00] allocator; [0x04] _First; [0x08] _Last; [0x0c] _End.
    char m_pad10[4];
    char m_dirty; // [0x14]
    char m_pad15[3];
    void InsertLast(RHUnk0051aa00 *value)
    {
        insert(end(), 1, value);
        m_dirty = 1;
    }
    void InsertBuildingDoor(iterator position, unsigned count, RHUnk0051aa00 *const &value);
};

class RHUnkSectorLiftGrid
{
public:
    char m_pad0[0x4080];
    RHSectorLiftArray m_4080; // [0x4080]
};

// SIZE 0x35
class RHSectorDoor
{
public:
    bool Serialize(SBFile &file);
    void Emit(SBFile &file);

    char m_pad0[0x34];
    char m_34; // [0x34]
};

#endif
