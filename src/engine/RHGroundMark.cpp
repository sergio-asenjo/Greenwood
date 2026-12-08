// RHGroundMark.cpp — translation unit with __FILE__ evidence at 0x0051c380
// ("P:\Robin Hood\RHgroundmark.cpp", symbols/functions-by-file.tsv).
//
// BINDING (0x0051c380 -> RHGroundMark::Serialize(SBFile&)):
//   - TU:        rhgroundmark.cpp (embedded __FILE__ string 0x006b0638).
//   - Class:     RHGroundMark (symbols/oracle-correlation.tsv: rhgroundmark ->
//                class RHGroundMark, 11 methods).
//   - Method:    RHGroundMark::Serialize(SBFile&) — the only serializer in the
//                TU (symbols/mac-functions-by-file.tsv: 0x0013946c Serialize).
//   - Signals:
//       * the first act writes the tag "RHGroundMark" (string 0x006b0658) via
//         0x005e1b70;
//       * a write path (file.m_bLoading == 0) that walks the SBList at this+0x14
//         and serialises each RHGroundInfo (an 8-byte SBGeoPoint2D plus two
//         unsigned shorts) — copy via 0x005fc090 (SBGeoPoint2D::operator=) and
//         the two Access calls;
//       * a read path that clears the list via 0x0051c7c0, reads a count, then
//         loops serialising each element and linking a new node through the
//         inlined list insert: operator new 0x006428b5 (size 0x14) plus the
//         RHGroundInfo copy ctor 0x00606040 (calls SBGeoPoint2D copy ctor
//         0x005fc040);
//       * the EH frame (handler 0x00663439) around the RHGroundInfo local at
//         [esp+0x20] (point ctor 0x005fc030 / dtor 0x005fc080).
//     This matches the Mac oracle's structure (SBList::GoTo on the write path,
//     std::list/__clear + insert on the read path).
//
// STATUS: BLOCKED — not a byte match (binding is solid; logic reproduced).
// The residual is the stack-frame / EH layout, the same family as
// RHTitbits::Serialize:
//   * target frame:  `sub esp, 0x1c`; locals at [esp+0x10] (count),
//     [esp+0x14], [esp+0x18], [esp+0x1c] and the 12-byte RHGroundInfo at
//     [esp+0x20]; EH state dword at [esp+0x34].
//   * VC6 at this source shape emits `sub esp, 0x14`: it elides two of the
//     three 4-byte slots before the element local, so every [esp+N] shifts by 8.
//     Isolate-probes (two out-of-line object locals, by-value insert result,
//     explicit iterator temporaries, `this` in a local reference) all reproduce
//     a 0x14 frame; the target's extra 8 bytes are VC6 EH bookkeeping for the
//     inlined list insert that this compiler does not materialise from any
//     tested source shape.
//   * Register residual (a consequence of the frame): target keeps `this` in
//     `esi` and the write-loop counter in `ebp`; we get `this` in `ebp` and the
//     counter in `ebx`.
// Kept as STUB so reccmp does not count it; the reconstruction is for reference.

#include "RHGroundMark.h"
#include "SBGeoBoundingBox2DCore.h"
#include "RHUnk005fc3b0.h"
#include "RHSpriteCore.h"
#include "SBDrawManagerCore.h"

extern SBDrawManager *g_unk0x6c11d0;
extern RHFrameHolder *g_unk0x006c0b1c;

#include "RHEngineWidenedCalls.h"

class RHGroundMarkSpriteDelete
{
public:
    virtual void *Destroy(unsigned flags) = 0;
};

// FUNCTION: GAME 0x0051bbb0
RHGroundMark::RHGroundMark()
{
    m_drawManager = g_unk0x6c11d0;
    m_spriteBank = g_unk0x006c0b1c;
    m_sprite = new RHSprite(0);
    m_surface = -1;
}

// FUNCTION: GAME 0x0051bc70
void *RHGroundMark::FUN_0051bc70(unsigned flags)
{
    this->~RHGroundMark();
    if (flags & 1)
        operator delete(this);
    return this;
}

// FUNCTION: GAME 0x0051bc90
RHGroundMark::~RHGroundMark()
{
    if (m_surface != -1)
        ((SBDrawManager *)m_drawManager)->FUN_005e5160(m_surface);
    if (m_sprite)
        ((RHGroundMarkSpriteDelete *)m_sprite)->Destroy(1);
}

#include "SBGeoVector2D.h"
#include "RHMobileVectorArray.h"
#include "RHFrameHolder.h"

DECOMP_SIZE_ASSERT(RHMobileVectorArray, 0x24)
DECOMP_STATIC_ASSERT(offsetof(RHMobileVectorArray, m_14) == 0x14)
DECOMP_STATIC_ASSERT(offsetof(RHMobileVectorArray, m_1c) == 0x1c)

class RHMapResources;
extern RHMapResources *g_unk0x006c1840;
SBGeoVector2D FUN_005fc580(const SBGeoVector2D &, float);

// FUNCTION: GAME 0x0051bd90
unsigned long RHGroundMark::LoadFromResource()
{
    RHMobileVectorArray offsets;
    RHUnk005fc3b0 size;
    unsigned short count;
    unsigned long first = ((RHFrameHolder *)m_spriteBank)->AddRowFromResource(
        (SBResourceManager *)g_unk0x006c1840, 0x44, count,
        offsets);
    m_sprite->FUN_005bad10(first, 6, 2, 0, &offsets);
    m_surface = m_drawManager->Unk005e4ed0(
        m_sprite->FUN_005bdd50(), m_sprite->FUN_005bdd70(), 0, false);
    size.FUN_005fc430(FUN_005fc580(SBGeoVector2D((float)m_sprite->FUN_005bdd50(),
        (float)m_sprite->FUN_005bdd70()), 0.5f));
    m_sprite->AssignBox(SBGeoBoundingBox2D(-size, size));
    return 0;
}


// Parked: source address uses edx rather than eax at element construction.
// STUB: GAME 0x0051bfb0
bool RHGroundMark::AddGroundMark(const SBGeoPoint2D &point, unsigned short type)
{
    RHGroundInfo info;
    (SBGeoPoint2D &)info = point.FUN_005fc200(((RHSpritePositionCalls *)((char *)m_sprite + 4))->FUN_004a4a10());
    info.m_a = 0;
    info.m_b = type;
    m_list.insert(RHGroundInfoIter(m_list.m_head->m_next), info);
    return true;
}

#include "RHEngine.h"

DECOMP_SIZE_ASSERT(RHGroundInfo, 0xc)
DECOMP_STATIC_ASSERT(offsetof(RHGroundMark, m_list) == 0x14)
DECOMP_STATIC_ASSERT(offsetof(RHFrameHolder, m_48) == 0x48)
DECOMP_STATIC_ASSERT(offsetof(RHEngine, m_frameCount) == 0x4a94)
DECOMP_STATIC_ASSERT(offsetof(RHPositionInterface, m_0) == 0)
DECOMP_STATIC_ASSERT(offsetof(RHSprite, m_0) == 4)

static inline RHPositionInterface *GroundMarkPosition(RHSprite *sprite)
{
    return reinterpret_cast<RHPositionInterface *>(reinterpret_cast<char *>(sprite) + offsetof(RHSprite, m_0));
}

// STUB: GAME 0x0051c0d0
bool RHGroundMark::RefreshMark(unsigned long surface, float scale, const SBGeoBoundingBox2D &view)
{
    RHspriteRenderingInfo rendering;
    SBGeoBoundingBox2D source;
    SBGeoBoundingBox2D destination;
    RHGroundInfo info;
    for (unsigned short index = 0; index < m_list.m_count; ++index)
    {
        RHGroundInfoList &marks = m_list;
        marks.GoTo(index);
        info = marks.m_cur->m_data;
        RHPositionInterface *position = GroundMarkPosition(m_sprite);
        position->m_18.m_x = (float)floor(info.m_x);
        position->m_18.m_y = (float)floor(info.m_y);
        position->m_4 = 4;
        RHPositionInterface *layerPosition = GroundMarkPosition(m_sprite);
        layerPosition->SetLayer(info.m_b);
        if (m_sprite->FUN_005b9b60(view, scale))
        {
            RHPositionInterface *mapPosition = GroundMarkPosition(m_sprite);
            rendering.m_masks = 1;
            rendering.m_surface = m_surface;
            mapPosition->ComputePositionMap();
            RHSprite *sprite = m_sprite;
            unsigned short frame = info.m_a;
            sprite->FUN_005bd450();
            sprite->m_184 = 0;
            sprite->m_186 = frame;
            if (!(g_pEngine->m_frameCount & 1))
                ++info.m_a;
            RHSprite *renderSprite = m_sprite;
            renderSprite->CreateTargetSprite(rendering);
            if (m_sprite->FUN_005ba130(view, scale, source, destination))
            {
                unsigned short opacity = g_unk0x006c0b1c->m_48;
                SBGeoBoundingBox2D *sourceBox = &source;
                SBGeoBoundingBox2D *destinationBox = &destination;
                m_drawManager->BlitAlphaKeying(m_surface, sourceBox, surface, destinationBox,
                    g_pEngine->FUN_004d2340(15), opacity, 1);
            }
        }
        if (info.m_a == 6)
        {
            marks.GoTo(index);
            RHGroundInfoNode *current = marks.m_cur;
            RHGroundInfoIter cursor(current);
            marks.Erase(cursor);
            marks.m_valid = true;
            --index;
        }
        else
        {
            marks.GoTo(index);
            RHGroundInfo &current = marks.m_cur->m_data;
            current = info;
        }
    }
    return true;
}

// Parked: serializer scalar-slot colouring and insertion EH temporaries differ.
// STUB: GAME 0x0051c380
bool RHGroundMark::Serialize(SBFile &file)
{
    RHGroundInfo info;
    unsigned long count;
    // STRING: GAME 0x6b0658
    RHSerializeName(file, "RHGroundMark");

    if (!file.m_bLoading)
    {
        count = m_list.m_count;
        if (file.Access(&count, 4) < 0)
        {
            SBString *err = file.GetError();
            const char *reason = err->m_chars ? err->m_chars : "";
            SBAssert(0,
                     // STRING: GAME 0x6b0638
                     "P:\\Robin Hood\\RHgroundmark.cpp",
                     197,
                     "Serialize failed reason is %s",
                     reason);
            return false;
        }
        for (unsigned int i = 0; i < count; i++)
        {
            RHGroundInfoList &list = m_list;
            list.GoTo(i);
            info = *(RHGroundInfo *)((char *)list.m_cur + 8);
            if (file.Access(&info.m_a, 2) < 0)
            {
                SBString *err = file.GetError();
                const char *reason = err->m_chars ? err->m_chars : "";
                SBAssert(0, "P:\\Robin Hood\\RHgroundmark.cpp", 202, "Serialize failed reason is %s", reason);
                return false;
            }
            if (file.Access(&info.m_b, 2) < 0)
            {
                SBString *err = file.GetError();
                const char *reason = err->m_chars ? err->m_chars : "";
                SBAssert(0, "P:\\Robin Hood\\RHgroundmark.cpp", 203, "Serialize failed reason is %s", reason);
                return false;
            }
            info.Serialize(file);
        }
    }
    else
    {
        RHGroundInfoList &list = m_list;
        list.Clear(list.begin(), list.end());
        list.m_valid = true;
        if (file.Access(&count, 4) < 0)
        {
            SBString *err = file.GetError();
            const char *reason = err->m_chars ? err->m_chars : "";
            SBAssert(0, "P:\\Robin Hood\\RHgroundmark.cpp", 211, "Serialize failed reason is %s", reason);
            return false;
        }
        for (unsigned int i = 0; i < count; i++)
        {
            if (file.Access(&info.m_a, 2) < 0)
            {
                SBString *err = file.GetError();
                const char *reason = err->m_chars ? err->m_chars : "";
                SBAssert(0, "P:\\Robin Hood\\RHgroundmark.cpp", 214, "Serialize failed reason is %s", reason);
                return false;
            }
            if (file.Access(&info.m_b, 2) < 0)
            {
                SBString *err = file.GetError();
                const char *reason = err->m_chars ? err->m_chars : "";
                SBAssert(0, "P:\\Robin Hood\\RHgroundmark.cpp", 215, "Serialize failed reason is %s", reason);
                return false;
            }
            info.Serialize(file);
            list.insert(list.end(), info);
        }
    }
    return true;
}

// FUNCTION: GAME 0x0051c720
void RHGroundInfoList::Dispose()
{
    RHGroundInfoNode *last = m_head;
    RHGroundInfoNode *current = last->m_next;
    while (current != last)
    {
        RHGroundInfoNode *node = current;
        current = current->m_next;
        node->m_prev->m_next = node->m_next;
        node->m_next->m_prev = node->m_prev;
        node->m_data.~RHGroundInfo();
        ::operator delete(node);
        --m_count;
    }
    ::operator delete(m_head);
    m_head = 0;
    m_count = 0;
}

// FUNCTION: GAME 0x0051c780
RHGroundInfoIter RHGroundInfoList::Erase(RHGroundInfoIter position)
{
    RHGroundInfoNode *node = (RHGroundInfoNode *)(position++).m_p;
    node->m_prev->m_next = node->m_next;
    node->m_next->m_prev = node->m_prev;
    node->m_data.~RHGroundInfo();
    ::operator delete(node);
    --m_count;
    return position;
}

// FUNCTION: GAME 0x0051c7c0
RHGroundInfoIter RHGroundInfoList::Clear(RHGroundInfoIter first, RHGroundInfoIter last)
{
    while (first.m_p != last.m_p)
    {
        RHGroundInfoNode *node = (RHGroundInfoNode *)(first++).m_p;
        node->m_prev->m_next = node->m_next;
        node->m_next->m_prev = node->m_prev;
        node->m_data.~RHGroundInfo();
        ::operator delete(node);
        --m_count;
    }
    return first;
}

void RHGroundMark::Emit(SBFile &file)
{
    RHGroundMark instance;
    LoadFromResource();
    AddGroundMark(m_list.m_point, 0);
    Serialize(file);
    instance.m_list.Clear(instance.m_list.begin(), instance.m_list.end());
    m_list.Dispose();
    m_list.Erase(m_list.end());
}
