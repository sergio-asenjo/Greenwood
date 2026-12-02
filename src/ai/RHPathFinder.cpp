#include "SBNullstr.h"
#include "RHPathFinder.h"
#include "RHFastFindRangeArray.h"
#include "RHMobileVectorArray.h"
#include "RHUnk0055b380.h"
#include "RHSpriteListStorage.h"
#include "SBEvent.h"
#include "RHActorDirectionCalls.h"
#include "RHMovementPathFinderCalls.h"
#include "SBGeoSegment2D.h"
#include "SBGeoSegmentVector.h"
#include <iterator>
#include "RHMotionAreaList.h"
#include "RHFastFindGridCore.h"
#include "RHScriptIndexedList.h"
#include "RHSpriteCore.h"
#include "RHElementActor.h"
#include "RHPathMotionArea.h"
#include "RHPathGraph.h"
#include "SBListCursor.h"
#include "RHPathSectorStateList.h"
#include "RHSectorBuilding.h"

struct RHUnk005c9010Iterator;
void FUN_005c9010(RHUnk005c9010Iterator &, int, std::bidirectional_iterator_tag);

inline RHPathRequestNode *&RHPathRequestList::GoTo(int wanted, bool inlineBegin)
{
    int size = _Size;
    if (valid)
    {
        if (wanted <= (size + 1) / 2)
        {
            if (inlineBegin)
                ((RHScriptListIterator &)cursor) = RHScriptListIterator(
                    (RHScriptListNode *)*(RHPathRequestNode *volatile *)&_Head->_Next);
            else
                ((RHScriptListIterator &)cursor) = RHScriptListIterator((RHScriptListNode *)begin().m_p);
            std::bidirectional_iterator_tag category;
            FUN_005c9010((RHUnk005c9010Iterator &)cursor, wanted, category);
        }
        else
        {
            ((RHScriptListIterator &)cursor) = RHScriptListIterator(
                (RHScriptListNode *)*(RHPathRequestNode *volatile *)&_Head);
            std::bidirectional_iterator_tag category;
            FUN_005c9010((RHUnk005c9010Iterator &)cursor, wanted - size, category);
        }
        valid = false;
        index = wanted;
    }
    else
    {
        int previous = index;
        if (wanted != previous)
        {
            if (wanted < previous)
            {
                if (wanted < (previous + 1) / 2)
                {
                    ((RHScriptListIterator &)cursor) = RHScriptListIterator((RHScriptListNode *)begin().m_p);
                    std::bidirectional_iterator_tag category;
                    FUN_005c9010((RHUnk005c9010Iterator &)cursor, wanted, category);
                }
                else
                {
                    std::bidirectional_iterator_tag category;
                    FUN_005c9010((RHUnk005c9010Iterator &)cursor, wanted - previous, category);
                }
            }
            else if (wanted < (previous + size) / 2)
            {
                std::bidirectional_iterator_tag category;
                FUN_005c9010((RHUnk005c9010Iterator &)cursor, wanted - previous, category);
            }
            else
            {
                ((RHScriptListIterator &)cursor) = RHScriptListIterator(
                    (RHScriptListNode *)*(RHPathRequestNode *volatile *)&_Head);
                std::bidirectional_iterator_tag category;
                FUN_005c9010((RHUnk005c9010Iterator &)cursor, wanted - size, category);
            }
            index = wanted;
        }
    }
    return cursor;
}

inline bool RHPathRequestList::PriorityOutOfOrder(RHPathRequestNode *const &left, RHPathRequestNode *const &right)
{
    RHpathRequest *leftRequest = *(RHpathRequest *volatile *)&left->_Value;
    RHpathRequest *rightRequest = *(RHpathRequest *volatile *)&right->_Value;
    return rightRequest->m_2d < leftRequest->m_2d;
}

DECOMP_SIZE_ASSERT(SBGeoPoint2D, 0x08)
DECOMP_SIZE_ASSERT(SBGeoBoundingBox2D, 0x14)
DECOMP_SIZE_ASSERT(RHScriptNode, 0x0c)
DECOMP_SIZE_ASSERT(RHScriptIter, 0x04)
DECOMP_SIZE_ASSERT(RHUnk004b1520List, 0x18)
DECOMP_SIZE_ASSERT(RHpathRequest, 0x3c)
DECOMP_SIZE_ASSERT(RHPathRequestList, 0x24)
DECOMP_SIZE_ASSERT(RHPathFinder, 0x34)
DECOMP_STATIC_ASSERT(offsetof(RHPathFinder, m_10) == 0x10)
DECOMP_STATIC_ASSERT(offsetof(RHPathFinder, m_c) == 0x0c)
DECOMP_STATIC_ASSERT(offsetof(RHPathRequestList, m_searching) == 0x18)
DECOMP_STATIC_ASSERT(offsetof(RHPathRequestList, m_found) == 0x1c)
DECOMP_STATIC_ASSERT(offsetof(RHPathRequestList, m_value) == 0x20)
DECOMP_STATIC_ASSERT(offsetof(RHUnk0057d490, m_pathSector) == 0x58)
DECOMP_SIZE_ASSERT(RHPathWorkList, 0x24)
DECOMP_SIZE_ASSERT(RHPathSectorStateStorage::Node, 0x0c)
DECOMP_SIZE_ASSERT(RHPathSectorStateStorage, 0x0c)
DECOMP_SIZE_ASSERT(RHPathSectorStateList, 0x24)
DECOMP_STATIC_ASSERT(offsetof(RHPathSectorStateList, m_current) == 0x0c)
DECOMP_STATIC_ASSERT(offsetof(RHPathSectorStateList, m_dirty) == 0x10)
DECOMP_STATIC_ASSERT(offsetof(RHMotionAreaList<RHSector *>, m_cursor) == 0x0c)
DECOMP_STATIC_ASSERT(offsetof(RHMotionAreaList<RHSector *>, m_dirty) == 0x10)
DECOMP_SIZE_ASSERT(RHMalignityQueryList, 0x24)
DECOMP_SIZE_ASSERT(RHUnk005fc3b0, 0x08)
DECOMP_STATIC_ASSERT(offsetof(RHUnk005594f0, m_18) == 0x18)
DECOMP_STATIC_ASSERT(offsetof(RHUnk005594f0, requiredState) == 0x68)
DECOMP_STATIC_ASSERT(offsetof(RHUnk005595b0, m_4) == 0x04)
DECOMP_STATIC_ASSERT(offsetof(RHUnk005595b0, requiredState) == 0x0c)
DECOMP_STATIC_ASSERT(offsetof(RHSector, m_34) == 0x34)
DECOMP_STATIC_ASSERT(offsetof(RHSector, m_54) == 0x54)
DECOMP_SIZE_ASSERT(RHPathPointList, 0x28)

// GLOBAL: GAME 0x006c0d40
char g_pathStatus;
// GLOBAL: GAME 0x006c0d98
RHPathObstacleGrid *g_pathObstacleGrid;
// GLOBAL: GAME 0x006c0da4
char g_pathThreadDone;
// GLOBAL: GAME 0x006c0da8
RHpathRequest *g_currentPathRequest;
// GLOBAL: GAME 0x006c0c78
SBGeoPolyLine2DList RHPathFinder::mPath;
// GLOBAL: GAME 0x006c0cb0
RHPathGraphLayers RHPathFinder::mListPathGraphLayers;
// GLOBAL: GAME 0x006c0d20
RHPathGraphLayers RHPathFinder::mListAlternativePathGraphLayers;
// GLOBAL: GAME 0x006c0cf8
RHUnk00564020 RHPathFinder::mListOpenNodes;
// GLOBAL: GAME 0x006c0cd0
RHMobileVectorArray RHPathFinder::mListHalfDiagonals;
// GLOBAL: GAME 0x006c0db8
SBGeoVector2D RHPathFinder::mCurrentHalfDiagonal;
// GLOBAL: GAME 0x006c0dc8
RHUnk0055b380 RHPathFinder::marrayStates;
// GLOBAL: GAME 0x006c0d78
SBArray<RHPathSectorConversion> RHPathFinder::mListSectorConversion;
#define g_unk0x006c0c78 RHPathFinder::mPath
#define g_pathOpenNodes (*(RHUnk004b1520List *)&RHPathFinder::mListOpenNodes)
#define g_unk0x006c0db8 (*(RHUnk005fc3b0 *)&RHPathFinder::mCurrentHalfDiagonal)
struct RHSpriteGraphEntry;
#define g_unk0x006c0cd4 (*(RHSpriteGraphEntry **)((char *)&RHPathFinder::mListHalfDiagonals + 4))
// GLOBAL: GAME 0x006c0d56
undefined2 g_unk0x006c0d56;
// GLOBAL: GAME 0x006c0d70
RHmotionArea *g_unk0x006c0d70;
// GLOBAL: GAME 0x006c0d9c
RHPathGraphArea *g_unk0x006c0d9c;
// GLOBAL: GAME 0x006c0da0
RHPathMotionLayers *g_unk0x006c0da0;
// GLOBAL: GAME 0x006c0dac
RHPathMotionLayers *g_unk0x006c0dac;
// GLOBAL: GAME 0x006c0d50
RHUnk005595e0 *g_pathConfigurations;
// GLOBAL: GAME 0x006c0dc4
RHUnk005595b0 *g_pathLinks;
// GLOBAL: GAME 0x006c0e2c
unsigned long g_pathNodeLists;
// GLOBAL: GAME 0x006c0e30
unsigned long g_pathAlternativeNodeLists;
// GLOBAL: GAME 0x006c0ca4
unsigned short g_unk0x006c0ca4;
class RHFastFindGrid;
extern RHFastFindGrid *g_unk0x6c0a9c;
// GLOBAL: GAME 0x006c0db0
RHUnk005594f0 *g_unk0x006c0db0;
// GLOBAL: GAME 0x006c0dc0
undefined2 g_unk0x006c0dc0;

// GLOBAL: GAME 0x006c0ca0
float g_pathShortestDistance;

// STRING: GAME 0x006b15d0
#define RH_PATH_WAKE_NAME "Wake up"
// GLOBAL: GAME 0x006c0d48
SBEvent g_pathWakeEvent(RH_PATH_WAKE_NAME);

// SYNTHETIC: GAME 0x00551ef0
// $E27

// SYNTHETIC: GAME 0x00551f40
// $E33

// SYNTHETIC: GAME 0x00551f90
// $E39

// SYNTHETIC: GAME 0x00551fe0
// $E44

// SYNTHETIC: GAME 0x00552030
// $E49

// SYNTHETIC: GAME 0x00552080
// $E54

// SYNTHETIC: GAME 0x005520d0
// $E59

// SYNTHETIC: GAME 0x00552120
// $E64

// SYNTHETIC: GAME 0x00552150
// $E68

// TEMPLATE: GAME 0x0051d120 FOLDED
// ??1?$SBArray@PAV?$SBArray@PAV?$SBArray@PAV?$SBList@PAVRHUnk005594f0@@@@@@@@@@QAE@XZ

// TEMPLATE: GAME 0x0051d120 FOLDED
// ??1?$SBArray@URHPathSectorConversion@@@@QAE@XZ

// GLOBAL: GAME 0x006c0e08
SBList<RHUnk005594f0 *> g_pathNodeBlocks;

// GLOBAL: GAME 0x006c0d58
CRITICAL_SECTION g_pathCriticalSection;

// TEMPLATE: GAME 0x00424410 FOLDED
// ?FUN_00424410@RHUnk004b1520List@@QAE?AURHScriptIter@@U2@ABQAX@Z
RHScriptIter RHUnk004b1520List::FUN_00424410(RHScriptIter position, void *const &value)
{
    RHScriptNode *next = position.node;
    RHScriptNode *previous = next->prev;
    RHScriptNode *node = (RHScriptNode *)operator new(sizeof(RHScriptNode));
    node->next = next ? next : node;
    node->prev = previous ? previous : node;
    next->prev = node;
    node->prev->next = node;
    new (&node->data) void *(value);
    ++Count();
    return RHScriptIter(node);
}

void RHUnk004b1520List::GoTo(int index)
{
    const int count = Count();
    if (m_10)
    {
        if (index <= (count + 1) / 2)
        {
            m_0c.node = Head()->next;
            AdvanceCursor(index);
        }
        else
        {
            m_0c.node = Head();
            AdvanceCursor(index - count);
        }
        m_10 = false;
        m_14 = index;
    }
    else
    {
        const int previous = m_14;
        if (index != previous)
        {
            if (index < previous)
            {
                if (index < (previous + 1) / 2)
                {
                    m_0c.node = Head()->next;
                    AdvanceCursor(index);
                }
                else
                    AdvanceCursor(index - previous);
            }
            else if (index < (previous + count) / 2)
                AdvanceCursor(index - previous);
            else
            {
                m_0c.node = Head();
                AdvanceCursor(index - count);
            }
            m_14 = index;
        }
    }
}

// FUNCTION: GAME 0x004f5750
bool RHPathObstacleGrid::FUN_004f5750(SBGeoBoundingBox2D &box, unsigned short sector)
{
    if (!(unsigned char)((RHUnk00608f10 *)&m_box)->FUN_00608f10(&box))
        return false;
    RHPathWorkList list;
    ((RHFastFindGrid *)this)->FUN_004ed070((RHFastFindUniqueList &)list, sector, box, 2);
    bool result = list.size() == 0;
    return result;
}

// Parked: 34.49%, geometry temporaries and cleanup scheduling.
// STUB: GAME 0x004f5890
bool RHPathObstacleGrid::FUN_004f5890(SBGeoBoundingBox2D &box, unsigned short sector)
{
    RHMalignityQueryList list;
    if (!(unsigned char)((RHUnk00608f10 *)&m_box)->FUN_00608f10(&box))
    {
        float x;
        float y;
        if (box.m_p1.m_x < 0.0f)
            x = -box.m_p0.m_x;
        else if (m_box.m_p1.m_x < box.m_p0.m_x)
            x = -(box.m_p1.m_x - m_box.m_p1.m_x);
        else
            x = 0.0f;
        if (box.m_p1.m_y < 0.0f)
            y = -box.m_p0.m_y;
        else if (m_box.m_p1.m_y < box.m_p0.m_y)
            y = -(box.m_p1.m_y - m_box.m_p1.m_y);
        else
            y = 0.0f;
        box.Translate(SBGeoPoint2D(x, y));
    }
    unsigned short iteration = 0;
    do
    {
        ((RHMalignityGridCalls *)this)->FUN_004ed070(list, sector, box, 2);
        unsigned short count = (unsigned short)list.Count();
        if (count == 0)
            return true;
        int index = 0;
        while (count != 0)
        {
            ((RHPathQueryCalls *)&list)->FUN_005c8e40(index);
            char *line = (char *)list.cursor->_Value;
            SBGeoPoint2D *origin = (SBGeoPoint2D *)(line + 4);
            SBGeoVector2D *normal = (SBGeoVector2D *)(line + 0x34);
            if (normal->FUN_005fc660(box.FUN_00608f40().Unk005fc110(*origin)) > 0.0f)
            {
                float distance = normal->FUN_005fc660(origin->Unk005fc110(box.m_p0));
                if (distance > (-0.10000000149011612f))
                    box.Translate(operator*(distance + 1.0f, *(SBGeoVector2D *)normal));
                distance = normal->FUN_005fc660(origin->Unk005fc110(box.m_p1));
                if (distance > (-0.10000000149011612f))
                    box.Translate(operator*(distance + 1.0f, *(SBGeoVector2D *)normal));
                distance = normal->FUN_005fc660(origin->Unk005fc110(SBGeoPoint2D(box.m_p1.m_x, box.m_p0.m_y)));
                if (distance > (-0.10000000149011612f))
                    box.Translate(operator*(distance + 1.0f, *(SBGeoVector2D *)normal));
                distance = normal->FUN_005fc660(origin->Unk005fc110(SBGeoPoint2D(box.m_p0.m_x, box.m_p1.m_y)));
                if (distance > (-0.10000000149011612f))
                    box.Translate(operator*(distance + 1.0f, *(SBGeoVector2D *)normal));
            }
            ++index;
            --count;
        }
        RHScriptNode *head = (RHScriptNode *)list.Head();
        RHScriptNode *node = head->next;
        while (node != head)
        {
            RHScriptNode *current = node;
            node = node->next;
            current->prev->next = current->next;
            current->next->prev = current->prev;
            operator delete(current);
            --list.Count();
        }
        list.dirty = true;
        ++iteration;
    } while (iteration < 50);
    return false;
}

// FUNCTION: GAME 0x00552290
RHPathFinder::RHPathFinder()
{
    g_unk0x006c0ca4 = 1;
    g_pathObstacleGrid = (RHPathObstacleGrid *)g_unk0x6c0a9c;
    m_c = 2;
    g_pathStatus = 0;
    g_pathThreadDone = 0;
    g_unk0x006c0da0 = new RHPathMotionLayers;
    g_unk0x006c0dac = new RHPathMotionLayers;
    InitializeCriticalSection(&g_pathCriticalSection);
}

// STUB: GAME 0x00552370
RHPathFinder::~RHPathFinder()
{
    typedef std::list<RHUnk005594f0 *> NodeList;
    typedef std::vector<RHPathGraphLayer *> GraphLayers;
    unsigned blockCount = g_pathNodeBlocks.size();
    if ((unsigned short)blockCount)
    {
        blockCount = (unsigned short)blockCount;
        unsigned block = 0;
        do
        {
            delete[] g_pathNodeBlocks.At(block);
            ++block;
        } while (--blockCount);
    }
    void (NodeList::*clearNodes)() = &NodeList::clear;
    (g_pathNodeBlocks.*clearNodes)();
    g_pathNodeBlocks.m_dirty = true;
    delete[] g_pathLinks;
    delete[] g_pathConfigurations;

    unsigned (GraphLayers::*size)() const = &GraphLayers::size;
    unsigned layerCount = (mListPathGraphLayers.*size)();
    if ((unsigned short)layerCount)
    {
        layerCount = (unsigned short)layerCount;
        unsigned layer = 0;
        do
        {
            RHPathGraphLayer *graph = mListPathGraphLayers[layer];
            RHPathMotionLayer *motion = (*g_unk0x006c0da0)[layer];
            if (graph->First())
            {
                unsigned areaCount = graph->size();
                if ((unsigned short)areaCount)
                {
                    areaCount = (unsigned short)areaCount;
                    unsigned area = 0;
                    do
                    {
                        RHPathGraphArea *groups = (*graph)[area];
                        RHmotionArea *motionArea = (*motion)[area];
                        if (groups->First())
                        {
                            unsigned groupCount = groups->size();
                            if ((unsigned short)groupCount)
                            {
                                groupCount = (unsigned short)groupCount;
                                unsigned group = 0;
                                do
                                {
                                    delete (*groups)[group];
                                    --g_pathNodeLists;
                                    ++group;
                                } while (--groupCount);
                            }
                        }
                        groups->EraseAll();
                        groups->m_changed = true;
                        motionArea->m_outline.RemoveAll();
                        delete groups;
                        delete motionArea;
                        ++area;
                    } while (--areaCount);
                }
            }
            graph->EraseAll();
            graph->m_changed = true;
            delete graph;
            delete motion;
            ++layer;
        } while (--layerCount);
    }
    mListPathGraphLayers.EraseAll();
    mListPathGraphLayers.m_changed = true;
    g_unk0x006c0da0->EraseAll();
    g_unk0x006c0da0->m_changed = true;
    delete g_unk0x006c0da0;

    layerCount = mListAlternativePathGraphLayers.size();
    if ((unsigned short)layerCount)
    {
        layerCount = (unsigned short)layerCount;
        unsigned layer = 0;
        do
        {
            RHPathGraphLayer *graph = mListAlternativePathGraphLayers[layer];
            RHPathMotionLayer *motion = (*g_unk0x006c0dac)[layer];
            if (graph->First())
            {
                unsigned areaCount = graph->size();
                if ((unsigned short)areaCount)
                {
                    areaCount = (unsigned short)areaCount;
                    unsigned area = 0;
                    do
                    {
                        RHPathGraphArea *groups = (*graph)[area];
                        if (groups->First())
                        {
                            unsigned groupCount = groups->size();
                            if ((unsigned short)groupCount)
                            {
                                groupCount = (unsigned short)groupCount;
                                unsigned group = 0;
                                do
                                {
                                    RHPathGraphNodes *nodes = (*groups)[group];
                                    NodeList::iterator (NodeList::*beginNodes)() = &NodeList::begin;
                                    NodeList::iterator (NodeList::*eraseNodes)(NodeList::iterator, NodeList::iterator) = &NodeList::erase;
                                    (nodes->*eraseNodes)((nodes->*beginNodes)(), nodes->end());
                                    nodes->m_dirty = true;
                                    delete nodes;
                                    --g_pathAlternativeNodeLists;
                                    ++group;
                                } while (--groupCount);
                            }
                        }
                        groups->EraseAll();
                        groups->m_changed = true;
                        delete groups;
                        ++area;
                    } while (--areaCount);
                }
            }
            graph->EraseAll();
            graph->m_changed = true;
            delete graph;
            delete motion;
            ++layer;
        } while (--layerCount);
    }
    mListAlternativePathGraphLayers.EraseAll();
    mListAlternativePathGraphLayers.m_changed = true;
    g_unk0x006c0dac->EraseAll();
    g_unk0x006c0dac->m_changed = true;
    delete g_unk0x006c0dac;

    mListSectorConversion.EraseAll();
    mListSectorConversion.m_changed = true;
    mListOpenNodes.ClearNodes();
    mListOpenNodes.dirty = true;
    mListHalfDiagonals.RemoveAll();
    DeleteCriticalSection(&g_pathCriticalSection);
}

void RHUnk00564020::ClearNodes()
{
    RHSpriteListNode *last = head;
    for (RHSpriteListNode *node = last->next; node != last;)
    {
        RHSpriteListNode *removed = node;
        node = node->next;
        removed->previous->next = node;
        node->previous = removed->previous;
        operator delete(removed);
        --count;
    }
}

// FUNCTION: GAME 0x00552900
RHUnk005594f0::~RHUnk005594f0()
{
}

// TEMPLATE: GAME 0x0055b9c0
// ?erase@?$vector@EV?$allocator@E@std@@@std@@QAEPAEPAE0@Z

// LIBRARY: GAME 0x00457cb0 FOLDED
// ?insert@?$vector@EV?$allocator@E@std@@@std@@QAEXPAEIABE@Z

// TEMPLATE: GAME 0x0044e8b0 FOLDED
// ?erase@?$list@TRHPathLinkReference@@V?$allocator@TRHPathLinkReference@@@std@@@std@@QAE?AViterator@12@V312@0@Z

// TEMPLATE: GAME 0x0046eb30 FOLDED
// ?erase@?$list@TRHPathLinkReference@@V?$allocator@TRHPathLinkReference@@@std@@@std@@QAE?AViterator@12@V312@@Z

// TEMPLATE: GAME 0x0046eb30 FOLDED
// ?erase@?$list@_NV?$allocator@_N@std@@@std@@QAE?AViterator@12@V312@@Z

// TEMPLATE: GAME 0x0046eb30 FOLDED
// ?erase@?$list@PAVRHUnk005594f0@@V?$allocator@PAVRHUnk005594f0@@@std@@@std@@QAE?AViterator@12@V312@@Z

// TEMPLATE: GAME 0x0046eb80 FOLDED
// ?begin@?$list@PAVRHSector@@V?$allocator@PAVRHSector@@@std@@@std@@QAE?AViterator@12@XZ

// TEMPLATE: GAME 0x005c9010 FOLDED
// ?_Advance@std@@YAXAAViterator@?$list@PAVRHSector@@V?$allocator@PAVRHSector@@@std@@@1@HUbidirectional_iterator_tag@1@@Z

// TEMPLATE: GAME 0x0057c9c0 FOLDED
// ??Eiterator@?$list@TRHPathLinkReference@@V?$allocator@TRHPathLinkReference@@@std@@@std@@QAE?AV012@H@Z

// TEMPLATE: GAME 0x0057c9c0 FOLDED
// ??Eiterator@?$list@TRHPathConfigurationReference@@V?$allocator@TRHPathConfigurationReference@@@std@@@std@@QAE?AV012@H@Z

// FUNCTION: GAME 0x00552a70
RHUnk005595b0::~RHUnk005595b0()
{
}

// TEMPLATE: GAME 0x0055b510
// ?insert@?$list@_NV?$allocator@_N@std@@@std@@QAE?AViterator@12@V312@AB_N@Z

// FUNCTION: GAME 0x00552b10
RHUnk005595e0::~RHUnk005595e0()
{
}

DECOMP_SIZE_ASSERT(SBGeoSegmentVector, 0x10)

RHPathMotionOutline::RHPathMotionOutline()
    : m_dirty(true), m_value(SBGeoPoint2D(0.0f, 0.0f), SBGeoPoint2D(0.0f, 0.0f))
{
}

// FUNCTION: GAME 0x00552c40
RHmotionArea::~RHmotionArea()
{
}

// FUNCTION: GAME 0x00552d50
void RHPathFinder::FUN_00552d50(unsigned char speed)
{
    switch (speed)
    {
    case 0:
        if (m_c != 0)
            SetThreadPriority(m_8, THREAD_PRIORITY_HIGHEST);
        break;
    case 1:
        if (m_c != 1 && m_c != 2)
            SetThreadPriority(m_8, THREAD_PRIORITY_NORMAL);
        break;
    case 2:
        if (m_c != 1 && m_c != 2)
            SetThreadPriority(m_8, THREAD_PRIORITY_NORMAL);
        break;
    case 3:
        if (m_c != 3)
            SetThreadPriority(m_8, THREAD_PRIORITY_LOWEST);
        break;
    }
    m_c = speed;
}

// Parked: 48.73%, frame/register scheduling.
// STUB: GAME 0x00552e00
void RHPathFinder::AddPathRequest(RHpathRequest *request)
{
    SBGeoBoundingBox2D box;
    ((RHMobileUnk00607da0 *)&box)->FUN_00607da0((const RHMobileUnk00607da0 &)(*(RHSprite **)((char *)request->m_1c + 0x50))->GetMoveBoxMap());
    if (!g_pathObstacleGrid->FUN_004f5750(box, request->m_0))
    {
        request->m_34 = 1;
        if (!g_pathObstacleGrid->FUN_004f5890(box, request->m_0))
        {
            ((RHElementActor *)request->m_1c)->FUN_0046bcb0(8);
            ((RHScriptBatchCalls *)request->m_1c)->Unk00464630();
            SBGeoPoint2D *position = (SBGeoPoint2D *)(*(char **)((char *)request->m_1c + 0x50) + 0x24);
            SBAssert(0,
                     // STRING: GAME 0x006b15b0
                     "P:\\Robin Hood\\RHpathfinder.cpp", 468,
                     // STRING: GAME 0x006b15d8
                     "UNERH\xd6RT : Path request impossible, character cannot be extracted from its obstacle (%f,%f) !",
                     position->m_x, position->m_y);
            return;
        }
        request->m_8 = box.FUN_00608f40();
    }
    else
        request->m_34 = 0;
    RHPathRequestList &requests = m_10;
    int count = requests._Size;
    if ((unsigned short)count < 2)
        requests.insert(requests.end(), request);
    else
    {
        unsigned short i = (unsigned short)(count - 1);
        for (; (short)i > 0; --i)
        {
            if (requests[(unsigned short)i]->m_2d <= request->m_2d)
            {
                unsigned next = (unsigned short)i + 1;
                if (next == requests._Size)
                    requests.insert(requests.end(), request);
                else
                {
                    requests[next];
                    requests.InsertInline(requests.cursor, request);
                }
                break;
            }
        }
        if (i == 0)
        {
            if (g_pathStatus != 4 && g_pathStatus != 3)
                requests.InsertInline(requests._Head->_Next, request);
            else
            {
                if (requests._Size == 1)
                    requests.insert(requests.end(), request);
                else
                {
                    requests[1];
                    requests.insert(RHUnkIter(requests.cursor), request);
                }
                if (request->m_2d < m_c)
                    FUN_00552d50(request->m_2d);
            }
        }
    }
}

// Parked: cached-list advance lowering and actor/count register allocation differ.
// STUB: GAME 0x00553100
void RHMovementPathFinderCalls::FUN_00553100(void *actor)
{
    RHPathRequestList &requests = ((RHPathFinder *)this)->m_10;
    int count = requests._Size;
    if ((unsigned short)count > 0)
    {
        if (requests._Head->_Next->_Value->m_1c == actor)
            g_pathThreadDone = 1;
        for (unsigned short index = 1; index < (unsigned short)count; ++index)
        {
            RHpathRequest *request = requests[index];
            if (request->m_1c == actor)
            {
                delete request;
                requests.GoTo(index);
                RHPathRequestNode *node = requests.cursor;
                node->_Prev->_Next = node->_Next;
                node->_Next->_Prev = node->_Prev;
                operator delete(node);
                --requests._Size;
                requests.valid = true;
                return;
            }
        }
    }
}

// STUB: GAME 0x005532a0
bool RHPathFinder::ProcessPathRequests(RHpathRequest **request, SBGeoPolyLine2DList &path, const SBGeoBoundingBox2D &bounds)
{
    bool changed = false;
    unsigned short first = 0;
    switch (*(unsigned *)&g_pathStatus & 0xff)
    {
    case 3:
    {
        GetPath(path);
        bool result = !g_pathThreadDone;
        g_pathThreadDone = false;
        RHPathRequestList &requests = m_10;
        *request = requests._Head->_Next->_Value;
        RHScriptIter removed = ((RHUnk0046eb30 *)&requests)->erase(RHScriptIter((RHScriptNode *)requests._Head->_Next));
        requests.valid = true;
        int count = requests._Size;
        if ((unsigned short)count > 0)
        {
            unsigned short index = count - 1;
            unsigned short last = index;
            for (; (short)index >= 0; --index)
            {
                RHpathRequest *pending = requests[index];
                if (pending->m_2d <= 1)
                {
                    first = index + 1;
                    break;
                }
                if (pending->m_2d == 3)
                {
                    if (bounds.FUN_00608400(pending->m_8))
                    {
                        changed = true;
                        pending->m_2d = 2;
                    }
                }
                else if (!bounds.FUN_00608400(pending->m_8))
                {
                    changed = true;
                    pending->m_2d = 3;
                }
            }
            if (changed)
            {
                for (; last >= first; --last)
                {
                    bool sorted = true;
                    for (unsigned short index = first; index < last; ++index)
                    {
                        unsigned next = index + 1;
                        ((RHTitbitList *)&requests)->At(next);
                        RHPathRequestNode *&right = requests.cursor;
                        ((RHTitbitList *)&requests)->At(index);
                        RHPathRequestNode *&left = requests.cursor;
                        if (RHPathRequestList::PriorityOutOfOrder(left, right))
                        {
                            RHpathRequest *&leftRequest = requests[index];
                            RHpathRequest *temporary = requests[next];
                            requests.cursor->_Value = leftRequest;
                            requests[index] = temporary;
                            sorted = false;
                        }
                    }
                    if (sorted)
                        break;
                }
            }
            g_currentPathRequest = m_10._Head->_Next->_Value;
            FUN_00552d50(g_currentPathRequest->m_2d);
            g_pathStatus = 2;
            g_pathWakeEvent.TriggerEvent();
        }
        else
            g_pathStatus = 1;
        return result;
    }
    case 1:
    {
        int count = m_10._Size;
        if ((unsigned short)count > 0)
        {
            unsigned short index = count - 1;
            unsigned short last = index;
            RHPathRequestList &requests = m_10;
            for (; (short)index >= 0; --index)
            {
                RHpathRequest *pending = requests[index];
                if (pending->m_2d <= 1)
                {
                    first = index + 1;
                    break;
                }
                if (pending->m_2d == 3)
                {
                    if (bounds.FUN_00608400(pending->m_8))
                    {
                        changed = true;
                        pending->m_2d = 2;
                    }
                }
                else if (!bounds.FUN_00608400(pending->m_8))
                {
                    changed = true;
                    pending->m_2d = 3;
                }
            }
            if (changed)
            {
                for (; last >= first; --last)
                {
                    bool sorted = true;
                    for (unsigned short index = first; index < last; ++index)
                    {
                        unsigned next = index + 1;
                        ((RHTitbitList *)&requests)->At(next);
                        RHPathRequestNode *&right = requests.cursor;
                        RHPathRequestNode *&left = requests.GoTo(index, false);
                        if (RHPathRequestList::PriorityOutOfOrder(left, right))
                        {
                            RHpathRequest *&leftRequest = requests[index];
                            RHpathRequest *temporary = requests[next];
                            requests.cursor->_Value = leftRequest;
                            requests[index] = temporary;
                            sorted = false;
                        }
                    }
                    if (sorted)
                        break;
                }
            }
            g_currentPathRequest = m_10._Head->_Next->_Value;
            FUN_00552d50(g_currentPathRequest->m_2d);
            g_pathStatus = 2;
            g_pathWakeEvent.TriggerEvent();
        }
        break;
    }
    case 4:
        return false;
    }
    return false;
}

// FUNCTION: GAME 0x00553760
void RHPathFinder::FUN_00553760(RHElementActor *actor)
{
    int count = m_10._Size;
    for (unsigned short index = 0; index < (unsigned short)count; ++index)
    {
        RHpathRequest *request = m_10[index];
        if (request->m_1c == actor)
        {
            switch (request->m_28)
            {
            case 6: case 16:
                request->m_28 = 10;
                request->m_24 = ((RHUnk00560410 *)(*(char **)((char *)actor + 0x50) + 4))->FUN_00560410(1);
                break;
            case 20:
                request->m_28 = 298;
                request->m_24 = ((RHUnk00560410 *)(*(char **)((char *)actor + 0x50) + 4))->FUN_00560410(5);
                break;
            case 21:
                request->m_28 = 299;
                request->m_24 = ((RHUnk00560410 *)(*(char **)((char *)actor + 0x50) + 4))->FUN_00560410(5);
                break;
            case 35:
                request->m_28 = 296;
                request->m_24 = ((RHUnk00560410 *)(*(char **)((char *)actor + 0x50) + 4))->FUN_00560410(4);
                break;
            case 38:
                request->m_28 = 297;
                request->m_24 = ((RHUnk00560410 *)(*(char **)((char *)actor + 0x50) + 4))->FUN_00560410(4);
                break;
            case 303:
                request->m_28 = 304;
                request->m_24 = ((RHUnk00560410 *)(*(char **)((char *)actor + 0x50) + 4))->FUN_00560410(1);
                break;
            case 305:
                request->m_28 = 10;
                request->m_24 = ((RHUnk00560410 *)(*(char **)((char *)actor + 0x50) + 4))->FUN_00560410(1);
                break;
            }
            return;
        }
    }
}

// FUNCTION: GAME 0x00553850
void RHPathFinder::FUN_00553850(RHElementActor *actor)
{
    int count = m_10._Size;
    for (unsigned short index = 0; index < (unsigned short)count; ++index)
    {
        RHpathRequest *request = m_10.GoTo(index)->_Value;
        if (request->m_1c == actor)
        {
            if (request->m_28 == 16)
            {
                request->m_28 = 6;
                request->m_24 = ((RHUnk00560410 *)(*(char **)((char *)actor + 0x50) + 4))->FUN_00560410(1);
            }
            return;
        }
    }
}

// Parked: the second command comparison and common return tail remain non-exact.
// STUB: GAME 0x005539a0
void RHPathFinder::FUN_005539a0(RHElementActor *actor)
{
    int count = m_10._Size;
    for (unsigned short index = 0; index < (unsigned short)count; ++index)
    {
        RHpathRequest *request = m_10[index];
        if (request->m_1c == actor)
        {
            switch (request->m_28)
            {
            case 6:
                request->m_28 = 16;
                break;
            case 10:
                request->m_28 = 16;
                break;
            default:
                request->m_28 = 16;
            }
            request->m_24 = ((RHUnk00560410 *)(*(char **)((char *)actor + 0x50) + 4))->FUN_00560410(10);
            goto done;
        }
    }
done:
    return;
}

// FUNCTION: GAME 0x00553a10
bool RHPathFinder::FUN_00553a10(const SBGeoPoint2D &point, SBGeoPoint2D &node, unsigned char place, SBGeoVector2D &half, bool forward)
{
    RHUnk005fc3b0 first;
    RHUnk005fc3b0 second;
    RHUnk005fc3b0 vector;
    vector.FUN_005fc430(point.Unk005fc110(FUN_00553d20(node, place, half)));
    if (forward)
    {
        float zero = 0.0f;
        switch (place)
        {
        case 1:
            first.m_y = zero;
            second.m_x = zero;
            first.m_x = -1.0f;
            second.m_y = 1.0f;
            break;
        case 2:
            first.m_x = zero;
            second.m_y = zero;
            first.m_y = -1.0f;
            second.m_x = -1.0f;
            break;
        case 8:
            first.m_x = zero;
            second.m_y = zero;
            first.m_y = 1.0f;
            second.m_x = 1.0f;
            break;
        case 4:
            first.m_y = zero;
            second.m_x = zero;
            first.m_x = 1.0f;
            second.m_y = -1.0f;
            break;
        }
        if (first.FUN_005fc680(vector, 1.0f) < 0.0f)
        {
            if (second.FUN_005fc680(vector, 1.0f) < 0.0f)
                goto failed;
            goto success;
        }
    }
    else
    {
        float zero = 0.0f;
        switch (place)
        {
        case 1:
            first.m_y = zero;
            second.m_x = zero;
            first.m_x = 1.0f;
            second.m_y = -1.0f;
            break;
        case 2:
            first.m_x = zero;
            second.m_y = zero;
            first.m_y = 1.0f;
            second.m_x = 1.0f;
            break;
        case 8:
            first.m_x = zero;
            second.m_y = zero;
            first.m_y = -1.0f;
            second.m_x = -1.0f;
            break;
        case 4:
            first.m_y = zero;
            second.m_x = zero;
            first.m_x = -1.0f;
            second.m_y = 1.0f;
            break;
        }
        if (first.FUN_005fc680(vector, 1.0f) <= 0.0f &&
            second.FUN_005fc680(vector, 1.0f) > 0.0f)
            goto success;
    }
    goto failed;
success:
    return true;
failed:
    return false;
}

// FUNCTION: GAME 0x00553d20
SBGeoPoint2D RHPathFinder::FUN_00553d20(SBGeoPoint2D &point, unsigned char place, SBGeoVector2D &vector)
{
    SBGeoPoint2D result;
    switch (place)
    {
    case 1:
        result = point.FUN_005fc200(vector);
        break;
    case 2:
        result.m_x = point.m_x + vector.m_x;
        result.m_y = point.m_y - vector.m_y;
        break;
    case 8:
        result.m_x = point.m_x - vector.m_x;
        result.m_y = point.m_y + vector.m_y;
        break;
    case 4:
        result = point.Unk005fc190(vector);
        break;
    }
    return result;
}

// Parked: cached-list reset lowering, iterator temporary slot and count-register allocation differ.
// STUB: GAME 0x00554360
void FUN_00554360(RHUnk005594f0 *node)
{
    float distance = node->m_14;
    unsigned short count = g_pathOpenNodes.Count();
    if (count == 0)
    {
        RHScriptNode *next = g_pathOpenNodes.Head()->next;
        next->prev = ((RHUnk0046eb30 *)&g_pathOpenNodes)->Unk0059f720(next, next->prev);
        RHScriptNode *created = next->prev;
        created->prev->next = created;
        RHSeqList::CopyData((RHSequenceElement **)&created->data, (RHSequenceElement *const *)&node);
        ++g_pathOpenNodes.Count();
        g_pathOpenNodes.m_10 = true;
    }
    else
    {
        unsigned short index = 0;
        ((RHTitbitList *)&g_pathOpenNodes)->At(0);
        while (distance > *(float *)((char *)g_pathOpenNodes.m_0c.node->data + 0x14))
        {
            ++index;
            if (index >= count)
                break;
            ((RHTitbitList *)&g_pathOpenNodes)->At(index);
            if (g_pathOpenNodes.m_0c.node->data == node)
                return;
        }
        if ((unsigned)index == g_pathOpenNodes.Count())
        {
            RHScriptNode *next = g_pathOpenNodes.Head();
            next->prev = ((RHUnk0046eb30 *)&g_pathOpenNodes)->Unk0059f720(next, next->prev);
            RHScriptNode *created = next->prev;
            created->prev->next = created;
            RHSeqList::CopyData((RHSequenceElement **)&created->data, (RHSequenceElement *const *)&node);
            ++g_pathOpenNodes.Count();
            g_pathOpenNodes.m_10 = true;
        }
        else
        {
            ((RHPathRequestList *)&g_pathOpenNodes)->GoTo(index, false);
            g_pathOpenNodes.FUN_00424410(g_pathOpenNodes.m_0c, (void *const &)node);
            g_pathOpenNodes.m_10 = true;
        }
    }
}

// FUNCTION: GAME 0x00554560
void RHPathFinder::GetPath(RHPathPointList &path)
{
    path.FUN_00610ac0();
    unsigned short count = (unsigned short)(unsigned)((RHUnk0053bf20 *)&g_unk0x006c0c78)->FUN_0053bf20();
    if (count > 0)
    {
        int index = 0;
        unsigned remaining = count;
        do
        {
            path.FUN_00610a60(g_unk0x006c0c78.FUN_00610cb0(index));
            ++index;
        } while (--remaining);
    }
    g_pathStatus = 1;
}

// FUNCTION: GAME 0x005545c0
DWORD WINAPI FUN_005545c0(void *)
{
    while (g_pathStatus)
    {
        switch (*(unsigned *)&g_pathStatus & 0xff)
        {
        case 3:
            if (!g_pathWakeEvent.WaitForEvent(INFINITE))
                SBAssert(0, "P:\\Robin Hood\\RHpathfinder.cpp", 0x651,
                    // STRING: GAME 0x006b1638
                    "Pathfinder error : WaitForEvent failed");
            break;
        case 2:
            EnterCriticalSection(&g_pathCriticalSection);
            g_pathStatus = 4;
            LeaveCriticalSection(&g_pathCriticalSection);
            FUN_005547c0(g_currentPathRequest->m_0, g_currentPathRequest->m_4,
                g_currentPathRequest->m_24, g_currentPathRequest->m_8,
                g_currentPathRequest->m_10);
            EnterCriticalSection(&g_pathCriticalSection);
            if (g_pathStatus)
            {
                g_pathStatus = 3;
                LeaveCriticalSection(&g_pathCriticalSection);
                if (!g_pathWakeEvent.WaitForEvent(INFINITE))
                    SBAssert(0, "P:\\Robin Hood\\RHpathfinder.cpp", 0x643,
                        "Pathfinder error : WaitForEvent failed");
            }
            else
                LeaveCriticalSection(&g_pathCriticalSection);
            break;
        case 1:
            if (!g_pathWakeEvent.WaitForEvent(INFINITE))
                SBAssert(0, "P:\\Robin Hood\\RHpathfinder.cpp", 0x65a,
                    "Pathfinder error : WaitForEvent failed");
            break;
        }
    }
    ExitThread(0);
    return 0;
}

// FUNCTION: GAME 0x005546e0
bool RHPathFinder::TurnOn()
{
    if (m_10._Size == 0)
        g_pathStatus = 1;
    else
    {
        g_pathStatus = 2;
        RHPathRequestNode *node = *(RHPathRequestNode *volatile *)&m_10._Head;
        node = node->_Next;
        g_currentPathRequest = node->_Value;
    }
    g_pathThreadDone = 0;
    m_8 = CreateThread(0, 0, FUN_005545c0, 0, 0, &m_4);
    if (!m_8)
    {
        SBAssert(0,
                 "P:\\Robin Hood\\RHpathfinder.cpp", 1676,
                 // STRING: GAME 0x006b1660
                 "Pathfinder error : Cannot create thread.");
        return false;
    }
    return true;
}

// FUNCTION: GAME 0x00554750
void RHPathFinder::FUN_00554750()
{
    EnterCriticalSection(&g_pathCriticalSection);
    if (g_pathStatus != 1 && g_pathStatus != 3)
    {
        g_pathStatus = 0;
        LeaveCriticalSection(&g_pathCriticalSection);
        g_pathThreadDone = 1;
    }
    else
    {
        g_pathStatus = 0;
        LeaveCriticalSection(&g_pathCriticalSection);
        g_pathWakeEvent.TriggerEvent();
    }
    WaitForSingleObject(m_8, INFINITE);
}

// Parked: 66.54%, receiver scheduling, return cleanup and annotated callees.
// STUB: GAME 0x005547c0
bool FUN_005547c0(unsigned short graph, unsigned short sector, unsigned short direction, SBGeoPoint2D &first, SBGeoPoint2D &last)
{
    SBGeoPoint2D previous;
    SBGeoPoint2D middle;
    SBGeoPoint2D current;
    RHUnk005fc3b0 vector;
    g_unk0x006c0dc0 = graph;
    unsigned converted = RHPathFinder::ConvertSector(sector);
    RHPathGraphLayer *const *graphs = g_pathGraphFirst;
    RHPathMotionLayers *motions = g_unk0x006c0da0;
    g_unk0x006c0d9c = (*graphs[graph])[converted];
    g_unk0x006c0d70 = (*(*motions)[graph])[converted];
    g_unk0x006c0d56 = direction;
    g_unk0x006c0db8.FUN_005fc430(((SBGeoPoint2D *)g_unk0x006c0cd4)[direction]);
    FUN_005557c0();
    g_unk0x006c0c78.FUN_00610ac0();
    if (!FUN_00558210(last))
        return false;
    if (g_currentPathRequest->m_34 && FUN_00557e70(first, last) && RHPathFinder::IsReachableGrid(first, last))
        g_unk0x006c0c78.FUN_00610a60(last);
    else
    {
        RHPathFinder::LinkSource(first, last);
        RHUnk005594f0 *node = RHPathFinder::FindPathNodes(last);
        g_unk0x006c0db0 = node;
        if (!node)
            return false;
        g_unk0x006c0c78.FUN_00610a00(last);
        unsigned char value = node->m_1c;
        RHUnk005595b0 *link = node->m_18;
        while (link)
        {
            value = RHPathFinder::PassAroundNode(link, value, g_unk0x006c0c78);
            node = link->m_4;
            link = node->m_18;
        }
        FUN_005553d0(node, node->m_1d, value, g_unk0x006c0c78);
        g_unk0x006c0c78.FUN_00610a00(first);
        unsigned short count = (unsigned short)(unsigned)((RHUnk0053bf20 *)&g_unk0x006c0c78)->FUN_0053bf20();
        if (count > 3)
        {
            previous = g_unk0x006c0c78.FUN_00610cb0(0);
            middle = g_unk0x006c0c78.FUN_00610cb0(1);
            for (unsigned short index = 2; index < count; ++index)
            {
                current = g_unk0x006c0c78.FUN_00610cb0(index);
                vector.FUN_005fc430(operator*(0.00005f, (const SBGeoVector2D &)current.Unk005fc110(previous)));
                if (RHPathFinder::IsReachableGrid(previous.Unk005fc190(vector), current.FUN_005fc200(vector)))
                {
                    g_unk0x006c0c78.FUN_00610b50(index - 1);
                    --count;
                    --index;
                }
                else
                    previous = middle;
                middle = current;
            }
        }
    }
    return true;
}

// Parked: docking-search local packing, layer-load width and branch scheduling differ.
// STUB: GAME 0x005553d0
void FUN_005553d0(RHUnk005594f0 *node, unsigned char first, unsigned char last, RHPathPointList &list)
{
    if (!last)
        return;
    unsigned char common = first & last;
    if (common && RHPathFinder::FUN_00556920(common) == 1)
    {
        list.FUN_00610a00(RHPathFinder::FUN_00553d20(*(SBGeoPoint2D *)node, common, (SBGeoVector2D &)g_unk0x006c0db8));
        return;
    }
    if (RHPathFinder::FUN_00556920(last) == 1)
    {
        bool forwardOpen = true;
        bool backwardOpen = true;
        bool found = false;
        bool forward;
        unsigned char clockwise = last;
        unsigned char counterclockwise = last;
        while (!found)
        {
            if (forwardOpen)
            {
                clockwise = RHPathFinder::FUN_005568f0(clockwise, true);
                if (!(clockwise & (*(unsigned char **)((char *)node + 0x80))[g_unk0x006c0d56]))
                    forwardOpen = false;
                else if (first & clockwise)
                {
                    found = true;
                    forward = true;
                    first = clockwise;
                }
            }
            if (backwardOpen)
            {
                counterclockwise = RHPathFinder::FUN_005568f0(counterclockwise, false);
                if (!(counterclockwise & (*(unsigned char **)((char *)node + 0x80))[g_unk0x006c0d56]))
                    backwardOpen = false;
                else if (first & counterclockwise)
                {
                    forward = false;
                    first = counterclockwise;
                    break;
                }
            }
        }
        unsigned char place = last;
        while (place != first)
        {
            list.FUN_00610a00(RHPathFinder::FUN_00553d20(*(SBGeoPoint2D *)node, place, (SBGeoVector2D &)g_unk0x006c0db8));
            place = RHPathFinder::FUN_005568f0(place, forward);
        }
        list.FUN_00610a00(RHPathFinder::FUN_00553d20(*(SBGeoPoint2D *)node, place, (SBGeoVector2D &)g_unk0x006c0db8));
        return;
    }
    unsigned char count = RHPathFinder::FUN_00556920(last);
    unsigned char place = 1;
    unsigned char shortest = 5;
    bool forward;
    unsigned char destination;
    unsigned char source;
    while (count != 0)
    {
        bool forwardOpen = true;
        bool backwardOpen = true;
        bool found = false;
        while (!(last & place))
            place <<= 1;
        unsigned char forwardDistance = 0;
        unsigned char backwardDistance = 0;
        unsigned char clockwise = place;
        unsigned char counterclockwise = place;
        while (!found)
        {
            if (forwardOpen)
            {
                clockwise = RHPathFinder::FUN_005568f0(clockwise, true);
                if (!(clockwise & (*(unsigned char **)((char *)node + 0x80))[g_unk0x006c0d56]))
                    forwardOpen = false;
                else if (first & clockwise)
                {
                    found = true;
                    if (forwardDistance < shortest)
                    {
                        shortest = forwardDistance;
                        forward = true;
                        destination = clockwise;
                        source = place;
                    }
                }
                else
                    ++forwardDistance;
            }
            if (backwardOpen)
            {
                counterclockwise = RHPathFinder::FUN_005568f0(counterclockwise, false);
                if (!(counterclockwise & (*(unsigned char **)((char *)node + 0x80))[g_unk0x006c0d56]))
                    backwardOpen = false;
                else if (first & counterclockwise)
                {
                    if (backwardDistance < shortest)
                    {
                        shortest = backwardDistance;
                        forward = false;
                        destination = counterclockwise;
                        source = place;
                    }
                    break;
                }
                else
                    ++backwardDistance;
            }
        }
        place <<= 1;
        --count;
    }
    unsigned char current = source;
    while (current != destination)
    {
        list.FUN_00610a00(RHPathFinder::FUN_00553d20(*(SBGeoPoint2D *)node, current, (SBGeoVector2D &)g_unk0x006c0db8));
        current = RHPathFinder::FUN_005568f0(current, forward);
    }
    list.FUN_00610a00(RHPathFinder::FUN_00553d20(*(SBGeoPoint2D *)node, current, (SBGeoVector2D &)g_unk0x006c0db8));
}

__forceinline RHUnk005594f0 *PathNodeForReset(RHPathGraphNodes &nodes, int wanted)
{
    typedef RHPathGraphNodes::iterator Cursor;
    void (*advance)(Cursor &, int, std::bidirectional_iterator_tag) = &std::_Advance;
    int size = nodes.size();
    Cursor &current = nodes.m_current;
    if (nodes.m_dirty)
    {
        if (wanted <= (size + 1) / 2)
        {
            current = nodes.begin();
            advance(current, wanted, std::bidirectional_iterator_tag());
        }
        else
        {
            current = nodes.end();
            advance(current, wanted - size, std::bidirectional_iterator_tag());
        }
        nodes.m_dirty = false;
        nodes.m_index = wanted;
    }
    else
    {
        int previous = nodes.m_index;
        if (wanted != previous)
        {
            if (wanted < previous)
            {
                if (wanted < (previous + 1) / 2)
                {
                    current = nodes.begin();
                    advance(current, wanted, std::bidirectional_iterator_tag());
                }
                else
                    advance(current, wanted - previous, std::bidirectional_iterator_tag());
            }
            else if (wanted < (previous + size) / 2)
                advance(current, wanted - previous, std::bidirectional_iterator_tag());
            else
            {
                current = nodes.end();
                std::advance(current, wanted - size);
            }
            nodes.m_index = wanted;
        }
    }
    return *current;
}

// Parked: cached-node iterator temporaries, null-count tail and reset-store scheduling differ.
// STUB: GAME 0x005557c0
void FUN_005557c0()
{
    g_unk0x006c0db0 = 0;
    RHScriptNode *last = g_pathOpenNodes.Head();
    RHSectorActorIter current((RHSectorActorNode *)last->next);
    while (current.m_p != (RHSectorActorNode *)last)
        ((RHUnk0046eb30 *)&g_pathOpenNodes)->erase(RHScriptIter((RHScriptNode *)(current++).m_p));
    g_pathOpenNodes.m_10 = true;
    g_pathShortestDistance = 20000000000.0f;
    RHPathGraphArea *area = g_unk0x006c0d9c;
    unsigned short count = area->size();
    if (count > 0)
    {
        unsigned graph = 0;
        unsigned remainingGraphs = count;
        do
        {
            RHPathGraphNodes &nodes = *g_unk0x006c0d9c->First()[graph];
            unsigned short nodeCount = nodes.size();
            if (nodeCount > 0)
            {
                int index = 0;
                unsigned remainingNodes = nodeCount;
                do
                {
                    RHUnk005594f0 *node = PathNodeForReset(nodes, index);
                    node->m_8 = 0;
                    node->m_c = 10000000000.0f;
                    node->m_10 = 10000000000.0f;
                    node->m_14 = 20000000000.0f;
                    node->m_18 = 0;
                    ++index;
                } while (--remainingNodes);
            }
            ++graph;
        } while (--remainingGraphs);
    }
}

// FUNCTION: GAME 0x005559b0
void RHPathFinder::FUN_005559b0(unsigned short graph, unsigned short node, unsigned short state, RHPathSectorStateList &list)
{
    unsigned long value = marrayStates[graph][node];
    unsigned long mask = 1UL << ((unsigned)state << 1);
    if (value & mask)
        value += mask;
    else
        value -= mask;
    SetStateArea(graph, node, value, list);
}

template<class T> inline T &RHPathGraphEntry(SBList<T> &list, int index)
{
    reinterpret_cast<RHProfileListCursor *>(&list)->GoTo(index);
    return *list.m_current;
}

template<class T> __forceinline void RemovePathGraphEntry(SBList<T> &list, int index)
{
    typedef std::list<T> List;
    typedef typename List::iterator Iterator;
    Iterator (List::*erase)(Iterator) = &List::erase;
    reinterpret_cast<RHProfileListCursor *>(&list)->GoTo(index);
    (list.*erase)(list.m_current);
    list.m_dirty = true;
}

// STUB: GAME 0x00555a10
bool RHPathFinder::SetStateArea(unsigned short layer, unsigned short area, unsigned long state, RHPathSectorStateList &activated)
{
    RHFastFindGrid *grid = g_unk0x6c0a9c;
    bool changed = false;
    marrayStates[layer][area] = state;
    RHPathGraphArea &active = *(*mListPathGraphLayers[layer])[area];
    RHPathGraphArea &inactive = *(*mListAlternativePathGraphLayers[layer])[area];
    unsigned short sectorIndex, sectorCount;
    RHUnk005594f0 *node;
    RHPathLinkReference link;
    RHSector *sector;
    RHPathGraphNodes *nodes, *disabled;
    unsigned short linkCount, entry;
    unsigned short groupCount = active.size();
    unsigned short group;
    for (group = 0; group < groupCount; ++group)
    {
        nodes = active[group];
        disabled = inactive[group];
        for (short i = nodes->size() - 1; i >= 0; --i)
        {
            node = RHPathGraphEntry(*nodes, (unsigned short)i);
            if ((state & node->requiredState) != node->requiredState)
            {
                disabled->InsertLast(node);
                RemovePathGraphEntry(*nodes, (unsigned short)i);
            }
            else
            {
                linkCount = node->m_20.size();
                for (entry = 0; entry < linkCount; ++entry)
                {
                    link = RHPathGraphEntry(node->m_20, entry);
                    unsigned long required = link.link->requiredState;
                    if ((state & required) != required)
                    {
                        node->m_44.InsertLast(link);
                        RemovePathGraphEntry(node->m_20, entry);
                        --entry;
                        --linkCount;
                    }
                }
                linkCount = node->m_44.size();
                for (entry = 0; entry < linkCount; ++entry)
                {
                    link = RHPathGraphEntry(node->m_44, entry);
                    unsigned long required = link.link->requiredState;
                    if ((state & required) == required)
                    {
                        node->m_20.InsertLast(link);
                        RemovePathGraphEntry(node->m_44, entry);
                        --entry;
                        --linkCount;
                    }
                }
            }
        }
    }
    groupCount = inactive.size();
    for (group = 0; group < groupCount; ++group)
    {
        nodes = active[group];
        disabled = inactive[group];
        for (short i = disabled->size() - 1; i >= 0; --i)
        {
            node = RHPathGraphEntry(*disabled, (unsigned short)i);
            if ((state & node->requiredState) == node->requiredState)
            {
                nodes->InsertLast(node);
                RemovePathGraphEntry(*disabled, (unsigned short)i);
                linkCount = node->m_20.size();
                for (entry = 0; entry < linkCount; ++entry)
                {
                    link = RHPathGraphEntry(node->m_20, entry);
                    unsigned long required = link.link->requiredState;
                    if ((state & required) != required)
                    {
                        node->m_44.InsertLast(link);
                        RemovePathGraphEntry(node->m_20, entry);
                        --entry;
                        --linkCount;
                    }
                }
                linkCount = node->m_44.size();
                for (entry = 0; entry < linkCount; ++entry)
                {
                    link = RHPathGraphEntry(node->m_44, entry);
                    unsigned long required = link.link->requiredState;
                    if ((state & required) == required)
                    {
                        node->m_20.InsertLast(link);
                        RemovePathGraphEntry(node->m_44, entry);
                        --entry;
                        --linkCount;
                    }
                }
            }
        }
    }
    RHMotionAreaList<RHSector *> &sectors = (*(*g_unk0x006c0da0)[layer])[area]->m_subsectors;
    RHMotionAreaList<RHSector *> &disabledSectors = (*(*g_unk0x006c0dac)[layer])[area]->m_subsectors;
    sectorCount = sectors.size();
    for (sectorIndex = 0; sectorIndex < sectorCount; ++sectorIndex)
    {
        sector = sectors.At(sectorIndex);
        if ((state & sector->m_54) != sector->m_54)
        {
            sector->m_34 = false;
            grid->FUN_004e9d00(false, layer, sector);
            changed = true;
            void (*construct)(RHSector **, RHSector *const &) = &std::_Construct;
            disabledSectors.InsertLastWithConstruct(sector, construct);
            sectors.GoTo(sectorIndex);
            sectors.erase(sectors.Cursor());
            sectors.m_dirty = true;
            --sectorIndex;
            --sectorCount;
        }
    }
    sectorCount = disabledSectors.size();
    for (sectorIndex = 0; sectorIndex < sectorCount; ++sectorIndex)
    {
        sector = disabledSectors.At(sectorIndex);
        if ((state & sector->m_54) == sector->m_54)
        {
            sector->m_34 = true;
            grid->FUN_004e9d00(true, layer, sector);
            activated.InsertLastInline(sector);
            changed = true;
            sectors.InsertLastInline(sector);
            disabledSectors.SeekForStateChange(sectorIndex);
            typedef std::list<RHSector *> SectorList;
            SectorList::iterator (SectorList::*erase)(SectorList::iterator) = &SectorList::erase;
            (disabledSectors.*erase)(disabledSectors.Cursor());
            disabledSectors.m_dirty = true;
            --sectorIndex;
            --sectorCount;
        }
    }
    return changed;
}

// FUNCTION: GAME 0x00556230
void RHPathFinder::FUN_00556230(unsigned short graph, unsigned short sector, unsigned short state, RHPathSectorStateList &list)
{
    FUN_005559b0(graph, ConvertSector(sector), state, list);
}

// FUNCTION: GAME 0x00556260
void RHPathFinder::FUN_00556260()
{
    RHPathSectorStateOwner<false> list;
    unsigned short graphs = mListPathGraphLayers.size();
    for (unsigned short graph = 0; graph < graphs; ++graph)
    {
        unsigned short count = mListPathGraphLayers[graph]->size();
        for (unsigned short node = 0; node < count; ++node)
            SetStateArea(graph, node, marrayStates[graph][node], list);
    }
}

// FUNCTION: GAME 0x005563f0
void RHPathFinder::InitializeAllStates(unsigned long value)
{
    const unsigned short layers = mListPathGraphLayers.size();
    for (unsigned short layer = 0; layer < layers; ++layer)
    {
        const unsigned short areas = mListPathGraphLayers[layer]->size();
        for (unsigned short area = 0; area < areas; ++area)
            marrayStates[layer][area] = value;
    }
}

// FUNCTION: GAME 0x005568f0
unsigned char RHPathFinder::FUN_005568f0(unsigned char place, bool forward)
{
    if (forward)
    {
        if (place == 8)
            return 1;
        return (unsigned)place << 1;
    }
    if (place == 1)
        return 8;
    return (unsigned)place >> 1;
}

// FUNCTION: GAME 0x00556920
unsigned char RHPathFinder::FUN_00556920(unsigned char places)
{
    switch (places)
    {
    case 0:
        return 0;
    case 1: case 2: case 4: case 8:
        return 1;
    case 3: case 5: case 6: case 9: case 10: case 12:
        return 2;
    case 7: case 11: case 13: case 14:
        return 3;
    case 15:
        return 4;
    }
    return 0;
}

inline void RHPathSetVector(RHUnk005fc3b0 &vector, float x, float y)
{
    vector.m_x = x;
    vector.m_y = y;
}

// STUB: GAME 0x00557e70
bool FUN_00557e70(const SBGeoPoint2D &first, const SBGeoPoint2D &last)
{
    SBGeoSegment2D segment(SBGeoPoint2D(0.0f, 0.0f), SBGeoPoint2D(0.0f, 0.0f));
    segment.First() = first;
    segment.Second() = last;
    unsigned short count = g_unk0x006c0d70->m_outline.Size();
    for (unsigned short index = 0; index < count; ++index)
        if (segment.IsIntersecting(g_unk0x006c0d70->m_outline[index]))
            return false;
    return true;
}

// FUNCTION: GAME 0x00557f90
bool FUN_00557f90(const SBGeoPoint2D &point, const void *node)
{
    RHUnk005fc3b0 vector;
    const SBGeoPoint2D &origin = *(const SBGeoPoint2D *)node;
    const RHUnk005fc3b0 &first = *(const RHUnk005fc3b0 *)((const char *)node + 0x6c);
    RHPathSetVector(vector, point.m_x - g_unk0x006c0db8.m_x - origin.m_x, point.m_y - g_unk0x006c0db8.m_y - origin.m_y);
    if (first.FUN_005fc680(vector, 1.0f) > 0.0f ||
        ((const RHUnk005fc3b0 *)((const char *)node + 0x74))->FUN_005fc680(vector, 1.0f) > 0.0f ||
        (RHPathSetVector(vector, point.m_x + g_unk0x006c0db8.m_x - origin.m_x, point.m_y - g_unk0x006c0db8.m_y - origin.m_y),
            first.FUN_005fc680(vector, 1.0f) > 0.0f) ||
        ((const RHUnk005fc3b0 *)((const char *)node + 0x74))->FUN_005fc680(vector, 1.0f) > 0.0f ||
        (RHPathSetVector(vector, point.m_x + g_unk0x006c0db8.m_x - origin.m_x, point.m_y + g_unk0x006c0db8.m_y - origin.m_y),
            first.FUN_005fc680(vector, 1.0f) > 0.0f) ||
        ((const RHUnk005fc3b0 *)((const char *)node + 0x74))->FUN_005fc680(vector, 1.0f) > 0.0f ||
        (RHPathSetVector(vector, point.m_x - g_unk0x006c0db8.m_x - origin.m_x, point.m_y + g_unk0x006c0db8.m_y - origin.m_y),
            first.FUN_005fc680(vector, 1.0f) > 0.0f) ||
        ((const RHUnk005fc3b0 *)((const char *)node + 0x74))->FUN_005fc680(vector, 1.0f) > 0.0f)
        return true;
    return false;
}

// FUNCTION: GAME 0x005581a0
float RHPathFinder::EstimateDistance(SBGeoPoint2D &first, SBGeoPoint2D &last)
{
    return ((RHUnk005fc3b0 *)&last.Unk005fc110(first))->Unk005fc6a0(1.0f);
}

// TEMPLATE: GAME 0x004582d0 FOLDED
// ?insert@?$vector@PAV?$SBArray@PAV?$SBArray@PAV?$SBList@PAVRHUnk005594f0@@@@@@@@V?$allocator@PAV?$SBArray@PAV?$SBArray@PAV?$SBList@PAVRHUnk005594f0@@@@@@@@@std@@@std@@QAEXPAPAV?$SBArray@PAV?$SBArray@PAV?$SBList@PAVRHUnk005594f0@@@@@@@@IABQAV3@@Z

// TEMPLATE: GAME 0x004582d0 FOLDED
// ?insert@?$vector@PAV?$SBArray@PAV?$SBList@PAVRHUnk005594f0@@@@@@V?$allocator@PAV?$SBArray@PAV?$SBList@PAVRHUnk005594f0@@@@@@@std@@@std@@QAEXPAPAV?$SBArray@PAV?$SBList@PAVRHUnk005594f0@@@@@@IABQAV3@@Z

// TEMPLATE: GAME 0x004582d0 FOLDED
// ?insert@?$vector@PAV?$SBList@PAVRHUnk005594f0@@@@V?$allocator@PAV?$SBList@PAVRHUnk005594f0@@@@@std@@@std@@QAEXPAPAV?$SBList@PAVRHUnk005594f0@@@@IABQAV3@@Z

// TEMPLATE: GAME 0x004582d0 FOLDED
// ?insert@?$vector@URHPathSectorConversion@@V?$allocator@URHPathSectorConversion@@@std@@@std@@QAEXPAURHPathSectorConversion@@IABU3@@Z

// TEMPLATE: GAME 0x0059f720 FOLDED
// ?_Buynode@?$list@PAVRHUnk005594f0@@V?$allocator@PAVRHUnk005594f0@@@std@@@std@@IAEPAU_Node@12@PAU312@0@Z

// TEMPLATE: GAME 0x00424410 FOLDED
// ?insert@?$list@PAVRHUnk005594f0@@V?$allocator@PAVRHUnk005594f0@@@std@@@std@@QAE?AViterator@12@V312@ABQAVRHUnk005594f0@@@Z

// TEMPLATE: GAME 0x00424410 FOLDED
// ?insert@?$list@TRHPathLinkReference@@V?$allocator@TRHPathLinkReference@@@std@@@std@@QAE?AViterator@12@V312@ABTRHPathLinkReference@@@Z

// TEMPLATE: GAME 0x00424410 FOLDED
// ?insert@?$list@TRHPathConfigurationReference@@V?$allocator@TRHPathConfigurationReference@@@std@@@std@@QAE?AViterator@12@V312@ABTRHPathConfigurationReference@@@Z

#include "RHPathStateInsert.h"

// STUB: GAME 0x00558670
void RHPathFinder::InitializeGraphFromProtoStream(SBFile &file)
{
    unsigned short diagonalCount;
    float x, y, linkWeight;
    file.Access(&diagonalCount, 2);
    for (unsigned short diagonal = 0; diagonal < diagonalCount; ++diagonal)
    {
        file.Access(&x, 4);
        file.Access(&y, 4);
        mListHalfDiagonals.InsertLast(SBGeoVector2D(x, y));
        g_pathObstacleGrid->m_4160.InsertLast(SBGeoVector2D(x, y));
    }

    unsigned short layerCount;
    file.Access(&layerCount, 2);
    unsigned short layer;
    unsigned short area;
    unsigned short group;
    unsigned short node;
    unsigned short areaCount, groupCount, nodeCount, linkCount, configurationCount, index;
    RHPathGraphLayer *areas;
    RHPathGraphArea *groups;
    RHPathGraphNodes *nodes;
    RHPathGraphLayer *alternatives;
    RHPathGraphArea *alternativeGroups;
    RHPathGraphNodes *alternativeNodes;
    union {
        unsigned char value;
        bool enabled;
    } byte;
    unsigned long flags;
    for (layer = 0; layer < layerCount; ++layer)
    {
        file.Access(&areaCount, 2);
        areas = new RHPathGraphLayer;
        mListPathGraphLayers.InsertLast(areas);
        marrayStates.Append(RHUnk0055b830());
        alternatives = new RHPathGraphLayer;
        mListAlternativePathGraphLayers.InsertLast(alternatives);

        for (area = 0; area < areaCount; ++area)
        {
            file.Access(&groupCount, 2);
            groups = new RHPathGraphArea;
            areas->InsertLast(groups);
            RHUnk0055b830 &states = marrayStates[layer];
            unsigned long initialState = 0;
            SBVectorAppend(states, initialState);
            states.m_dirty = true;
            alternativeGroups = new RHPathGraphArea;
            alternatives->InsertLast(alternativeGroups);

            for (group = 0; group < groupCount; ++group)
            {
                file.Access(&nodeCount, 2);
                nodes = new RHPathGraphNodes;
                ++g_pathNodeLists;
                groups->InsertLast(nodes);
                alternativeNodes = new RHPathGraphNodes;
                ++g_pathAlternativeNodeLists;
                alternativeGroups->InsertLast(alternativeNodes);
                RHUnk005594f0 *block = new RHUnk005594f0[nodeCount];
                g_pathNodeBlocks.InsertLast(block);

                for (node = 0; node < nodeCount; ++node)
                {
                    nodes->InsertLast(block + node);
                    file.Access(&configurationCount, 2);
                    for (unsigned short mode = 0; mode < configurationCount; ++mode)
                    {
                        file.Access(&byte.value, 1);
                        RHUnk005594f0Array &modes = block[node].m_7c;
                        SBVectorAppend(modes, byte.value);
                        modes.m_dirty = true;
                    }

                    struct { short x, y; } point;
                    file.Access(&point.x, 2);
                    file.Access(&point.y, 2);
                    block[node].m_0.Set((float)point.x, (float)point.y);
                    file.Access(&point.x, 2);
                    file.Access(&point.y, 2);
                    block[node].m_74.Set((float)point.x, (float)point.y);
                    file.Access(&point.x, 2);
                    file.Access(&point.y, 2);
                    block[node].m_6c.Set((float)point.x, (float)point.y);
                    file.Access(&flags, 4);
                    block[node].requiredState = flags;
                    file.Access(&linkCount, 2);
                    for (unsigned short linkIndex = 0; linkIndex < linkCount; ++linkIndex)
                    {
                        file.Access(&index, 2);
                        RHPathLinkReference reference;
                        reference.index = index;
                        block[node].m_20.InsertLast(reference);
                    }
                }
            }
        }
    }

    file.Access(&linkCount, 2);
    RHUnk005595b0 *links = new RHUnk005595b0[linkCount];
    g_pathLinks = links;
    unsigned short i;
    for (i = 0; i < linkCount; ++i)
    {
        file.Access(&layer, 2);
        file.Access(&area, 2);
        file.Access(&group, 2);
        file.Access(&node, 2);
        links[i].m_0 = RHPathGraphEntry(*(*(*mListPathGraphLayers[layer])[area])[group], node);

        file.Access(&layer, 2);
        file.Access(&area, 2);
        file.Access(&group, 2);
        file.Access(&node, 2);
        links[i].m_4 = RHPathGraphEntry(*(*(*mListPathGraphLayers[layer])[area])[group], node);

        file.Access(&linkWeight, 4);
        links[i].m_8 = linkWeight;
        file.Access(&flags, 4);
        links[i].requiredState = flags;

        file.Access(&configurationCount, 2);
        for (unsigned short entry = 0; entry < configurationCount; ++entry)
        {
            file.Access(&index, 2);
            RHPathConfigurationReference reference;
            reference.index = index;
            links[i].m_10.InsertLast(reference);
        }
    }

    file.Access(&configurationCount, 2);
    RHUnk005595e0 *configurations = new RHUnk005595e0[configurationCount];
    g_pathConfigurations = configurations;
    for (i = 0; i < configurationCount; ++i)
    {
        file.Access(&byte.value, 1);
        configurations[i].m_0 = byte.value;
        if (byte.value != 0xff)
        {
            file.Access(&byte.value, 1);
            configurations[i].m_1 = byte.value;
            unsigned short count;
            file.Access(&count, 2);
            unsigned short entry;
            for (entry = 0; entry < count; ++entry)
            {
                file.Access(&byte.enabled, 1);
                configurations[i].m_4.InsertLast(byte.enabled);
            }
            file.Access(&count, 2);
            for (entry = 0; entry < count; ++entry)
            {
                file.Access(&byte.enabled, 1);
                configurations[i].m_28.InsertLast(byte.enabled);
            }
        }
    }

    for (i = 0; i < linkCount; ++i)
    {
        RHUnk005595b0 &link = links[i];
        configurationCount = link.m_10.size();
        for (unsigned short entry = 0; entry < configurationCount; ++entry)
        {
            SBList<RHPathConfigurationReference> &references = link.m_10;
            if (configurations[(unsigned short)RHPathGraphEntry(references, entry).index].m_0 != 0xff)
            {
                RHUnk005595e0 *configuration = configurations + (unsigned short)RHPathGraphEntry(references, entry).index;
                RHPathGraphEntry(references, entry).configuration = configuration;
            }
            else
                RHPathGraphEntry(references, entry).configuration = 0;
        }
    }

    for (layer = 0; layer < layerCount; ++layer)
    {
        areas = mListPathGraphLayers[layer];
        areaCount = areas->size();
        for (area = 0; area < areaCount; ++area)
        {
            groups = (*areas)[area];
            groupCount = groups->size();
            for (group = 0; group < groupCount; ++group)
            {
                nodes = (*groups)[group];
                nodeCount = nodes->size();
                for (node = 0; node < nodeCount; ++node)
                {
                    RHUnk005594f0 *graphNode = RHPathGraphEntry(*nodes, node);
                    linkCount = graphNode->m_20.size();
                    for (unsigned short entry = 0; entry < linkCount; ++entry)
                    {
                        SBList<RHPathLinkReference> &references = graphNode->m_20;
                        RHUnk005595b0 *link = links + (unsigned short)RHPathGraphEntry(references, entry).index;
                        RHPathGraphEntry(references, entry).link = link;
                    }
                }
            }
        }
    }

    groupCount = 0;
    for (layer = 0; layer < layerCount; ++layer)
    {
        RHPathMotionLayer *areas = (*g_unk0x006c0da0)[layer];
        areaCount = areas->size();
        for (area = 0; area < areaCount; ++area)
        {
            RHmotionArea *motion = (*areas)[area];
            RHPathSectorConversion conversion;
            conversion.destination = area;
            conversion.source = groupCount;
            mListSectorConversion.InsertLast(conversion);
            groupCount += 1 + motion->m_subsectors.size();
        }
    }

    for (layer = 0; layer < layerCount; ++layer)
    {
        RHPathMotionLayer *areas = (*g_unk0x006c0da0)[layer];
        areaCount = areas->size();
        for (area = 0; area < areaCount; ++area)
        {
            RHmotionArea *motion = (*areas)[area];
            motion->m_sector->m_pathSector = ConvertSector(motion->m_sector->m_38);
        }
    }
}

// FUNCTION: GAME 0x005594f0
RHUnk005594f0::RHUnk005594f0()
{
}

// FUNCTION: GAME 0x005595b0
RHUnk005595b0::RHUnk005595b0()
{
}

// FUNCTION: GAME 0x005595e0
RHUnk005595e0::RHUnk005595e0()
{
}

// FUNCTION: GAME 0x00559660
unsigned short RHPathFinder::ConvertSector(unsigned short sector)
{
    unsigned short size = g_pathSectorFirst == 0 ? 0 : g_pathSectorLast - g_pathSectorFirst;
    for (unsigned short i = 0; i < size; ++i)
        if (g_pathSectorFirst[i].source == sector)
            return g_pathSectorFirst[i].destination;
    SBAssert(0, "P:\\Robin Hood\\RHpathfinder.cpp", 5049,
             // STRING: GAME 0x006b168c
             "ConvertSector failed (sector %d)", sector);
    return 0;
}

#define PATH_ACCESS(pointer, size, line) \
    if (file.Access(pointer, size) < 0) \
    { \
        SBString *err = file.GetError(); \
        SBAssert(0, "P:\\Robin Hood\\RHpathfinder.cpp", line, \
                 "Serialize failed reason is %s", err->m_chars ? err->m_chars : ""); \
        return false; \
    }

#define PATH_REQUEST_FIELDS(request, line) \
    PATH_ACCESS(&(request)->m_28, 4, line) \
    PATH_ACCESS(&(request)->m_2c, 1, line + 1) \
    PATH_ACCESS(&(request)->m_34, 1, line + 2) \
    PATH_ACCESS(&(request)->m_30, 4, line + 3) \
    PATH_ACCESS(&(request)->m_2d, 1, line + 4) \
    PATH_ACCESS(&(request)->m_4, 2, line + 5) \
    PATH_ACCESS(&(request)->m_24, 2, line + 6) \
    PATH_ACCESS(&(request)->m_0, 2, line + 7) \
    PATH_ACCESS(&(request)->m_2, 2, line + 8) \
    (request)->m_10.Serialize(file); \
    (request)->m_8.Serialize(file); \
    g_pEngine->FUN_004c3af0(file, (request)->m_1c); \
    g_pEngine->SerializeElementPointer(file, (request)->m_20); \
    ((RHPathSequenceSerializer *)g_unk0x6c1040)->FUN_0058b7c0(file, (request)->m_18);

// Parked: counted begin callee corrected; iterator-result/local scheduling and engine-call residuals remain.
// STUB: GAME 0x0055aa60
bool RHPathFinder::Serialize(SBFile &file)
{
    RHSerializeName(file,
                    // STRING: GAME 0x006b16b0
                    "RHPathFinder");
    RHpathRequest *request;
    unsigned short graphCount;
    RHPathGraphLayer *const *first = g_pathGraphFirst;
    if (first == 0)
        graphCount = 0;
    else
        graphCount = g_pathGraphLast - first;
    if (file.m_bLoading)
    {
        FUN_00554750();
        PATH_ACCESS(&g_pathThreadDone, 1, 5485)
        RHPathRequestList &requests = m_10;
        requests.clear();
        unsigned short count;
        PATH_ACCESS(&count, 2, 5490)
        for (unsigned short i = 0; i < (unsigned short)count; ++i)
        {
            request = new RHpathRequest;
            PATH_REQUEST_FIELDS(request, 5495)
            requests.insert(requests.end(), request);
        }
        for (unsigned short graph = 0; graph < (unsigned short)graphCount; ++graph)
        {
            unsigned short size = g_pathGraphFirst[graph]->size();
            for (unsigned short node = 0; node < size; ++node)
            {
                unsigned value;
                PATH_ACCESS(&value, 4, 5523)
                marrayStates[graph][node] = value;
            }
        }
        FUN_00556260();
        TurnOn();
    }
    else
    {
        unsigned short count = m_10._Size;
        unsigned short i = 0;
        if (g_pathThreadDone)
        {
            i = 1;
            --count;
        }
        bool done = false;
        PATH_ACCESS(&done, 1, 5544)
        PATH_ACCESS(&count, 2, 5546)
        for (; i < m_10._Size; ++i)
        {
            request = m_10[i];
            PATH_ACCESS(&request->m_28, 4, 5552)
            PATH_ACCESS(&request->m_2c, 1, 5553)
            PATH_ACCESS(&request->m_34, 1, 5554)
            PATH_ACCESS(&request->m_30, 4, 5555)
            PATH_ACCESS(&request->m_2d, 1, 5556)
            PATH_ACCESS(&request->m_4, 2, 5557)
            PATH_ACCESS(&request->m_24, 2, 5558)
            PATH_ACCESS(&request->m_0, 2, 5559)
            PATH_ACCESS(&request->m_2, 2, 5560)
            request->m_10.Serialize(file);
            request->m_8.Serialize(file);
            g_pEngine->FUN_004c3af0(file, request->m_1c);
            g_pEngine->SerializeElementPointer(file, request->m_20);
            ((RHPathSequenceSerializer *)g_unk0x6c1040)->FUN_0058b7c0(file, request->m_18);
        }
        for (unsigned short graph = 0; graph < (unsigned short)graphCount; ++graph)
        {
            unsigned short size = g_pathGraphFirst[graph]->size();
            for (unsigned short node = 0; node < size; ++node)
            {
                unsigned value = marrayStates[graph][node];
                PATH_ACCESS(&value, 4, 5579)
            }
        }
    }
    return true;
}

#undef PATH_REQUEST_FIELDS
#undef PATH_ACCESS

void RHPathFinder::Emit(SBFile &file, RHpathRequest *request)
{
    FUN_00553760((RHElementActor *)request->m_1c);
    FUN_00553850((RHElementActor *)request->m_1c);
    FUN_005539a0((RHElementActor *)request->m_1c);
    FUN_00553a10(request->m_8, request->m_10, 1, (SBGeoVector2D &)request->m_10, true);
    FUN_00553d20(request->m_8, 1, (SBGeoVector2D &)request->m_10);
    FUN_00554360((RHUnk005594f0 *)request);
    GetPath(g_unk0x006c0c78);
    FUN_005568f0(1, false);
    FUN_00556920(1);
    EstimateDistance(request->m_8, request->m_10);
    FUN_00557f90(request->m_8, request);
    AddPathRequest(request);
    ProcessPathRequests(&request, g_unk0x006c0c78, g_pathObstacleGrid->m_box);
    TurnOn();
    ConvertSector(0);
    Serialize(file);
}
