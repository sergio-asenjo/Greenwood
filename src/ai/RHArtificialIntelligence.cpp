#include "SBNullstr.h"
#include "RHArtificialIntelligence.h"
#include "Decomp.h"
#include "RHFastFindArcheryArray.h"
#include "RHFastFindAmbushArray.h"
#include "RHFastFindGridCore.h"
#include "RHArtificialIntelligenceValueList.h"
#include "RHElementActorCivilianCore.h"
#include "RHElementActorSoldierCore.h"
#include "RHArtificialMalignityCore.h"
#include "RHSpriteListStorage.h"
#include "RHShadowPointNodeList.h"
#include "SBList.h"
#include "SBListTraversal.h"
#include "RHSectorBuilding.h"
#include "RHGate.h"
#include "RHElementObject.h"
#include "RHEngine.h"
#include "SBListFind.h"
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <wchar.h>
#include "RHPlayerProfileManagerStorage.h"
#include "RHPlayerProfileAccess.h"
#include "RHTitbitsCore.h"
#include "SBListCursor.h"
#include "RHOrderCore.h"

extern char g_consoleBabylon;
extern RHTitbits *g_unk0x6c10e8;

DECOMP_SIZE_ASSERT(RHArtificialIntelligenceActor, 0x54)
DECOMP_STATIC_ASSERT(offsetof(RHArtificialIntelligenceActor, m_flags) == 4)
DECOMP_STATIC_ASSERT(offsetof(RHArtificialIntelligenceActor, m_data) == 0x50)
DECOMP_STATIC_ASSERT(offsetof(RHArtificialIntelligence, m_npcActor) == 4)

// TEMPLATE: GAME 0x004e6c10 FOLDED
// ?clear@?$list@PAXV?$allocator@PAX@std@@@std@@QAEXXZ

// TEMPLATE: GAME 0x004e6c10 FOLDED
// ?clear@?$list@HV?$allocator@H@std@@@std@@QAEXXZ

// TEMPLATE: GAME 0x004e6c10 FOLDED
// ?clear@?$list@URHArtificialIntelligenceTriple@@V?$allocator@URHArtificialIntelligenceTriple@@@std@@@std@@QAEXXZ

// TEMPLATE: GAME 0x004e6c10 FOLDED
// ?clear@?$list@VRHStimulus@@V?$allocator@VRHStimulus@@@std@@@std@@QAEXXZ

// TEMPLATE: GAME 0x0046eb30 FOLDED
// ?erase@?$list@VRHStimulus@@V?$allocator@VRHStimulus@@@std@@@std@@QAE?AViterator@12@V312@@Z

// TEMPLATE: GAME 0x004e52a0 FOLDED
// ??1?$list@PAXV?$allocator@PAX@std@@@std@@QAE@XZ

// TEMPLATE: GAME 0x004e52a0 FOLDED
// ??1?$list@HV?$allocator@H@std@@@std@@QAE@XZ

// TEMPLATE: GAME 0x004e52a0 FOLDED
// ??1?$list@URHArtificialIntelligenceTriple@@V?$allocator@URHArtificialIntelligenceTriple@@@std@@@std@@QAE@XZ

// TEMPLATE: GAME 0x004e52a0 FOLDED
// ??1?$list@VRHStimulus@@V?$allocator@VRHStimulus@@@std@@@std@@QAE@XZ

// TEMPLATE: GAME 0x0048be30 FOLDED
// ??1RHStimulus@@QAE@XZ

// TEMPLATE: GAME 0x0040eab0 FOLDED
// ??_GRHStimulus@@QAEPAXI@Z

// GLOBAL: GAME 0x006c078a
unsigned short g_unk0x006c078a;
// GLOBAL: GAME 0x006c06c2
unsigned short g_unk0x006c06c2;
// GLOBAL: GAME 0x006c0738
bool g_unk0x006c0738;
// GLOBAL: GAME 0x006c06c0
bool g_unk0x006c06c0;

// GLOBAL: GAME 0x006c07b4
RHAIConsiderationThreshold g_unk0x006c07b4;

template <class T> inline T &RHAIField(void *object, unsigned offset)
{
    return *(T *)((char *)object + offset);
}

#include <list>

class RHArtificialIntelligenceSeekList : public std::list<RHArtificialIntelligenceElement *>
{
public:
    iterator Begin()
    {
        _Nodeptr sentinel = _Head;
        _Nodeptr first = *(_Nodeptr volatile *)&sentinel->_Next;
        return iterator(first);
    }
    iterator End()
    {
        _Nodeptr sentinel = *(_Nodeptr volatile *)&_Head;
        return iterator(sentinel);
    }
    struct Cursor : std::list<RHArtificialIntelligenceElement *>::iterator
    {
        Cursor &Assign(_Nodeptr value)
        {
            *(_Nodeptr volatile *)this = value;
            return *this;
        }
    };
    void Seek(int wanted)
    {
        int size = _Size;
        if (m_dirty)
        {
            if (wanted <= (size + 1) / 2)
            {
                m_cursor = Begin();
                std::bidirectional_iterator_tag category;
                FUN_005c9010((RHUnk005c9010Iterator &)m_cursor, wanted, category);
            }
            else
            {
                m_cursor = End();
                std::bidirectional_iterator_tag category;
                FUN_005c9010((RHUnk005c9010Iterator &)m_cursor, wanted - size, category);
            }
            m_dirty = false;
            m_index = wanted;
        }
        else
        {
            int previous = m_index;
            if (wanted != previous)
            {
                if (wanted < previous)
                {
                    if (wanted < (previous + 1) / 2)
                    {
                        std::bidirectional_iterator_tag category;
                        FUN_005c9010((RHUnk005c9010Iterator &)((Cursor &)m_cursor).Assign(*(_Nodeptr volatile *)&_Head->_Next), wanted, category);
                    }
                    else
                    {
                        int distance = wanted - previous;
                        std::bidirectional_iterator_tag category;
                        FUN_005c9010((RHUnk005c9010Iterator &)m_cursor, distance, category);
                    }
                }
                else if (wanted < (size + previous) / 2)
                    std::advance(m_cursor, wanted - previous);
                else
                {
                    m_cursor = End();
                    std::advance(m_cursor, wanted - size);
                }
                m_index = wanted;
            }
        }
    }
    iterator m_cursor;
    bool m_dirty;
    int m_index;
};

// GLOBAL: GAME 0x006c0740
SBGeoBoundingBox2D RHArtificialIntelligence::mboxViewRect;
// GLOBAL: GAME 0x006c0718
RHFastFindAmbushArray RHArtificialIntelligence::marrayAmbushPoints;

// FUNCTION: GAME 0x00423c20
RHArtificialIntelligenceElement *&RHArtificialIntelligenceList::FUN_00423c20(int wanted)
{
    RHArtificialIntelligenceSeekList *self = (RHArtificialIntelligenceSeekList *)this;
    self->Seek(wanted);
    return *self->m_cursor;
}

#include "RHMalignityPosition.h"

// GLOBAL: GAME 0x006774e4
float g_unk0x006774e4 = 15.0f;
// GLOBAL: GAME 0x006774e8
float g_unk0x006774e8 = 0.016f;

SBGeoVector2D FUN_0040ec20(const RHMalignityPosition &first, RHMalignityPosition second);

#include "RHFastFindSeekArray.h"

struct RHArtificialIntelligenceStaticArray
{
    int m_grow;
    void **m_first;
    void **m_last;
    unsigned size() { return m_first == 0 ? 0 : m_last - m_first; }
    void *operator[](unsigned index) { return m_first[index]; }
};

class RHArtificialIntelligenceStaticObject
{
public:
    virtual void V00() = 0;
    virtual void V04() = 0;
    virtual void V08() = 0;
    virtual bool V0c(SBFile &file) = 0;
};

#include "RHFastFindSeekArray.h"

// GLOBAL: GAME 0x006c06f0
RHFastFindSeekArray RHArtificialIntelligence::marraySeekPoints;

static inline unsigned char RHAIActorKind(void *actor)
{
    return RHAIField<unsigned>(actor, 4) & 0x1f;
}

// GLOBAL: GAME 0x006c06d0
RHFastFindArcheryArray RHArtificialIntelligence::marrayArcherySectors;

class RHArtificialIntelligenceForbiddenRemark
{
public:
    ~RHArtificialIntelligenceForbiddenRemark() {}
    int remark;
    unsigned short flags;
    unsigned long voice;
    unsigned short actorID;
    bool soldier;
    unsigned deadline;
};

struct RHArtificialIntelligenceRemarkEntry
{
    unsigned short m_command;
    unsigned short m_02;
    std::string m_name;
    int m_remark;
    RHArtificialIntelligenceRemarkEntry(unsigned flags)
    {
        *(unsigned char *)&m_name = (unsigned char)flags;
    }
};

struct RHArtificialIntelligenceRemarkNode
{
    RHArtificialIntelligenceRemarkNode *m_next;
    RHArtificialIntelligenceRemarkNode *m_previous;
    RHArtificialIntelligenceRemarkEntry *m_entry;
};

class RHUnk00424060List : public SBListAutoDeleteStorage<RHArtificialIntelligenceForbiddenRemark *>
{
public:
    RHUnk00424060List() {}
    ~RHUnk00424060List();
    void Destroy()
    {
        for (m_current = begin(); m_current != end(); m_current++)
            if (*m_current)
                operator delete(*m_current);
        Clear();
    }
};

class RHUnk004241a0List : public SBListAutoDeleteStorage<RHArtificialIntelligenceRemarkEntry *>
{
public:
    RHUnk004241a0List() {}
    ~RHUnk004241a0List();
};

typedef SBListUnique<RHSectorBuilding *> RHAIHouseList;
DECOMP_SIZE_ASSERT(RHAIHouseList, 0x24)
DECOMP_STATIC_ASSERT(offsetof(RHAIHouseList, m_current) == 0x0c)
DECOMP_STATIC_ASSERT(offsetof(RHAIHouseList, m_dirty) == 0x10)
DECOMP_STATIC_ASSERT(offsetof(RHAIHouseList, m_index) == 0x14)
DECOMP_STATIC_ASSERT(offsetof(RHAIHouseList, m_searching) == 0x18)
DECOMP_STATIC_ASSERT(offsetof(RHAIHouseList, m_found) == 0x1c)
DECOMP_STATIC_ASSERT(offsetof(RHAIHouseList, m_20) == 0x20)

// TEMPLATE: GAME 0x0040f060 FOLDED
// ??0?$SBListUnique@PAVRHSectorBuilding@@@@QAE@XZ

// TEMPLATE: GAME 0x00564020 FOLDED
// ??1?$SBListUnique@PAVRHSectorBuilding@@@@QAE@XZ

// TEMPLATE: GAME 0x0057c9c0 FOLDED
// ??Eiterator@?$list@PAVRHSectorBuilding@@V?$allocator@PAVRHSectorBuilding@@@std@@@std@@QAE?AV012@H@Z

// TEMPLATE: GAME 0x004b8f80 FOLDED
// ?Find@?$SBList@PAVRHSectorBuilding@@@@QAEHABQAVRHSectorBuilding@@_N@Z

// TEMPLATE: GAME 0x0059f720 FOLDED
// ?_Buynode@?$list@PAVRHSectorBuilding@@V?$allocator@PAVRHSectorBuilding@@@std@@@std@@IAEPAU_Node@12@PAU312@0@Z

// TEMPLATE: GAME 0x0059fb00 FOLDED
// ?_Construct@std@@YAXPAPAVRHSectorBuilding@@ABQAV2@@Z

template<> SBListUnique<RHSectorBuilding *>::SBListUnique() {}

// GLOBAL: GAME 0x006c0758
RHAIHouseList RHArtificialIntelligence::mlistHouses;

// FUNCTION: GAME 0x00424060
RHUnk00424060List::~RHUnk00424060List()
{
    Destroy();
}

// TEMPLATE: GAME 0x0046eb30 FOLDED
// ?erase@?$list@PAVRHArtificialIntelligenceForbiddenRemark@@V?$allocator@PAVRHArtificialIntelligenceForbiddenRemark@@@std@@@std@@QAE?AViterator@12@V312@@Z

// TEMPLATE: GAME 0x0057c9c0 FOLDED
// ??Eiterator@?$list@PAVRHArtificialIntelligenceForbiddenRemark@@V?$allocator@PAVRHArtificialIntelligenceForbiddenRemark@@@std@@@std@@QAE?AV012@H@Z

// TEMPLATE: GAME 0x004e52a0 FOLDED
// ??1?$list@PAVRHArtificialIntelligenceForbiddenRemark@@V?$allocator@PAVRHArtificialIntelligenceForbiddenRemark@@@std@@@std@@QAE@XZ

DECOMP_SIZE_ASSERT(RHArtificialIntelligenceForbiddenRemark, 0x14)
DECOMP_SIZE_ASSERT(RHUnk00424060List, 0x18)
DECOMP_STATIC_ASSERT(offsetof(RHUnk00424060List, m_current) == 0xc)
DECOMP_STATIC_ASSERT(offsetof(RHUnk00424060List, m_dirty) == 0x10)
DECOMP_STATIC_ASSERT(offsetof(RHUnk00424060List, m_index) == 0x14)

// GLOBAL: GAME 0x006c0790
RHUnk004241a0List RHArtificialIntelligence::mlistScreenRemarks;

// FUNCTION: GAME 0x004241a0
RHUnk004241a0List::~RHUnk004241a0List()
{
    Destroy();
}

// STUB: GAME 0x00419640
void FUN_00419640()
{
    if (!g_consoleBabylon)
        return;

    unsigned y = 0x1e;
    unsigned short index;
    unsigned short count;
    wchar_t buffer[256];
    int right = (int)(*(float *)(((RHUnk0055dbb0 *)g_unk0x006c0e48)->FUN_0055dbb0() + 0x54) - 30.0f);
    count = RHArtificialIntelligence::mlistScreenRemarks.Count();
    index = 0;

    while ((unsigned short)index < (unsigned short)count)
    {
        RHUnk004241a0List &list = RHArtificialIntelligence::mlistScreenRemarks;
        ((RHSectorActorList *)&list)->Unk005c8e40((unsigned short)index);
        RHArtificialIntelligenceRemarkEntry *entry = *list.m_current;
        if (entry->m_command-- == 0)
        {
            ((RHSectorActorList *)&list)->Unk005c8e40((unsigned short)index);
            entry = *list.m_current;
            if (entry)
                delete entry;
            typedef std::list<RHArtificialIntelligenceRemarkEntry *> RemarkList;
            typedef RemarkList::iterator (RemarkList::*Erase)(RemarkList::iterator);
            Erase erase = &RemarkList::erase;
            (list.*erase)(list.m_current);
            list.m_dirty = true;
            --index;
            --count;
        }
        else
        {
            {
                // STRING: GAME 0x006a7ac0
                swprintf(buffer, L"(%S) %S", entry->m_name.c_str(),
                    FUN_00420d40(entry->m_remark).c_str());
                std::wstring text(buffer);
                g_unk0x6c10e8->RenderText(text, SBGeoBoundingBox2D(
                    SBGeoPoint2D(20.0f, (float)(int)(unsigned short)y),
                    SBGeoPoint2D((float)(int)((unsigned short)right - 0x14),
                        (float)(int)((unsigned short)y + 0x14))), 2);
            }
            y += 0x10;
        }
        ++index;
    }
}

// TEMPLATE: GAME 0x0046eb30 FOLDED
// ?erase@?$list@PAURHArtificialIntelligenceRemarkEntry@@V?$allocator@PAURHArtificialIntelligenceRemarkEntry@@@std@@@std@@QAE?AViterator@12@V312@@Z

// TEMPLATE: GAME 0x0057c9c0 FOLDED
// ??Eiterator@?$list@PAURHArtificialIntelligenceRemarkEntry@@V?$allocator@PAURHArtificialIntelligenceRemarkEntry@@@std@@@std@@QAE?AV012@H@Z

// TEMPLATE: GAME 0x004e52a0 FOLDED
// ??1?$list@PAURHArtificialIntelligenceRemarkEntry@@V?$allocator@PAURHArtificialIntelligenceRemarkEntry@@@std@@@std@@QAE@XZ

DECOMP_SIZE_ASSERT(RHArtificialIntelligenceRemarkEntry, 0x18)
DECOMP_SIZE_ASSERT(RHArtificialIntelligenceRemarkNode, 0x0c)
DECOMP_SIZE_ASSERT(RHUnk004241a0List, 0x18)
DECOMP_STATIC_ASSERT(offsetof(RHUnk004241a0List, m_current) == 0xc)
DECOMP_STATIC_ASSERT(offsetof(RHUnk004241a0List, m_dirty) == 0x10)
DECOMP_STATIC_ASSERT(offsetof(RHUnk004241a0List, m_index) == 0x14)
DECOMP_STATIC_ASSERT(offsetof(RHArtificialIntelligenceRemarkEntry, m_name) == 4)

// GLOBAL: GAME 0x006c07b8
RHUnk00424060List RHArtificialIntelligence::mlistForbiddenRemarks;

// SYNTHETIC: GAME 0x0040ee10
// $E27

// SYNTHETIC: GAME 0x0040eeb0
// $E33

// SYNTHETIC: GAME 0x0040ef00
// $E38

// SYNTHETIC: GAME 0x0040ef50
// $E44

// SYNTHETIC: GAME 0x0040efa0
// $E50

// SYNTHETIC: GAME 0x0040eff0
// $E56

// SYNTHETIC: GAME 0x0040f040
// $E62

#define g_unk0x006c07b8 (*(RHArtificialIntelligenceList *)&RHArtificialIntelligence::mlistForbiddenRemarks)

// GLOBAL: GAME 0x006c06ca
unsigned char g_unk0x006c06ca;
// GLOBAL: GAME 0x006c07de
char g_unk0x006c07de;
// GLOBAL: GAME 0x006c07e2
unsigned short g_unk0x006c07e2;
// GLOBAL: GAME 0x006c07e4
unsigned short g_unk0x006c07e4;
// GLOBAL: GAME 0x006c07e6
unsigned short g_unk0x006c07e6;
// GLOBAL: GAME 0x006c078c
unsigned g_unk0x006c078c;
// GLOBAL: GAME 0x006c0780
unsigned g_unk0x006c0780;
// GLOBAL: GAME 0x006c0784
long g_unk0x006c0784;

extern "C" long __cdecl time(long *value);
extern "C" void __cdecl srand(unsigned seed);
extern "C" int __cdecl rand();
void operator delete(void *pointer) throw();

// GLOBAL: GAME 0x006a73c8
extern const char g_unk0x006a73c8[] = "P:\\Robin Hood\\RHartificialintelligence.cpp";

#define RHAI_STIMULUS_ACCESS(offset, size, line) \
    if (file.Access((char *)this + offset, size) < 0) \
    { \
        SBString *err = file.GetError(); \
        const char *reason = err->m_chars ? err->m_chars : ""; \
        SBAssert(0, g_unk0x006a73c8, line, "Serialize failed reason is %s", reason); \
        return false; \
    }

#define RHAI_STIMULUS_POINTER(offset, line) \
    if (!FUN_00416b30(*(void **)((char *)this + offset), file)) \
    { \
        SBAssert(1, "P:\\Robin Hood\\RHartificialintelligence.cpp", line, "Serialization failed"); \
        return false; \
    }

// FUNCTION: GAME 0x0040f090
bool RHStimulus::Serialize(SBFile &file)
{
    // STRING: GAME 0x006a7424
    RHSerializeName(file, "RHStimulus");
    if (file.m_version >= 10)
    {
        RHAI_STIMULUS_ACCESS(0x28, 1, 171);
    }
    RHAI_STIMULUS_ACCESS(0x20, 4, 174);
    if (file.Access(&m_type, 4) < 0)
    {
        SBString *err = file.GetError();
        const char *reason = err->m_chars ? err->m_chars : "";
        SBAssert(0, g_unk0x006a73c8, 175, "Serialize failed reason is %s", reason);
        return false;
    }
    if (!((RHReconnaissanceEngine *)g_pEngine)->Unk004c3cb0(file, m_24))
    {
        SBAssert(1, "P:\\Robin Hood\\RHartificialintelligence.cpp", 176, "Serialization failed");
        return false;
    }
    switch (m_type)
    {
    case 0:
        break;
    case 1:
        RHAI_STIMULUS_ACCESS(0, 16, 184);
        ((RHUnkPathGeometry *)g_unk0x6c0a9c)->Unk004fbec0(file, *(void **)((char *)this + 8));
        if (file.m_version >= 22)
        {
            RHAI_STIMULUS_ACCESS(0, 4, 189);
            RHAI_STIMULUS_ACCESS(4, 4, 190);
            RHAI_STIMULUS_ACCESS(12, 2, 191);
            ((RHUnkPathGeometry *)g_unk0x6c0a9c)->Unk004fbec0(file, *(void **)((char *)this + 8));
        }
        RHAI_STIMULUS_ACCESS(16, 4, 195);
        RHAI_STIMULUS_ACCESS(20, 2, 196);
        RHAI_STIMULUS_ACCESS(22, 2, 197);
        break;
    case 2:
        RHAI_STIMULUS_ACCESS(0, 4, 202);
        RHAI_STIMULUS_ACCESS(4, 4, 203);
        ((RHUnkPathGeometry *)g_unk0x6c0a9c)->Unk004fbec0(file, *(void **)((char *)this + 8));
        RHAI_STIMULUS_ACCESS(12, 2, 205);
        break;
    case 3:
        RHAI_STIMULUS_POINTER(0, 209);
        break;
    case 4:
        RHAI_STIMULUS_ACCESS(0, 4, 213);
        RHAI_STIMULUS_ACCESS(4, 4, 214);
        ((RHUnkPathGeometry *)g_unk0x6c0a9c)->Unk004fbec0(file, *(void **)((char *)this + 8));
        RHAI_STIMULUS_ACCESS(12, 2, 216);
        RHAI_STIMULUS_POINTER(20, 217);
        RHAI_STIMULUS_ACCESS(16, 2, 218);
        break;
    case 5:
        RHAI_STIMULUS_POINTER(0, 222);
        break;
    case 6:
        RHAI_STIMULUS_POINTER(0, 226);
        RHAI_STIMULUS_POINTER(4, 227);
    case 7:
        RHAI_STIMULUS_ACCESS(4, 4, 230);
        RHAI_STIMULUS_ACCESS(8, 4, 231);
        ((RHUnkPathGeometry *)g_unk0x6c0a9c)->Unk004fbec0(file, *(void **)((char *)this + 12));
        RHAI_STIMULUS_ACCESS(16, 2, 233);
        RHAI_STIMULUS_POINTER(0, 234);
        break;
    case 8:
        RHAI_STIMULUS_ACCESS(0, 2, 238);
        RHAI_STIMULUS_ACCESS(20, 2, 239);
        RHAI_STIMULUS_ACCESS(4, 4, 240);
        RHAI_STIMULUS_ACCESS(8, 4, 241);
        ((RHUnkPathGeometry *)g_unk0x6c0a9c)->Unk004fbec0(file, *(void **)((char *)this + 12));
        RHAI_STIMULUS_ACCESS(16, 2, 243);
        RHAI_STIMULUS_POINTER(24, 244);
        break;
    case 9:
        RHAI_STIMULUS_ACCESS(0, 2, 248);
        break;
    default:
        return false;
    }
    return true;
}

#undef RHAI_STIMULUS_ACCESS
#undef RHAI_STIMULUS_POINTER

#define RHAI_STIMULUS_FIELD(type, offset, stimulus) (*(const type *)((stimulus).m_00 + (offset)))
#define RHAI_STIMULUS_DIFF(type, offset) (RHAI_STIMULUS_FIELD(type, offset, *this) != RHAI_STIMULUS_FIELD(type, offset, other))
#define RHAI_STIMULUS_POINT_DIFF(offset) \
    (RHAI_STIMULUS_FIELD(SBGeoPoint2D, offset, *this).m_x != RHAI_STIMULUS_FIELD(SBGeoPoint2D, offset, other).m_x || \
     RHAI_STIMULUS_FIELD(SBGeoPoint2D, offset, *this).m_y != RHAI_STIMULUS_FIELD(SBGeoPoint2D, offset, other).m_y)

// Parked: VC6 cross-jumps different identical case tails than the target.
// STUB: GAME 0x0040f840
bool RHStimulus::operator==(RHStimulus &other)
{
    if (m_20 != other.m_20 || m_type != other.m_type)
        return false;
    switch (m_type)
    {
    case 0:
        break;
    case 1:
        if (RHAI_STIMULUS_POINT_DIFF(0) || RHAI_STIMULUS_DIFF(int, 16))
            return false;
        break;
    case 2:
        if (RHAI_STIMULUS_POINT_DIFF(0))
            return false;
        break;
    case 3:
    case 5:
        if (RHAI_STIMULUS_DIFF(void *, 0))
            return false;
        break;
    case 4:
        if (RHAI_STIMULUS_POINT_DIFF(0) || RHAI_STIMULUS_DIFF(short, 16))
            return false;
        break;
    case 6:
        if (RHAI_STIMULUS_DIFF(void *, 0) || RHAI_STIMULUS_DIFF(void *, 4))
            return false;
        break;
    case 7:
        if (RHAI_STIMULUS_POINT_DIFF(4) || RHAI_STIMULUS_DIFF(void *, 0))
            return false;
        break;
    case 8:
        if (RHAI_STIMULUS_POINT_DIFF(4))
            return false;
        break;
    case 9:
        if (RHAI_STIMULUS_DIFF(short, 0))
            return false;
        break;
    default:
        return false;
    }
    return true;
}

#undef RHAI_STIMULUS_POINT_DIFF
#undef RHAI_STIMULUS_DIFF
#undef RHAI_STIMULUS_FIELD

bool EmitRHStimulusCompare(RHStimulus &first, RHStimulus &second)
{
    return first == second;
}

namespace std
{
    template <>
    inline list<void *>::list(const std::allocator<void *> &source) : allocator(source)
    {
        _Head = reinterpret_cast<_Nodeptr>(reinterpret_cast<RHUnk0046eb30 *>(this)->Unk0059f720(0, 0));
        _Size = 0;
    }

    template <>
    inline list<int>::list(const std::allocator<int> &source) : allocator(source)
    {
        _Head = reinterpret_cast<_Nodeptr>(reinterpret_cast<RHUnk0046eb30 *>(this)->Unk0059f720(0, 0));
        _Size = 0;
    }

    template <>
    inline list<RHStimulus>::list(const std::allocator<RHStimulus> &source) : allocator(source)
    {
        _Head = reinterpret_cast<_Nodeptr>(reinterpret_cast<RHArtificialIntelligenceStimulusList *>(this)->Unk00424340(0, 0));
        _Size = 0;
    }

    template <>
    inline list<RHArtificialIntelligenceTriple>::list(const std::allocator<RHArtificialIntelligenceTriple> &source) : allocator(source)
    {
        _Head = reinterpret_cast<_Nodeptr>(reinterpret_cast<RHShadowPointNodeList *>(this)->FUN_004243e0(0, 0));
        _Size = 0;
    }
}

#pragma inline_depth(2)
// FUNCTION: GAME 0x0040f970
RHArtificialIntelligence::RHArtificialIntelligence()
{
    m_18 = 0;
    m_1c = 11;
    m_72 = false;
    m_74 = 0;
    m_fc = false;
    m_7e = false;
    m_98 = false;
    m_a8 = 0;
    m_a0 = false;
    m_80 = 0;
    m_84 = 0;
    m_88 = 0;
    m_cc = 0;
    m_90 = 0;
    m_1d0 = 0;
    m_0c = 1;
    m_14 = 11;
    m_ac = 0x47;
    m_b0 = 0x47;
    m_b4 = 0x47;
    m_b8 = 0x47;
    m_bc = 0x47;
    m_c0 = 1;
    m_c2 = 1;
    m_c4 = 1;
    m_c6 = 1;
    m_c8 = 1;
    m_8c = 0;
    m_171[0] = 0;
    m_171[1] = 0;
    m_174 = 0;
    m_1c4 = false;
    m_175 = false;
    m_94 = 0;
    m_1fc = 0;
    m_200 = 0;
    m_204 = false;
    m_1f8 = 0;
    m_d8 = 0;
    m_e0.area = 0;
    m_7f = false;
    m_1cc = 1;
    m_22c = 0;
    m_254 = 0;
    m_258 = 0x79;
    m_25c = 0;
    m_25e = false;
    m_25f = false;
    m_260 = 0;
    m_268 = false;
    m_aa = 0;
    m_2ac = false;
    m_348 = false;
    m_2ad = false;
    m_08 = 0xffff;
    m_0a = 0xffff;
    m_2b0 = 0;
    m_24 = 0;
    m_344 = false;
    m_346 = 0;
    m_378.area = 0;
    m_388 = 0;
    m_38a = 0;
}
#pragma inline_depth()

void RHArtificialIntelligence::V00(int) {}
void RHArtificialIntelligence::V04(int) {}
void RHArtificialIntelligence::V14() {}
void RHArtificialIntelligence::V18(unsigned char) {}
void RHArtificialIntelligence::V1c() {}
bool RHArtificialIntelligence::V28() { return false; }
void RHArtificialIntelligence::DisplayBattleInfo(SBDrawManager *, unsigned short &) {}
void RHArtificialIntelligence::V38(bool) {}

// FUNCTION: GAME 0x0040bf90
void RHArtificialIntelligence::NonScriptLockAI(unsigned char flags)
{
    m_174 |= flags;
}

void RHArtificialIntelligence::V40(unsigned short, unsigned short, unsigned short) {}

// FUNCTION: GAME 0x0040fd10
bool RHArtificialIntelligence::V24(RHMalignityStimulus *)
{
    return true;
}

// FUNCTION: GAME 0x00410000
void RHArtificialIntelligence::SetBrainOwner(RHElementActorNPC *actor)
{
    m_npcActor = actor;
}

// GLOBAL: GAME 0x006c07e8
char g_unk0x006c07e8;

// Parked: 59.63%; switch/register scheduling and recursive ILT operands.
// FUNCTION: GAME 0x0040fd20
void *RHArtificialIntelligence::FUN_0040fd20(unsigned flags)
{
    this->RHArtificialIntelligence::~RHArtificialIntelligence();
    if (flags & 1)
        operator delete(this);
    return this;
}

// STUB: GAME 0x0040fd40
RHArtificialIntelligence::~RHArtificialIntelligence()
{
}

// STUB: GAME 0x00410010
void RHArtificialIntelligence::Unk00410010(bool mode)
{
    RHArtificialIntelligenceActor *actor;
    RHPath *cursor;
    for (;;)
    {
        if (RHAIField<int>(this, 0x0c) == 1)
            V10(1, 15);
        actor = m_actor;
        RHAIField<unsigned short>(this, 0xa8) = 0;
        void *interfaceObject = RHAIField<void *>(actor, 0x49c);
        cursor = (RHPath *)((char *)actor + 0x4cc + RHAIField<int>(interfaceObject, 4));
        if (RHAIField<short>(this, 0x7c) <= 0)
            break;
        unsigned char *commands = RHAIField<unsigned char *>(this, 0x78);
        --RHAIField<short>(this, 0x7c);
        unsigned char command = *commands++;
        RHAIField<unsigned char *>(this, 0x78) = commands;
        RHAIField<char>(this, 0x7e) = 1;
        switch (command)
        {
        case 0:
            RHAIField<char>(cursor, 2) ^= 1;
            mode = false;
            continue;
        case 1:
            cursor->Unk005505c0();
            RHAIField<short>(this, 0x7c) = 0;
            mode = false;
            continue;
        case 2:
        {
            unsigned short waypoint = *(unsigned short *)commands;
            if (waypoint == RHAIField<unsigned char>(cursor, 0) && !g_unk0x006c07e8)
                SBAssert(1, g_unk0x006a73c8, 582,
                         // STRING: GAME 0x006a769c
                         "It's a crusade of the Good against the Evil ! : NPC going from a waypoint to the same waypoint !");
            cursor->Unk005505b0(waypoint);
            RHAIField<short>(this, 0x7c) = 0;
            mode = true;
            continue;
        }
        case 3:
            V10(1, 16);
            Unk00412f70(RHAIField<unsigned short>(RHAIField<void *>(this, 0x78), 0), 0);
            RHAIField<char *>(this, 0x78) += 2;
            RHAIField<short>(this, 0x7c) -= 2;
            return;
        case 4:
            ((RHArtificialIntelligenceActorCalls *)m_actor)->Unk0048b450(*(unsigned short *)commands, 1);
            RHAIField<char>(this, 0x7f) = 0;
            RHAIField<char *>(this, 0x78) += 2;
            RHAIField<short>(this, 0x7c) -= 2;
            return;
        case 5:
        {
            unsigned short first = *(unsigned short *)commands;
            unsigned short second = *(unsigned short *)(commands + 2);
            RHAIField<short>(this, 0x7c) -= 4;
            RHAIField<unsigned char *>(this, 0x78) = commands + 4;
            if ((RHAIField<unsigned>(m_actor, 4) & 31) != 20)
                SBAssert(1, g_unk0x006a73c8, 611,
                         // STRING: GAME 0x006a75b8
                         "Waypoint command 'CheckFor' is illegal for civilists");
            if (!m_actor->V130())
                SBAssert(1, g_unk0x006a73c8, 616,
                         // STRING: GAME 0x006a7578
                         "Waypoint command 'CheckFor' is illegal for friendly soldiers");
            V40(first, second, 0xffff);
            RHAIField<char>(this, 0x7f) = 0;
            return;
        }
        case 6:
        {
            unsigned short first = *(unsigned short *)commands;
            unsigned short second = *(unsigned short *)(commands + 2);
            unsigned short third = *(unsigned short *)(commands + 4);
            RHAIField<unsigned char *>(this, 0x78) = commands + 6;
            RHAIField<short>(this, 0x7c) -= 6;
            if ((RHAIField<unsigned>(m_actor, 4) & 31) != 20)
                SBAssert(1, g_unk0x006a73c8, 633,
                         // STRING: GAME 0x006a753c
                         "Waypoint command 'CheckForSync' is illegal for civilists");
            if (!m_actor->V130())
                SBAssert(1, g_unk0x006a73c8, 638,
                         // STRING: GAME 0x006a74f8
                         "Waypoint command 'CheckForSync' is illegal for friendly soldiers");
            V40(first, second, third);
            RHAIField<char>(this, 0x7f) = 0;
            return;
        }
        case 7:
            Unk00418600(0xffff);
            return;
        case 8:
            Unk00418600(*(unsigned short *)commands);
            Unk00410600();
            V00(0);
            return;
        case 9:
            RHAIField<unsigned char>(this, 0x22c) |= 1;
            Unk00410010(false);
            if ((RHAIField<unsigned>(m_actor, 4) & 31) == 4 && (RHAIField<unsigned short>(this, 0x22c) & 0xd802))
                RHAIField<unsigned short>(this, 0x22c) &= 0x27fd;
            return;
        case 10:
            RHAIField<unsigned short>(this, 0x22c) &= 0xfffe;
            Unk00410010(false);
            if ((RHAIField<unsigned>(m_actor, 4) & 31) == 4 && (RHAIField<unsigned short>(this, 0x22c) & 0xd802))
                RHAIField<unsigned short>(this, 0x22c) &= 0x27fd;
            return;
        case 11:
            if ((RHAIField<unsigned>(m_actor, 4) & 31) != 20)
                SBAssert(1, g_unk0x006a73c8, 689,
                         // STRING: GAME 0x006a749c
                         "Waypoint command 'LookLeft' is illegal for civilists, even if they are called Guisbourne!");
            V04(0);
            V10(1, 16);
            RHAIField<char>(this, 0x7f) = 0;
            return;
        case 12:
            if ((RHAIField<unsigned>(m_actor, 4) & 31) != 20)
                SBAssert(1, g_unk0x006a73c8, 700,
                         // STRING: GAME 0x006a7464
                         "Waypoint command 'LookRight' is illegal for civilists");
            V04(1);
            V10(1, 16);
            RHAIField<char>(this, 0x7f) = 0;
            return;
        case 13:
            if ((RHAIField<unsigned>(m_actor, 4) & 31) != 20)
                SBAssert(1, g_unk0x006a73c8, 710,
                         // STRING: GAME 0x006a7430
                         "Waypoint command 'Bend' is illegal for civilists");
            V04(4);
            ((RHArtificialIntelligenceActorCalls *)m_actor)->Unk0048b450(RHAIField<unsigned short>(RHAIField<void *>(this, 0x78), 0), 1);
            RHAIField<char>(this, 0x7f) = 0;
            RHAIField<char *>(this, 0x78) += 2;
            RHAIField<short>(this, 0x7c) -= 2;
            return;
        case 14:
            if ((RHAIField<unsigned>(actor, 4) & 31) != 20)
                SBAssert(1, g_unk0x006a73c8, 722,
                         // STRING: GAME 0x006a7664
                         "Waypoint command 'PatrolStop' is illegal for civilists");
            RHAIField<char>(this, 0x344) = 1;
            if ((RHAIField<unsigned>(m_actor, 4) & 31) == 20 && RHAIField<int>(RHAIField<void *>(m_actor, 0xa1c), 0x58) == 1)
                Unk00418c40(59, 0);
            mode = false;
            continue;
        case 15:
            if ((RHAIField<unsigned>(actor, 4) & 31) != 20)
                SBAssert(1, g_unk0x006a73c8, 735,
                         // STRING: GAME 0x006a7628
                         "Waypoint command 'PatrolDirection' is illegal for civilists");
            Unk0041a960(RHAIField<unsigned short>(RHAIField<void *>(this, 0x78), 0));
            RHAIField<short>(this, 0x7c) -= 2;
            RHAIField<char *>(this, 0x78) += 2;
            mode = false;
            continue;
        case 16:
            if ((RHAIField<unsigned>(actor, 4) & 31) != 20)
                SBAssert(1, g_unk0x006a73c8, 746,
                         // STRING: GAME 0x006a75f0
                         "Waypoint command 'PatrolStart' is illegal for civilists");
            RHAIField<char>(this, 0x344) = 0;
            if ((RHAIField<unsigned>(m_actor, 4) & 31) == 20 && RHAIField<int>(RHAIField<void *>(m_actor, 0xa1c), 0x58) == 1)
                Unk00418c40(60, 0);
            Unk0041ac50();
            mode = false;
            continue;
        default:
            RHAIField<short>(this, 0x7c) = 0;
            mode = false;
            continue;
        }
    }
    if (V28())
    {
        Unk00410600();
        return;
    }
    void *path = RHAIField<void *>(cursor, 4);
    if (path && RHAIField<void **>(path, 4) && (unsigned short)(RHAIField<void **>(path, 8) - RHAIField<void **>(path, 4)) == 1)
    {
        if (RHAIField<char>(this, 0x7f))
        {
            V10(1, 15);
            RHAIField<char>(this, 0x7f) = 0;
            ((RHArtificialIntelligenceActorCalls *)m_actor)->Unk0048b450(100, 1);
        }
        else
        {
            RHAIField<char>(this, 0x7e) = 0;
            m_npcActor->Unk0048b4e0(1);
            V10(1, 13);
            DispatchWorldEvent(3);
        }
        return;
    }
    if (!mode)
        cursor->Unk005505c0();
    V10(1, 13);
    if (Unk00419cc0())
        Unk00412c80(RHAIField<void **>(RHAIField<void *>(cursor, 4), 4)[RHAIField<unsigned char>(cursor, 0)], RHAIField<unsigned short>(this, 0x22c));
    else
        Unk00412c80(RHAIField<void **>(RHAIField<void *>(cursor, 4), 4)[RHAIField<unsigned char>(cursor, 0)], RHAIField<unsigned short>(this, 0x22c) | 0x400);
    RHAIField<char>(this, 0x7e) = 0;
    m_npcActor->Unk0048b4e0(1);
}

// FUNCTION: GAME 0x00410600
void RHArtificialIntelligence::Unk00410600()
{
    RHElementActorNPC *actor = m_npcActor;
    RHAIField<char>(this, 0x7e) = 0;
    actor->Unk0048b4e0(1);
    FUN_0041a300(0);
}

extern RHElementActor *g_unk0x6c100c;
extern char g_unk0x6c0691;
extern char g_consoleFrozen;

// STUB: GAME 0x00410620
bool RHArtificialIntelligence::AcceptStimulus(RHMalignityStimulus stimulus)
{
    RHAIField<int>(this, 0x10) = m_0c;
    unsigned event = stimulus.m_20;
    m_16c[0] = 0;
    m_16c[1] = 0;
    m_16c[2] = 0;
    ++g_unk0x006c06ca;

    int scriptEvent;
    switch (event)
    {
    case 0x00: scriptEvent = 0x00; break;
    case 0x01: scriptEvent = 0x01; break;
    case 0x02: scriptEvent = 0x02; break;
    case 0x03: scriptEvent = 0x03; break;
    case 0x04: scriptEvent = 0x04; break;
    case 0x05: scriptEvent = 0x05; break;
    case 0x06: scriptEvent = 0x06; break;
    case 0x07: scriptEvent = 0x07; break;
    case 0x09: scriptEvent = 0x08; break;
    case 0x0a: scriptEvent = 0x09; break;
    case 0x0b: scriptEvent = 0x0a; break;
    case 0x0c: scriptEvent = 0x0b; break;
    case 0x0d: scriptEvent = 0x0c; break;
    case 0x0e: scriptEvent = 0x0d; break;
    case 0x0f: scriptEvent = 0x0e; break;
    case 0x10: scriptEvent = 0x0f; break;
    case 0x11: scriptEvent = 0x10; break;
    case 0x12: scriptEvent = 0x11; break;
    case 0x13: scriptEvent = 0x12; break;
    case 0x14: scriptEvent = 0x13; break;
    case 0x15: scriptEvent = 0x14; break;
    case 0x16: scriptEvent = 0x15; break;
    case 0x17: scriptEvent = 0x16; break;
    case 0x18: scriptEvent = 0x17; break;
    case 0x19: scriptEvent = 0x18; break;
    case 0x1a: scriptEvent = 0x19; break;
    case 0x1b: scriptEvent = 0x1a; break;
    case 0x1c: scriptEvent = 0x1b; break;
    case 0x1d: scriptEvent = 0x1c; break;
    case 0x1e: scriptEvent = 0x1d; break;
    case 0x1f: scriptEvent = 0x1e; break;
    case 0x20: scriptEvent = 0x1f; break;
    case 0x21: scriptEvent = 0x20; break;
    case 0x22: scriptEvent = 0x21; break;
    case 0x23: scriptEvent = 0x22; break;
    case 0x24: scriptEvent = 0x24; break;
    case 0x25: scriptEvent = 0x27; break;
    case 0x26: scriptEvent = 0x28; break;
    case 0x27: scriptEvent = 0x29; break;
    case 0x28: scriptEvent = 0x2a; break;
    case 0x29: scriptEvent = 0x2b; break;
    case 0x2a: scriptEvent = 0x2c; break;
    case 0x2b: scriptEvent = 0x2d; break;
    case 0x2c: scriptEvent = 0x2e; break;
    case 0x2d: scriptEvent = 0x2f; break;
    case 0x2e: scriptEvent = 0x25; break;
    case 0x2f: scriptEvent = 0x26; break;
    case 0x30: scriptEvent = 0x23; break;
    case 0x31: scriptEvent = 0x30; break;
    case 0x32: scriptEvent = 0x31; break;
    case 0x33: scriptEvent = 0x32; break;
    case 0x34: scriptEvent = 0x33; break;
    case 0x35: scriptEvent = 0x34; break;
    default:   scriptEvent = -2;   break;
    }

    void *source = 0;
    switch (stimulus.m_type)
    {
    case 1:
        goto afterActor;
    case 3:
        {
            RHElementActor *actorSource;
            memcpy(&actorSource, &stimulus, sizeof(actorSource));
            source = actorSource;
            m_94 = reinterpret_cast<unsigned long>(actorSource);
        }
        break;
    }
afterActor:
    if (stimulus.m_20 == 0xf)
        SetMusicState(0, 1);

    RHElementActorNPC *actor = m_npcActor;
    if (RHAIField<char>(actor, 0x100) && g_unk0x6c0691)
    {
        RHElementActor *previous = g_unk0x6c100c;
        g_unk0x6c100c = actor;
        RHActorScriptContext &script = RHAIField<RHActorScriptContext>(m_npcActor, 0x108);
        bool allowed = script.FilterAIEvent(source, scriptEvent) != 0;
        g_unk0x6c100c = previous;
        if (!allowed)
        {
            Unk00422b70(1, 0);
            return false;
        }
    }
    m_16c[0] = 0;
    m_16c[1] = 0;
    m_16c[2] = 0;
    if (g_consoleFrozen)
        return false;

    typedef RHArtificialIntelligenceValueList<RHStimulus> StimulusList;
    typedef std::list<RHStimulus> StimulusStorage;
    typedef StimulusStorage::iterator (StimulusStorage::*Insert)(StimulusStorage::iterator, const RHStimulus &);
    Insert insert = reinterpret_cast<Insert>(&StimulusList::Insert);
    if (m_1c4)
    {
        if (m_1c5[0])
        {
            switch (event)
            {
            case 3:
            case 5:
                break;
            default:
                RHArtificialIntelligenceCachedList<RHStimulus> &pending = m_178;
                (pending.*insert)(pending.end(), reinterpret_cast<const RHStimulus &>(stimulus));
                pending.dirty = true;
                break;
            }
        }
        Unk00422b70(1, 2);
        return false;
    }
    if (m_174 > 0)
    {
        RHArtificialIntelligenceCachedList<RHStimulus> &pending = m_178;
        (pending.*insert)(pending.end(), reinterpret_cast<const RHStimulus &>(stimulus));
        pending.dirty = true;
        Unk00422b70(1, 3);
        return false;
    }
    if (m_14 == 0x24 && event != 0xf && event != 0x1b)
    {
        Unk00422b70(1, 4);
        return false;
    }
    if (m_14 == 0x3a && event != 0xf && event != 0x1e)
    {
        Unk00422b70(1, 5);
        return false;
    }
    if (m_14 == 0xe9 && event != 3)
    {
        Unk00422b70(1, 6);
        return false;
    }
    int state = m_14;
    actor = m_npcActor;
    if (RHAIField<char>(actor, 0x1ce))
    {
        switch (event)
        {
        default:
            Unk00422b70(1, 8);
            return false;
        case 0xd:
            if (RHAIField<int>(actor->m_50, 0x8c) == 7)
            {
                Unk00422b70(1, 7);
                return false;
            }
            break;
        case 0xf:
            break;
        }
    }

    m_a8 = 0;
    if (m_98)
    {
        if (state != m_1c)
            actor->Unk0048b4e0(0);
    }
    else if (event == 7 && state != m_1c)
    {
        Unk00422b70(1, 9);
        return false;
    }
    if (m_actor->V48())
    {
        Unk00422b70(1, 10);
        return false;
    }

    state = m_14;
    if (state == 2 && event != 0xd)
    {
        Unk00422b70(1, 11);
        return false;
    }
    switch (event)
    {
    case 0xd:
        if (state < 2 || state > 3)
        {
            Unk00422b70(1, 12);
            return false;
        }
        break;
    case 0xf:
    {
        Unk00410600();
        SetReactionState(0);
        actor = m_npcActor;
        unsigned actorType = actor->RHElement::m_04 & 31;
        if (actorType == 0x14 && m_14 >= 0x29 && m_14 <= 0x34)
            RHAIField<RHArtificialMalignity>(actor, 0x6e8).FUN_00445b40();
        V10(0, 2);
        m_npcActor->FUN_00486f30(5);
        SetMusicState(0, 1);
        actor = m_npcActor;
        m_aa = 0;
        actorType = actor->RHElement::m_04 & 31;
        if (actorType == 0x14)
            static_cast<RHElementActorSoldier *>(actor)->ResetReactionFlags();
        Unk00422b70(1, 13);
        return false;
    }
    case 0x1a:
    {
        Unk00410600();
        SetReactionState(7);
        V10(2, 0x24);
        m_npcActor->FUN_00486f30(0);
        actor = m_npcActor;
        m_aa = 0;
        unsigned actorType = actor->RHElement::m_04 & 31;
        if (actorType == 0x14)
            static_cast<RHElementActorSoldier *>(actor)->ResetReactionFlags();
        Unk00422b70(1, 14);
        return false;
    }
    case 0x1d:
    {
        Unk00410600();
        V10(2, 0x3a);
        m_npcActor->FUN_00486f30(0);
        actor = m_npcActor;
        m_aa = 0;
        unsigned actorType = actor->RHElement::m_04 & 31;
        if (actorType == 0x14)
            static_cast<RHElementActorSoldier *>(actor)->ResetReactionFlags();
        Unk00422b70(1, 15);
        return false;
    }
    }
    return true;
}

// FUNCTION: GAME 0x004121a0
void RHArtificialIntelligence::FUN_004121a0()
{
    RHPath *cursor = &RHAIField<RHPath>(m_actor, RHAIField<int>(RHAIField<void *>(m_actor, 0x49c), 4) + 0x4cc);
    V10(1, 13);
    RHPathArray *path = cursor->m_4;
    if (path && path->Count() == 1)
    {
        RHAIField<char>(this, 0x16d) = 1;
        return;
    }
    cursor->Unk005505c0();
    if (Unk00419cc0())
    {
        unsigned short flags = RHAIField<unsigned short>(this, 0x22c) | 4;
        void *waypoint = RHAIField<void **>(RHAIField<void *>(cursor, 4), 4)[(unsigned char)cursor->m_0];
        Unk00412c80(waypoint, flags);
        return;
    }
    unsigned short flags = RHAIField<unsigned short>(this, 0x22c) | 0x404;
    void *waypoint = RHAIField<void **>(RHAIField<void *>(cursor, 4), 4)[(unsigned char)cursor->m_0];
    Unk00412c80(waypoint, flags);
}

// FUNCTION: GAME 0x00412c80
bool RHArtificialIntelligence::Unk00412c80(void *waypoint, unsigned short flags)
{
    RHUnk00571160Position position;
    position.x = RHAIField<short>(waypoint, 0x64);
    position.y = RHAIField<short>(waypoint, 0x66);
    position.area = RHAIField<void *>(waypoint, 0x68);
    position.layer = RHAIField<short>(waypoint, 0x6c);
    RHUnk00571160Position destination = position;
    return Unk00412240(destination, flags, 1.0f);
}

// FUNCTION: GAME 0x00412e90
void RHArtificialIntelligence::FUN_00412e90(SBGeoPoint2D point, int mode)
{
    Unk00412f40((RHUnk005fc3b0 *)&FUN_0040ec20(*(const RHMalignityPosition *)&point, FUN_004165e0(m_actor, true)), mode);
}

// FUNCTION: GAME 0x00412f40
bool RHArtificialIntelligence::Unk00412f40(RHUnk005fc3b0 *direction, int mode)
{
    return Unk00412f70((unsigned short)direction->FUN_005fcc50(0.57357645f), mode);
}

#include "RHSequenceConstructionCalls.h"

#include "RHPositionInterfaceCore.h"
#include "RHPathObstacleGrid.h"
#include "RHMobileUnk00607da0.h"

DECOMP_SIZE_ASSERT(RHPath, 0x24)
DECOMP_SIZE_ASSERT(RHPathHistoryList, 0x18)
DECOMP_SIZE_ASSERT(RHSequence, 0x3c)
DECOMP_SIZE_ASSERT(RHSequenceElementList, 0x18)
DECOMP_SIZE_ASSERT(RHSprite, 0x22c)

// STUB: GAME 0x00413cb0
bool RHArtificialIntelligence::FUN_00413cb0(RHUnk00571160Position &position)
{
    SBGeoBoundingBox2D box;
    SBGeoPoint2D point;
    ((RHMobileUnk00607da0 *)&box)->FUN_00607da0(*(const RHMobileUnk00607da0 *)m_actor->m_data->Unk0055fa10(m_actor->m_data->m_88));
    box.Translate(SBGeoVector2D((const SBGeoVector2D &)FUN_0040cbf0((const RHMalignityPosition &)position)));
    if (((RHPathObstacleGrid *)g_unk0x6c0a9c)->FUN_004f5890(box, position.layer))
    {
        point = box.FUN_00608f40();
        position.y = point.m_y;
        position.x = point.m_x;
        return true;
    }
    return false;
}

#include "RHSequenceGenericConstruction.h"

class RHSeekPointSelectionList : public std::list<RHSeekPoint *>
{
public:
    RHSeekPointSelectionList() : dirty(true) {}
    ~RHSeekPointSelectionList() { clear(); }
    iterator cursor;
    bool dirty;
    int index;
};

DECOMP_SIZE_ASSERT(RHSeekPointSelectionList, 0x18)

// STUB: GAME 0x004139d0
bool RHArtificialIntelligence::FUN_004139d0(RHMalignityPosition &position, float scale, unsigned short extra)
{
    RHSeekPointSelectionList candidates;
    unsigned short limit = FUN_0040ec20(FUN_004165e0(m_actor, true), position).FUN_005fc700(1.0f) * scale + extra;
    unsigned short count = g_unk0x006c06f0.size();
    for (unsigned short index = 0; index < count; ++index)
    {
        RHSeekPoint *seek = g_unk0x006c06f0[index];
        int distance = FUN_0040ec20(seek->Position(), position).FUN_005fc700(1.0f);
        if (seek->Position().layer != position.layer)
            distance += 100;
        if ((unsigned short)distance < limit)
        {
            typedef RHSeekPointSelectionList::iterator Iterator;
            Iterator (std::list<RHSeekPoint *>::*insertOne)(Iterator, RHSeekPoint *const &) = &std::list<RHSeekPoint *>::insert;
            (candidates.*insertOne)(candidates.end(), seek);
            candidates.dirty = true;
        }
    }
    unsigned short choices = candidates.size();
    if (choices != 0)
    {
        ((RHSeqList *)&candidates)->GoTo(rand() % choices);
        position = (*candidates.cursor)->Position();
        return true;
    }
    return false;
}

// FUNCTION: GAME 0x004137a0
RHSeekPoint *RHArtificialIntelligence::FUN_004137a0()
{
    SBGeoPoint2D origin;
    SBGeoVector2D direction;
    unsigned bestDistance = 0xffff;
    RHSeekPoint *nearest = 0;
    origin = FUN_0040cc20(m_actor);
    unsigned short count = g_unk0x006c06f0.size();
    for (unsigned short index = 0; index < count; ++index)
    {
        RHSeekPoint *seek = g_unk0x006c06f0[index];
        direction = FUN_0040cbf0(seek->Position()).Unk005fc110(origin);
        int distance = direction.FUN_005fc700(1.0f);
        if (seek->Position().area != m_actor->m_data->m_dc)
            distance += 1000;
        if (RHAIField<char>(this, 0xfd))
        {
            bool approaching = direction.FUN_005fc660(RHAIField<SBGeoPoint2D>(this, 0xf4).Unk005fc110(origin)) > 0.0f;
            if (approaching)
                distance += 5000;
        }
        if ((unsigned short)distance < (unsigned short)bestDistance)
        {
            nearest = seek;
            bestDistance = distance;
        }
    }
    return nearest;
}

#include "RHSequenceElementGeneric.h"
#include "RHSequenceMovementConstruction.h"
#include "RHMalignityStimulus.h"
#include "RHWaypoint.h"
#include "RHMalignityActorCalls.h"
#include "RHAIStateCalls.h"

DECOMP_SIZE_ASSERT(RHUnk005866a0, 0x74)
DECOMP_SIZE_ASSERT(RHUnk00588530, 0x9c)
DECOMP_SIZE_ASSERT(RHPositionInterface, 0x140)
DECOMP_SIZE_ASSERT(RHWaypoint, 0x7c)
DECOMP_STATIC_ASSERT(offsetof(RHFastFindGrid, m_width) == 0x3e98)
DECOMP_STATIC_ASSERT(offsetof(RHSequence, m_elements) == 0x08)
DECOMP_STATIC_ASSERT(offsetof(RHSequenceElementList, m_cursor) == 0x0c)
DECOMP_STATIC_ASSERT(offsetof(RHSequenceElementList, m_dirty) == 0x10)
DECOMP_STATIC_ASSERT(offsetof(RHUnk00584d60, m_orders) == 0x18)
DECOMP_STATIC_ASSERT(offsetof(RHUnk005866a0, m_64) == 0x64)
DECOMP_STATIC_ASSERT(offsetof(RHUnk00588530, m_68) == 0x68)
DECOMP_STATIC_ASSERT(offsetof(RHUnk00588530, m_98) == 0x98)
DECOMP_STATIC_ASSERT(offsetof(RHPath, m_c) == 0x0c)
DECOMP_STATIC_ASSERT(offsetof(RHPositionInterface, m_88) == 0x88)
DECOMP_STATIC_ASSERT(offsetof(RHWaypoint, m_64) == 0x64)
DECOMP_STATIC_ASSERT(offsetof(RHWaypoint, m_6c) == 0x6c)

// STUB: GAME 0x00411a00
void RHArtificialIntelligence::FUN_00411a00(unsigned flags)
{
    SBGeoVector2D direction;
    SetMusicState(0, 0);
    if (!(flags & 1))
        SetReactionState(0);
    m_30.ResetHistory();
    typedef std::list<void *> PositionList;
    RHMotionAreaList<void *> &positions = m_26c.m_14;
    PositionList::iterator (PositionList::*begin)() = &PositionList::begin;
    PositionList::iterator (PositionList::*erase)(PositionList::iterator, PositionList::iterator) = &PositionList::erase;
    (positions.*erase)((positions.*begin)(), positions.end());
    positions.m_dirty = true;
    m_26c.m_priority = 0;
    m_26c.m_38 = 0;
    if (RHAIField<unsigned short>(m_actor, 0x5a8) == 0)
        RHAIField<int>(this, 0x88) = 0;
    if (RHAIField<RHMalignityActorCalls *>(this, 0x2b0) &&
        RHAIField<RHMalignityActorCalls *>(this, 0x2b0)->V11c() &&
        m_npcActor->FUN_0048a130(RHAIField<void *>(this, 0x2b0)))
    {
        V10(1, 239);
        FUN_00412cf0(FUN_004165e0(RHAIField<void *>(this, 0x2b0), true), 70, 0);
        if (!RHAIField<char>(this, 0x16c))
            return;
        RHAIField<char>(this, 0x16c) = 0;
    }
    if (m_hasWaypoints)
    {
        RHPath *path = (RHPath *)((char *)m_actor + RHAIField<int>(RHAIField<void *>(m_actor, 0x49c), 4) + 0x4cc);
        unsigned short count = path->GetWaypointCount();
        RHMalignityPosition current;
        current = FUN_004165e0(m_actor, true);
        float closest = FUN_0040ec20((const RHMalignityPosition &)FUN_00412160(path->m_4->First()[0]), current).FUN_005fc700(1.0f);
        unsigned short selected = 0;
        for (unsigned short index = 0; index < count; ++index)
        {
            float distance = FUN_0040ec20((const RHMalignityPosition &)FUN_00412160(path->m_4->First()[index]), current).FUN_005fc700(1.0f);
            if (distance < closest)
            {
                selected = index;
                closest = distance;
            }
        }
        path->Unk005505b0(selected);
        RHWaypoint *waypoint = path->m_4->First()[(unsigned char)path->m_0];
        RHUnk00571160Position position = waypoint->Position();
        direction = FUN_0040ec20((const RHMalignityPosition &)position, current);
        if (selected < (int)path->GetWaypointCount() - 1)
        {
            if (direction.FUN_005fc700(1.0f) < 10.0f ||
                direction.FUN_005fc660(FUN_0040ec20((const RHMalignityPosition &)FUN_00412160(path->LookupNextWaypoint()), (const RHMalignityPosition &)position)) < 0.0f)
                path->Unk005505c0();
        }
        V10(1, 9);
        if (RHAIField<int>(this, 0x304) > 0 && RHAIField<int>(g_pEngine, 0x4a94) == 0 && direction.FUN_005fc700(1.0f) < 50.0f)
            path->InitializeHistoryEntriesOnPath();
        if (Unk00419cc0())
        {
            waypoint = path->m_4->First()[(unsigned char)path->m_0];
            Unk00412240(waypoint->Position(), RHAIField<unsigned short>(this, 0x22c), 1.0f);
        }
        else
        {
            waypoint = path->m_4->First()[(unsigned char)path->m_0];
            Unk00412240(waypoint->Position(), RHAIField<unsigned short>(this, 0x22c) | 0x400, 1.0f);
        }
        return;
    }
    if (m_16f)
    {
        if (m_actor->m_data->m_88 == 8 &&
            FUN_0040ec20(FUN_004165e0(m_actor, true), m_npcActor->m_4dc).FUN_005fc700(1.0f) < 3.0f)
        {
            V10(1, 11);
            Unk00416710(Unk0041a420());
            return;
        }
        V10(1, 7);
        Unk00412240(RHAIField<RHUnk00571160Position>(m_actor, 0x4dc), 0x20, 1.0f);
        return;
    }
    if (m_170)
    {
        if (m_actor->m_data->m_88 == 24 &&
            FUN_0040ec20(FUN_004165e0(m_actor, true), m_npcActor->m_4dc).FUN_005fc700(1.0f) < 3.0f)
        {
            V10(1, 11);
            Unk00416710(Unk0041a420());
            return;
        }
        V10(1, 7);
        Unk00412240(RHAIField<RHUnk00571160Position>(m_actor, 0x4dc), 0x20, 1.0f);
        return;
    }
    V10(1, 7);
    Unk00412240(RHAIField<RHUnk00571160Position>(m_actor, 0x4dc), 0, 1.0f);
}


#include "RHSequenceManager.h"

class RHUnk6c1040;
extern RHUnk6c1040 *g_unk0x6c1040;

SBGeoVector2D FUN_0040ec60(const RHMalignityPosition &first, SBGeoPoint2D second);
RHMalignityPosition FUN_0040ece0(const RHMalignityPosition &position, SBGeoPoint2D point);

// STUB: GAME 0x00410de0
bool RHArtificialIntelligence::HandleWaypointStimulus(const RHMalignityStimulus &stimulus)
{
    unsigned event = stimulus.m_20;
    switch (m_14)
    {
    case 7:
        if (event == 3)
        {
            Unk00412f40(&RHAIField<RHUnk005fc3b0>(m_npcActor, 0x4d4), 0);
            V10(1, 8);
        }
        break;
    case 8:
        if (event == 5)
        {
            if (m_16f)
                m_actor->V44(8);
            else if (m_170)
                m_actor->V44(24);
            V10(1, 0xb);
            Unk00416710(Unk0041a420());
        }
        break;
    case 9:
        if (event == 3)
        {
            V10(1, 10);
            Unk0041ac50();
            RHPath &path = m_npcActor->ActorPath();
            if (path.GetWaypointCount() > 1 && (*path.m_4)[(unsigned char)path.m_0]->m_70)
            {
                path.Unk00550640();
                RHUnk00571160Position waypoint = (*path.m_4)[(unsigned char)path.m_0]->Position();
                path.Unk005505c0();
                RHUnk005866a0 *command = new RHUnk005866a0(1, 0x1a, m_npcActor);
                RHUnk005fc3b0 direction;
                const RHMalignityPosition destination = {waypoint.x, waypoint.y, waypoint.area, (unsigned short)waypoint.layer};
                direction.FUN_005fc430(FUN_0040ec20(FUN_004165e0(m_npcActor, true), destination));
                RHGenericValue value;
                value.m_0 = direction.FUN_005fcc50(1.0f);
                command->m_64.FUN_005873a0(RHGenericPair(0, value));
                RHSequence *sequence = new RHSequence;
                command->m_14 = 1;
                command->AppendToSequence(sequence);
                RHSequenceManager::Instance()->Launch("", 0, sequence);
            }
            else
                DispatchWorldEvent(5);
        }
        break;
    case 10:
    case 0xd:
    {
        if (event != (m_14 == 10 ? 5 : 3))
            break;
        RHPath &path = m_npcActor->ActorPath();
        if (!path.GetWaypointCount())
        {
            V00(0);
            return false;
        }
        RHWaypoint *waypoint = (*path.m_4)[(unsigned char)path.m_0];
        for (unsigned short index = 0; index < m_208.size();)
        {
            RHArtificialIntelligenceCachedList<void *>::iterator entry = m_208.Seek(index);
            RHElementActorNPC *actor = static_cast<RHElementActorNPC *>(*entry);
            RHArtificialIntelligence &ai = actor->Intelligence();
            if (ai.m_14 == 0x16)
            {
                RHMalignityStimulus reaction;
                reaction.m_type = 9;
                reaction.m_20 = 0x13;
                *reinterpret_cast<unsigned short *>(reaction.m_00) = (unsigned char)path.m_0;
                ai.V24(&reaction);
                if (ai.m_14 == 0x16)
                {
                    ++index;
                    continue;
                }
            }
            m_208.erase(m_208.Seek(index));
            m_208.dirty = true;
        }
        if (!waypoint->m_70)
        {
            path.Unk005505c0();
            if (V28())
                break;
            waypoint = (*path.m_4)[(unsigned char)path.m_0];
            if (path.GetWaypointCount() == 1)
            {
                m_hasWaypoints = false;
                m_npcActor->FUN_0048d050();
                V00(0);
            }
            else
            {
                unsigned short flags = m_22c;
                if (!Unk00419cc0())
                    flags |= 0x400;
                if (m_14 == 0xd)
                    flags |= 4;
                V10(1, 0xd);
                Unk00412c80(waypoint, flags);
            }
            break;
        }
        if (waypoint->m_6e)
        {
            ActivateWaypoint(waypoint);
            break;
        }
        unsigned char *commands = static_cast<unsigned char *>((*path.m_4)[(unsigned char)path.m_0]->m_74);
        unsigned char *alternative = commands + 2;
        if (!path.Unk00550660(*alternative))
        {
            alternative += 3;
            if (*reinterpret_cast<unsigned short *>(commands) != 2 || !path.Unk00550660(*alternative))
            {
                FUN_004121a0();
                break;
            }
        }
        unsigned char *entry = commands + *reinterpret_cast<unsigned short *>(alternative + 1);
        const unsigned short count = *reinterpret_cast<unsigned short *>(entry);
        entry += 2;
        unsigned char choice = Unk00419c50();
        for (unsigned short choiceIndex = 0; choiceIndex < count; ++choiceIndex, entry += 3)
        {
            if (choice <= *entry)
            {
                unsigned char *selection = commands + *reinterpret_cast<unsigned short *>(entry + 1);
                m_waypointCommandCount = *reinterpret_cast<short *>(selection);
                m_waypointCommands = selection + 2;
                V10(1, 0xf);
                m_7f = true;
                Unk00410010(false);
                return true;
            }
            choice -= *entry;
        }
        FUN_004121a0();
        break;
    }
    case 0xb:
        if (event == 7 && !V28())
            Unk00416710(Unk0041a420());
        break;
    case 0x10:
        if (event == 5)
            Unk00410010(false);
        break;
    case 0xdc:
    case 0xdd:
        if (event == 3)
        {
            V10(6, 0xde);
            SetMusicState(1, 0);
            SetReactionState(0);
            FUN_00412e90(m_f4, 0);
            m_npcActor->FUN_0048e420(0);
            Unk00416710(rand() % 500 + 500);
        }
        break;
    case 0xde:
        if (event == 7)
            V00(0);
        break;
    case 0xe0:
        if (event != 3 && event != 4)
            break;
        if (!m_fc)
        {
            V10(6, 0xde);
            if (m_fd[0])
                FUN_00412e90(m_f4, 0);
            else
                Unk00412f70(rand() & 0xf, 0);
            SetReactionState(0);
            SetMusicState(1, 0);
            m_npcActor->FUN_0048e420(0);
            Unk00416710(rand() % 500 + 500);
        }
        else if (event == 3)
        {
            --m_fc;
            int heading;
            if (!m_fd[0])
                heading = rand();
            else
            {
                RHUnk005fc3b0 bearing;
                bearing.FUN_005fc430(FUN_0040ec60(FUN_004165e0(m_npcActor, true), m_f4));
                heading = bearing.FUN_005fcc50(1.0f);
                if (m_hasEvaded)
                    heading += rand() % 5 - 2;
                else
                    heading = ((heading + (RHAIField<unsigned char>(m_npcActor, 0xc) & 1 ? 4 : -4)) & 0xf) + rand() % 7 - 3;
            }
            RHUnk005fc3b0 direction;
            direction.Unk005fcd40(heading & 0xf, 1.0f);
            direction.FUN_005fc4d0((float)(rand() % 120 + 50));
            m_hasEvaded = true;
            RHMalignityPosition destination = FUN_0040ece0(FUN_004165e0(m_npcActor, true), direction);
            RHUnk00571160Position position = {destination.x, destination.y, destination.area, (short)destination.layer};
            Unk00412240(position, m_fc ? 0x415 : 0x15, 1.0f);
        }
        else
        {
            m_hasEvaded = false;
            RHSeekPoint *seek = FUN_004137a0();
            if (seek)
            {
                RHMalignityPosition destination = seek->Position();
                RHUnk00571160Position position = {destination.x, destination.y, destination.area, (short)destination.layer};
                Unk00412240(position, m_fc ? 0x401 : 1, 1.0f);
            }
            else
                DispatchWorldEvent(3);
            if (m_16c[2])
            {
                m_16c[2] = 0;
                --m_fc;
                DispatchWorldEvent(3);
            }
        }
        break;
    }
    return true;
}

// STUB: GAME 0x00412240
bool RHArtificialIntelligence::Unk00412240(const RHUnk00571160Position &position, unsigned short flags, float length)
{
    m_378 = position;
    m_388 = flags;
    if ((flags & 0x200) && !FUN_00413cb0((RHUnk00571160Position &)position))
        goto failed;
    if ((RHAIField<unsigned>(m_actor, 4) & 0x1f) == 4 && (flags & 0xd802) > 0)
        flags &= 0x27fd;
    if (FUN_0040ec20(FUN_004165e0(m_actor, true), (const RHMalignityPosition &)position).FUN_005fc700(1.0f) < 5.0f && !m_16f && !m_170)
    {
        const RHOrder *current = m_npcActor->m_134;
        switch (current ? current->m_24 : 0x11b)
        {
        case 3:
        case 0x8c:
        case 0x11b:
            if (g_unk0x006c06ca > 0)
                RHAIField<char>(this, 0x16d) = 1;
            else
            {
                RHMalignityStimulus stimulus;
                stimulus.m_20 = 3;
                RHAIField<unsigned short>(&stimulus, 0) = 0;
                stimulus.m_type = 0;
                V24(&stimulus);
            }
            return true;
        }
    }
    {
        unsigned short distance;
        if (flags & 0x80)
        {
            distance = RHAIField<unsigned short>(this, 0x74);
            if (FUN_0040ec20(FUN_004165e0(m_actor, true), (const RHMalignityPosition &)position).Unk005fc6d0(1.0f) <= distance * distance &&
                position.layer == RHAIField<short>(m_actor->m_data, 0xde))
            {
                if (g_unk0x006c06ca > 0)
                    RHAIField<char>(this, 0x16d) = 1;
                else
                {
                    RHMalignityStimulus stimulus;
                    RHAIField<unsigned short>(&stimulus, 0) = 0;
                    stimulus.m_type = 0;
                    stimulus.m_20 = 3;
                    V24(&stimulus);
                }
                return true;
            }
        }
        else
            distance = 0;
        if (!(position.x > 0.0f && RHAIField<float>(g_pEngine, 0x4730) > position.x &&
            position.y > 0.0f && RHAIField<float>(g_pEngine, 0x4734) > position.y && position.area && position.layer >= 0))
            goto failed;
        if (flags & 0x10)
        {
            SBGeoBoundingBox2D box;
            RHPositionInterface &profile = RHAIField<RHPositionInterface>(m_actor->m_data, 4);
            SBGeoBoundingBox2D *bounds = profile.Unk0055fa10(profile.m_88);
            unsigned short layer = RHAIField<unsigned short>(m_actor->m_data, 0xde);
            if (!g_unk0x6c0a9c->Unk004f9170(FUN_0040cc20(m_actor), FUN_0040cbf0((const RHMalignityPosition &)position), layer, bounds))
            {
                RHAIField<char>(this, 0x16c) = 1;
                return false;
            }
        }
        if ((flags & 4) && !(flags & 0x10) &&
            (RHAIField<void *>(m_actor->m_data, 0xe0) != position.area || RHAIField<short>(m_actor->m_data, 0xde) != position.layer))
            flags ^= 4;
        int animation = flags & 8 ? 6 : flags & 0x8000 ? 290 : flags & 1 ? 10 : 6;
        RHSequence *sequence = new RHSequence;
        unsigned short level = 1;
        unsigned short movementFlags = 0;
        if ((flags & 4) > 0)
            movementFlags = 1;
        if ((flags & 2) > 0)
            movementFlags |= 0x10;
        if ((flags & 0x400) > 0)
            movementFlags |= 0x40;
        if ((flags & 0x4000) > 0)
            movementFlags |= 0x4000;
        if ((flags & 0x800) > 0)
        {
            int posture = RHAIField<int>(m_actor, 0x144);
            if (posture < 7 || posture > 11)
            {
                RHUnk005866a0 *command = new RHUnk005866a0(level++, 50, m_actor);
                command->Unk00586ed0(33, 0);
                command->Unk00586ed0(24, 0);
                command->Unk00586e00(34, false);
                command->AppendToSequence(sequence);
            }
            movementFlags |= 0x200;
        }
        else
        {
            int posture = RHAIField<int>(m_actor, 0x144);
            if (posture >= 7)
            {
                if (posture > 11)
                {
                    if (posture == 15)
                        (new RHUnk00584d60(level++, 139, m_actor))->AppendToSequence(sequence);
                }
                else
                    (new RHUnk00584d60(level++, 51, m_actor))->AppendToSequence(sequence);
            }
        }
        if ((flags & 0x1000) > 0)
            movementFlags |= 0x1000;
        int posture = RHAIField<int>(m_actor, 0x144);
        if (posture >= 12 && posture <= 14)
            (new RHUnk00584d60(level++, 107, m_actor))->AppendToSequence(sequence);
        const RHSprite &sprite = *m_actor->m_data;
        if (sprite.m_dc == position.area && sprite.Layer() == static_cast<unsigned short>(position.layer))
        {
            RHUnk00588530 *movement = new RHUnk00588530(level++, 20, m_actor, animation,
                FUN_0040cbf0((const RHMalignityPosition &)position), 0, (float)distance, movementFlags);
            movement->m_98 = length;
            movement->AppendToSequence(sequence);
        }
        else if (!sequence->FUN_00582640(level, m_actor, animation, m_actor->m_data->m_20,
            m_actor->m_data->m_dc, m_actor->m_data->Layer(),
            FUN_0040cbf0((const RHMalignityPosition &)position), position.area, position.layer, 0, (float)distance, movementFlags, length))
        {
            if (sequence)
                delete sequence;
            goto failed;
        }
        if (flags & 0x20)
        {
            RHUnk005866a0 *command = new RHUnk005866a0(level++, 26, m_actor);
            ((RHSequenceElementGeneric *)command)->FUN_00586e50(0, ((RHUnk005fc3b0 *)((char *)m_actor + 0x4d4))->FUN_005fcc50(0.57357645f));
            command->AppendToSequence(sequence);
            if (m_170)
                (new RHUnk00584d60(level++, 144, m_actor))->AppendToSequence(sequence);
            else
                (new RHUnk00584d60(level++, 122, m_actor))->AppendToSequence(sequence);
        }
        if ((unsigned short)sequence->m_elements.size() > 0)
            RHSequenceManager::Instance()->Launch("", 0, sequence);
        else if (sequence)
            delete sequence;
        if (m_npcActor->FUN_0046bd20() == 23)
            m_npcActor->FUN_0048d020();
        return true;
    }
failed:
    RHAIField<char>(this, 0x16c) = 1;
    return false;
}

// FUNCTION: GAME 0x00412f70
bool RHArtificialIntelligence::Unk00412f70(unsigned short direction, int mode)
{
    SBGeoPoint2D point;
    RHArtificialIntelligenceActor *actor = m_actor;
    if ((unsigned)direction == (int)RHAIField<short>(actor->m_data, 0xd8) &&
        RHAIField<int>(actor, 0x144) >= 0 && RHAIField<int>(actor, 0x144) <= 1)
    {
        RHAIField<char>(this, 0x16e) = 1;
        return true;
    }
    m_npcActor->FUN_0048d020();
    RHSequence *sequence = new RHSequence;
    RHUnk005866a0 *command = new RHUnk005866a0(1, (unsigned char)mode ? 28 : 26, m_actor);
    command->Unk00586e90(0, direction);
    command->AppendToSequence(sequence);
    RHSequenceManager::Instance()->Launch("", 0, sequence);
    return true;
}

// FUNCTION: GAME 0x00413240
void RHArtificialIntelligence::FUN_00413240(SBGeoPoint2D point, int first, int second)
{
    SBGeoPoint2D origin = RHAIField<SBGeoPoint2D>(RHAIField<void *>(m_actor, 0x50), 0x24);
    RHAIField<SBGeoPoint2D>(this, 0xf4) = point;
    FUN_004132d0(first, 1, second);
}

RHUnk00613e90 FUN_00414360(const RHMalignityPosition &position, bool mode);

// FUNCTION: GAME 0x004130b0
void RHArtificialIntelligence::FUN_004130b0(RHMalignityPosition position)
{
    RHUnk00613e90 direction;
    direction = FUN_00414360(position, true).FUN_005df550(m_actor->m_data->m_c);
    unsigned short heading = ((const RHUnk005fc3b0 &)SBGeoVector2D(direction.x, direction.y)).FUN_005fcc50(0.57357645f);
    ((RHScriptBatchCalls *)m_actor)->Unk00486f50(&position, false);
    RHSequence *sequence = new RHSequence;
    RHUnk005866a0 *turn = new RHUnk005866a0(1, 26, m_actor);
    turn->Unk00586e90(0, heading);
    turn->AppendToSequence(sequence);
    RHUnk005866a0 *action = new RHUnk005866a0(2, 119, m_actor);
    action->Unk00586e90(0, heading);
    action->AppendToSequence(sequence);
    RHSequenceManager::Instance()->Launch("", 0, sequence);
}

// Parked: house-branch register and insertion scheduling.
// STUB: GAME 0x00414550
bool RHArtificialIntelligence::InitState()
{
    SBGeoPoint2D point;
    m_16f = false;
    m_170 = false;
    m_173 = false;
    RHSector *sector = static_cast<RHSector *>(m_npcActor->m_50->m_dc);
    bool done = true;
    const unsigned short sectorFlags = static_cast<unsigned>(sector->m_30) >> 13;
    if (sectorFlags & 1)
    {
        m_173 = done;
        V10(1, 17);
        RHSectorBuilding *house = static_cast<RHSectorBuilding *>(sector);
        typedef SBList<RHSectorBuilding *> HouseList;
        int (HouseList::*findHouse)(RHSectorBuilding *const &, bool) = &HouseList::Find;
        if ((mlistHouses.*findHouse)(house, true) == -1)
            mlistHouses.InsertLastWithNodeAllocator(house);
    }
    else
    {
        RHElementActorNPC *actor;
        switch (m_initialAction)
        {
        case 0:
        case 1:
        case 3:
            V10(1, 11);
            Unk00416710(Unk0041a420());
            return done;
        case 45:
            V10(0, 1);
            m_npcActor->StoreLifePoints(0);
            m_npcActor->Unk0046bcf0(13, 0);
            ((RHScriptBatchCalls *)m_actor)->Unk00464630();
            actor = m_npcActor;
            actor->m_490 = done;
            break;
        case 47:
            V10(0, 1);
            m_npcActor->StoreLifePoints(0);
            m_npcActor->Unk0046bcf0(12, 0);
            ((RHScriptBatchCalls *)m_actor)->Unk00464630();
            actor = m_npcActor;
            actor->m_490 = done;
            break;
        case 48:
            V10(0, 2);
            m_actor->Vdc(300, 0, 0);
            m_npcActor->Unk0046bcf0(3, 0);
            ((RHScriptBatchCalls *)m_actor)->Unk00464630();
            break;
        case 270:
            V10(1, 11);
            m_npcActor->Unk0046bcf0(24, 0);
            ((RHScriptBatchCalls *)m_actor)->Unk00464630();
            m_170 = done;
            break;
        case 162:
            V10(0, 3);
            ((RHArtificialIntelligence *)m_actor)->Unk00486f60();
            m_npcActor->Unk0046bcf0(1, 16);
            ((RHScriptBatchCalls *)m_actor)->Unk00464630();
            SetReactionState(4);
            break;
        case 159:
            V10(1, 11);
            Unk00416710(Unk0041a420());
            m_npcActor->Unk0046bcf0(8, 0);
            ((RHScriptBatchCalls *)m_actor)->Unk00464630();
            m_16f = done;
            break;
        default:
            V10(1, 11);
            Unk00416710(Unk0041a420());
            SBAssert(0, g_unk0x006a73c8, 3734,
                     // STRING: GAME 0x006a7700
                     "Actor at (%f, %f): Initial action %u not supported by AI.",
                     m_actor->m_data->m_20.m_x, m_actor->m_data->m_20.m_y, (unsigned short)m_initialAction);
            return done;
        }
    }
    return false;
}

// Parked: delete omits the ecx-to-eax transfer and reloads the sentinel before the cursor.
// STUB: GAME 0x004148b0
bool RHArtificialIntelligence::SerializeAllAI(SBFile &file)
{
    // STRING: GAME 0x006a773c
    RHSerializeName(file, "RHArtificialIntelligence");
    if (file.Access(&g_unk0x006c07de, 1) < 0)
    {
        SBString *err = file.GetError();
        const char *reason = err->m_chars ? err->m_chars : "";
        SBAssert(0, g_unk0x006a73c8,
                 3764, "Serialize failed reason is %s", reason);
        return false;
    }
    unsigned count = g_unk0x006c06f0.size();
    for (unsigned i = 0; i < count; ++i)
    {
        if (!g_unk0x006c06f0[i]->SerializeStatus(file))
        {
            SBAssert(1, "P:\\Robin Hood\\RHartificialintelligence.cpp", 3772, "Serialization failed");
            return false;
        }
    }
    count = g_unk0x006c06d0.size();
    for (i = 0; i < count; ++i)
    {
        if (!((RHArtificialIntelligenceStaticObject *)g_unk0x006c06d0[i])->V0c(file))
        {
            SBAssert(1, "P:\\Robin Hood\\RHartificialintelligence.cpp", 3779, "Serialization failed");
            return false;
        }
    }
    if (file.Access(&g_unk0x006c07e2, 2) < 0)
    {
        SBString *err = file.GetError();
        const char *reason = err->m_chars ? err->m_chars : "";
        SBAssert(0, g_unk0x006a73c8,
                 3782, "Serialize failed reason is %s", reason);
        return false;
    }
    if (file.Access(&g_unk0x006c07e4, 2) < 0)
    {
        SBString *err = file.GetError();
        const char *reason = err->m_chars ? err->m_chars : "";
        SBAssert(0, g_unk0x006a73c8,
                 3783, "Serialize failed reason is %s", reason);
        return false;
    }
    if (file.Access(&g_unk0x006c07e6, 2) < 0)
    {
        SBString *err = file.GetError();
        const char *reason = err->m_chars ? err->m_chars : "";
        SBAssert(0, g_unk0x006a73c8,
                 3784, "Serialize failed reason is %s", reason);
        return false;
    }
    if (file.Access(&g_unk0x006c078c, 4) < 0)
    {
        SBString *err = file.GetError();
        const char *reason = err->m_chars ? err->m_chars : "";
        SBAssert(0, g_unk0x006a73c8,
                 3786, "Serialize failed reason is %s", reason);
        return false;
    }
    if (file.Access(&g_unk0x006c0780, 4) < 0)
    {
        SBString *err = file.GetError();
        const char *reason = err->m_chars ? err->m_chars : "";
        SBAssert(0, g_unk0x006a73c8,
                 3787, "Serialize failed reason is %s", reason);
        return false;
    }
    if (!file.m_bLoading)
    {
        g_unk0x006c0784 = time(0);
        if (file.Access(&g_unk0x006c0784, 4) < 0)
        {
            SBString *err = file.GetError();
            const char *reason = err->m_chars ? err->m_chars : "";
            SBAssert(0, g_unk0x006a73c8,
                      3800, "Serialize failed reason is %s", reason);
            return false;
        }
        srand(g_unk0x006c0784);
    }
    else
    {
        if (file.Access(&g_unk0x006c0784, 4) < 0)
        {
            SBString *err = file.GetError();
            const char *reason = err->m_chars ? err->m_chars : "";
            SBAssert(0, g_unk0x006a73c8,
                      3812, "Serialize failed reason is %s", reason);
            return false;
        }
        srand(g_unk0x006c0784);
    }
    if (file.m_bLoading)
    {
        mlistForbiddenRemarks.Destroy();
        mlistForbiddenRemarks.m_dirty = true;
    }
    return true;
}

template <class T> inline void RHArtificialIntelligenceValueList<T>::clear()
{
    typedef RHScriptIter (RHTitbitList::*Erase)(RHScriptIter, RHScriptIter);
    (((RHTitbitList *)this)->*(Erase)&RHTitbitList::Clear)(((RHUnk0046eb30 *)this)->FUN_0046eb80(), RHScriptIter((RHScriptNode *)m_head));
    m_dirty = true;
}

template <class T> inline T &RHArtificialIntelligenceValueList<T>::operator[](unsigned index)
{
    ((RHTitbitList *)this)->At(index);
    return m_current->m_value;
}

// TEMPLATE: GAME 0x004242e0
// ?Insert@?$RHArtificialIntelligenceValueList@VRHStimulus@@@@QAE?AUIterator@1@U21@ABVRHStimulus@@@Z
template <class T>
typename RHArtificialIntelligenceValueList<T>::Iterator RHArtificialIntelligenceValueList<T>::Insert(Iterator position, const T &value)
{
    RHArtificialIntelligenceValueNode<T> *previous = position.node->m_previous;
    RHArtificialIntelligenceValueNode<T> *node = (RHArtificialIntelligenceValueNode<T> *)operator new(sizeof(RHArtificialIntelligenceValueNode<T>));
    node->m_next = position.node ? position.node : node;
    node->m_previous = previous ? previous : node;
    position.node->m_previous = node;
    node->m_previous->m_next = node;
    new (&node->m_value) T(value);
    ++m_count;
    Iterator result = {node};
    return result;
}

RHArtificialIntelligenceValueList<RHStimulus>::Iterator EmitAIStimulusInsert(RHArtificialIntelligenceValueList<RHStimulus> &list, RHArtificialIntelligenceValueList<RHStimulus>::Iterator position, const RHStimulus &value)
{
    typedef RHArtificialIntelligenceValueList<RHStimulus> List;
    List::Iterator (List::*insert)(List::Iterator, const RHStimulus &) = &List::Insert;
    return (list.*insert)(position, value);
}

// TEMPLATE: GAME 0x0048f110
// ?Append@?$RHArtificialIntelligenceValueList@VRHStimulus@@@@QAEXABVRHStimulus@@@Z
template <class T>
void RHArtificialIntelligenceValueList<T>::Append(const T &value)
{
    RHArtificialIntelligenceValueNode<T> *position = m_head;
    RHArtificialIntelligenceValueNode<T> *previous = position->m_previous;
    RHArtificialIntelligenceValueNode<T> *node = (RHArtificialIntelligenceValueNode<T> *)operator new(sizeof(RHArtificialIntelligenceValueNode<T>));
    node->m_next = position ? position : node;
    node->m_previous = previous ? previous : node;
    position->m_previous = node;
    node->m_previous->m_next = node;
    new (&node->m_value) T(value);
    ++m_count;
}

void EmitAIStimulusAppend(RHArtificialIntelligenceValueList<RHStimulus> &list, const RHStimulus &value)
{
    void (RHArtificialIntelligenceValueList<RHStimulus>::*append)(const RHStimulus &) = &RHArtificialIntelligenceValueList<RHStimulus>::Append;
    (list.*append)(value);
}

#include "Decomp.h"

DECOMP_SIZE_ASSERT(RHStimulus, 0x2c)
DECOMP_STATIC_ASSERT(sizeof(std::list<RHStimulus>::iterator) == sizeof(RHArtificialIntelligenceValueList<RHStimulus>::Iterator))
DECOMP_SIZE_ASSERT(RHArtificialIntelligenceCachedList<void *>, 0x24)
DECOMP_SIZE_ASSERT(RHArtificialIntelligenceCachedList<RHStimulus>, 0x4c)
DECOMP_SIZE_ASSERT(RHArtificialIntelligenceCachedList<RHStimulus>::Node, 0x34)
DECOMP_SIZE_ASSERT(RHArtificialIntelligenceCachedList<RHArtificialIntelligenceTriple>, 0x2c)
DECOMP_STATIC_ASSERT(offsetof(RHArtificialIntelligenceCachedList<RHStimulus>, value) == 0x20)
DECOMP_SIZE_ASSERT(RHArtificialIntelligence, 0x38c)
DECOMP_STATIC_ASSERT(offsetof(RHArtificialIntelligence, m_30) == 0x30)
DECOMP_STATIC_ASSERT(offsetof(RHArtificialIntelligence, m_f4) == 0xf4)
DECOMP_STATIC_ASSERT(offsetof(RHArtificialIntelligence, m_100) == 0x100)
DECOMP_STATIC_ASSERT(offsetof(RHArtificialIntelligence, m_124) == 0x124)
DECOMP_STATIC_ASSERT(offsetof(RHArtificialIntelligence, m_148) == 0x148)
DECOMP_STATIC_ASSERT(offsetof(RHArtificialIntelligence, m_178) == 0x178)
DECOMP_STATIC_ASSERT(offsetof(RHArtificialIntelligence, m_1d4) == 0x1d4)
DECOMP_STATIC_ASSERT(offsetof(RHArtificialIntelligence, m_1f8) == 0x1f8)
DECOMP_STATIC_ASSERT(sizeof(SBList<RHElementObject *>) == 0x24)
DECOMP_STATIC_ASSERT(offsetof(SBList<RHElementObject *>, m_current) == 0x0c)
DECOMP_STATIC_ASSERT(offsetof(SBList<RHElementObject *>, m_found) == 0x1c)
DECOMP_STATIC_ASSERT(offsetof(RHArtificialIntelligence, m_208) == 0x208)
DECOMP_STATIC_ASSERT(offsetof(RHArtificialIntelligence, m_230) == 0x230)
DECOMP_STATIC_ASSERT(offsetof(RHArtificialIntelligence, m_26c) == 0x26c)
DECOMP_STATIC_ASSERT(offsetof(RHArtificialIntelligence, m_2b4) == 0x2b4)
DECOMP_STATIC_ASSERT(offsetof(RHArtificialIntelligence, m_2d8) == 0x2d8)
DECOMP_STATIC_ASSERT(offsetof(RHArtificialIntelligence, m_2fc) == 0x2fc)
DECOMP_STATIC_ASSERT(offsetof(RHArtificialIntelligence, m_320) == 0x320)
DECOMP_STATIC_ASSERT(offsetof(RHArtificialIntelligence, m_34c) == 0x34c)
DECOMP_SIZE_ASSERT(RHArtificialIntelligenceValueList<RHStimulus>, 0x18)
DECOMP_SIZE_ASSERT(RHArtificialIntelligenceValueNode<RHStimulus>, 0x34)
DECOMP_STATIC_ASSERT(offsetof(RHPath, m_0) == 0)
DECOMP_STATIC_ASSERT(offsetof(RHPath, m_1) == 1)
DECOMP_STATIC_ASSERT(offsetof(RHPath, m_2) == 2)
DECOMP_STATIC_ASSERT(offsetof(RHPath, m_4) == 4)
DECOMP_STATIC_ASSERT(offsetof(RHPath, m_8) == 8)

#define RHAI_LOCAL_ACCESS(address, size, line) \
    if (file.Access(address, size) < 0) \
    { \
        SBString *error = file.GetError(); \
        const char *reason = error->m_chars ? error->m_chars : ""; \
        SBAssert(0, g_unk0x006a73c8, line, "Serialize failed reason is %s", reason); \
        return false; \
    }

#define RHAI_LOCAL_FIELD(offset, size, line) RHAI_LOCAL_ACCESS((char *)this + offset, size, line)

#define RHAI_LOCAL_CHECK(expression, line) \
    if (!(expression)) \
    { \
        SBAssert(1, "P:\\Robin Hood\\RHartificialintelligence.cpp", line, "Serialization failed"); \
        return false; \
    }

// Parked: 87.95%; four-byte frame gap, container scheduling and rule 28.
// STUB: GAME 0x00414be0
bool RHArtificialIntelligence::Unk00414be0(SBFile &file)
{
    RHStimulus stimulus;
    // STRING: GAME 0x006a77ac
    RHSerializeName(file, "RHArtificialIntelligenceLocalAI");
    unsigned count;
    unsigned i;
    if (file.m_version > 37)
    {
        SerializePosition(RHAIField<RHArtificialIntelligencePosition>(this, 0x378), file);
        RHAI_LOCAL_FIELD(0x388, 2, 0xf1b)
        RHAI_LOCAL_FIELD(0x38a, 2, 0xf1c)
    }
    else
        RHAIField<void *>(this, 0x380) = 0;
    if (file.m_version > 32)
    {
        RHArtificialIntelligenceValueList<int> &list = RHAIField<RHArtificialIntelligenceValueList<int> >(this, 0x230);
        int value;
        if (file.m_bLoading)
        {
            RHAI_LOCAL_ACCESS(&count, 4, 0xf2b)
            list.clear();
            for (i = 0; i < count; ++i)
            {
                RHAI_LOCAL_ACCESS(&value, 4, 0xf31)
                ((RHUnkList *)&list)->insert(RHUnkIter(list.m_head), (RHOrder *const &)value);
                list.m_dirty = true;
            }
        }
        else
        {
            count = list.m_count;
            RHAI_LOCAL_ACCESS(&count, 4, 0xf39)
            for (i = 0; i < count; ++i)
            {
                value = list[i];
                RHAI_LOCAL_ACCESS(&value, 4, 0xf3f)
            }
        }
    }
    if (file.m_version >= 14)
    {
        RHAI_LOCAL_FIELD(0x25c, 2, 0xf46)
    }
    if (file.m_version >= 12)
    {
        RHArtificialIntelligenceValueList<RHArtificialIntelligenceTriple> &list = RHAIField<RHArtificialIntelligenceValueList<RHArtificialIntelligenceTriple> >(this, 0x34c);
        RHArtificialIntelligenceTriple value;
        if (file.m_bLoading)
        {
            RHAI_LOCAL_ACCESS(&count, 4, 0xf4e)
            list.clear();
            for (i = 0; i < count; ++i)
            {
                RHAI_LOCAL_ACCESS(&value, 12, 0xf54)
                ((RHArtificialIntelligenceTripleList *)&list)->insert(RHArtificialIntelligenceIterator((RHArtificialIntelligenceNode *)list.m_head), value);
                list.m_dirty = true;
            }
        }
        else
        {
            count = list.m_count;
            RHAI_LOCAL_ACCESS(&count, 4, 0xf5c)
            for (i = 0; i < count; ++i)
            {
                RHAI_LOCAL_ACCESS(&list[i], 12, 0xf61)
            }
        }
    }
    RHAI_LOCAL_CHECK(FUN_00416b30((void *&)m_actor, file), 0xf67)
    RHAI_LOCAL_FIELD(0x0c, 4, 0xf6a)
    RHAI_LOCAL_FIELD(0x10, 4, 0xf6b)
    RHAI_LOCAL_FIELD(0x14, 4, 0xf6c)
    RHAI_LOCAL_FIELD(0x18, 4, 0xf6d)
    RHAI_LOCAL_FIELD(0x1c, 4, 0xf6e)
    RHAI_LOCAL_FIELD(0x20, 4, 0xf6f)
    RHAI_LOCAL_FIELD(0x24, 1, 0xf70)
    RHAI_LOCAL_FIELD(0x28, 4, 0xf71)
    RHAI_LOCAL_FIELD(0x2c, 1, 0xf73)
    RHAI_LOCAL_FIELD(0x71, 1, 0xf75)
    RHAI_LOCAL_FIELD(0x72, 1, 0xf78)
    RHAI_LOCAL_FIELD(0x73, 1, 0xf79)
    RHAI_LOCAL_FIELD(0x74, 2, 0xf7a)
    RHPath *cursor = (RHPath *)((char *)this + 0x30);
    RHAI_LOCAL_CHECK(cursor->SerializeStatus(file), 0xf7e)
    RHAI_LOCAL_FIELD(0x70, 1, 0xf7f)
    if (RHAIField<char>(this, 0x70))
    {
        unsigned short offset;
        if (file.m_bLoading)
        {
            RHAI_LOCAL_ACCESS(&offset, 2, 0xf87)
            void *waypoint = RHAIField<void **>(RHAIField<void *>(cursor, 4), 4)[RHAIField<unsigned char>(cursor, 0)];
            RHAIField<char *>(this, 0x78) = RHAIField<char *>(waypoint, 0x74) + offset;
        }
        else
        {
            void *waypoint = RHAIField<void **>(RHAIField<void *>(cursor, 4), 4)[RHAIField<unsigned char>(cursor, 0)];
            offset = (unsigned short)(RHAIField<char *>(this, 0x78) - RHAIField<char *>(waypoint, 0x74));
            RHAI_LOCAL_ACCESS(&offset, 2, 0xf8d)
        }
    }
    RHAI_LOCAL_FIELD(0x7c, 2, 0xf90)
    RHAI_LOCAL_FIELD(0x7e, 1, 0xf91)
    RHAI_LOCAL_CHECK(FUN_00416b30(RHAIField<void *>(this, 0x80), file), 0xf94)
    RHAI_LOCAL_CHECK(FUN_00416b30(RHAIField<void *>(this, 0x84), file), 0xf95)
    RHAI_LOCAL_CHECK(FUN_00416b30(RHAIField<void *>(this, 0x88), file), 0xf96)
    RHAI_LOCAL_CHECK(FUN_00416b30(RHAIField<void *>(this, 0x8c), file), 0xf97)
    RHAI_LOCAL_CHECK(FUN_00416b30(RHAIField<void *>(this, 0x90), file), 0xf9a)
    RHAI_LOCAL_CHECK(FUN_00416b30(RHAIField<void *>(this, 0x94), file), 0xf9b)
    RHAI_LOCAL_FIELD(0x98, 1, 0xf9e)
    RHAI_LOCAL_FIELD(0x9c, 4, 0xf9f)
    RHAI_LOCAL_FIELD(0xa0, 1, 0xfa0)
    RHAI_LOCAL_FIELD(0xa4, 4, 0xfa1)
    RHAI_LOCAL_FIELD(0xa8, 2, 0xfa4)
    RHAI_LOCAL_FIELD(0xaa, 2, 0xfa7)
    RHAI_LOCAL_FIELD(0xac, 4, 0xfaa)
    RHAI_LOCAL_FIELD(0xb0, 4, 0xfab)
    RHAI_LOCAL_FIELD(0xb4, 4, 0xfac)
    RHAI_LOCAL_FIELD(0xb8, 4, 0xfad)
    RHAI_LOCAL_FIELD(0xbc, 4, 0xfae)
    RHAI_LOCAL_FIELD(0xc0, 2, 0xfaf)
    RHAI_LOCAL_FIELD(0xc2, 2, 0xfb0)
    RHAI_LOCAL_FIELD(0xc4, 2, 0xfb1)
    RHAI_LOCAL_FIELD(0xc6, 2, 0xfb2)
    RHAI_LOCAL_FIELD(0xc8, 2, 0xfb3)
    RHAI_LOCAL_FIELD(0xca, 1, 0xfb6)
    RHAI_LOCAL_CHECK(FUN_00416b30(RHAIField<void *>(this, 0xcc), file), 0xfb7)
    SerializePosition(RHAIField<RHArtificialIntelligencePosition>(this, 0xd0), file);
    SerializePosition(RHAIField<RHArtificialIntelligencePosition>(this, 0xe0), file);
    RHAI_LOCAL_FIELD(0xf0, 1, 0xfbe)
    RHAI_LOCAL_FIELD(0xf4, 4, 0xfc1)
    RHAI_LOCAL_FIELD(0xf8, 4, 0xfc2)
    RHAI_LOCAL_FIELD(0xfc, 1, 0xfc3)
    RHAI_LOCAL_FIELD(0xfd, 1, 0xfc4)
    RHAI_LOCAL_CHECK(SerializeListOfPointersToHumans(RHAIField<RHArtificialIntelligenceList>(this, 0x100), file), 0xfc8)
    RHAI_LOCAL_CHECK(SerializeListOfPointersToActorsNPC(RHAIField<RHArtificialIntelligenceList>(this, 0x124), file), 0xfc9)
    RHAI_LOCAL_CHECK(SerializeListOfPointersToActorsNPC(RHAIField<RHArtificialIntelligenceList>(this, 0x148), file), 0xfca)
    RHAI_LOCAL_FIELD(0x16c, 1, 0xfcd)
    RHAI_LOCAL_FIELD(0x16d, 1, 0xfce)
    RHAI_LOCAL_FIELD(0x16e, 1, 0xfcf)
    RHAI_LOCAL_FIELD(0x16f, 1, 0xfd2)
    RHAI_LOCAL_FIELD(0x170, 1, 0xfd3)
    RHAI_LOCAL_FIELD(0x171, 1, 0xfd7)
    RHAI_LOCAL_FIELD(0x172, 1, 0xfda)
    RHAI_LOCAL_FIELD(0x173, 1, 0xfdd)
    RHAI_LOCAL_FIELD(0x174, 1, 0xfe1)
    RHAI_LOCAL_FIELD(0x175, 1, 0xfe2)
    RHArtificialIntelligenceValueList<RHStimulus> &stimuli = RHAIField<RHArtificialIntelligenceValueList<RHStimulus> >(this, 0x178);
    if (file.m_bLoading)
    {
        RHAI_LOCAL_ACCESS(&count, 4, 0xfe6)
        RHScriptIter first((RHScriptNode *)stimuli.m_head->m_next);
        RHScriptNode *last = (RHScriptNode *)stimuli.m_head;
        while (first.node != last)
        {
            typedef RHProfilePointerList::iterator Native;
            typedef Native (Native::*Increment)(int);
            typedef RHScriptIter (RHSectorActorIter::*Forward)(int);
            Increment increment = &Native::operator++;
            ((RHUnk0046eb30 *)&stimuli)->erase((((RHSectorActorIter *)&first)->*(Forward)increment)(0));
        }
        stimuli.m_dirty = true;
        for (i = 0; i < count; ++i)
        {
            RHAI_LOCAL_CHECK(stimulus.Serialize(file), 0xfec)
            RHArtificialIntelligenceStimulusNode *head = (RHArtificialIntelligenceStimulusNode *)stimuli.m_head;
            head->m_previous = ((RHArtificialIntelligenceStimulusList *)&stimuli)->Unk00424340(head, head->m_previous);
            RHArtificialIntelligenceStimulusNode *node = head->m_previous;
            node->m_previous->m_next = node;
            FUN_00424470((RHStimulus *)(node + 1), &stimulus);
            ++stimuli.m_count;
            stimuli.m_dirty = true;
        }
    }
    else
    {
        count = stimuli.m_count;
        RHAI_LOCAL_ACCESS(&count, 4, 0xff4)
        for (i = 0; i < count; ++i)
        {
            RHAI_LOCAL_CHECK(stimuli[i].Serialize(file), 0xff9)
        }
    }
    RHAI_LOCAL_FIELD(0x1c4, 1, 0xffc)
    RHAI_LOCAL_FIELD(0x1c5, 1, 0xffd)
    RHAI_LOCAL_FIELD(0x1c6, 2, 0x1000)
    RHAI_LOCAL_FIELD(0x1c8, 4, 0x1003)
    RHAI_LOCAL_FIELD(0x1cc, 4, 0x1004)
    RHAI_LOCAL_CHECK(((RHUnkPathGeometry *)g_unk0x6c0a9c)->Unk004fc030(file, RHAIField<void *>(this, 0x1d0)), 0x1006)
    RHAI_LOCAL_CHECK(SerializeListOfPointersToObjects(m_1d4, file), 0x1008)
    RHAI_LOCAL_CHECK(g_pEngine->FUN_004c4110(file, m_1f8), 0x1009)
    RHAI_LOCAL_CHECK(((RHReconnaissanceEngine *)g_pEngine)->Unk004c3cb0(file, RHAIField<void *>(this, 0x1fc)), 0x100a)
    RHAI_LOCAL_CHECK(((RHReconnaissanceEngine *)g_pEngine)->Unk004c3cb0(file, RHAIField<void *>(this, 0x200)), 0x100b)
    RHAI_LOCAL_FIELD(0x204, 1, 0x100c)
    RHAI_LOCAL_FIELD(0x7f, 1, 0x100e)
    SerializeListOfPointersToActorsNPC(RHAIField<RHArtificialIntelligenceList>(this, 0x208), file);
    unsigned short &walkingFlags = RHAIField<unsigned short>(this, 0x22c);
    if (file.m_bLoading)
    {
        RHAI_LOCAL_ACCESS(&walkingFlags, 2, 0x1013)
        if ((RHAIField<unsigned>(m_actor, 4) & 31) == 4 && (walkingFlags & 0xd802))
        {
            SBAssert(0, g_unk0x006a73c8, 0x1017,
                     // STRING: GAME 0x006a7784
                     "Bad walking flags for civilians read!");
            walkingFlags &= 0x27fd;
        }
    }
    else
    {
        if ((RHAIField<unsigned>(m_actor, 4) & 31) == 4 && (walkingFlags & 0xd802))
        {
            SBAssert(0, g_unk0x006a73c8, 0x1020,
                     // STRING: GAME 0x006a7758
                     "Bad walking flags for civilians written!");
            walkingFlags &= 0x27fd;
        }
        RHAI_LOCAL_ACCESS(&walkingFlags, 2, 0x1023)
    }
    RHAI_LOCAL_FIELD(0x22e, 1, 0x1025)
    RHAI_LOCAL_FIELD(0x258, 4, 0x1027)
    if (file.m_bLoading && RHAIField<int>(this, 0x258) != 121)
    {
        unsigned short flags = RHAIField<unsigned short>(this, 0x25c);
        RHAIField<int>(this, 0x258) = 121;
        RHAIField<unsigned short>(this, 0x25c) = 0;
        Unk004195f0(flags);
    }
    RHAI_LOCAL_FIELD(0x25e, 2, 0x1031)
    RHAI_LOCAL_FIELD(0x25f, 1, 0x1032)
    RHAI_LOCAL_FIELD(0x260, 4, 0x1034)
    RHAI_LOCAL_FIELD(0x264, 4, 0x1035)
    RHAI_LOCAL_FIELD(0x268, 1, 0x1036)
    RHAI_LOCAL_CHECK(((RHReconnaissanceReport *)((char *)this + 0x26c))->Serialize(file), 0x1038)
    RHAI_LOCAL_FIELD(0x2ac, 1, 0x103a)
    RHAI_LOCAL_FIELD(0x348, 1, 0x103b)
    RHAI_LOCAL_CHECK(((RHReconnaissanceEngine *)g_pEngine)->Unk004c3cb0(file, RHAIField<void *>(this, 0x2b0)), 0x103d)
    SerializeListOfPointersToActorsNPC(RHAIField<RHArtificialIntelligenceList>(this, 0x2b4), file);
    SerializeListOfPointersToActorsNPC(RHAIField<RHArtificialIntelligenceList>(this, 0x2d8), file);
    SerializeListOfPointersToActorsNPC(RHAIField<RHArtificialIntelligenceList>(this, 0x2fc), file);
    RHAI_LOCAL_FIELD(0x344, 1, 0x1041)
    RHAI_LOCAL_FIELD(0x346, 2, 0x1042)
    return SerializeExactlyThisAI(file);
}

#undef RHAI_LOCAL_ACCESS
#undef RHAI_LOCAL_FIELD
#undef RHAI_LOCAL_CHECK

// FUNCTION: GAME 0x00416710
void RHArtificialIntelligence::Unk00416710(unsigned value)
{
    Unk00422b70(7, value);
    if (value == 0)
        value = 1;
    ((RHArtificialIntelligenceActorCalls *)m_actor)->Unk0048b450(value, 0);
}

// FUNCTION: GAME 0x00416740
short FUN_00416740()
{
    const unsigned short &weight = g_unk0x006c078a;
    const unsigned short &value = g_unk0x006c06c2;
    short result;
    if (weight > 0)
        result = (int)(unsigned short)value / (int)(unsigned short)weight;
    else if (g_unk0x006c0738 == g_unk0x006c06c0)
        result = 50;
    else
        result = g_unk0x006c0738 ? 0 : 100;
    if (g_unk0x006c07b4.weight > 0)
    {
        short weighted = *(unsigned long *)&g_unk0x006c07b4 * result;
        weighted += g_unk0x006c07b4.value;
        weighted += value;
        result = weighted / (g_unk0x006c07b4.weight + (int)(unsigned short)weight);
    }
    if (result < 0)
        result = 0;
    else if (result > 100)
        result = 100;
    g_unk0x006c078a = 0;
    g_unk0x006c06c2 = 0;
    g_unk0x006c07b4.weight = 0;
    g_unk0x006c07b4.value = 0;
    g_unk0x006c0738 = false;
    g_unk0x006c06c0 = false;
    return result;
}

short EmitRHAIConsiderations()
{
    return FUN_00416740();
}


// Parked: target keeps maximum in EBP and the consideration level in its own slot.
// STUB: GAME 0x00416800
short FUN_00416800(int distribution, short minimum, short maximum)
{
    short range = maximum - minimum;
    unsigned char level = (unsigned char)FUN_00416740();
    short value;
    switch (distribution)
    {
    case 3:
        return level * range / 100 + minimum;
    case 0:
        if (range == 0)
            return minimum;
        return rand() % range + minimum;
    case 2:
    {
        int scale = range;
        short spread = (short)(scale * 0.333);
        int offset = (int)((double)scale * 0.5);
        short center = level * scale / 100 + minimum;
        short sum;
        if (spread > 0)
            sum = rand() % spread + rand() % spread + rand() % spread;
        else
            sum = 0;
        value = sum + (center - offset);
        break;
    }
    case 1:
    {
        int scale = range;
        short spread = (short)(scale * 0.166);
        int offset = (int)(scale * 0.25);
        short center = level * scale / 100 + minimum;
        short sum;
        if (spread > 0)
            sum = rand() % spread + rand() % spread + rand() % spread;
        else
            sum = 0;
        value = sum + (center - offset);
        break;
    }
    default:
        return 0;
    }
    if (value < minimum)
        value = minimum;
    if (value > maximum)
        value = maximum;
    return value;
}

short EmitRHAIRandomValue()
{
    return FUN_00416800(0, 0, 0);
}

// FUNCTION: GAME 0x00416b30
bool FUN_00416b30(void *&value, SBFile &file)
{
    unsigned short index;
    RHArtificialIntelligenceEngineView *engine;
    if (file.m_bLoading)
    {
        if (file.Access(&index, 2) < 0)
        {
            SBString *err = file.GetError();
            const char *reason = err->m_chars ? err->m_chars : "";
            SBAssert(0,
                     g_unk0x006a73c8,
                     4772, "Serialize failed reason is %s", reason);
            return false;
        }
        if (index == 0xd431)
        {
            value = 0;
            return true;
        }
        engine = (RHArtificialIntelligenceEngineView *)g_pEngine;
        if (index >= engine->m_elements.size())
            return false;
        value = engine->m_elements[index];
        return true;
    }
    {
        if (value)
        {
            engine = (RHArtificialIntelligenceEngineView *)g_pEngine;
            engine->m_elements.Find(value, index);
        }
        else
            index = 0xd431;
        if (file.Access(&index, 2) < 0)
        {
            SBString *err = file.GetError();
            const char *reason = err->m_chars ? err->m_chars : "";
            SBAssert(0, g_unk0x006a73c8,
                     4820, "Serialize failed reason is %s", reason);
            return false;
        }
        return true;
    }
}

// FUNCTION: GAME 0x00416c80
bool RHArtificialIntelligence::SerializeListOfPointersToActorsNPC(RHArtificialIntelligenceList &list, SBFile &file)
{
    // STRING: GAME 0x006a77cc
    RHSerializeName(file, "ListOfPointerToActorsNPC");
    unsigned count;
    RHArtificialIntelligenceElement *element;
    if (file.m_bLoading)
    {
        list.clear();
        if (file.Access(&count, 4) < 0)
        {
            SBString *err = file.GetError();
            const char *reason = err->m_chars ? err->m_chars : "";
            SBAssert(0, g_unk0x006a73c8,
                     4980, "Serialize failed reason is %s", reason);
            return false;
        }
        for (unsigned i = 0; i < count; ++i)
        {
            if (!FUN_00416b30((void *&)element, file))
            {
                SBAssert(1, "P:\\Robin Hood\\RHartificialintelligence.cpp", 4985, "Serialization failed");
                return false;
            }
            if (element)
            {
                unsigned type = element->m_flags & 0xf;
                if (type != 4)
                    return false;
                list.InsertLast((void *)element);
            }
        }
    }
    else
    {
        count = list.m_count;
        if (file.Access(&count, 4) < 0)
        {
            SBString *err = file.GetError();
            const char *reason = err->m_chars ? err->m_chars : "";
            SBAssert(0, g_unk0x006a73c8,
                     5013, "Serialize failed reason is %s", reason);
            return false;
        }
        for (unsigned i = 0; i < count; ++i)
        {
            list.Traverse(i, RHArtificialIntelligenceTraversal<true>(), RHArtificialIntelligenceList::SaveNPCPointers);
            element = list.m_current.m_node->m_data;
            if (!FUN_00416b30((void *&)element, file))
            {
                SBAssert(1, "P:\\Robin Hood\\RHartificialintelligence.cpp", 5019, "Serialization failed");
                return false;
            }
        }
    }
    return true;
}

// FUNCTION: GAME 0x00416f40
bool RHArtificialIntelligence::SerializeListOfPointersToHumans(RHArtificialIntelligenceList &list, SBFile &file)
{
    // STRING: GAME 0x006a77e8
    RHSerializeName(file, "ListOfPointerToHumans");
    unsigned count;
    RHArtificialIntelligenceElement *element;
    if (file.m_bLoading)
    {
        list.clear();
        if (file.Access(&count, 4) < 0)
        {
            SBString *err = file.GetError();
            const char *reason = err->m_chars ? err->m_chars : "";
            SBAssert(0, g_unk0x006a73c8,
                     5053, "Serialize failed reason is %s", reason);
            return false;
        }
        for (unsigned i = 0; i < count; ++i)
        {
            if (!FUN_00416b30((void *&)element, file))
            {
                SBAssert(1,
                         // STRING: GAME 0x006a73f8
                         "P:\\Robin Hood\\RHartificialintelligence.cpp",
                         5058, "Serialization failed");
                return false;
            }
            list.InsertLast((void *)element);
        }
    }
    else
    {
        count = list.m_count;
        if (file.Access(&count, 4) < 0)
        {
            SBString *err = file.GetError();
            const char *reason = err->m_chars ? err->m_chars : "";
            SBAssert(0, g_unk0x006a73c8,
                     5068, "Serialize failed reason is %s", reason);
            return false;
        }
        for (unsigned i = 0; i < count; ++i)
        {
            list.Traverse(i, RHArtificialIntelligenceTraversal<true>(), RHArtificialIntelligenceList::SaveHumanPointers);
            element = list.m_current.m_node->m_data;
            if (!FUN_00416b30((void *&)element, file))
            {
                SBAssert(1, "P:\\Robin Hood\\RHartificialintelligence.cpp",
                         5075, "Serialization failed");
                return false;
            }
        }
    }
    return true;
}

template<> inline void SBList<RHElementObject *>::InsertLast(RHElementObject *const &value)
{
    _Nodeptr (SBList::*allocate)(_Nodeptr, _Nodeptr) = &SBList::_Buynode;
    void (__cdecl *construct)(RHElementObject **, RHElementObject *const &) = std::_Construct;
    _Nodeptr position = _Head;
    _Acc::_Prev(position) = (this->*allocate)(position, _Acc::_Prev(position));
    position = _Acc::_Prev(position);
    _Acc::_Next(_Acc::_Prev(position)) = position;
    construct(&_Acc::_Value(position), value);
    ++_Size;
    m_dirty = true;
}

template<> inline void SBList<RHElementObject *>::GoToForTraversal(int wanted)
{
    typedef std::list<RHElementObject *> List;
    void (*advance)(List::iterator &, int, std::bidirectional_iterator_tag) = &std::_Advance;
    int count = _Size;
    List::iterator &current = m_current;
    if (m_dirty)
    {
        if (wanted <= (count + 1) / 2)
        {
            std::advance(current = List::iterator((*(List::_Nodeptr volatile *)&_Head)->_Next), wanted);
            m_dirty = false;
        }
        else
        {
            std::bidirectional_iterator_tag category;
            int distance = wanted;
            distance -= count;
            advance(SetCurrent(end()), distance, category);
            m_dirty = false;
        }
    }
    else
    {
        int previous = m_index;
        if (wanted == previous)
            return;
        if (wanted < previous)
        {
            if (wanted < (previous + 1) / 2)
            {
                std::bidirectional_iterator_tag category;
                advance(SetCurrent(begin()), wanted, category);
            }
            else
            {
                int distance = wanted;
                distance -= previous;
                std::advance(current, distance);
            }
        }
        else if (wanted < (previous + count) / 2)
        {
            int distance = wanted;
            distance -= previous;
            std::advance(current, distance);
        }
        else
        {
            current = List::iterator(*(List::_Nodeptr volatile *)&_Head);
            int distance = wanted - count;
            for (; distance > 0; --distance)
                ++current;
            for (; distance < 0; ++distance)
                --current;
        }
    }
    m_index = wanted;
}

// TEMPLATE: GAME 0x0044e8b0 FOLDED
// ?erase@?$list@PAVRHElementObject@@V?$allocator@PAVRHElementObject@@@std@@@std@@QAE?AViterator@12@V312@0@Z
// TEMPLATE: GAME 0x004e52a0 FOLDED
// ??1?$list@PAVRHElementObject@@V?$allocator@PAVRHElementObject@@@std@@@std@@QAE@XZ
// TEMPLATE: GAME 0x0059f720 FOLDED
// ?_Buynode@?$list@PAVRHElementObject@@V?$allocator@PAVRHElementObject@@@std@@@std@@IAEPAU_Node@12@PAU312@0@Z
// TEMPLATE: GAME 0x0059fb00 FOLDED
// ?_Construct@std@@YAXPAPAVRHElementObject@@ABQAV2@@Z
// TEMPLATE: GAME 0x005c9010 FOLDED
// ?_Advance@std@@YAXAAViterator@?$list@PAVRHElementObject@@V?$allocator@PAVRHElementObject@@@std@@@1@HUbidirectional_iterator_tag@1@@Z

// FUNCTION: GAME 0x004171f0
bool RHArtificialIntelligence::SerializeListOfPointersToObjects(SBList<RHElementObject *> &list, SBFile &file)
{
    // STRING: GAME 0x006a7800
    RHSerializeName(file, "ListOfPointerToObjects");
    unsigned count;
    void *element;
    if (file.m_bLoading)
    {
        list.RemoveAll();
        if (file.Access(&count, 4) < 0)
        {
            SBString *err = file.GetError();
            const char *reason = err->m_chars ? err->m_chars : "";
            SBAssert(0, g_unk0x006a73c8,
                     5110, "Serialize failed reason is %s", reason);
            return false;
        }
        for (unsigned i = 0; i < count; ++i)
        {
            if (!FUN_00416b30(element, file))
            {
                SBAssert(1, "P:\\Robin Hood\\RHartificialintelligence.cpp", 5115, "Serialization failed");
                return false;
            }
            if (element)
            {
                RHElement *candidate = static_cast<RHElement *>(element);
                unsigned type = candidate->m_04 & 3;
                if (type == 3)
                {
                    RHElementObject *object = static_cast<RHElementObject *>(candidate);
                    list.InsertLast(object);
                }
            }
        }
    }
    else
    {
        count = list.Count();
        if (file.Access(&count, 4) < 0)
        {
            SBString *err = file.GetError();
            const char *reason = err->m_chars ? err->m_chars : "";
            SBAssert(0, g_unk0x006a73c8,
                     5134, "Serialize failed reason is %s", reason);
            return false;
        }
        for (unsigned i = 0; i < count; ++i)
        {
            list.GoToForTraversal(i);
            element = *list.m_current;
            if (!FUN_00416b30(element, file))
            {
                SBAssert(1, "P:\\Robin Hood\\RHartificialintelligence.cpp", 5140, "Serialization failed");
                return false;
            }
        }
    }
    return true;
}

// FUNCTION: GAME 0x004174b0
bool RHArtificialIntelligence::SerializePosition(RHArtificialIntelligencePosition &position, SBFile &file)
{
    // STRING: GAME 0x006a7818
    RHSerializeName(file, "RHArtificialIntelligencePosition");
    if (file.Access(&position.m_00, 4) < 0)
    {
        SBString *err = file.GetError();
        const char *reason = err->m_chars ? err->m_chars : "";
        SBAssert(0, g_unk0x006a73c8,
                 5166, "Serialize failed reason is %s", reason);
        return false;
    }
    if (file.Access(&position.m_04, 4) < 0)
    {
        SBString *err = file.GetError();
        const char *reason = err->m_chars ? err->m_chars : "";
        SBAssert(0, g_unk0x006a73c8,
                 5167, "Serialize failed reason is %s", reason);
        return false;
    }
    if (file.Access(&position.m_0c, 2) < 0)
    {
        SBString *err = file.GetError();
        const char *reason = err->m_chars ? err->m_chars : "";
        SBAssert(0, g_unk0x006a73c8,
                 5168, "Serialize failed reason is %s", reason);
        return false;
    }
    ((RHUnkPathGeometry *)g_unk0x6c0a9c)->Unk004fbec0(file, position.m_08);
    return true;
}

#include "RHDrawManagerCore.h"

extern float g_unk0x006774cc;

void FUN_00417ab0(const SBGeoBoundingBox2D &box, unsigned char red, unsigned char green, unsigned char blue,
                 SBDrawManager *draw, bool shade);
void FUN_00417ca0(const SBGeoBoundingBox2D &box, unsigned char red, unsigned char green, unsigned char blue,
                 SBDrawManager *draw, unsigned char thickness, bool shade);

// Parked: 94.29%; clipped-box vector temporaries use different stack slots and argument registers.
// STUB: GAME 0x00417580
void RHArtificialIntelligence::FUN_00417580()
{
    SBGeoPoint2D center;
    SBGeoBoundingBox2D outline;
    SBGeoBoundingBox2D fill;
    RHDrawManager *draw = RHDrawManager::mpDrawManager;
    SBGeoBoundingBox2D clip = draw->FUN_00417a20();
    float scale = draw->m_14;
    center = RHAIField<SBGeoPoint2D>(RHAIField<void *>(m_actor, 0x50), 0x24).Unk005fc190(SBGeoVector2D(0.0f, -55.0f));
    void *interfaceObject = RHAIField<void *>(m_actor, 0x49c);
    unsigned short first = RHAIField<unsigned short>(m_actor, 0x648);
    unsigned short second = RHAIField<unsigned short>(m_actor, 0x546 + RHAIField<int>(interfaceObject, 4));
    unsigned short maximum = first > second ? first : second;
    unsigned value;
    if (maximum > 1000)
        value = 1000;
    else
        value = (unsigned short)(first > second ? first : second);
    fill.FUN_00609050(center.FUN_005fc200(SBGeoVector2D(20.0f, 2.0f)),
        center.Unk005fc190(SBGeoVector2D(((unsigned short)value * g_unk0x006774cc) * 40.0f - 20.0f, 0.0f)));
    ((RHMobileUnk00607da0 *)&fill)->FUN_00607da0((const RHMobileUnk00607da0 &)clip.FUN_006092c0(fill));
    if (fill.Unk00608f30())
    {
        fill -= (SBGeoVector2D)clip.m_p0;
        fill.FUN_006091d0(scale);
        FUN_00417ab0(fill, 255, 0, 0, draw->m_drawManager, false);
    }
    outline.FUN_00609050(center.FUN_005fc200(SBGeoVector2D(20.0f, 2.0f)),
        center.Unk005fc190(SBGeoVector2D(20.0f, 2.0f)));
    ((RHMobileUnk00607da0 *)&outline)->FUN_00607da0((const RHMobileUnk00607da0 &)clip.FUN_006092c0(outline));
    if (outline.Unk00608f30())
    {
        outline -= (SBGeoVector2D)clip.m_p0;
        outline.FUN_006091d0(scale);
        FUN_00417ca0(outline, 255, 255, 255, draw->m_drawManager, 0, false);
    }
}

// FUNCTION: GAME 0x00417a20
SBGeoBoundingBox2D SBGeoBoundingBox2D::FUN_00417a20()
{
    return *this;
}

// FUNCTION: GAME 0x00417a40
unsigned short FUN_00417a40(unsigned char red, unsigned char green, unsigned char blue, unsigned short depth)
{
    switch ((unsigned char)depth)
    {
    case 15:
        return (((red & 0xf8) << 5) | (green & 0xf8)) << 2 | (blue >> 3);
    case 16:
        return (((red & 0xf8) << 5) | (green & 0xfc)) << 3 | (blue >> 3);
    }
    return 0;
}


// FUNCTION: GAME 0x00417ab0
void FUN_00417ab0(const SBGeoBoundingBox2D &box, unsigned char red, unsigned char green, unsigned char blue,
                 SBDrawManager *draw, bool shade)
{
    SBGeoPoint2D lowerLeft;
    SBGeoPoint2D upperRight;
    unsigned short depth = draw->UnkField10c();
    unsigned short color = FUN_00417a40(red, green, blue, depth);
    double r;
    unsigned short brightRed = (unsigned short)((r = red) * 1.5);
    if (brightRed > 255)
        brightRed = 255;
    double g;
    unsigned short brightGreen = (unsigned short)((g = green) * 1.5);
    if (brightGreen > 255)
        brightGreen = 255;
    double b;
    unsigned short brightBlue = (unsigned short)((b = blue) * 1.5);
    if (brightBlue > 255)
        brightBlue = 255;
    unsigned short bright = FUN_00417a40((unsigned char)brightRed, (unsigned char)brightGreen, (unsigned char)brightBlue,
        draw->UnkField10c());
    unsigned short dark = FUN_00417a40((unsigned char)(0.7 * r), (unsigned char)(0.7 * g),
        (unsigned char)(0.7 * b), draw->UnkField10c());
    draw->FUN_005e61e0(0, &box, color, 0);
    if (shade)
    {
        upperRight.Set(box.m_p1.m_x, box.m_p0.m_y);
        lowerLeft.Set(box.m_p0.m_x, box.m_p1.m_y);
        draw->FUN_005ecbd0(0, lowerLeft, box.m_p1, dark);
        draw->FUN_005ecbd0(0, box.m_p1, upperRight, dark);
        draw->FUN_005ecbd0(0, lowerLeft, box.m_p0, bright);
        draw->FUN_005ecbd0(0, box.m_p0, upperRight, bright);
    }
}

// FUNCTION: GAME 0x00417ca0
void FUN_00417ca0(const SBGeoBoundingBox2D &box, unsigned char red, unsigned char green, unsigned char blue,
                 SBDrawManager *draw, unsigned char thickness, bool shade)
{
    SBGeoBoundingBox2D expanded;
    SBGeoPoint2D first;
    SBGeoPoint2D last;
    unsigned short color = FUN_00417a40(red, green, blue, draw->UnkField10c());
    unsigned short dark = FUN_00417a40((unsigned char)(red * 0.7), (unsigned char)(green * 0.7),
        (unsigned char)(blue * 0.7), draw->UnkField10c());
    float top = box.m_p0.m_y;
    float left = box.m_p0.m_x;
    float size = thickness;
    first.m_x = left - size - 1.0f;
    first.m_y = top - size - 1.0f;
    double bottom = box.m_p1.m_y;
    double right = box.m_p1.m_x;
    last.m_x = size + right;
    last.m_y = size + bottom;
    expanded.FUN_00609050(first, last);
    if (shade)
        draw->FUN_005ecdc0(0, expanded.FUN_006090d0(SBGeoVector2D(1.0f, 1.0f)), dark, 0);
    draw->FUN_005ecdc0(0, expanded, color, 0);
}

void EmitArtificialIntelligenceDebug(SBGeoBoundingBox2D &box)
{
    box.FUN_00417a20();
    FUN_00417a40(0, 0, 0, 0);
    FUN_00417ab0(box, 0, 0, 0, (SBDrawManager *)&box, false);
    FUN_00417ca0(box, 0, 0, 0, (SBDrawManager *)&box, 0, false);
}

class RHArtificialIntelligenceDoorCalls
{
public:
    virtual bool V00(int mode, void *actor, int first, int second, int third) = 0;
};

// Parked: 26.76%; nearest-door stack layout, temporary lifetimes and iterator register allocation differ.
// STUB: GAME 0x00417ed0
void *RHArtificialIntelligence::FUN_00417ed0(SBGeoPoint2D *position, bool active)
{
    RHUnk005fc3b0 direction;
    SBGeoPoint2D own;
    unsigned short best = 0xffff;
    void *result = 0;
    own = RHAIField<SBGeoPoint2D>(RHAIField<void *>(m_actor, 0x50), 0x24);
    RHArtificialIntelligenceStaticArray &doors = RHAIField<RHArtificialIntelligenceStaticArray>(g_unk0x6c0a9c, 0x4080);
    unsigned short count = doors.size();
    for (unsigned short index = 0; index < count; ++index)
    {
        void *door = doors[index];
        if (RHAIField<int>(door, 4) != 1)
            continue;
        direction.FUN_005fc430(RHAIField<SBGeoPoint2D>(door, 0x18).Unk005fc110(own));
        if (RHAIField<int>(door, 0x88) != 1)
            continue;
        void *area = RHAIField<void *>(RHAIField<void *>(m_actor, 0x50), 0xe0);
        if (!((RHAIField<unsigned>(area, 0x30) >> 13) & 1))
            area = 0;
        if (RHAIField<void *>(door, 0x10) == area ||
            !((RHArtificialIntelligenceDoorCalls *)door)->V00(1, m_actor, 0, 0, 0))
            continue;
        if (position)
        {
            SBGeoPoint2D offset = FUN_0040ec20(*(RHMalignityPosition *)position,
                FUN_004165e0(m_actor, true));
            if (((SBGeoVector2D &)direction).FUN_005fc660(offset) >= 0.0f)
                continue;
        }
        if (active && !RHAIField<bool>(RHAIField<void *>(door, 0x10), 0x118))
            continue;
        RHMalignityPosition destination;
        destination.x = RHAIField<float>(door, 0x18);
        destination.y = RHAIField<float>(door, 0x1c);
        destination.area = RHAIField<void *>(door, 0x0c);
        destination.layer = RHAIField<unsigned short>(door, 0x14);
        SBGeoPoint2D offset = FUN_0040ec20(destination, FUN_004165e0(m_actor, true));
        direction.FUN_005fc430(offset);
        int distance = (int)direction.FUN_005fc700(1.0f);
        void *profile = RHAIField<void *>(m_actor, 0x50);
        if (destination.area != RHAIField<void *>(profile, 0xe0))
            distance += 500;
        if (destination.layer != RHAIField<unsigned short>(profile, 0xde))
            distance += 300;
        unsigned short candidate = (unsigned short)distance;
        if (candidate >= best)
            continue;
        bool blocked = false;
        if (m_actor->V130() == 1)
        {
            RHArtificialIntelligenceList &occupants = RHAIField<RHArtificialIntelligenceList>(RHAIField<void *>(door, 0x10), 0xf4);
            unsigned short size = occupants.m_count;
            for (unsigned short occupant = 0; occupant < size; ++occupant)
            {
                occupants.Traverse(occupant, RHArtificialIntelligenceTraversal<false>());
                if ((occupants.m_current.m_node->m_data->m_flags & 15) == 12)
                {
                    blocked = true;
                    break;
                }
            }
        }
        if (!blocked)
        {
            best = candidate;
            result = door;
        }
    }
    return result;
}

class RHArtificialIntelligenceDispatchView
{
public:
    virtual void V00() = 0;
    virtual void V04() = 0;
    virtual void V08() = 0;
    virtual void V0c() = 0;
    virtual void V10() = 0;
    virtual void V14() = 0;
    virtual void V18() = 0;
    virtual void V1c() = 0;
    virtual void V20() = 0;
    virtual void V24(RHStimulus *stimulus) = 0;
};

#include "RHHikingGuideStorage.h"

// Parked: 82.38%; argument/register scheduling and dispatch tail merging.
// STUB: GAME 0x00418600
bool RHArtificialIntelligence::Unk00418600(unsigned short path)
{
    RHUnk005fc3b0 direction;
    Unk00410600();
    if (path == 0xffff)
    {
        RHAIField<char>(this, 0x70) = 0;
        ((RHPath *)((char *)this + 0x30))->Unk00550f60(0xffff);
        RHUnk00571160Position position;
        ((RHPositionInterface *)((char *)m_actor->m_data + 4))->GetPosition(position);
        RHAIField<RHUnk00571160Position>(m_actor, 0x4dc) = position;
        direction.Unk005fcd40(RHAIField<unsigned short>(m_actor->m_data, 0xd8), 0.57357645f);
        RHAIField<SBGeoVector2D>(m_actor, 0x4d4) = direction;
        char disabled = RHAIField<char>(this, 0x1c4);
        m_16f = 0;
        m_170 = 0;
        m_173 = 0;
        if (!disabled)
        switch (RHAIField<int>(this, 0x0c))
        {
        case 1:
        {
            RHStimulus stimulus;
            stimulus.Unk004188d0(0x15);
            ((RHArtificialIntelligenceDispatchView *)this)->V24(&stimulus);
            break;
        }
        }
    }
    else if (path == 0xfffe)
    {
        RHAIField<char>(this, 0x70) = 0;
        ((RHPath *)((char *)this + 0x30))->Unk00550f60(0xffff);
        RHUnk00571160Position position;
        ((RHPositionInterface *)((char *)m_actor->m_data + 4))->GetPosition(position);
        RHAIField<RHUnk00571160Position>(m_actor, 0x4dc) = position;
        direction.Unk005fcd40(RHAIField<unsigned short>(m_actor->m_data, 0xd8), 0.57357645f);
        RHAIField<SBGeoVector2D>(m_actor, 0x4d4) = direction;
        char disabled = RHAIField<char>(this, 0x1c4);
        m_16f = 1;
        m_170 = 0;
        m_173 = 0;
        if (!disabled)
        switch (RHAIField<int>(this, 0x0c))
        {
        case 1:
        {
            RHStimulus stimulus;
            stimulus.m_20 = 0x15;
            *(unsigned short *)stimulus.m_00 = 0;
            stimulus.m_type = 0;
            ((RHArtificialIntelligenceDispatchView *)this)->V24(&stimulus);
            break;
        }
        }
    }
    else
    {
        RHAIField<char>(this, 0x70) = 1;
        RHUnk0051d2c0 **first = g_unk0x6c0b9c->m_04.begin();
        unsigned count = first == 0 ? 0 : g_unk0x6c0b9c->m_04.end() - first;
        if (path > (unsigned short)count)
        {
            SBAssert(1, g_unk0x006a73c8, 5598,
                     // STRING: GAME 0x006a783c
                     "Assigned illegal path on point (%f,%f) !", m_actor->m_data->m_20.m_x, m_actor->m_data->m_20.m_y);
            return false;
        }
        ((RHPath *)((char *)this + 0x30))->Unk00550f60(path);
        char disabled = RHAIField<char>(this, 0x1c4);
        m_16f = 0;
        m_170 = 0;
        if (!disabled)
        switch (RHAIField<int>(this, 0x0c))
        {
        case 1:
        {
            RHStimulus stimulus;
            stimulus.m_20 = 0x15;
            *(unsigned short *)stimulus.m_00 = 0;
            stimulus.m_type = 0;
            ((RHArtificialIntelligenceDispatchView *)this)->V24(&stimulus);
            break;
        }
        }
    }
    return true;
}

// FUNCTION: GAME 0x004188d0
void RHStimulus::Unk004188d0(int value)
{
    *(unsigned short *)m_00 = 0;
    m_20 = value;
    m_type = 0;
}

#include "RHSoundCore.h"

// GLOBAL: GAME 0x006c07e0
unsigned short g_unk0x006c07e0;
// GLOBAL: GAME 0x006c1070
RHSound *g_unk0x006c1070;

#define RHAI_REMARK_ERROR(message, line) \
    { \
        std::string name = FUN_00420d40(remark); \
        const char *text = name.c_str(); \
        RHSprite *data = m_actor->m_data; \
        SBAssert(0, g_unk0x006a73c8, line, message, text, \
                 (unsigned short)data->m_20.m_x, (unsigned short)data->m_20.m_y); \
    }

// Parked: 61.78%; string cleanup, search/register scheduling and switch layout.
// STUB: GAME 0x00418c40
void RHArtificialIntelligence::Unk00418c40(int remark, unsigned short flags)
{
    SBGeoPoint2D position;
    unsigned variant = 0xffff;
    Unk00422b70(4, remark);
    if (RHAIField<char>(m_actor, 8))
    {
        Unk00422b70(5, 0);
        Unk004195f0(flags);
        return;
    }
    RHArtificialIntelligenceList &forbidden = RHAIField<RHArtificialIntelligenceList>(this, 0x230);
    RHAIField<int>(this, 0x250) = remark;
    RHAIField<char>(this, 0x248) = 1;
    forbidden.m_current.m_node = forbidden.m_head->m_next;
    int count = forbidden.m_count;
    int i = 0;
    while (i < count)
    {
        if ((int)forbidden.m_current.m_node->m_data == RHAIField<int>(this, 0x250))
            break;
        ++i;
        ((RHSectorActorIter *)&forbidden.m_current)->operator++(0);
    }
    if (i < count)
    {
        RHAIField<int>(this, 0x24c) = i;
        forbidden.m_dirty = false;
        forbidden.m_index = i;
    }
    else
    {
        forbidden.m_dirty = true;
        RHAIField<int>(this, 0x24c) = -1;
    }
    if (RHAIField<int>(this, 0x24c) != -1)
    {
        Unk00422b70(5, 1);
        Unk004195f0(flags);
        return;
    }
    if (!(flags & 8) && Unk00419b20(remark))
    {
        Unk00422b70(5, 2);
        Unk004195f0(flags);
        return;
    }
    if (!(flags & 1) && ((RHArtificialIntelligenceActorCalls *)m_actor)->Unk00485e60())
    {
        Unk00422b70(5, 3);
        Unk004195f0(flags);
        return;
    }
    if (flags & 0x800)
    {
        variant = ((int)g_unk0x006c07e0 + 1) % 3;
        g_unk0x006c07e0 = variant;
    }
    if (RHAIField<int>(this, 0x258) != 121)
    {
        if (!(flags & 2))
        {
            Unk00422b70(5, 4);
            Unk004195f0(flags);
            return;
        }
        g_unk0x006c1070->StopExclamation(m_npcActor);
    }
    position = RHAIField<SBGeoPoint2D>(m_actor->m_data, 0x24);
    RHAIField<int>(this, 0x258) = remark;
    RHAIField<unsigned short>(this, 0x25c) = (unsigned short)flags;
    unsigned long speechId = m_npcActor->GetSpeechID();
    if (speechId)
    {
        if (remark >= 106)
        {
            if ((unsigned char)(RHAIField<unsigned>(m_actor, 4) & 31) == 20 && !m_actor->Vf8())
            {
                if (!(flags & 4))
                    // STRING: GAME 0x006a7a78
                    RHAI_REMARK_ERROR("AI error: Trying to play VIP remark [%s] for non-VIP soldier at (%u,%u)", 5885)
                else
                    // STRING: GAME 0x006a7a2c
                    RHAI_REMARK_ERROR("Script error: Trying to play VIP remark [%s] for non-VIP soldier at (%u,%u)", 5889)
                Unk00422b70(5, 5);
                Unk004195f0(flags);
                RHAIField<int>(this, 0x258) = 121;
                RHAIField<unsigned short>(this, 0x25c) = 0;
                return;
            }
            if (m_actor->m_kind == 4 && !reinterpret_cast<RHElementActorCivilian *>(m_actor)->FUN_00470ce0())
            {
                if (!(flags & 4))
                    // STRING: GAME 0x006a79e0
                    RHAI_REMARK_ERROR("AI error: Trying to play VIP remark [%s] for non-VIP civilian at (%u,%u)", 5901)
                else
                    // STRING: GAME 0x006a7990
                    RHAI_REMARK_ERROR("Script error: Trying to play VIP remark [%s] for non-VIP civilian at (%u,%u)", 5905)
                Unk00422b70(5, 6);
                Unk004195f0(flags);
                RHAIField<int>(this, 0x258) = 121;
                RHAIField<unsigned short>(this, 0x25c) = 0;
                return;
            }
            g_unk0x006c1070->PlayExclamation(3, speechId, remark - 106, variant, position, m_npcActor);
        }
        else if (remark >= 78)
        {
            if ((unsigned char)(RHAIField<unsigned>(m_actor, 4) & 31) == 20)
            {
                if (!(flags & 4))
                    // STRING: GAME 0x006a7948
                    RHAI_REMARK_ERROR("AI error: Trying to play civilian remark [%s] for soldier at (%u,%u)", 5924)
                else
                    // STRING: GAME 0x006a78fc
                    RHAI_REMARK_ERROR("Script error: Trying to play civilian remark [%s] for soldier at (%u,%u)", 5928)
                Unk00422b70(5, 7);
                Unk004195f0(flags);
                RHAIField<int>(this, 0x258) = 121;
                RHAIField<unsigned short>(this, 0x25c) = 0;
                return;
            }
            if (reinterpret_cast<RHElementActorCivilian *>(m_actor)->FUN_00470ce0())
            {
                Unk004195f0(flags);
                Unk00422b70(5, 8);
                RHAIField<int>(this, 0x258) = 121;
                RHAIField<unsigned short>(this, 0x25c) = 0;
                return;
            }
            g_unk0x006c1070->PlayExclamation(2, speechId, remark - 78, variant, position, m_npcActor);
        }
        else
        {
            if ((unsigned char)(RHAIField<unsigned>(m_actor, 4) & 31) != 20)
            {
                if (!(flags & 4))
                    // STRING: GAME 0x006a78b4
                    RHAI_REMARK_ERROR("AI error: Trying to play soldier remark [%s] for civilian at (%u,%u)", 5956)
                else
                    // STRING: GAME 0x006a7868
                    RHAI_REMARK_ERROR("Script error: Trying to play soldier remark [%s] for civilian at (%u,%u)", 5960)
                Unk004195f0(flags);
                Unk00422b70(5, 9);
                RHAIField<int>(this, 0x258) = 121;
                RHAIField<unsigned short>(this, 0x25c) = 0;
                return;
            }
            if (m_actor->Vf8())
            {
                Unk00422b70(5, 10);
                Unk004195f0(flags);
                RHAIField<int>(this, 0x258) = 121;
                RHAIField<unsigned short>(this, 0x25c) = 0;
                return;
            }
            g_unk0x006c1070->PlayExclamation(2, speechId, remark, variant, position, m_npcActor);
        }
    }
    RHArtificialIntelligenceRemarkEntry *entry = new RHArtificialIntelligenceRemarkEntry(flags);
    entry->m_command = 100;
    entry->m_remark = remark;
    const char *name = RHAIField<char *>(m_actor->m_data, 0x168);
    entry->m_name = name ? name : "";
    RHArtificialIntelligenceRemarkNode *head = (RHArtificialIntelligenceRemarkNode *)mlistScreenRemarks.Head();
    RHArtificialIntelligenceRemarkNode *previous = head->m_previous;
    RHArtificialIntelligenceRemarkNode *node = (RHArtificialIntelligenceRemarkNode *)::operator new(12);
    node->m_next = head ? head : node;
    node->m_previous = previous ? previous : node;
    head->m_previous = node;
    node->m_previous->m_next = node;
    node->m_entry = entry;
    ++mlistScreenRemarks.Count();
    mlistScreenRemarks.m_dirty = true;
    switch (remark)
    {
    case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8:
    case 9: case 10: case 11:
    case 25: case 26: case 27: case 28:
    case 32: case 33: case 34: case 35:
    case 37: case 38: case 39: case 40: case 41: case 42: case 43: case 44:
    case 45: case 46: case 47: case 48: case 49:
    case 51: case 52: case 53: case 54: case 55: case 56:
    case 61:
    case 73: case 74: case 75: case 76:
    case 80: case 81: case 82: case 83:
    case 86: case 87: case 88: case 89: case 90: case 91: case 92: case 93:
    case 94: case 95: case 96: case 97:
    case 103: case 104: case 105: case 106: case 107: case 108:
    case 111: case 112: case 113: case 114: case 115: case 116: case 117: case 118: case 119:
        Unk00419970(remark, 200, 1);
        break;
    case 29:
        Unk00419970(29, 10, 1);
        break;
    case 36:
        Unk00419970(36, 200, 1);
        Unk00419970(36, 1000, 8);
        break;
    case 78:
    case 79:
        Unk00419970(remark, 200, 6);
        break;
    }
}

// FUNCTION: GAME 0x004195f0
void RHArtificialIntelligence::Unk004195f0(unsigned short flags)
{
    if ((flags & 0x100) > 0)
        DispatchWorldEvent(59);
    else if ((flags & 0x200) > 0)
        DispatchWorldEvent(60);
    else if ((flags & 0x400) > 0)
        DispatchWorldEvent(61);
    else if ((flags & 0x1000) > 0)
        DispatchWorldEvent(68);
}

extern unsigned *g_unk0x006c08a4;

// FUNCTION: GAME 0x00419970
void RHArtificialIntelligence::Unk00419970(int remark, int time, int flags)
{
    if (flags & 0x1000)
        flags |= (RHAIField<unsigned>(m_actor, 4) & 0x1f) == 0x14 ? 4 : 2;
    RHArtificialIntelligenceForbiddenRemark *speech = (RHArtificialIntelligenceForbiddenRemark *)operator new(sizeof(RHArtificialIntelligenceForbiddenRemark));
    speech->remark = remark;
    speech->soldier = (RHAIField<unsigned>(m_actor, 4) & 0x1f) == 0x14;
    speech->deadline = *g_unk0x006c08a4 + (unsigned short)time;
    speech->flags = flags;
    speech->voice = m_npcActor->GetSpeechID();
    unsigned actorID = RHAIField<unsigned>(m_actor, 0x0c);
    speech->actorID = actorID;
    RHArtificialIntelligenceNode *head = g_unk0x006c07b8.m_head;
    RHArtificialIntelligenceNode *previous = head->m_prev;
    RHArtificialIntelligenceNode *node = (RHArtificialIntelligenceNode *)operator new(sizeof(RHArtificialIntelligenceNode));
    node->m_next = head ? head : node;
    node->m_prev = previous ? previous : node;
    head->m_prev = node;
    node->m_prev->m_next = node;
    RHArtificialIntelligenceElement **destination = &node->m_data;
    if (destination)
        *destination = (RHArtificialIntelligenceElement *)speech;
    ++g_unk0x006c07b8.m_count;
    g_unk0x006c07b8.m_dirty = true;
}

// STUB: GAME 0x00419b20
bool RHArtificialIntelligence::Unk00419b20(int remark)
{
    unsigned short count = (unsigned short)g_unk0x006c07b8.m_count;
    for (unsigned short index = 0; index < count; ++index)
    {
        ((RHSeqList *)&g_unk0x006c07b8)->GoTo(index);
        RHArtificialIntelligenceForbiddenRemark *speech = (RHArtificialIntelligenceForbiddenRemark *)g_unk0x006c07b8.m_current.m_node->m_data;
        if (speech->deadline < *g_unk0x006c08a4)
        {
            ((RHSeqList *)&g_unk0x006c07b8)->GoTo(index);
            delete (RHArtificialIntelligenceForbiddenRemark *)g_unk0x006c07b8.m_current.m_node->m_data;
            RHArtificialIntelligenceNode *node = g_unk0x006c07b8.m_current.m_node;
            node->m_prev->m_next = node->m_next;
            node->m_next->m_prev = node->m_prev;
            operator delete(node);
            --g_unk0x006c07b8.m_count;
            g_unk0x006c07b8.m_dirty = true;
            --index;
            --count;
        }
        else if (speech->remark == remark)
        {
            RHArtificialIntelligence *self = this;
            if ((unsigned)(speech->flags & 1) > 0 &&
                (unsigned char)speech->soldier == (unsigned char)(self->m_actor->m_kind == 0x14) &&
                speech->voice == self->m_npcActor->GetSpeechID())
                return true;
            if ((unsigned)(speech->flags & 8) > 0 && speech->actorID == RHAIField<unsigned>(self->m_actor, 0xc))
                return true;
            if (self->m_actor->m_kind == 0x14)
            {
                if ((unsigned)(speech->flags & 4) > 0)
                    return true;
            }
            else if ((unsigned)(speech->flags & 2) > 0)
                return true;
        }
    }
    return false;
}

struct RHAIActorSelectionList : RHArtificialIntelligenceList
{
    bool searched;
    int found;
    RHArtificialIntelligenceElement *value;

    int FindForward(const int &wanted)
    {
        RHArtificialIntelligenceElement *sought = *(RHArtificialIntelligenceElement *const volatile *)&wanted;
        RHArtificialIntelligenceNode *head = m_head;
        value = sought;
        int count = m_count;
        searched = true;
        m_current = RHArtificialIntelligenceIterator(head->m_next);
        int index;
        for (index = 0; index < count; ++index, ++m_current)
            if (m_current.m_node->m_data == value)
                break;
        if (index < count)
        {
            found = index;
            m_dirty = false;
            m_index = index;
        }
        else
        {
            m_dirty = true;
            found = -1;
        }
        return found;
    }
};

#include "RHUnk00419a40.h"

// FUNCTION: GAME 0x00419a40
void RHUnk00419a40::Unk(int remark, bool enabled)
{
    RHAIActorSelectionList &list = RHAIField<RHAIActorSelectionList>(this, 0x230);
    int found = list.FindForward(remark);
    if (enabled)
    {
        if (found == -1)
        {
            list.insert(list.end(), reinterpret_cast<void *const &>(remark));
            static_cast<volatile RHAIActorSelectionList &>(list).m_dirty = true;
        }
    }
    else if (found != -1)
    {
        ((RHSeqList *)&list)->GoTo(found);
        RHArtificialIntelligenceNode *node = list.m_current.m_node;
        node->m_prev->m_next = node->m_next;
        node->m_next->m_prev = node->m_prev;
        operator delete(node);
        --list.m_count;
        static_cast<volatile RHAIActorSelectionList &>(list).m_dirty = true;
    }
}

// Parked: command-decoder frame and register scheduling.
// STUB: GAME 0x00419cc0
bool RHArtificialIntelligence::Unk00419cc0()
{
    char *actor = (char *)m_actor;
    RHPath *cursor = (RHPath *)(actor + RHAIField<int>(RHAIField<void *>(actor, 0x49c), 4) + 0x4cc);
    void *path = RHAIField<void *>(cursor, 4);
    if (!path || !RHAIField<void **>(path, 4) || (unsigned short)(RHAIField<void **>(path, 8) - RHAIField<void **>(path, 4)) == 0)
        return true;
    void *waypoint = RHAIField<void **>(path, 4)[RHAIField<unsigned char>(cursor, 0)];
    if (RHAIField<unsigned short>(waypoint, 0x70) == 0)
        return false;
    if (RHAIField<char>(waypoint, 0x6e))
        return true;
    unsigned char *base = RHAIField<unsigned char *>(waypoint, 0x74);
    unsigned char *stream = base;
    unsigned short alternatives = *(unsigned short *)stream;
    stream += 2;
    int condition = *stream++;
    unsigned offset;
    if (cursor->Unk00550660(condition))
        offset = *(unsigned short *)stream;
    else
    {
        stream += 2;
        if (alternatives != 2 || !cursor->Unk00550660(*stream))
            return false;
        offset = *(unsigned short *)(stream + 1);
    }
    stream = base + offset;
    unsigned short count = *(unsigned short *)stream;
    stream += 2;
    unsigned char choice = Unk00419c80();
    unsigned short index = 0;
    while (choice > *stream)
    {
        choice -= *stream;
        stream += 3;
        if (++index == count)
            return false;
    }
    stream = base + *(unsigned short *)(stream + 1);
    count = *(unsigned short *)stream;
    stream += 2;
    while (count > 0)
    {
        switch (*stream)
        {
        case 3: case 4: case 5: case 6: case 7: case 11: case 12: case 13:
            return true;
        case 9: case 10: case 14: case 16:
            --count;
            ++stream;
            break;
        case 15:
            count -= 3;
            stream += 3;
            break;
        case 0: case 1: case 2: case 8:
        default:
            return false;
        }
    }
    return false;
}

// FUNCTION: GAME 0x00419e40
void RHArtificialIntelligence::FUN_00419e40(int &state, unsigned short &amount)
{
    if (m_actor->V48() || RHAIField<unsigned char>(m_actor, 0x1ce) ||
        RHAIField<int>(RHAIField<void *>(m_actor, 0x50), 0x8c) == 0x12)
    {
        amount = 0;
        state = 0;
        return;
    }
    if (RHAIField<unsigned char>(this, 0x24) > 0 && RHAIField<int>(this, 0x260) == 0)
    {
        amount = 0;
        state = 8;
        return;
    }
    unsigned short first = RHAIField<unsigned short>(m_actor, 0x648);
    unsigned short second = RHAIField<unsigned short>(m_actor,
        RHAIField<int>(RHAIField<void *>(m_actor, 0x49c), 4) + 0x546);
    unsigned short value = 1000 < (first > second ? first : second) ? 1000 : (first > second ? first : second);
    bool active;
    if (value == 0)
        active = false;
    else if (RHAIField<int>(this, 0x260) == 0)
        active = true;
    else
    {
        switch (RHAIField<int>(this, 0x0c))
        {
        case 0:
        case 1: active = true; break;
        case 2: active = RHAIField<int>(m_actor, 0x64c) >= 2; break;
        case 3:
        case 5:
        case 6: active = RHAIField<int>(m_actor, 0x64c) >= 1; break;
        case 4: active = false; break;
        }
    }
    amount = 0;
    if (active)
    {
        float scaled = value * g_unk0x006774e8;
        amount = scaled < g_unk0x006774e4 ? scaled : g_unk0x006774e4;
        state = 1;
    }
    else
    {
        amount = 0;
        state = RHAIField<int>(this, 0x260);
    }
}

void EmitRHAIStateAmount(RHArtificialIntelligence &ai, int &state, unsigned short &amount)
{
    ai.FUN_00419e40(state, amount);
}

// FUNCTION: GAME 0x00419fb0
void RHArtificialIntelligence::SetReactionState(int value)
{
    RHAIField<char>(this, 0x268) = 0;
    RHAIField<int>(this, 0x260) = value;
}

extern "C" int __cdecl rand();

// FUNCTION: GAME 0x0041a0f0
int RHArtificialIntelligence::ValueBetween(unsigned short first, unsigned short second, unsigned char percent)
{
    return (int)((float)(second - first) * (percent * 0.01f) + first);
}

template<class T> inline T RHAISoldierProperty(void *actor, unsigned offset)
{
    if ((RHAIField<unsigned>(actor, 4) & 31) != 20)
        return T();
    return RHAIField<T>(RHAIField<void *>(actor, 0xa1c), offset);
}

DECOMP_SIZE_ASSERT(RHMalignityPosition, 0x10)
DECOMP_STATIC_ASSERT(offsetof(RHArtificialIntelligence, m_e0) == 0xe0)
DECOMP_STATIC_ASSERT(offsetof(RHArtificialIntelligence, m_f4) == 0xf4)

// FUNCTION: GAME 0x0041a140
void RHArtificialIntelligence::FUN_0041a140(RHMalignityPosition position, unsigned value)
{
    int team = ((RHMalignityActorCalls *)m_actor)->V130();
    RHUnk0046eb30 &list = RHAIField<RHUnk0046eb30>(m_actor, 0x5a0);
    typedef RHScriptIter (RHTitbitList::*Erase)(RHScriptIter, RHScriptIter);
    (reinterpret_cast<RHTitbitList &>(list).*(Erase)&RHTitbitList::Clear)(
        list.FUN_0046eb80(), RHScriptIter(list.head));
    list.valid = true;
    m_e0 = position;
    if (value != 2)
        RHAIField<int>(this, 0x88) = 0;
    bool categories[3];
    struct Kind5 { unsigned value : 5; };
    if (((Kind5 *)((char *)m_actor + 4))->value == 4)
    {
        categories[0] = true;
        categories[1] = true;
        categories[2] = true;
    }
    else
    {
        switch (RHAIField<int>(RHAIField<void *>(m_actor, 0xa1c), 0x58))
        {
        case 0:
            categories[0] = false;
            categories[1] = true;
            categories[2] = false;
            break;
        case 1:
            categories[0] = true;
            categories[1] = false;
            categories[2] = false;
            break;
        case 2:
            categories[0] = false;
            categories[1] = false;
            categories[2] = false;
            break;
        }
    }
    void *previous;
    if (RHAIField<int>(this, 0x2bc) > 0)
    {
        RHArtificialIntelligenceList &opponents = *(RHArtificialIntelligenceList *)&m_2b4;
        ((RHSectorActorList *)&opponents)->Unk005c8e40(0);
        if (((Kind5 *)((char *)opponents.m_current.m_node->m_data + 4))->value == 20)
        {
            ((RHSectorActorList *)&opponents)->Unk005c8e40(0);
            previous = opponents.m_current.m_node->m_data;
            if (categories[RHAIField<int>(RHAIField<void *>(previous, 0xa1c), 0x58)] == true)
            {
                m_npcActor->FUN_0048c700(previous, 3);
                goto selected;
            }
        }
    }
    previous = 0;
selected:
    unsigned short count = RHAIField<RHArtificialIntelligencePointerArray>(g_pEngine, 0x4d08 + team * 0x20).size();
    for (unsigned short index = 0; index < count; ++index)
    {
        void *actor = RHAIField<RHArtificialIntelligencePointerArray>(g_pEngine, 0x4d08 + team * 0x20)[index];
        if (categories[RHAIField<int>(RHAIField<void *>(actor, 0xa1c), 0x58)] == true && actor != previous)
            m_npcActor->FUN_0048c700(actor, 3);
    }
}

// FUNCTION: GAME 0x0041a420
unsigned short RHArtificialIntelligence::Unk0041a420()
{
    RHArtificialIntelligenceActor *actor = m_actor;
    if (RHAISoldierProperty<int>(actor, 0x58) == 1)
        return rand() % 600 + 200;
    if (RHAISoldierProperty<unsigned short>(actor, 0x38) > 0)
        return rand() % 800 + 400;
    return rand() % 70 + 70;
}

#include "RHMalignityActorCalls.h"

#include "RHAIStateCalls.h"

// Parked: complete panic procedure; temporary layout and EH scheduling remain unmatched.
// STUB: GAME 0x004132d0
void RHArtificialIntelligence::FUN_004132d0(int first, int mode, int second)
{
    RHAIField<unsigned char>(this, 0xfd) = (unsigned char)mode;
    bool start = RHAIField<int>(this, 0x14) != 0xe0 && RHAIField<int>(this, 0x14) != 0xdd;
    void *destination;
    if ((unsigned char)mode)
    {
        destination = FUN_00417ed0(&RHAIField<SBGeoPoint2D>(this, 0xf4), false);
        if (!destination)
        {
            destination = FUN_00417ed0(0, false);
            RHAIField<unsigned char>(this, 0xfd) = 0;
        }
    }
    else
        destination = FUN_00417ed0(0, false);
    Unk00410600();
    SetReactionState(3);
    if (destination)
    {
        if ((RHAIField<unsigned>(m_actor, 4) & 0x1f) == 4)
            Unk00418c40(0x53, 0);
        V10(6, 0xdd);
        SetMusicState(second, 0);
        RHAIField<unsigned char>(this, 0xfc) = 0;
        {
            RHUnk00571160Position position;
            position.x = RHAIField<float>(destination, 0x20);
            position.y = RHAIField<float>(destination, 0x24);
            position.area = RHAIField<void *>(destination, 0x10);
            position.layer = RHAIField<unsigned short>(destination, 0x16);
            RHUnk00571160Position next = position;
            Unk00412240(next, 1, 1.0f);
        }
        if (RHAIField<unsigned char>(this, 0x16c) != 1)
            return;
        RHAIField<unsigned char>(this, 0x16c) = 0;
        if (RHAIField<unsigned char>(this, 0xfd))
        {
            destination = FUN_00417ed0(0, false);
            RHAIField<unsigned char>(this, 0xfd) = 0;
            RHUnk00571160Position position;
            position.x = RHAIField<float>(destination, 0x20);
            position.y = RHAIField<float>(destination, 0x24);
            position.area = RHAIField<void *>(destination, 0x10);
            position.layer = RHAIField<unsigned short>(destination, 0x16);
            RHUnk00571160Position next = position;
            Unk00412240(next, 1, 1.0f);
            if (RHAIField<unsigned char>(this, 0x16c) != 1)
                return;
            RHAIField<unsigned char>(this, 0x16c) = 0;
        }
    }
    RHMalignityPosition own = FUN_004165e0(m_actor, true);
    if ((unsigned char)mode)
        start |= ((RHElementActor *)m_actor)->FUN_004135b0().FUN_005fc660(
            FUN_0040ec20(RHAIField<RHMalignityPosition>(this, 0xf4), own)) > 0.0f;
    if (start)
    {
        V10(6, 0xe0);
        Unk00418c40((RHAIField<unsigned>(m_actor, 4) & 0x1f) == 4 ? 0x53 : 0x2e, 0);
        SetMusicState(second, 0);
        RHAIField<unsigned char>(this, 0xfc) = (unsigned char)((unsigned char)first + 1);
        RHStimulus stimulus;
        stimulus.Unk004188d0(3);
        ((RHArtificialIntelligenceDispatchView *)this)->V24(&stimulus);
    }
    else if (RHAIField<unsigned char>(this, 0xfc) < (unsigned char)first)
        RHAIField<unsigned char>(this, 0xfc) = (unsigned char)first;
}

// Parked: receiver and scan-index registers are exchanged throughout the body.
// STUB: GAME 0x00418bc0
void RHScriptBatchCalls::Unk00418bc0()
{
    RHArtificialIntelligence *ai = (RHArtificialIntelligence *)this;
    ai->m_npcActor->FUN_0048e420(0);
    unsigned index = 0;
    unsigned count = RHAIField<unsigned>(this, 0x180);
    bool found = false;
    if ((unsigned short)count > 0)
    {
        RHArtificialIntelligenceValueList<RHStimulus> &stimuli = RHAIField<RHArtificialIntelligenceValueList<RHStimulus> >(this, 0x178);
        for (; (unsigned short)index < (unsigned short)count; ++index)
        {
            if (stimuli[(unsigned short)index].m_20 == 20)
            {
                found = true;
                break;
            }
        }
    }
    void *pending = RHAIField<void *>(this, 0xc);
    RHAIField<char>(this, 0x1c4) = 0;
    if (pending && !found && !RHAIField<char>(ai->m_actor, 0x1ce))
        reinterpret_cast<RHArtificialIntelligence *>(this)->DispatchWorldEvent(21);
}

// FUNCTION: GAME 0x0041a490
void RHArtificialIntelligence::FUN_0041a490()
{
    unsigned short count = (unsigned short)RHAIField<RHArtificialIntelligenceStaticArray>(g_pEngine, 0x48d8).size();
    for (unsigned short i = 0; i < count; ++i)
    {
        void *object = RHAIField<RHArtificialIntelligenceStaticArray>(g_pEngine, 0x48d8)[i];
        if ((RHAIField<unsigned>(object, 4) & 3) == 3 && RHAIField<char>(object, 0x12))
        {
            bool alert;
            if (RHAIField<int>(object, 0xb0) == 3)
                alert = true;
            else if (RHAIField<int>(object, 0xb0) == 8)
                alert = !RHAIField<bool>(this, 0x2ac);
            else
                alert = false;
            if (alert && !m_npcActor->FUN_0048c8e0(object, 2))
                m_npcActor->FUN_0048c700(object, 2);
        }
    }
}

void EmitRHAIFresh603(RHArtificialIntelligence *value)
{
    value->FUN_004121a0();
    ((RHScriptBatchCalls *)value)->Unk00418bc0();
    value->FUN_0041a490();
}

// STUB: GAME 0x0041a530
void RHArtificialIntelligence::RefreshPatrol()
{
    if (m_npcActor->FUN_0046d710())
        return;
    unsigned short count = m_2b4.size();
    if ((!count && m_2d8.empty()) || !m_30.m_4 || m_0c != 1 || m_14 == 0xf0 || m_344 == true)
        return;
    m_30.FUN_005512a0(m_npcActor);
    if (RHAIField<unsigned char>(g_pEngine, 0x4a94) & 7)
        return;
    {
        RHMotionAreaList<RHUnk00571160Position> positions;
        RHMotionAreaList<unsigned short> headings;
        m_30.FUN_00551530(positions, headings, count, *m_npcActor);
        int remaining = (unsigned short)positions.size();
        for (int i = 0; remaining; ++i, --remaining)
        {
            m_2b4.GoTo(i);
            void *member = *m_2b4.Current();
            const RHMalignityPosition &position = reinterpret_cast<const RHMalignityPosition &>(positions.At(i));
            if (FUN_0040ec20(FUN_004165e0(member, true), position).FUN_005fc700(1.0f) > 3.0f)
            {
                m_2b4.GoTo(i);
                RHElementActorNPC *follower = static_cast<RHElementActorNPC *>(*m_2b4.Current());
                {
                    RHArtificialIntelligence &brain = *follower;
                    RHStimulus stimulus;
                    stimulus.FUN_0041a930(0x2d, position);
                    brain.V24(reinterpret_cast<RHMalignityStimulus *>(&stimulus));
                }
                m_2b4.GoTo(i);
                follower = static_cast<RHElementActorNPC *>(*m_2b4.Current());
                follower->Unk0041ab10(headings.At(i));
            }
        }
    }
    int waiting = m_2d8.size();
    if (waiting <= 0)
        return;
    for (unsigned short index = 0; index < (unsigned short)waiting; ++index)
    {
        m_2d8.GoTo(index);
        RHElementActorNPC *actor = static_cast<RHElementActorNPC *>(*m_2d8.Current());
        if (m_npcActor->FUN_0048a130(actor) && actor->IsAbleToHelp() && actor->RHArtificialIntelligence::m_0c == 1)
        {
            m_2d8.GoTo(index);
            m_2d8.erase(m_2d8.Current());
            m_2d8.dirty = true;
            --index;
            --waiting;
            m_2b4.push_back(actor);
            m_2b4.dirty = true;
            actor->m_2b0 = m_npcActor;
        }
    }
}

// FUNCTION: GAME 0x0041a930
void RHStimulus::FUN_0041a930(int event, const RHMalignityPosition &position)
{
    m_20 = event;
    *(RHMalignityPosition *)m_00 = position;
    m_type = 2;
}

void EmitRHUnk0041a930(RHStimulus *a)
{
    RHMalignityPosition value = {0, 0, 0, 0};
    a->FUN_0041a930(0, value);
}

#include "RHScriptIndexedList.h"

// FUNCTION: GAME 0x0041a960
void RHArtificialIntelligence::Unk0041a960(unsigned short direction)
{
    unsigned count = (*(RHScriptIndexedList *)((char *)this + 0x2b4)).count;
    for (unsigned short index = 0; index < (unsigned short)count; ++index)
    {
        char *actor = (char *)(*(RHScriptIndexedList *)((char *)this + 0x2b4))[index];
        ((RHArtificialIntelligence *)(actor + (*(int **)(actor + 0x49c))[1] + 0x49c))->Unk0041ab10(direction);
    }
}

template<> inline RHElementActorHuman *&SBList<RHElementActorHuman *>::GetForTraversal(int index)
{
    GoToForTraversal(index);
    return *m_current;
}

// STUB: GAME 0x0041b220
void RHArtificialIntelligence::EnemyInHouseAlert()
{
    SBList<RHElementActorHuman *> firstCamp;
    SBList<RHElementActorHuman *> secondCamp;
    SBList<RHElementActorNPC *> civilians;
    RHSector *sector = static_cast<RHSector *>(m_npcActor->m_50->m_dc);
    if (!(sector->m_30 & 0x2000))
        return;

    RHBuildingActorList &occupants = static_cast<RHSectorBuilding *>(sector)->m_occupants;
    unsigned short count = occupants.size();
    for (int i = 0; i < count; ++i)
    {
        RHElementActorHuman *actor = (RHElementActorHuman *)((RHArtificialIntelligenceList *)&occupants)->FUN_00423c20(i);
        if (actor->IsDead() || actor->m_1ce)
            continue;
        if (actor->m_elementType == 0xc)
            firstCamp.InsertLast(actor);
        else if (actor->m_kind5 == 4)
            civilians.InsertLast(static_cast<RHElementActorNPC *>(actor));
        else if (actor->DetectionCamp() == 1)
            secondCamp.InsertLast(actor);
        else
            firstCamp.InsertLast(actor);
    }
    if (firstCamp.empty() || secondCamp.empty())
        return;

    count = civilians.size();
    for (int c = 0; c < count; ++c)
    {
        civilians.GoToForTraversal(c);
        static_cast<RHArtificialIntelligence *>(*civilians.Current())->FUN_004132d0(8, 0, 2);
    }
    if ((int)firstCamp.size() > (int)secondCamp.size())
        InitBattleBeforeDoor(secondCamp, firstCamp);
    else
        InitBattleBeforeDoor(firstCamp, secondCamp);
}

// STUB: GAME 0x0041b5c0
void RHArtificialIntelligence::InitBattleBeforeDoor(SBList<RHElementActorHuman *> &smaller, SBList<RHElementActorHuman *> &larger)
{
    SBGeoPoint2D origin;
    RHUnk005fc3b0 offset;
    RHSector *sector = static_cast<RHSector *>(smaller.GetForTraversal(0)->m_50->m_dc);
    RHSectorBuilding *house = (sector->m_30 & 0x2000) ? static_cast<RHSectorBuilding *>(sector) : 0;
    origin = smaller.GetForTraversal(0)->m_50->m_20;

    RHUnk0051aa00 *door = 0;
    unsigned short nearest = 0xffff;
    unsigned short count = house->m_gates.size();
    for (int i = 0; i < count; ++i)
    {
        RHUnk0051aa00 *gate = static_cast<RHUnk0051aa00 *>(house->m_gates.At(i));
        if (gate->m_8c[0] || gate->m_8c[1])
            continue;
        unsigned short distance = gate->m_20.Unk005fc110(origin).FUN_005fc700(1.0f);
        if (distance < nearest)
        {
            nearest = distance;
            door = gate;
        }
    }
    if (!door)
        return;

    RHMalignityPosition entrance = {door->m_18.m_x, door->m_18.m_y, door->m_0c, door->m_14};
    unsigned short facing = door->m_18.Unk005fc110(door->m_94).FUN_005fcc50(0.57357645f);
    unsigned short smallerCount = smaller.size();
    unsigned short largerCount = larger.size();
    for (unsigned short index = 0; index < largerCount; ++index)
    {
        RHMalignityPosition farPoint = entrance;
        RHMalignityPosition nearPoint = entrance;
        unsigned short heading = facing;
        for (int attempt = 0; attempt < 10; ++attempt)
        {
            unsigned short direction = (rand() % 7 + facing - 3) & 15;
            offset.Unk005fcd40(direction, 0.57357645f);
            offset.FUN_005fc4d0((float)((rand() & 63) + 30));
            RHMalignityPosition point = FUN_0040ece0(entrance, offset);
            RHPositionInterface *position = m_npcActor->m_50;
            SBGeoBoundingBox2D *box = position->Unk0055fa10(position->m_88);
            if (g_unk0x6c0a9c->Unk004f9170(FUN_0040cbf0(entrance), FUN_0040cbf0(point), entrance.layer, box))
            {
                heading = direction;
                farPoint = point;
                nearPoint = FUN_0040ece0(entrance, 0.5f * offset);
                break;
            }
        }
        int opponentIndex = index;
        if (index < smallerCount)
            smaller.GetForTraversal(index)->SendBeforeDoorToFight(farPoint, heading ^ 8, (index + 1) * 10, 0);
        else
            opponentIndex = rand() % smallerCount;
        RHElementActorHuman *opponent = smaller.GetForTraversal(opponentIndex);
        larger.GetForTraversal(index)->SendBeforeDoorToFight(nearPoint, heading, (smallerCount + index + 2) * 10, opponent);
    }
}

static inline RHUnk00571160Position RHAIWaypointPosition(void *waypoint)
{
    RHUnk00571160Position position;
    position.x = RHAIField<short>(waypoint, 0x64);
    position.y = RHAIField<short>(waypoint, 0x66);
    position.area = RHAIField<void *>(waypoint, 0x68);
    position.layer = RHAIField<short>(waypoint, 0x6c);
    return position;
}

// STUB: GAME 0x0041bd20
void RHArtificialIntelligence::SetPathWalkingFlags(unsigned short flags)
{
    RHUnk00571160Position first;
    RHUnk00571160Position second;
    RHAIField<unsigned short>(this, 0x22c) = flags;
    if (RHAIField<bool>(this, 0x70) &&
        (RHAIField<int>(this, 0x14) == 9 || RHAIField<int>(this, 0x14) == 13))
    {
        if (Unk00419cc0())
        {
            RHPath *cursor = (RHPath *)((char *)m_actor + RHAIField<int>(RHAIField<void *>(m_actor, 0x49c), 4) + 0x4cc);
            void *waypoint = RHAIField<void **>(cursor->m_4, 4)[(unsigned char)cursor->m_0];
            first = RHAIWaypointPosition(waypoint);
            Unk00412240(first, RHAIField<unsigned short>(this, 0x22c), 1.0f);
        }
        else
        {
            RHPath *cursor = (RHPath *)((char *)m_actor + RHAIField<int>(RHAIField<void *>(m_actor, 0x49c), 4) + 0x4cc);
            void *waypoint = RHAIField<void **>(cursor->m_4, 4)[(unsigned char)cursor->m_0];
            second = RHAIWaypointPosition(waypoint);
            Unk00412240(second, RHAIField<unsigned short>(this, 0x22c) | 0x400, 1.0f);
        }
    }
}

class RHUnk00613e90;
void FUN_0059fb20(RHUnk00613e90 *, const RHUnk00613e90 &);

struct RHArtificialIntelligenceHistoryEntry
{
    int m_property;
    unsigned short m_value;
    unsigned m_time;
};

struct RHArtificialIntelligenceHistoryNode
{
    RHArtificialIntelligenceHistoryNode *m_next;
    RHArtificialIntelligenceHistoryNode *m_prev;
    RHArtificialIntelligenceHistoryEntry m_data;
};

struct RHArtificialIntelligenceHistory
{
    int m_allocator;
    RHArtificialIntelligenceHistoryNode *m_head;
    int m_count;
    RHArtificialIntelligenceHistoryNode *m_current;
    bool m_dirty;

    void InsertLast(const RHArtificialIntelligenceHistoryEntry &value)
    {
        RHArtificialIntelligenceHistoryNode *head = m_head;
        RHArtificialIntelligenceHistoryNode *previous = head->m_prev;
        RHArtificialIntelligenceHistoryNode *node = (RHArtificialIntelligenceHistoryNode *)::operator new(0x14);
        node->m_next = head ? head : node;
        node->m_prev = previous ? previous : node;
        head->m_prev = node;
        node->m_prev->m_next = node;
        FUN_0059fb20((RHUnk00613e90 *)&node->m_data, (const RHUnk00613e90 &)value);
        ++m_count;
        m_dirty = true;
    }
    void RemoveFirst()
    {
        RHArtificialIntelligenceHistoryNode *first = m_head->m_next;
        first->m_prev->m_next = first->m_next;
        first->m_next->m_prev = first->m_prev;
        ::operator delete(first);
        --m_count;
        m_dirty = true;
    }
};

// FUNCTION: GAME 0x00422b70
void RHArtificialIntelligence::Unk00422b70(int property, int value)
{
    RHArtificialIntelligenceHistory &history = RHAIField<RHArtificialIntelligenceHistory>(this, 0x34c);
    RHArtificialIntelligenceHistoryEntry entry;
    entry.m_property = property;
    RHArtificialIntelligenceHistoryNode *head = history.m_head;
    entry.m_value = (unsigned short)value;
    entry.m_time = *(unsigned *)((char *)g_pEngine + 0x4a94);
    RHArtificialIntelligenceHistoryNode *previous = head->m_prev;
    RHArtificialIntelligenceHistoryNode *node = (RHArtificialIntelligenceHistoryNode *)::operator new(0x14);
    node->m_next = head ? head : node;
    node->m_prev = previous ? previous : node;
    head->m_prev = node;
    node->m_prev->m_next = node;
    FUN_0059fb20((RHUnk00613e90 *)&node->m_data, (const RHUnk00613e90 &)entry);
    ++history.m_count;
    history.m_dirty = true;
    RHArtificialIntelligenceHistory &recent = RHAIField<RHArtificialIntelligenceHistory>(this, 0x34c);
    if (recent.m_count > 26)
        recent.RemoveFirst();
}

#include "RHActorWorldPoint.h"
#include "RHEngineElementArray.h"

class RHElementActorNPC;

// FUNCTION: GAME 0x004235a0
void RHArtificialIntelligence::FUN_004235a0()
{
    RHMalignityStimulus stimulus;
    SBGeoBoundingBox2D bounds;
    SBGeoVector2D radius;
    SBGeoPoint2D center;
    unsigned short distance = RHAIField<unsigned short>(g_pEngine, 0x4cc0);
    stimulus.m_20 = 0x16;
    stimulus.m_actor = (RHElementActor *)m_actor;
    stimulus.m_type = 3;
    center = ((RHElement *)m_actor)->FUN_004237d0();
    radius.m_x = distance;
    radius.m_y = distance * 0.57357645f;
    bounds.FUN_00609050(center.FUN_005fc200(radius), center.Unk005fc190(radius));
    unsigned short count = RHAIField<RHEngineElementArray<RHElementActorNPC> >(g_pEngine, 0x4958).size();
    for (unsigned short index = 0; index < count; ++index)
    {
        RHElementActorNPC *actor = RHAIField<RHEngineElementArray<RHElementActorNPC> >(g_pEngine, 0x4958)[index];
        struct Kind5 { unsigned value : 5; };
        if (((Kind5 *)((char *)actor + 4))->value == 4 &&
            bounds.FUN_00608400(((RHElement *)actor)->FUN_004237d0()) &&
            actor->FUN_0048a130(m_actor))
        {
            RHArtificialIntelligence *ai = (RHArtificialIntelligence *)((char *)actor +
                RHAIField<int>(RHAIField<void *>(actor, 0x49c), 4) + 0x49c);
            ai->V24(&stimulus);
        }
    }
}

// FUNCTION: GAME 0x00424340
RHArtificialIntelligenceStimulusNode *RHArtificialIntelligenceStimulusList::Unk00424340(RHArtificialIntelligenceStimulusNode *next, RHArtificialIntelligenceStimulusNode *previous)
{
    RHArtificialIntelligenceStimulusNode *node = (RHArtificialIntelligenceStimulusNode *)::operator new(0x34);
    node->m_next = next ? next : node;
    node->m_previous = previous ? previous : node;
    return node;
}

// FUNCTION: GAME 0x00424370
RHArtificialIntelligenceIterator RHArtificialIntelligenceTripleList::insert(RHArtificialIntelligenceIterator position, const RHArtificialIntelligenceTriple &value)
{
    RHArtificialIntelligenceNode *head = position.m_node;
    RHArtificialIntelligenceNode *previous = head->m_prev;
    RHArtificialIntelligenceNode *node = (RHArtificialIntelligenceNode *)::operator new(20);
    node->m_next = head ? head : node;
    node->m_prev = previous ? previous : node;
    head->m_prev = node;
    node->m_prev->m_next = node;
    RHArtificialIntelligenceTriple *destination = (RHArtificialIntelligenceTriple *)((char *)node + 8);
    if (destination)
        *destination = value;
    ++RHAIField<unsigned>(this, 8);
    return RHArtificialIntelligenceIterator(node);
}

// FUNCTION: GAME 0x00424470
void FUN_00424470(RHStimulus *destination, const RHStimulus *source)
{
    if (destination)
        *destination = *source;
}

// deferred: unannotated pending reccmp #534
class RHUnk0044e640
{
public:
    void FUN_0044e640();
    char m_00[4];
    RHArtificialIntelligenceNode *m_head;
    int m_count;
    char m_0c[4];
    bool m_dirty;
};

// Parked: payload load uses ECX/EAX instead of EAX/ECX after two shapes.
// STUB: GAME 0x0044e640
void RHUnk0044e640::FUN_0044e640()
{
    void *value = m_head->m_next->m_data;
    if (value)
        operator delete(value);
    RHArtificialIntelligenceNode *node = m_head->m_next;
    node->m_prev->m_next = node->m_next;
    node->m_next->m_prev = node->m_prev;
    operator delete(node);
    --m_count;
    m_dirty = true;
}

// Parked (rule-28 deferral): the body matches the shared original 0x44e8b0, but
// binding it as one canonical view regresses every caller that binds a different
// view class (RHTitbitList::Clear, RHAIUnk0044e8b0 with another iterator type,
// RHUnk004b1520List::FUN_0044e8b0, RHShadowUnk0044e8b0...).
RHArtificialIntelligenceIterator RHAIUnk0044e8b0::FUN_0044e8b0(RHArtificialIntelligenceIterator first, RHArtificialIntelligenceIterator last)
{
    while (first.m_node != last.m_node)
    {
        RHArtificialIntelligenceNode *node = first.m_node;
        first.m_node = first.m_node->m_next;
        node->m_prev->m_next = node->m_next;
        node->m_next->m_prev = node->m_prev;
        ::operator delete(node);
        --m_count;
    }
    return first;
}

struct RHUnk0042c750Value
{
    int m_00;
    int m_04;
    int m_08;
    int m_0c;
};

class RHUnk0042c730
{
public:
    unsigned short FUN_0042c730();
};

class RHUnk0042c750
{
public:
    void FUN_0042c750(int level, const RHUnk0042c750Value *value);
};

struct RHUnk0042c730Vector
{
    int m_0;
    int *m_first;
    int *m_last;

    unsigned size() const { return m_first == 0 ? 0 : m_last - m_first; }
};

// FUNCTION: GAME 0x0042c730
unsigned short RHUnk0042c730::FUN_0042c730()
{
    RHUnk0042c730Vector *outer = *(RHUnk0042c730Vector **)((char *)this + 4);
    if (!outer)
        return 0;
    return outer->size();
}

// FUNCTION: GAME 0x0042c750
void RHUnk0042c750::FUN_0042c750(int level, const RHUnk0042c750Value *value)
{
    if (*(int *)((char *)this + 0x10) <= level)
    {
        *(int *)((char *)this + 0x10) = level;
        *(RHUnk0042c750Value *)((char *)this) = *value;
    }
}

class RHUnk0042c780
{
public:
    RHUnk0042c780 *FUN_0042c780();
    void FUN_0042c790(int first, int second);
    void FUN_0042c7b0(int first, int *second);
};

class RHUnk0042c960
{
public:
    int FUN_0042c960();
};

// FUNCTION: GAME 0x0042c780
RHUnk0042c780 *RHUnk0042c780::FUN_0042c780()
{
    int zero = 0;
    *(int *)((char *)this + 0x1c) = zero;
    *(int *)((char *)this + 0x24) = zero;
    *(char *)((char *)this + 0x28) = (char)zero;
    return this;
}

// FUNCTION: GAME 0x0042c790
void RHUnk0042c780::FUN_0042c790(int first, int second)
{
    *(int *)((char *)this + 0x20) = first;
    *(int *)this = second;
    *(int *)((char *)this + 0x1c) = 3;
}

// FUNCTION: GAME 0x0042c7b0
void RHUnk0042c780::FUN_0042c7b0(int first, int *second)
{
    *(int *)((char *)this + 0x20) = first;
    *(int *)this = second[0];
    *(int *)((char *)this + 4) = second[1];
    *(int *)((char *)this + 0x1c) = 6;
}

// FUNCTION: GAME 0x0042c960
int RHUnk0042c960::FUN_0042c960()
{
    void *value = *(void **)((char *)this + 0x134);
    if (!value)
        return 0x11b;
    return *(int *)((char *)value + 0x24);
}

void EmitRHUnk0042c780(RHUnk0042c780 *a, RHUnk0042c960 *b)
{
    a->FUN_0042c780();
    a->FUN_0042c790(0, 0);
    a->FUN_0042c7b0(0, 0);
    b->FUN_0042c960();
}

// FUNCTION: GAME 0x00486f60
void RHArtificialIntelligence::Unk00486f60()
{
    RHAIField<char>(this, 0x65d) = 0;
    RHAIField<char>(this, 0x65c) = 0;
}

extern unsigned *g_unk0x006c08a4;

struct RHAIActorTimerView
{
    char m_00[0x4b0];
    unsigned m_4b0;
    char m_4b4[4];
    unsigned m_4b8;
    unsigned Field4b0() { return m_4b0; }
    void Field4b8(unsigned value) { m_4b8 = value; }
};

inline RHAIActorTimerView &RHArtificialIntelligenceActorCalls::TimerView()
{
    return *(RHAIActorTimerView *)((char *)this + RHAIField<int>(RHAIField<void *>(this, 0x49c), 4));
}

// FUNCTION: GAME 0x0048b450
void RHArtificialIntelligenceActorCalls::Unk0048b450(unsigned value, int mode)
{
    if ((unsigned char)mode)
    {
        unsigned time = *g_unk0x006c08a4 + value;
        RHAIField<unsigned>((char *)this + RHAIField<int>(RHAIField<void *>(this, 0x49c), 4), 0x540) = time;
        RHAIField<char>((char *)this + RHAIField<int>(RHAIField<void *>(this, 0x49c), 4), 0x53c) = 1;
    }
    else
    {
        TimerView().Field4b8(TimerView().Field4b0());
        unsigned time = *g_unk0x006c08a4 + value;
        RHAIField<unsigned>((char *)this + RHAIField<int>(RHAIField<void *>(this, 0x49c), 4), 0x538) = time;
        RHAIField<char>((char *)this + RHAIField<int>(RHAIField<void *>(this, 0x49c), 4), 0x534) = 1;
    }
}

// FUNCTION: GAME 0x0048b4e0
void RHElementActorNPC::Unk0048b4e0(int mode)
{
    if ((unsigned char)mode)
        RHAIField<char>((char *)this + RHAIField<int>(RHAIField<void *>(this, 0x49c), 4), 0x53c) = 0;
    else
        RHAIField<char>((char *)this + RHAIField<int>(RHAIField<void *>(this, 0x49c), 4), 0x534) = 0;
}

RHArtificialMalignity &RHElementActorSoldier::Malignity()
{
    return *this;
}

// FUNCTION: GAME 0x005505b0
void RHPath::Unk005505b0(unsigned short waypoint)
{
    m_1 = m_0;
    m_0 = (unsigned char)waypoint;
}

// FUNCTION: GAME 0x005505c0
RHPath &RHPath::Unk005505c0()
{
    RHPathArray *path = m_4;
    m_1 = m_0;
    if (path && path->Count(true) > 1)
    {
        if (m_2)
        {
            if ((unsigned char)m_0 < path->Count() - 1)
            {
                ++m_0;
                return *this;
            }
            else
            {
                --m_0;
                m_2 = 0;
                return *this;
            }
        }
        else if ((unsigned char)m_0 > 0)
        {
            --m_0;
            return *this;
        }
        else
        {
            ++m_0;
            m_2 = 1;
        }
    }
    return *this;
}

// FUNCTION: GAME 0x00550640
RHPath &RHPath::Unk00550640()
{
    m_2 = m_2 ^ 1;
    Unk005505c0();
    m_2 = m_2 ^ 1;
    return *this;
}

// FUNCTION: GAME 0x00550f60
void RHPath::Unk00550f60(unsigned short path)
{
    m_8 = path;
    if (path == 0xffff)
        m_4 = 0;
    else
    {
        m_0 = 0;
        m_2 = 1;
        m_4 = RHAIField<RHPathArray **>(g_unk0x6c0b9c, 8)[path];
    }
}

// TEMPLATE: GAME 0x0059f720 FOLDED
// ?Unk0059f720@RHUnk0046eb30@@QAEPAURHScriptNode@@PAU2@0@Z
RHScriptNode *RHUnk0046eb30::Unk0059f720(RHScriptNode *next, RHScriptNode *previous)
{
    RHScriptNode *node = (RHScriptNode *)::operator new(12);
    node->next = next ? next : node;
    node->prev = previous ? previous : node;
    return node;
}

// TEMPLATE: GAME 0x0059fb00 FOLDED
// ?CopyData@RHSeqList@@SAXPAPAVRHSequenceElement@@PBQAV2@@Z
void RHSeqList::CopyData(RHSequenceElement **destination, RHSequenceElement *const *source)
{
    if (destination)
        *destination = *source;
}

// GLOBAL: GAME 0x0067a7a0
const unsigned g_unk0x0067a7a0[16] = {
    0x00000000, 0x3ec3ef15, 0x3f3504f3, 0x3f6c835e,
    0x3f800000, 0x3f6c835e, 0x3f3504f3, 0x3ec3ef15,
    0x00000000, 0xbec3ef15, 0xbf3504f3, 0xbf6c835e,
    0xbf800000, 0xbf6c835e, 0xbf3504f3, 0xbec3ef15
};

// GLOBAL: GAME 0x0067a7e0
const unsigned g_unk0x0067a7e0[16] = {
    0xbf800000, 0xbf6c835e, 0xbf3504f3, 0xbec3ef15,
    0x00000000, 0x3ec3ef15, 0x3f3504f3, 0x3f6c835e,
    0x3f800000, 0x3f6c835e, 0x3f3504f3, 0x3ec3ef15,
    0x00000000, 0xbec3ef15, 0xbf3504f3, 0xbf6c835e
};

// FUNCTION: GAME 0x005fcd40
RHUnk005fc3b0 &RHUnk005fc3b0::Unk005fcd40(unsigned char direction, float length)
{
    unsigned offset = (direction & 15) * 4;
    m_x = *(const float *)((const char *)g_unk0x0067a7a0 + offset);
    m_y = length * *(const float *)((const char *)g_unk0x0067a7e0 + offset);
    return *this;
}

void RHArtificialIntelligence::Emit(SBFile &file, RHArtificialIntelligencePosition &position)
{
    FUN_004235a0();
    ((RHUnk00419a40 *)this)->Unk(0, false);
    FUN_00417ed0(0, false);
    FUN_00417580();
    SerializePosition(position, file);
    ((RHStimulus *)this)->Serialize(file);
    InitState();
    SerializeAllAI(file);
    RHArtificialIntelligenceList list;
    SerializeListOfPointersToHumans(list, file);
    SerializeListOfPointersToActorsNPC(list, file);
    SerializeListOfPointersToObjects(m_1d4, file);
    Unk00418600(0);
    Unk00410010(false);
    Unk00418c40(0, 0);
    Unk00414be0(file);
    Unk00486f60();
    ((RHAIUnk0044e8b0 *)this)->FUN_0044e8b0(RHArtificialIntelligenceIterator(0), RHArtificialIntelligenceIterator(0));
}
