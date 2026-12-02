#ifndef RHACTORPOINTLIST_H
#define RHACTORPOINTLIST_H

#ifndef SBGEO_POINT2D_VIEW
#include "SBGeoPoint2D.h"
#endif
#include <iterator>
#include <list>

namespace std
{
    template <>
    inline list<SBGeoPoint2D>::list(const std::allocator<SBGeoPoint2D> &source) : allocator(source)
    {
        _Nodeptr (_Myt::*buy)(_Nodeptr, _Nodeptr) = &_Myt::_Buynode;
        _Head = (this->*buy)(0, 0);
        _Size = 0;
    }
}

struct RHUnk005c9010Iterator;
void FUN_005c9010(RHUnk005c9010Iterator &current, int distance, std::bidirectional_iterator_tag category);

class RHActorPointList : public std::list<SBGeoPoint2D>
{
public:
    RHActorPointList() : dirty(1) {}
    ~RHActorPointList() { erase(begin(), end()); }
    iterator cursor;
    char dirty;
    char m_11[3];
    int index;
    char m_18[8];
    SBGeoPoint2D m_20;
    SBGeoPoint2D &Get(int wanted)
    {
        int size = this->size();
        if (dirty)
        {
            if (wanted <= (size + 1) / 2)
            {
                std::bidirectional_iterator_tag category;
                FUN_005c9010((RHUnk005c9010Iterator &)(cursor = begin()), wanted, category);
            }
            else
            {
                std::bidirectional_iterator_tag category;
                FUN_005c9010((RHUnk005c9010Iterator &)(cursor = end()), wanted - size, category);
            }
            dirty = 0;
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
                        std::bidirectional_iterator_tag category;
                        FUN_005c9010((RHUnk005c9010Iterator &)(cursor = begin()), wanted, category);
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
                    std::bidirectional_iterator_tag category;
                        FUN_005c9010((RHUnk005c9010Iterator &)(cursor = end()), wanted - size, category);
                }
                index = wanted;
            }
        }
        return *cursor;
    }
    iterator InsertPoint(iterator position, const SBGeoPoint2D &source)
    {
        iterator result = insert(position, source);
        dirty = 1;
        return result;
    }
};

#endif
