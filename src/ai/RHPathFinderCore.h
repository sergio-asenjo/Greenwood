#ifndef RHPATHFINDERCORE_H
#define RHPATHFINDERCORE_H

#include "Decomp.h"
#include <windows.h>
#include <list>

class SBFile;
struct RHpathRequest;
class RHUnkIter;
class RHPathSectorStateList;
class SBGeoPolyLine2DList;
class SBGeoPoint2D;
class SBGeoBoundingBox2D;
class RHElementActor;
class SBGeoVector2D;

class RHPathRequestList : public std::list<RHpathRequest *>
{
    typedef std::list<RHpathRequest *> Base;

public:
    typedef _Node Node;
    RHPathRequestList() : valid(1) {}
    ~RHPathRequestList()
    {
        void (Base::*clearNodes)() = &Base::clear;
        (this->*clearNodes)();
    }
    using Base::_Head;
    using Base::_Size;
    Node *cursor; // +0x0c
    char valid; // +0x10
    undefined padding[3]; // 0x11
    int index; // +0x14
    bool m_searching;
    int m_found;
    RHpathRequest *m_value;
    RHUnkIter FUN_0046eb80();
    RHUnkIter begin();
    RHUnkIter end();
    RHUnkIter insert(RHUnkIter position, RHpathRequest *const &request);
    void clear();
    RHpathRequest *&operator[](int wanted);
    void InsertInline(Node *node, RHpathRequest *const &request);
    Node *&GoTo(int wanted, bool inlineBegin = true);
    static bool PriorityOutOfOrder(Node *const &left, Node *const &right);
};

typedef RHPathRequestList::Node RHPathRequestNode;

class RHFastFindRangeArray;
class RHUnk00564020;
class RHMobileVectorArray;
class RHUnk0055b380;
class RHUnk005594f0;
class RHUnk005595b0;
struct RHPathSectorConversion
{
    unsigned short source;
    unsigned short destination;
};
template<class T> class SBList;
template<class T> class SBArray;
typedef SBList<RHUnk005594f0 *> RHPathGraphNodes;
typedef SBArray<RHPathGraphNodes *> RHPathGraphArea;
typedef SBArray<RHPathGraphArea *> RHPathGraphLayer;
typedef SBArray<RHPathGraphLayer *> RHPathGraphLayers;

class RHPathFinder
{
public:
    static SBGeoPolyLine2DList mPath;
    static RHPathGraphLayers mListPathGraphLayers;
    static RHPathGraphLayers mListAlternativePathGraphLayers;
    static RHUnk00564020 mListOpenNodes;
    static RHMobileVectorArray mListHalfDiagonals;
    static SBGeoVector2D mCurrentHalfDiagonal;
    static RHUnk0055b380 marrayStates;
    static SBArray<RHPathSectorConversion> mListSectorConversion;
    RHPathFinder();
    ~RHPathFinder();
    void InitializeGraphFromProtoStream(SBFile &file);
    void AddPathRequest(RHpathRequest *request);
    bool ProcessPathRequests(RHpathRequest **request, SBGeoPolyLine2DList &path, const SBGeoBoundingBox2D &bounds);
    void FUN_00553760(RHElementActor *actor);
    void FUN_00553850(RHElementActor *actor);
    void FUN_005539a0(RHElementActor *actor);
    static bool FUN_00553a10(const SBGeoPoint2D &point, SBGeoPoint2D &node, unsigned char place, SBGeoVector2D &half, bool forward);
    static SBGeoPoint2D FUN_00553d20(SBGeoPoint2D &point, unsigned char place, SBGeoVector2D &vector);
    static void LinkSource(SBGeoPoint2D &first, SBGeoPoint2D &last);
    static unsigned char PassAroundNode(RHUnk005595b0 *link, unsigned char places, SBGeoPolyLine2DList &path);
    static RHUnk005594f0 *FindPathNodes(SBGeoPoint2D &destination);
    static bool IsReachableGrid(SBGeoPoint2D first, SBGeoPoint2D last);
    bool TurnOn();
    void GetPath(SBGeoPolyLine2DList &path);
    static unsigned char FUN_005568f0(unsigned char place, bool forward);
    static unsigned char FUN_00556920(unsigned char places);
    static float EstimateDistance(SBGeoPoint2D &first, SBGeoPoint2D &last);
    void FUN_00554750();
    void InitializeAllStates(unsigned long value);
    void FUN_00556260();
    void FUN_005596d0(const SBGeoBoundingBox2D &bounds, float scale, unsigned short layer);
    void FUN_00559e00(const SBGeoBoundingBox2D &bounds, float scale, unsigned short layer);
    void FUN_005559b0(unsigned short graph, unsigned short node, unsigned short state, RHPathSectorStateList &list);
    void FUN_00556230(unsigned short graph, unsigned short sector, unsigned short state, RHPathSectorStateList &list);
    bool SetStateArea(unsigned short layer, unsigned short area, unsigned long state, RHPathSectorStateList &activated);
    void FUN_00552d50(unsigned char speed);
    static unsigned short ConvertSector(unsigned short sector);
    bool Serialize(SBFile &file);
    void Emit(SBFile &file, RHpathRequest *request);

    int m_0; // +0x00
    DWORD m_4; // +0x04: thread id
    HANDLE m_8; // +0x08: thread handle
    int m_c; // +0x0c
    RHPathRequestList m_10; // +0x10, head +0x14, count +0x18
};

#endif
