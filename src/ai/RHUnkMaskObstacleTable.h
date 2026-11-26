#ifndef RHUNKMASKOBSTACLETABLE_H
#define RHUNKMASKOBSTACLETABLE_H

#include "RHFastFindPointerArray.h"
#include "RHFastFindSlotArray.h"
#include <vector>

class RHFastFindLine;
class RHMask;
class RHPatch;
class RHUnk005209d0;
class RHUnk005a3450;
class RHSector;

class RHFastFindLayerPaths : public std::vector<RHPatch *>
{
public:
    RHFastFindLayerPaths() : m_changed(true) {}
    RHFastFindLayerPaths(const RHFastFindLayerPaths &other)
    {
        typedef std::vector<RHPatch *> Storage;
        void (Storage::*assign)(RHPatch *const *, RHPatch *const *) = &Storage::assign;
        (this->*assign)(other.begin(), other.end());
        m_changed = true;
    }
    void InsertLast(RHPatch *const &value)
    {
        SBVectorAppend(*this, value);
        m_changed = true;
    }
    void EraseAll()
    {
        typedef std::vector<RHPatch *> Storage;
        RHPatch **(Storage::*eraseRange)(RHPatch **, RHPatch **) = &Storage::erase;
        (this->*eraseRange)(begin(), end());
    }
    RHPatch **m_search;
    bool m_changed;
    bool m_searching;
    int m_index;
    RHPatch *m_value;
};

class RHUnk004fd7f0
{
public:
    RHUnk004fd7f0();
    ~RHUnk004fd7f0();
    RHUnk004fd7f0 &operator=(const RHUnk004fd7f0 &other);
    void InsertObstacle(const RHFastFindPointerValue<RHUnk005a3450> &area)
    {
        m_obstacles.InsertSingleLast(area.Value());
    }
    SBArray<unsigned long> m_points;
    SBArray<RHFastFindLine *> m_lines;
    SBArray<RHSector *> m_sectors;
    RHFastFindSlotArray<RHUnk005a3450> m_obstacles;
    SBArray<RHMask *> m_masks;
    RHFastFindLayerPaths m_paths;
};

template<> class SBArray<RHUnk004fd7f0>;

#endif
