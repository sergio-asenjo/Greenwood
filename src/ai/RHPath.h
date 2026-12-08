#ifndef RHPATH_H
#define RHPATH_H
#include "RHSectorActorList.h"

#include "RHSector.h"

#include "RHPathCore.h"

#include "RHWaypoint.h"
#include "RHHikingGuideStorage.h"

#include "RHPathGeometryCalls.h"

class RHUnkPathEngine
{
public:
    void Unk004dab90(RHPathArray *path, unsigned short index);
};
class RHEngine;
extern RHEngine *g_pEngine;

#include "RHPositionInterfaceCore.h"
struct RHUnkPathActorInfo
{
    char m_pad0[4];
    RHPositionInterface m_4; // +0x04
};
struct RHUnkPathActorView
{
    char m_pad0[0x50];
    RHUnkPathActorInfo *m_50; // +0x50
    RHPositionInterface &Base() { return m_50->m_4; }
    void *UnkRadius() { return Base().Current(); }
};
struct RHUnkPathPointSet
{
    float m_x;
    float m_y;
    void Set(float x, float y) { m_x = x; m_y = y; }
};
struct RHUnkPathEngineView
{
    struct ActorPointer
    {
        RHUnkPathActorView *m_0;
        RHUnkPathActorView *&Get() { return m_0; }
    };
    char m_pad0[0x493c];
    ActorPointer *m_493c; // +0x493c
    RHUnkPathActorView &Actor()
    {
        ActorPointer *pointer = m_493c;
        RHUnkPathActorView *actor = pointer->Get();
        return *actor;
    }
};

// SIZE 0x08
#include "RHUnk005fc3b0.h"

#include "SBGeoBoundingBox2DCore.h"

#include "RHPathObstacleGrid.h"

#include "RHMalignityQueryList.h"

class RHMalignityGridCalls
{
public:
    void FUN_004ed070(RHMalignityQueryList &list, unsigned short layer, const SBGeoBoundingBox2D &box, unsigned mask);
};

// SIZE 0x10
class RHMalignitySegment
{
public:
    RHMalignitySegment(const SBGeoPoint2D &first, const SBGeoPoint2D &second);
    ~RHMalignitySegment();
    SBGeoPoint2D m_0; // 0x00
    SBGeoPoint2D m_8; // 0x08
};

// SIZE 0x0c
struct RHPathHelperNode
{
    RHPathHelperNode *m_next; // 0x00
    RHPathHelperNode *m_prev; // 0x04
    void *m_data; // 0x08
};

// SIZE 0x18
class RHPathHelperList
{
public:
    RHPathHelperList(const char &allocator);
    void FUN_005c8e40(unsigned index) { ((RHTitbitList *)this)->At(index); }
    undefined4 m_0; // 0x00
    RHPathHelperNode *m_head; // 0x04
    int m_count; // 0x08
    RHPathHelperNode *m_cur; // 0x0c
    undefined m_valid; // 0x10
    undefined m_pad11[3]; // 0x11
    int m_index; // 0x14
};

template <class T>
inline T &RHPathField(void *object, unsigned offset)
{
    return *(T *)((undefined *)object + offset);
}

#endif
