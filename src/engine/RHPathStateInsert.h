#ifndef RHPATHSTATEINSERT_H
#define RHPATHSTATEINSERT_H

#include "RHUnk0055b380.h"
#include "RHCampaignArrayOps.h"
#include "SBResourceManager.h"

namespace std
{
    template<> void _Construct(RHUnk0055b830 *, const RHUnk0055b830 &);
}

template<> inline void std::vector<RHUnk0055b830>::insert(RHUnk0055b830 *position, unsigned count,
    const RHUnk0055b830 &value)
{
    if ((unsigned)(_End - _Last) < count)
    {
        unsigned capacity = size() + (count < size() ? size() : count);
        RHUnk0055b830 *storage = allocator.allocate(capacity, 0);
        RHUnk0055b830 *next = _Ucopy(_First, position, storage);
        _Ufill(next, count, value);
        _Ucopy(position, _Last, next + count);
        _Destroy(_First, _Last);
        allocator.deallocate(_First, _End - _First);
        _End = storage + capacity;
        _Last = storage + size() + count;
        _First = storage;
    }
    else if ((unsigned)(_Last - position) < count)
    {
        _Ucopy(position, _Last, position + count);
        _Ufill(_Last, count - (_Last - position), value);
        RHUnk0055b830 *last = _Last;
        for (RHUnk0055b830 *current = position; current != last; ++current)
            if (&value != current)
            {
                ((RHCampaignArrayOps *)current)->FUN_0044ea70();
                ((SBResourceSurfaceArray *)current)->Assign(*(const SBResourceSurfaceArray *)&value, 0);
            }
        _Last += count;
    }
    else if (0 < count)
    {
        _Ucopy(_Last - count, _Last, _Last);
        RHUnk0055b830 *first = _Last - count;
        RHUnk0055b830 *destination = _Last;
        while (position != first)
        {
            --first;
            --destination;
            if (first != destination)
            {
                ((RHCampaignArrayOps *)destination)->FUN_0044ea70();
                ((SBResourceSurfaceArray *)destination)->Assign(*(const SBResourceSurfaceArray *)first, 0);
            }
        }
        for (RHUnk0055b830 *current = position; current != position + count; ++current)
            if (&value != current)
            {
                typedef std::vector<int, std::allocator<int> > Values;
                int *(Values::*erase)(int *, int *) = &Values::erase;
                (((Values *)current)->*erase)((int *)current->begin(), (int *)current->end());
                ((SBResourceSurfaceArray *)current)->Assign(*(const SBResourceSurfaceArray *)&value, 0);
            }
        _Last += count;
    }
}

inline void RHUnk0055b380::Append(const RHUnk0055b830 &value)
{
    insert(end(), 1, value);
    m_14 = true;
}

#endif
