// RHGroundMark — declarations shared by RHGroundMark.cpp (decompiled TU) and
// RHGroundMark_stubs.cpp (external-symbol stubs).
//
// BINDING (0x0051c380 -> RHGroundMark::Serialize(SBFile&)): see src/RHGroundMark.cpp.
//
// Member layout derived from the target instructions of
// RHGroundMark::Serialize (0x0051c380):
//   - +0x14: an SBList<RHGroundInfo> at +0x14 (head pointer at +0x04, count at
//     +0x08, cursor at +0x0c, valid flag at +0x10, index at +0x14);
//   - RHGroundInfo = SBGeoPoint2D (8 bytes) + two unsigned shorts.

#ifndef RHGROUNDMARK_H
#define RHGROUNDMARK_H

#include "SB.h"
#include "RHSectorActorList.h"
#include <memory>

#ifndef SBGEO_POINT2D_VIEW
#include "SBGeoPoint2D.h"
#endif

#include "RHGroundInfo.h"

struct RHGroundInfoNode
{
    RHGroundInfoNode *m_next;
    RHGroundInfoNode *m_prev;
    RHGroundInfo m_data;
};

class RHGroundInfoIter
{
public:
    void *m_p;
    RHGroundInfoIter() : m_p(0) {}
    RHGroundInfoIter(void *p) : m_p(p) {}
    RHGroundInfoIter operator++(int)
    {
        RHGroundInfoIter previous = *this;
        m_p = ((RHGroundInfoNode *)m_p)->m_next;
        return previous;
    }
};

class RHGroundInfoListStorage
{
public:
    RHGroundInfoListStorage(const std::allocator<RHGroundInfo> &allocator) : m_allocator(allocator)
    {
        RHGroundInfoNode *node = (RHGroundInfoNode *)::operator new(sizeof(RHGroundInfoNode));
        node->m_next = node;
        node->m_prev = node;
        m_head = node;
        m_count = 0;
    }
    ~RHGroundInfoListStorage()
    {
        RHGroundInfoNode *last = m_head;
        RHGroundInfoNode *current = last->m_next;
        while (current != last)
        {
            RHGroundInfoNode *node = current;
            current = current->m_next;
            node->m_prev->m_next = node->m_next;
            node->m_next->m_prev = node->m_prev;
            node->m_data.Destroy(0);
            ::operator delete(node);
            --m_count;
        }
        ::operator delete(m_head);
        m_head = 0;
        m_count = 0;
    }

    void insert(RHGroundInfoIter pos, const RHGroundInfo &value)
    {
        RHGroundInfoNode *next = (RHGroundInfoNode *)pos.m_p;
        RHGroundInfoNode *previous = next->m_prev;
        RHGroundInfoNode *node = (RHGroundInfoNode *)::operator new(sizeof(RHGroundInfoNode));
        node->m_next = next ? next : node;
        node->m_prev = previous ? previous : node;
        next->m_prev = node;
        node->m_prev->m_next = node;
        m_allocator.construct(&node->m_data, value);
        ++m_count;
    }

    std::allocator<RHGroundInfo> m_allocator;
    RHGroundInfoNode *m_head; // [0x04]
    int m_count;              // [0x08]
};

class RHGroundInfoList : public RHGroundInfoListStorage
{
public:
    RHGroundInfoList() : RHGroundInfoListStorage(std::allocator<RHGroundInfo>()), m_valid(true) {}
    // FUNCTION: GAME 0x0051c660
    ~RHGroundInfoList()
    {
        RHGroundInfoNode *last = m_head;
        RHGroundInfoNode *current = last->m_next;
        while (current != last)
        {
            RHGroundInfoNode *node = current;
            current = current->m_next;
            Erase(RHGroundInfoIter(node));
        }
    }
    RHGroundInfoNode *m_cur;
    bool m_valid;
    char m_pad1[3];
    int m_index;
    char m_18[8];
    SBGeoPoint2D m_point;
    unsigned short m_a;
    unsigned short m_b;

    __forceinline void GoTo(int index) { ((RHSectorActorList *)this)->Unk005c8e40(index); }
    RHGroundInfoIter Clear(RHGroundInfoIter first, RHGroundInfoIter last);
    RHGroundInfoIter Erase(RHGroundInfoIter position);
    void Dispose();

    RHGroundInfoIter end() { return RHGroundInfoIter(m_head); }
    RHGroundInfoIter begin() { return RHGroundInfoIter(m_head->m_next); }

    void insert(RHGroundInfoIter pos, const RHGroundInfo &value)
    {
        RHGroundInfoListStorage::insert(pos, value);
        m_valid = true;
    }
};

class RHSprite;
class SBDrawManager;
class RHFrameHolder;
class SBGeoBoundingBox2D;

// VTABLE: GAME 0x006790b4
class RHGroundMark
{
public:
    RHGroundMark();
    ~RHGroundMark();
    virtual void *FUN_0051bc70(unsigned flags);
    bool AddGroundMark(const SBGeoPoint2D &point, unsigned short type);
    unsigned long LoadFromResource();
    bool RefreshMark(unsigned long surface, float scale, const SBGeoBoundingBox2D &view);
    bool Serialize(SBFile &file);
    void Emit(SBFile &file);

    RHSprite *m_sprite;
    int m_surface;
    SBDrawManager *m_drawManager;
    RHFrameHolder *m_spriteBank;
    RHGroundInfoList m_list;
};

void RHSerializeName(SBFile &file, const char *name);
#endif
