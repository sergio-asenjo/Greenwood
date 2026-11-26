#ifndef RHPATHFINDER_H
#define RHPATHFINDER_H
#include "RHSectorActorList.h"

#include "SB.h"
#include "Decomp.h"
#include <windows.h>
#include <new>
#include "RHPathFinderCore.h"

#include "SBGeoBoundingBox2DCore.h"

class RHElement;
class RHEngine;
class RHUnk6c1040;
class RHOrder;
class RHSequenceElement;
struct RHScriptNode;
struct RHTitbitNode;

#include "RHScriptListCore.h"

#include "RHUnk004b1520List.h"

class RHUnkIter
{
public:
    void *m_p;
    RHUnkIter() {}
    RHUnkIter(void *p) : m_p(p) {}
};

class RHUnkList
{
public:
    RHUnkIter insert(RHUnkIter position, RHOrder *const &value);
};

#include "RHTitbitsCore.h"

#include "RHEngine.h"

#include "RHSectorActorIterator.h"
#include "RHMotionAreaList.h"
#include "RHPathWorkList.h"

#include "RHMalignityQueryList.h"

class RHMalignityGridCalls
{
public:
    void FUN_004ed070(RHMalignityQueryList &list, unsigned short layer, const SBGeoBoundingBox2D &box, unsigned mask);
};

#include "RHUnk00608f10.h"

#include "SBGeoVector2D.h"
#include "RHUnk005fc3b0.h"




#include "SBGeoPolyLine2DList.h"

SBGeoVector2D operator*(float factor, const SBGeoVector2D &point);

#include "RHSeqList.h"

#include "RHActorCancelCalls.h"

class RHScriptBatchCalls
{
public:
    void Unk00464630();
};


#include "RHPathRequest.h"


inline RHUnkIter RHPathRequestList::begin()
{
    return RHUnkIter(((RHUnk0046eb30 *)this)->FUN_0046eb80().node);
}

inline RHUnkIter RHPathRequestList::end() { return RHUnkIter(_Head); }

inline RHUnkIter RHPathRequestList::insert(RHUnkIter position, RHpathRequest *const &request)
{
    RHUnkIter result = ((RHUnkList *)this)->insert(position, (RHOrder *const &)request);
    valid = 1;
    return result;
}

inline void RHPathRequestList::clear()
{
    RHUnkIter result;
    ((RHTitbitList *)this)->Clear(&result, (RHTitbitNode *)begin().m_p, (RHTitbitNode *)end().m_p);
    valid = 1;
}

#include "RHPathRequestLookup.h"

inline void RHPathRequestList::InsertInline(RHPathRequestNode *node, RHpathRequest *const &request)
{
    node->_Prev = (RHPathRequestNode *)((RHUnk0046eb30 *)this)->Unk0059f720((RHScriptNode *)node, (RHScriptNode *)node->_Prev);
    RHPathRequestNode *created = node->_Prev;
    created->_Prev->_Next = created;
    RHSeqList::CopyData((RHSequenceElement **)&created->_Value, (RHSequenceElement *const *)&request);
    ++_Size;
    valid = 1;
}

#define SBGEO_BOUNDINGBOX2D_VIEW
#include "RHPathObstacleGrid.h"

// SIZE 0x20
struct RHPathSearchNode
{
    undefined m_00[4]; // 0x00
    RHPathSearchNode *m_04; // 0x04
    undefined m_08[0x10]; // 0x08
    RHPathSearchNode *m_18; // 0x18
    unsigned char m_1c; // 0x1c
    unsigned char m_1d; // 0x1d
    undefined m_1e[2]; // 0x1e
};

typedef SBGeoPolyLine2DList RHPathPointList;

#include "RHUnk0053bf20.h"

bool FUN_005547c0(unsigned short graph, unsigned short sector, unsigned short direction, const SBGeoPoint2D &first, const SBGeoPoint2D &last);
void FUN_005557c0();
bool FUN_00558210(const SBGeoPoint2D &point);
bool FUN_00557e70(const SBGeoPoint2D &first, const SBGeoPoint2D &last);
bool FUN_00557f90(const SBGeoPoint2D &point, const void *node);
bool FUN_00556990(SBGeoPoint2D first, SBGeoPoint2D last);
void FUN_00553e60(const SBGeoPoint2D &first, const SBGeoPoint2D &last);
RHPathSearchNode *FUN_00556490(const SBGeoPoint2D &point);
unsigned char FUN_00554b80(RHPathSearchNode *node, unsigned char value, RHPathPointList &list);
void FUN_005553d0(RHPathSearchNode *node, unsigned char first, unsigned char last, RHPathPointList &list);

extern char g_pathStatus;
extern char g_pathThreadDone;
extern RHpathRequest *g_currentPathRequest;
extern RHPathObstacleGrid *g_pathObstacleGrid;
#define g_pathSectorFirst (RHPathFinder::mListSectorConversion.First())
#define g_pathSectorLast (RHPathFinder::mListSectorConversion.Last())
#define g_pathGraphFirst (RHPathFinder::mListPathGraphLayers.First())
#define g_pathGraphLast (RHPathFinder::mListPathGraphLayers.Last())
extern RHEngine *g_pEngine;
extern RHUnk6c1040 *g_unk0x6c1040;
void RHSerializeName(SBFile &file, const char *name);

#endif
