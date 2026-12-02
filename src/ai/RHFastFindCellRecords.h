#ifndef RHFASTFINDCELLRECORDS_H
#define RHFASTFINDCELLRECORDS_H

#include "RHUnkMaskObstacleTable.h"
#include "SBResourceManager.h"

class RHSector;

template<class T>
class RHFastFindCellWords : public std::vector<unsigned long>
{
public:
    RHFastFindCellWords() : m_changed(true) {}
    RHFastFindCellWords(const RHFastFindCellWords &other)
    {
        typedef std::vector<unsigned long> Storage;
        void (Storage::*assignRange)(const unsigned long *, const unsigned long *) = &Storage::assign;
        (this->*assignRange)(other.begin(), other.end());
        m_changed = true;
    }

    ~RHFastFindCellWords();
    void InsertLast(T *const &value)
    {
        SBVectorAppend<unsigned long>(*this, reinterpret_cast<const unsigned long &>(value));
        m_changed = true;
    }

    unsigned long *m_search;
    bool m_changed;
    bool m_searching;
    int m_index;
    unsigned long m_value;

protected:
    void EraseAll()
    {
        typedef std::vector<unsigned long> Storage;
        unsigned long *(Storage::*eraseRange)(unsigned long *, unsigned long *) = &Storage::erase;
        (this->*eraseRange)(begin(), end());
    }
};

template<> RHFastFindCellWords<RHFastFindLine>::~RHFastFindCellWords();
template<> RHFastFindCellWords<RHSector>::~RHFastFindCellWords() throw();

typedef RHFastFindCellWords<RHFastFindLine> RHFastFindCellLines;
typedef RHFastFindCellWords<RHSector> RHFastFindCellSectors;

template<class T>
class RHFastFindCellPointers : public std::vector<T *>
{
public:
    RHFastFindCellPointers() : m_changed(true) {}
    RHFastFindCellPointers(const RHFastFindCellPointers &other)
    {
        typedef std::vector<T *> Storage;
        void (Storage::*assignRange)(T *const *, T *const *) = &Storage::assign;
        (this->*assignRange)(other.begin(), other.end());
        m_changed = true;
    }
    ~RHFastFindCellPointers() throw()
    {
        typedef std::vector<T *> Storage;
        T **(Storage::*eraseRange)(T **, T **) = &Storage::erase;
        (this->*eraseRange)(begin(), end());
    }
    void InsertLast(T *const &value)
    {
        SBVectorAppend(*this, value);
        m_changed = true;
    }
    T **m_search;
    bool m_changed;
    bool m_searching;
    int m_index;
    T *m_value;
};

class RHFastFindCellMasks
{
public:
    RHFastFindCellMasks() : m_changed(true) {}
    RHFastFindCellMasks(const RHFastFindCellMasks &other)
    {
        reinterpret_cast<SBResourceSurfaceArray *>(this)->FUN_006069e0(
            reinterpret_cast<const SBResourceSurfaceArray &>(other));
    }
    ~RHFastFindCellMasks()
    {
        typedef std::vector<unsigned long> Storage;
        unsigned long *(Storage::*eraseRange)(unsigned long *, unsigned long *) = &Storage::erase;
        (m_values.*eraseRange)(m_values.begin(), m_values.end());
    }
    void InsertLast(RHMask *const &mask)
    {
        SBVectorAppend<unsigned long>(m_values, reinterpret_cast<const unsigned long &>(mask));
        m_changed = true;
    }
    SBResourceScalarVector m_values;
    unsigned long *m_search;
    bool m_changed;
    bool m_searching;
    int m_index;
    RHMask *m_value;
};

class RHUnk004fda20
{
public:
    RHUnk004fda20();
    SBArray<RHUnk005209d0 *> m_00;
    RHFastFindCellLines m_20;
    RHFastFindCellSectors m_40;
    RHFastFindCellPointers<RHUnk005a3450> m_60;
    RHFastFindCellMasks m_masks;
    ~RHUnk004fda20();
    RHUnk004fda20 &operator=(const RHUnk004fda20 &other);
};

template<> class SBArray<RHUnk004fda20>;

#endif
