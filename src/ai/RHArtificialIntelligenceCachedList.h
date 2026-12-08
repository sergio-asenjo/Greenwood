#ifndef RHARTIFICIALINTELLIGENCECACHEDLIST_H
#define RHARTIFICIALINTELLIGENCECACHEDLIST_H

#include <list>
#include "RHStimulus.h"
#include "SBListCursor.h"

template<class T>
class RHArtificialIntelligenceCachedList : public std::list<T>
{
public:
    typedef std::allocator<T> Allocator;
    RHArtificialIntelligenceCachedList(const Allocator &allocation = Allocator())
        : std::list<T>(allocation), dirty(true) {}
    ~RHArtificialIntelligenceCachedList()
    {
        typedef std::list<T> Storage;
        void (Storage::*clear)() = &Storage::clear;
        (this->*clear)();
    }
    __forceinline void GoTo(int wanted)
    {
        reinterpret_cast<RHProfileListCursor *>(this)->GoTo(wanted);
    }
    __forceinline iterator &Current()
    {
        return *reinterpret_cast<iterator *>(&cursor);
    }
    void AdvanceCursor(iterator position, int distance)
    {
        Current() = position;
        AdvanceCursor(distance);
    }
    void AdvanceCursor(int distance)
    {
        void (*advance)(iterator &, int, std::bidirectional_iterator_tag) = &std::_Advance;
        std::bidirectional_iterator_tag category;
        advance(Current(), distance, category);
    }
    T SeekCursor(int wanted)
    {
        int count = _Size;
        if (dirty)
        {
            if (wanted <= (count + 1) / 2)
            {
                AdvanceCursor(iterator(_Head->_Next), wanted);
            }
            else
            {
                AdvanceCursor(iterator(_Head), wanted - count);
            }
            dirty = false;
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
                        typedef std::list<T> Storage;
                        iterator (Storage::*first)() = &Storage::begin;
                        AdvanceCursor((this->*first)(), wanted);
                    }
                    else
                        AdvanceCursor(wanted - previous);
                }
                else if (wanted < (previous + count) / 2)
                    AdvanceCursor(wanted - previous);
                else
                {
                    AdvanceCursor(iterator(_Head), wanted - count);
                }
                index = wanted;
            }
        }
        return *Current();
    }
    iterator Seek(int wanted)
    {
        typedef typename std::list<T>::_Nodeptr Node;
        iterator position = dirty || wanted < index ? begin() : iterator(static_cast<Node>(cursor));
        int start = dirty || wanted < index ? 0 : index;
        if ((_Size + start) / 2 < wanted)
        {
            position = end();
            start = _Size;
        }
        std::advance(position, wanted - start);
        cursor = *reinterpret_cast<Node *>(&position);
        index = wanted;
        dirty = false;
        return position;
    }
    void *cursor;
    bool dirty;
    char m_11[3];
    int index;
    bool searching;
    char m_19[3];
    int found;
    T value;
};

template<>
class RHArtificialIntelligenceCachedList<RHStimulus> : public std::list<RHStimulus>
{
public:
    typedef _Node Node;
    typedef std::allocator<RHStimulus> Allocator;
    RHArtificialIntelligenceCachedList(const Allocator &allocation = Allocator())
        : std::list<RHStimulus>(allocation), dirty(true) {}
    // FUNCTION: GAME 0x00423fa0
    ~RHArtificialIntelligenceCachedList()
    {
        ClearNodes();
    }
    void ClearNodes()
    {
        this->clear();
    }
    Node *cursor;
    bool dirty;
    char m_11[3];
    int index;
    bool searching;
    char m_19[3];
    int found;
    RHStimulus value;
};

#endif
