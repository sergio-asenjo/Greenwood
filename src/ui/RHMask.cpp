#include "SBNullstr.h"
#include "RHMask.h"
#include "RHGame.h"
#include "RHGameMenuCalls.h"
#include "RHMenuCloseCalls.h"

DECOMP_SIZE_ASSERT(RHMobileUnk00611360, 0x24)
DECOMP_STATIC_ASSERT(offsetof(RHMask, m_points28) == 0x28)
DECOMP_STATIC_ASSERT(offsetof(RHMask, m_points4c) == 0x4c)
DECOMP_STATIC_ASSERT(offsetof(RHMask, m_obstacles) == 0x70)

template<class T> static inline T *CopyConstructRange(const T *first, const T *last, T *next)
{
    void (*construct)(T *, const T &) = &std::_Construct;
    for (; first != last; ++next, ++first)
        construct(next, *first);
    return next;
}

template<> void SBArray<RHUnk005a3450 *>::InsertCount(RHUnk005a3450 **position, unsigned count, RHUnk005a3450 *const &value)
{
    typedef RHUnk005a3450 *T;
    void (*construct)(T *, const T &) = &std::_Construct;
    if ((unsigned)(_End - _Last) < count) {
        unsigned capacity = size() + (count < size() ? size() : count);
        T *storage = std::_Allocate((int)capacity, (T *)0);
        T *next = CopyConstructRange(_First, position, storage);
        for (unsigned i = 0; i < count; ++i)
            construct(next + i, value);
        CopyConstructRange(position, _Last, next + count);
        _Destroy(_First, _Last);
        allocator.deallocate(_First, _End - _First);
        _End = storage + capacity;
        _Last = storage + size() + count;
        _First = storage;
    } else if ((unsigned)(_Last - position) < count) {
        CopyConstructRange(position, _Last, position + count);
        unsigned remaining = count - (_Last - position);
        for (T *next = _Last; remaining; --remaining, ++next)
            construct(next, value);
        std::fill(position, _Last, value);
        _Last += count;
    } else if (count > 0) {
        typedef std::vector<T> Base;
        T *(Base::*copy)(const T *, const T *, T *) = &SBArray::_Ucopy;
        (this->*copy)(_Last - count, _Last, _Last);
        std::copy_backward(position, _Last - count, _Last);
        std::fill(position, position + count, value);
        _Last += count;
    }
}

namespace std {
template<> RHUnk005a3450 **vector<RHUnk005a3450 *>::erase(RHUnk005a3450 **first, RHUnk005a3450 **last)
{
    typedef RHUnk005a3450 *T;
    T *(*copy)(const T *, const T *, T *) = &std::copy;
    T *next = copy(last, end(), first);
    void (_Myt::*destroy)(T *, T *) = &_Myt::_Destroy;
    (this->*destroy)(next, end());
    _Last = next;
    return first;
}
}

template<> SBArray<RHUnk005a3450 *>::~SBArray()
{
    erase(begin(), end());
}

// STRING: GAME 0x006b08ac
static const char RHMaskFile[] = "P:\\Robin Hood\\RHmask.cpp";
// STRING: GAME 0x006b08c8
static const char RHMaskObstacleError[] = "VERBOTEN : Obstacle-mask with no obstacle associated !";

// FUNCTION: GAME 0x00523b20
RHMask::RHMask()
{
    m_data = 0;
    m_size = 0;
    m_00 = true;
}

// SYNTHETIC: GAME 0x00523ba0
// RHMobileUnk00611360::~RHMobileUnk00611360

// FUNCTION: GAME 0x00523c60
RHMask::~RHMask()
{
    delete[] m_data;
}

// STUB: GAME 0x00523df0
void RHMask::InitializeFromProtoStream(SBFile &file, RHFastFindGrid *grid)
{
    unsigned char flags;
    char marker;
    unsigned short count;
    short x, y;
    unsigned short obstacleCount;
    unsigned short obstacleIndex;
    file.Access(&flags, 1);
    m_flags = flags;
    unsigned int bytes = 1;
    if (m_flags & 1)
    {
        file.Access(&marker, bytes);
        file.Access(&count, 2);
        bytes = 3;
        for (unsigned i = 0; (unsigned short)i < count; ++i)
        {
            file.Access(&x, 2);
            file.Access(&y, 2);
            bytes += 4;
            m_points28.FUN_00611100(SBGeoPoint2D((float)x, (float)y));
            if ((unsigned short)i == 0)
                m_1c = (float)y;
            else if ((float)y > m_1c)
                m_1c = (float)y;
        }
        file.Access(&marker, 1);
    }
    if ((m_flags >> 1) & 1)
    {
        file.Access(&marker, 1);
        file.Access(&count, 2);
        bytes += 2;
        for (unsigned i = 0; (unsigned short)i < count; ++i)
        {
            file.Access(&x, 2);
            file.Access(&y, 2);
            bytes += 4;
            m_points4c.FUN_00611100(SBGeoPoint2D((float)x, (float)y));
            if ((unsigned short)i == 0)
                m_1c = (float)y;
            else if ((float)y > m_1c)
                m_1c = (float)y;
        }
        file.Access(&marker, 1);
    }
    file.Access(&x, 2);
    file.Access(&y, 2);
    m_box.SetMin(SBGeoPoint2D((float)x, (float)y));
    file.Access(&x, 2);
    file.Access(&y, 2);
    m_box.SetMax(m_box.Min().Unk005fc190(SBGeoVector2D((float)x, (float)y)));
    file.Access(&m_size, 2);
    m_data = new unsigned char[m_size];
    file.Access(m_data, m_size);
    if ((m_flags >> 4) & 1)
    {
        file.Access(&obstacleCount, 2);
        if (obstacleCount == 0)
        {
            m_flags &= ~2;
            SBAssert(0, RHMaskFile, 344, RHMaskObstacleError);
        }
        for (unsigned i = 0; (unsigned short)i < obstacleCount; ++i)
        {
            file.Access(&obstacleIndex, 2);
            m_obstacles.AppendValue(grid->m_layerRecords.First()->m_obstacles[obstacleIndex]);
        }
    }
}

// FUNCTION: GAME 0x005243a0
bool RHMask::IsAppliedToPointCharacter(const SBGeoPoint2D &point) const
{
    SBGeoSegment2D segment(SBGeoPoint2D(0, 0), SBGeoPoint2D(0, 0));
    RHMobileUnk00611360 &line = const_cast<RHMobileUnk00611360 &>(m_points28);
    unsigned long last = ((RHMobileUnk00611360 &)line).FUN_00610f30();
    if (point.GetX() >= line.FUN_006112c0(0).GetX() && point.GetX() <= line.FUN_006112c0(--last).GetX())
    {
        unsigned long index = 1;
        while (point.m_x > line.FUN_006112c0(index).m_x)
            ++index;
        const SBGeoPoint2D &second = line.FUN_006112c0(index);
        const SBGeoPoint2D &first = line.FUN_006112c0(index - 1);
        segment.First() = first;
        segment.Second() = second;
        if (const_cast<RHMobileUnk006100e0 &>(segment.Line()).FUN_00610520(point.GetX()) > point.GetY())
            return true;
        return false;
    }
    return false;
}

// FUNCTION: GAME 0x00524530
bool RHMask::IsAppliedToPointProjectile(const SBGeoPoint2D &point) const
{
    SBGeoSegment2D segment(SBGeoPoint2D(0, 0), SBGeoPoint2D(0, 0));
    RHMobileUnk00611360 &line = const_cast<RHMobileUnk00611360 &>(m_points4c);
    unsigned long last = ((RHMobileUnk00611360 &)line).FUN_00610f30();
    if (point.GetX() >= line.FUN_006112c0(0).GetX() && point.GetX() <= line.FUN_006112c0(--last).GetX())
    {
        unsigned long index = 1;
        while (point.m_x > line.FUN_006112c0(index).m_x)
            ++index;
        const SBGeoPoint2D &second = line.FUN_006112c0(index);
        const SBGeoPoint2D &first = line.FUN_006112c0(index - 1);
        segment.First() = first;
        segment.Second() = second;
        if (const_cast<RHMobileUnk006100e0 &>(segment.Line()).FUN_00610520(point.GetX()) > point.GetY())
            return true;
        return false;
    }
    return false;
}

// Parked at 0.7500: loop index and obstacle count take swapped callee-saved registers (target index edi, count ebp).
// FUNCTION: GAME 0x005246c0
bool RHMask::IsAppliedToPoint(const RHUnk00613e90 &point, bool flag) const
{
    SBGeoPoint2D position(point.x, point.y);
    if (IsAppliedToPointProjectile(position))
        return true;
    if (m_flags & 0x10)
    {
        unsigned int count = m_obstacles.size();
        for (unsigned int i = 0; i < count; ++i)
        {
            RHMaskObstacle *obstacle = (RHMaskObstacle *)m_obstacles[i];
            if (obstacle->m_24.FUN_00608400(position) && obstacle->m_7c.FUN_0060c660(position))
            {
                if (flag)
                {
                    if (obstacle->m_100.FUN_005df9e0(position.m_x, position.m_y) > point.z)
                        return true;
                }
                else if (obstacle->m_a8.FUN_005df9e0(position.m_x, position.m_y) > point.z + 0.1f)
                    return true;
            }
        }
    }
    return false;
}

// FUNCTION: GAME 0x00524800
unsigned char RHMask::FUN_00524800(unsigned long index)
{
    return m_data[index];
}

// TEMPLATE: GAME 0x00524840
// ?erase@?$vector@VSBGeoPoint2D@@V?$allocator@VSBGeoPoint2D@@@std@@@std@@QAEPAVSBGeoPoint2D@@PAV3@0@Z

class RHUnk0048a970
{
public:
    void Unk(int);
};

class RHUnk00524910
{
public:
    bool FUN_00524930(int value);
    void FUN_00524910(int value);
};

// FUNCTION: GAME 0x00524910
void RHUnk00524910::FUN_00524910(int value)
{
    if (FUN_00524930(value))
        ((RHUnk0048a970 *)this)->Unk(value);
}

struct RHMaskMenuEvent
{
    int m_type;
    void *m_widget;
    void *m_data;
};

struct RHMaskMenuBlazonProfile
{
    char m_00[0x6e];
    unsigned short m_6e;
};

struct RHMaskMenuBlazon
{
    RHMaskMenuBlazonProfile *m_00;
    unsigned short m_04;
    unsigned short m_06;
};

struct RHMaskMenuDescription
{
    char m_00[0xb8];
    RHMenuCampaignMap *m_b8;
};

class RHMaskMenuCalls
{
public:
    bool FUN_00525040(int message, void *widget, void *data);
    char m_00[0xb8];
    RHMaskMenuDescription *m_b8;
    char m_bc[0x384];
    RHMaskMenuBlazon *m_440;
};

// FUNCTION: GAME 0x00524930
bool RHUnk00524910::FUN_00524930(int value)
{
    RHMaskMenuEvent *event = (RHMaskMenuEvent *)value;
    bool handled = false;
    if (event->m_type == 2 && event->m_widget == (char *)this + 0x140)
        handled = ((RHMaskMenuCalls *)this)->FUN_00525040(2, event->m_widget, event->m_data);
    if (event->m_type == 2 && event->m_widget == (char *)this + 0x240)
        handled = ((RHMenuCloseCalls *)this)->FUN_0052b520(2, event->m_widget, event->m_data);
    return handled;
}

#include "RHCampaignValueCalls.h"

class RHUnk00450b60
{
public:
    void Unk(int property, int amount);
};

class RHScriptBatchCalls
{
public:
    void Unk004520e0(int index, int value);
};

extern RHUnk0048a970 *g_unk0x6c0b3c;
extern RHUnk00452030 *g_unk0x6c07fc;

// FUNCTION: GAME 0x00525040
bool RHMaskMenuCalls::FUN_00525040(int, void *, void *)
{
    RHUnk0048a970 *game = g_unk0x6c0b3c;
    RHUnk00452030 *campaign = g_unk0x6c07fc;
    int money = campaign->Get(1);
    ((RHScriptBatchCalls *)campaign)->Unk004520e0(1, money - m_440->m_06);
    ((RHUnk00450b60 *)campaign)->Unk(3, 1);
    m_440->m_06 += m_440->m_00->m_6e;
    ((RHGameMenuCalls *)this)->FUN_00544b30();
    RHMaskMenuDescription *description = m_b8;
    ((RHGame *)game)->UpdateBlazons(description->m_b8, (RHMenuMissionDescription *)description, 0, false);
    return true;
}

void RHMask::Emit(SBFile &file, RHFastFindGrid *grid)
{
    FUN_00524800(0);
    InitializeFromProtoStream(file, grid);
}
