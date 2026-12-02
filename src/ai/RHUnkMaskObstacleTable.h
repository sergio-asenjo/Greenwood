#ifndef RHUNKMASKOBSTACLETABLE_H
#define RHUNKMASKOBSTACLETABLE_H

#include "RHFastFindPointerArray.h"
#include "RHFastFindSlotArray.h"
#include "SBResourceManager.h"
#include <vector>

class RHFastFindLine;
class RHMask;
class RHPatch;
class RHUnk005209d0;
class RHUnk005a3450;
class RHSector;

class RHFastFindLayerLineVector : public std::vector<unsigned long>
{
public:
    __forceinline RHFastFindLayerLineVector() {}
    __forceinline RHFastFindLayerLineVector(const RHFastFindLayerLineVector &other)
    {
        typedef std::vector<unsigned long> Storage;
        void (Storage::*assignRange)(const unsigned long *, const unsigned long *) = &Storage::assign;
        (this->*assignRange)(other.begin(), other.end());
    }
    ~RHFastFindLayerLineVector();
};

class RHFastFindLayerLines : public RHFastFindLayerLineVector
{
public:
    RHFastFindLayerLines() : m_changed(true) {}
    __forceinline RHFastFindLayerLines(const RHFastFindLayerLines &other)
        : RHFastFindLayerLineVector(other), m_changed(true) {}
    ~RHFastFindLayerLines()
    {
        typedef std::vector<unsigned long> Storage;
        unsigned long *(Storage::*eraseRange)(unsigned long *, unsigned long *) = &Storage::erase;
        (this->*eraseRange)(begin(), end());
    }
    void InsertLast(RHFastFindLine *const &line)
    {
        SBVectorAppend<unsigned long>(*this, reinterpret_cast<const unsigned long &>(line));
        m_changed = true;
    }
    unsigned long *m_search;
    bool m_changed;
    bool m_searching;
    int m_index;
    unsigned long m_value;
};

template<class T>
class RHFastFindLayerBucket : public std::vector<T *>
{
    typedef std::vector<T *> Storage;

public:
    __forceinline RHFastFindLayerBucket() : m_changed(true) {}
    __forceinline RHFastFindLayerBucket(const RHFastFindLayerBucket &other)
    {
        reinterpret_cast<SBResourceScalarArray *>(this)->FUN_006069e0(
            reinterpret_cast<const SBResourceScalarArray &>(other));
    }
    ~RHFastFindLayerBucket() throw()
    {
        T **(Storage::*eraseRange)(T **, T **) = &Storage::erase;
        (this->*eraseRange)(begin(), end());
    }
    void InsertLast(T *const &value)
    {
        SBVectorAppend(*this, value);
        m_changed = true;
    }
    void InsertSingleLast(T *const &value)
    {
        T **(Storage::*insertValue)(T **, T *const &) = &Storage::insert;
        (this->*insertValue)(end(), value);
        m_changed = true;
    }
    T **m_search;
    bool m_changed;
    bool m_searching;
    int m_index;
    T *m_value;
};

class RHFastFindLayerPathVector : public std::vector<RHPatch *>
{
public:
    __forceinline RHFastFindLayerPathVector() {}
    RHFastFindLayerPathVector(const std::allocator<RHPatch *> &allocator);
};

class RHFastFindLayerPaths : public RHFastFindLayerPathVector
{
public:
    __forceinline RHFastFindLayerPaths() : m_changed(true) {}
    __forceinline RHFastFindLayerPaths(const RHFastFindLayerPaths &other,
        const std::allocator<RHPatch *> &allocator)
        : RHFastFindLayerPathVector(allocator)
    {
        reinterpret_cast<SBResourceScalarArray *>(this)->FUN_006069e0(
            reinterpret_cast<const SBResourceScalarArray &>(other));
    }
    void InsertLast(RHPatch *const &value)
    {
        SBVectorAppend(*this, value);
        m_changed = true;
    }
    ~RHFastFindLayerPaths() throw()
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

class RHFastFindLayerMasks : public std::vector<RHMask *>
{
public:
    __forceinline RHFastFindLayerMasks() : m_changed(true) {}
    __forceinline RHFastFindLayerMasks(const RHFastFindLayerMasks &other)
    {
        reinterpret_cast<SBResourceScalarArray *>(this)->FUN_006069e0(
            reinterpret_cast<const SBResourceScalarArray &>(other));
    }
    ~RHFastFindLayerMasks()
    {
        typedef std::vector<RHMask *> Storage;
        RHMask **(Storage::*eraseRange)(RHMask **, RHMask **) = &Storage::erase;
        (this->*eraseRange)(begin(), end());
    }
    void InsertLast(RHMask *const &value)
    {
        SBVectorAppend(*this, value);
        m_changed = true;
    }
    RHMask **m_search;
    bool m_changed;
    bool m_searching;
    int m_index;
    RHMask *m_value;
};

class RHUnk004fd7f0
{
public:
    RHUnk004fd7f0();
    RHUnk004fd7f0(const RHUnk004fd7f0 &other);
    ~RHUnk004fd7f0();
    RHUnk004fd7f0 &operator=(const RHUnk004fd7f0 &other);
    void InsertObstacle(const RHFastFindPointerValue<RHUnk005a3450> &area)
    {
        m_obstacles.InsertSingleLast(reinterpret_cast<RHUnk005a3450 *const &>(area.Value()));
    }
    SBArray<RHUnk005209d0 *> m_points;
    RHFastFindLayerLines m_lines;
    RHFastFindLayerBucket<RHSector> m_sectors;
    RHFastFindLayerBucket<RHUnk005a3450> m_obstacles;
    RHFastFindLayerMasks m_masks;
    RHFastFindLayerPaths m_paths;
};

template<> class SBArray<RHUnk004fd7f0>;

#endif
