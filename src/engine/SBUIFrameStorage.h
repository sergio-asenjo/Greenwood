#ifndef SB_UI_FRAME_STORAGE_H
#define SB_UI_FRAME_STORAGE_H

#include <vector>
#include "RHUnk0055b830Values.h"
#include "SBGeoPoint2D.h"

#include "SBGeoVector2D.h"

template <class T>
class SBUIFrameArray : public std::vector<T>
{
public:
    SBUIFrameArray() : m_dirty(true) {}
    ~SBUIFrameArray() { clear(); }
    void Append(const SBUIFrameArray &other);
    void Resize(unsigned count)
    {
        typedef std::vector<T> Values;
        T value = T();
        if (size() < count)
        {
            void (Values::*insertCount)(T *, unsigned, const T &) = &Values::insert;
            (this->*insertCount)(end(), count - size(), value);
        }
        else if (count < size())
        {
            T *(Values::*eraseRange)(T *, T *) = &Values::erase;
            (this->*eraseRange)(begin() + count, end());
        }
        m_dirty = true;
    }
    __forceinline void ResizeForInsert(unsigned count) { Resize(count); }
    __forceinline void Insert(const SBUIFrameArray &other, int position)
    {
        typedef std::vector<T> Values;
        unsigned (Values::*getSize)() const = &Values::size;
        if (position == (int)(this->*getSize)())
            Append(other);
        else
        {
            int last = (this->*getSize)() - 1;
            int destination = (other.*getSize)();
            destination += (this->*getSize)();
            unsigned added = (other.*getSize)();
            ResizeForInsert((this->*getSize)() + added);
            for (--destination; last >= position; --last, --destination)
                begin()[destination] = begin()[last];
            int index = 0;
            int count = (other.*getSize)();
            for (; index < count; ++index)
                begin()[position + index] = other.begin()[index];
            m_dirty = true;
        }
    }
    SBUIFrameArray &operator=(const SBUIFrameArray &other)
    {
        if (&other != this)
        {
            clear();
            Insert(other, 0);
        }
        return *this;
    }
    T *m_cursor;
    bool m_dirty;
    bool m_cursorValid;
    int m_index;
};

template <> __forceinline void SBUIFrameArray<int>::ResizeForInsert(unsigned count)
{
    reinterpret_cast<RHUnk0055b830 *>(this)->Resize(count);
}

class RHUnk00627cc0
{
public:
    ~RHUnk00627cc0();
    RHUnk00627cc0 &operator=(const RHUnk00627cc0 &other);
    unsigned long m_type;
    unsigned short m_key;
    unsigned short m_opacity;
    unsigned long m_08;
    unsigned long m_0c;
    SBUIFrameArray<int> m_values;
    char m_2c[4];
    SBUIFrameArray<int> m_durations;
    char m_4c[4];
    SBGeoVector2D m_point;
};

// FUNCTION: GAME 0x00627cc0
inline RHUnk00627cc0::~RHUnk00627cc0()
{
}

class RHUnk00628480
{
public:
    bool FUN_00628480();
    char m_00[4];
    unsigned short m_frame;
    unsigned short m_value;
    unsigned short m_tick;
    char m_0a[6];
    RHUnk00627cc0 *m_frames;
};

#endif
