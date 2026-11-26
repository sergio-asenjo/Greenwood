#include "SBNullstr.h"
#include "RHSoundSourceManager.h"

// TEMPLATE: GAME 0x004582d0 FOLDED
// ?insert@?$vector@PAVRHSoundSource@@V?$allocator@PAVRHSoundSource@@@std@@@std@@QAEXPAPAVRHSoundSource@@IABQAV3@@Z

// LIBRARY: GAME 0x0059fbc0 FOLDED
// ?size@?$vector@PAVRHSoundSource@@V?$allocator@PAVRHSoundSource@@@std@@@std@@QBEIXZ

// TEMPLATE: GAME 0x005008e0 FOLDED
// ?_Destroy@?$vector@PAVRHSoundSource@@V?$allocator@PAVRHSoundSource@@@std@@@std@@IAEXPAPAVRHSoundSource@@0@Z

// TEMPLATE: GAME 0x004fe420 FOLDED
// ?_Ucopy@?$vector@PAVRHSoundSource@@V?$allocator@PAVRHSoundSource@@@std@@@std@@IAEPAPAVRHSoundSource@@PBQAV3@0PAPAV3@@Z

// TEMPLATE: GAME 0x004fe450 FOLDED
// ?_Ufill@?$vector@PAVRHSoundSource@@V?$allocator@PAVRHSoundSource@@@std@@@std@@IAEXPAPAVRHSoundSource@@IABQAV3@@Z
#include "RHSoundCacheCore.h"
#include "RHSoundCacheEntry.h"
#include "RHTreeDec.h"
#include "RHCampaignPointerArray.h"

template<> inline unsigned RHCampaignPointerArray<RHSoundSource *>::SizeForGrowth()
{
    return size();
}

DECOMP_SIZE_ASSERT(SBGeoPoint2D, 0x08)
DECOMP_SIZE_ASSERT(RHSoundSourcePointStorage, 0x10)
DECOMP_SIZE_ASSERT(RHSoundSourcePoints, 0x24)
DECOMP_SIZE_ASSERT(RHSoundSourceFields, 0x3c)
DECOMP_SIZE_ASSERT(RHSoundSource, 0x50)
DECOMP_SIZE_ASSERT(RHSoundSourceArray, 0x20)
DECOMP_SIZE_ASSERT(RHSoundSourceIterator, 0x04)
DECOMP_SIZE_ASSERT(RHSoundSourceManager, 0x24)

// FUNCTION: GAME 0x005b3880
RHSoundSource::RHSoundSource() : m_04(0), m_08(1), m_0c(-1), m_4c(false)
{
}

// FUNCTION: GAME 0x005b49d0
RHSoundSourceManager::RHSoundSourceManager(RHSoundCache *cache)
{
    *(RHSoundCache **)m_00 = cache;
}

// FUNCTION: GAME 0x005b4a00
RHSoundSourceManager::~RHSoundSourceManager()
{
    unsigned short count = m_sources.GetSize();
    unsigned int index = 0;
    if (count > 0)
    {
        unsigned int remaining = count;
        do
        {
            RHSoundSource *source = m_sources[index];
            if (source)
            {
                source->RHSoundSource::~RHSoundSource();
                operator delete(source);
            }
            ++index;
            --remaining;
        }
        while (remaining);
    }
    m_sources.RemoveAll();
}

// FUNCTION: GAME 0x005b4ae0
void RHSoundSourceManager::RHUnk005b4ae0()
{
    for (short index = m_sources.GetSize() - 1; index >= 0; --index)
        FUN_005b4f00(m_sources[index]);
    m_sources.RemoveAll();
}

void FUN_005e1d50(SBFile &file, unsigned long tag, int level);
void FUN_005e20c0(SBFile &file);

// FUNCTION: GAME 0x005b4b50
void RHSoundSourceManager::FUN_005b4b50(void *input, void *mask, void *output)
{
    SBFile &file = *(SBFile *)input;
    FUN_005e1d50(file, 0x4c4f5544, 2);
    unsigned short count;
    file.Access(&count, 2);
    for (unsigned int index = 0; (unsigned short)index < count; ++index) {
        RHSoundSourceArray &sources = m_sources;
        RHSoundSource *source = new RHSoundSource;
        source->FUN_005b3f30(file);
        if (source->m_04 & (unsigned long)mask) {
            unsigned long id = source->m_0c;
            ((RHSoundSourceIDTree *)output)->FUN_005b52f0(id);
        }
        else {
            delete source;
            source = 0;
        }
        sources.InsertCount(sources.end(), 1, source);
        sources.m_changed = true;
    }
    FUN_005e20c0(file);
}

// FUNCTION: GAME 0x005b4db0
void RHSoundSourceManager::FUN_005b4db0()
{
    unsigned int count = m_sources.GetSize();
    for (unsigned int index = 0; index < count; ++index)
    {
        RHSoundSource *source = m_sources[index];
        if (source)
        {
            unsigned long id = source->m_0c;
            RHSoundCache *cache = *(RHSoundCache **)m_00;
            RHSoundCacheEntry *entry = cache->GetSourceCacheEntryForID(id);
            entry->m_loop = source->m_08 == 1;
        }
    }
}

// FUNCTION: GAME 0x005b4e00
RHSoundSource *RHSoundSourceManager::GetSoundSource(unsigned short id)
{
    if (id >= m_sources.GetSize())
        SBAssert(1,
                 // STRING: GAME 0x006b86cc
                 "P:\\Robin Hood\\RHsoundsourcemanager.cpp", 0xa4,
                 // STRING: GAME 0x006b86f4
                 "Invalid sound source ID !");
    return m_sources[id];
}

// FUNCTION: GAME 0x005b4e60
bool RHSoundSourceManager::AddSoundSource(RHSoundSource *source)
{
    RHSoundSourceArray &list = m_sources;
    short id = list.Find(source);
    if (id == -1)
    {
        source->m_4c = false;
        list.InsertLast(source);
        return true;
    }
    SBAssert(0, "P:\\Robin Hood\\RHsoundsourcemanager.cpp", 0xc2,
             // STRING: GAME 0x006b8710
             "Sound source already managed", source->m_0c);
    return false;
}

// FUNCTION: GAME 0x005b4f00
bool RHSoundSourceManager::FUN_005b4f00(RHSoundSource *source)
{
    bool result = true;
    if (source)
    {
        short index = m_sources.Find(source, result);
        if (index != -1)
        {
            RHSoundSource *owned = m_sources[index];
            if (owned)
            {
                owned->RHSoundSource::~RHSoundSource();
                operator delete(owned);
            }
            m_sources[index] = 0;
        }
        else
            result = false;
    }
    return result;
}

// FUNCTION: GAME 0x005b5000
bool RHSoundSourceManager::Serialize(SBFile &file)
{
    // STRING: GAME 0x006b8730
    RHSerializeName(file, "RHSoundSourceManager");
    int count;
    unsigned int index;
    RHSoundSource *source;
    int id;
    int resource;
    if (file.m_bLoading)
    {
        RHUnk005b4ae0();
        if (file.Access(&count, 2) < 0)
        {
            SBString *error = file.GetError();
            SBAssert(0, "P:\\Robin Hood\\RHsoundsourcemanager.cpp", 0x115,
                     "Serialize failed reason is %s", error->m_chars ? error->m_chars : "");
            return false;
        }
        for (index = 0; (unsigned short)index < (unsigned short)count; ++index)
        {
            if (file.Access(&id, 2) < 0)
            {
                SBString *error = file.GetError();
                SBAssert(0, "P:\\Robin Hood\\RHsoundsourcemanager.cpp", 0x119,
                         "Serialize failed reason is %s", error->m_chars ? error->m_chars : "");
                return false;
            }
            if ((short)id != -1)
            {
                source = new RHSoundSource;
                source->Serialize(file);
                if (file.Access(&resource, 4) < 0)
                {
                    SBString *error = file.GetError();
                    SBAssert(0, "P:\\Robin Hood\\RHsoundsourcemanager.cpp", 0x120,
                             "Serialize failed reason is %s", error->m_chars ? error->m_chars : "");
                    return false;
                }
            }
            else
                source = 0;
            m_sources.InsertLast(source);
        }
    }
    else
    {
        id = -1;
        count = m_sources.GetSize();
        if (file.Access(&count, 2) < 0)
        {
            SBString *error = file.GetError();
            SBAssert(0, "P:\\Robin Hood\\RHsoundsourcemanager.cpp", 0x131,
                     "Serialize failed reason is %s", error->m_chars ? error->m_chars : "");
            return false;
        }
        for (index = 0; (unsigned short)index < (unsigned short)count; ++index)
        {
            source = m_sources[(unsigned short)index];
            if (source)
            {
                if (file.Access(&index, 2) < 0)
                {
                    SBString *error = file.GetError();
                    SBAssert(0, "P:\\Robin Hood\\RHsoundsourcemanager.cpp", 0x139,
                             "Serialize failed reason is %s", error->m_chars ? error->m_chars : "");
                    return false;
                }
                source->Serialize(file);
                resource = source->m_0c;
                if (file.Access(&resource, 4) < 0)
                {
                    SBString *error = file.GetError();
                    SBAssert(0, "P:\\Robin Hood\\RHsoundsourcemanager.cpp", 0x13d,
                             "Serialize failed reason is %s", error->m_chars ? error->m_chars : "");
                    return false;
                }
            }
            else if (file.Access(&id, 2) < 0)
            {
                SBString *error = file.GetError();
                SBAssert(0, "P:\\Robin Hood\\RHsoundsourcemanager.cpp", 0x141,
                         "Serialize failed reason is %s", error->m_chars ? error->m_chars : "");
                return false;
            }
        }
    }
    return true;
}

void RHSoundSourceManager::Emit(SBFile &file, RHSoundSource *source, unsigned short id)
{
    RHSoundSourceManager manager(0);
    GetSoundSource(id);
    AddSoundSource(source);
    Serialize(file);
}

class RHUnk00597a70;
void FUN_0059fb00(RHUnk00597a70 **, RHUnk00597a70 *const &);

// FUNCTION: GAME 0x005b52f0
RHSoundSourceIDTree::Pair RHSoundSourceIDTree::FUN_005b52f0(const unsigned long &value)
{
    Node *parent = m_head;
    Node *node = parent->m_parent;
    bool left = true;
    {
        RHUnk00641782Lock lock;
        while (node != (Node *)g_unk0x006c1088)
        {
            parent = node;
            left = value < node->m_key;
            node = left ? node->m_left : node->m_right;
        }
    }
    if (*(bool *)&m_08)
    {
        Pair result(FUN_005b5420(node, parent, value), true);
        return result;
    }
    Iterator previous(parent);
    if (left)
    {
        if (previous.m_node == m_head->m_left)
        {
            Pair result(FUN_005b5420(node, parent, value), true);
            return result;
        }
        ((RHTreeDec005b5720 *)&previous)->FUN_005b5720();
    }
    if (previous.m_node->m_key < value)
    {
        Pair result(FUN_005b5420(node, parent, value), true);
        return result;
    }
    Pair result(previous, false);
    return result;
}

// FUNCTION: GAME 0x005b5420
RHSoundSourceIDTree::Iterator RHSoundSourceIDTree::FUN_005b5420(Node *x, Node *y, const unsigned long &value)
{
    RHUnk00641782Lock lock;
    Node *z = (Node *)operator new(sizeof(Node));
    z->m_parent = y;
    z->m_color = 0;
    z->m_left = (Node *)g_unk0x006c1088;
    z->m_right = (Node *)g_unk0x006c1088;
    FUN_0059fb00((RHUnk00597a70 **)&z->m_key, *(RHUnk00597a70 *const *)&value);
    ++m_size;
    if (y == m_head || x != (Node *)g_unk0x006c1088 || value < y->m_key)
    {
        y->m_left = z;
        if (y == m_head)
        {
            Root() = z;
            m_head->m_right = z;
        }
        else if (y == m_head->m_left)
            m_head->m_left = z;
    }
    else
    {
        y->m_right = z;
        if (y == m_head->m_right)
            m_head->m_right = z;
    }
    for (x = z; x != Root() && x->m_parent->m_color == 0; )
        if (x->m_parent == Node::Left(x->m_parent->m_parent))
        {
            y = x->m_parent->m_parent->m_right;
            if (y->m_color == 0)
            {
                x->m_parent->m_color = 1;
                y->m_color = 1;
                x->m_parent->m_parent->m_color = 0;
                x = x->m_parent->m_parent;
            }
            else
            {
                if (x == x->m_parent->m_right)
                {
                    x = x->m_parent;
                    Lrotate(x);
                }
                x->m_parent->m_color = 1;
                x->m_parent->m_parent->m_color = 0;
                Rrotate(x->m_parent->m_parent);
            }
        }
        else
        {
            y = Node::Left(x->m_parent->m_parent);
            if (y->m_color == 0)
            {
                x->m_parent->m_color = 1;
                y->m_color = 1;
                x->m_parent->m_parent->m_color = 0;
                x = x->m_parent->m_parent;
            }
            else
            {
                if (x == x->m_parent->m_left)
                {
                    x = x->m_parent;
                    Rrotate(x);
                }
                x->m_parent->m_color = 1;
                x->m_parent->m_parent->m_color = 0;
                Lrotate(x->m_parent->m_parent);
            }
        }
    Root()->m_color = 1;
    return Iterator(z);
}

void EmitSoundSourceIDTree(RHSoundSourceIDTree &tree, const unsigned long &value)
{
    tree.FUN_005b5420(0, 0, value);
    tree.FUN_005b52f0(value);
}
