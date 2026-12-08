#include "SBNullstr.h"
#include "RHSectorActorList.h"
#include "RHSaveGame.h"
#include "RHSaveGameManager.h"
#include "RHEngine.h"
#include "RHCivilianProfile.h"
#include "VMCore.h"
#include "RHScriptLocation.h"
#include "RHSpriteListStorage.h"
#include "RHSeqList.h"
#include "RHProfilePointerList.h"
#include "RHPathGeometryCalls.h"
#include "SBList.h"
#include "SBListTraversal.h"
#include <windows.h>
#include <algorithm>
#include <iterator>
#include <stdlib.h>
#include <math.h>

#include "RHFastFindGridCore.h"
#include "RHTransientPointerList.h"
#include "RHGate.h"

#include "RHEngineActorActionCalls.h"
#include "RHUnk00422c40.h"
#include "RHHumanActorCalls.h"
#include "RHOrderCore.h"
#include "SBGeoVector2D.h"

void FUN_004ba000();
void FUN_00413e40();
extern char g_unk0x6c0691;

// GLOBAL: GAME 0x006785d8
float g_unk0x006785d8 = -1.0f;

class RHSequenceElement;
#include "RHUnk004b1520List.h"

class RHEngineSeqList
{
public:
    int allocator;
    RHScriptNode *head;
    int count;
    RHScriptNode *cursor;
    __forceinline void GoTo(int index) { ((RHSectorActorList *)this)->Unk005c8e40(index); }
    static void CopyData(RHSequenceElement **destination, RHSequenceElement *const *source);
};

class RHEngineBuildingActorCalls
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual char v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
};

#include "RHActorPositionCalls.h"


struct RHUnk005c9010Iterator;
void FUN_005c9010(RHUnk005c9010Iterator &current, int distance, std::bidirectional_iterator_tag category);

#include "RHTitbitsCore.h"

template<class Iterator, class Distance> inline void RHAdvanceCursor(Iterator &current, Distance distance)
{
    FUN_005c9010((RHUnk005c9010Iterator &)current, distance, std::_Iter_cat(current));
}

#include "RHScriptIndexedList.h"

class RHEngineSequenceList
{
public:
    int allocator;
    RHScriptNode *head;
    int count;
    RHScriptNode *cursor;
    bool dirty;
    int index;
    void Clear();
    void *GetByCursor(int wanted)
    {
        ((RHTitbitList *)this)->At(wanted);
        return cursor->data;
    }
    __forceinline void Advance(int distance)
    {
        while (distance > 0) { cursor = cursor->next; --distance; }
        while (distance < 0) { cursor = cursor->prev; ++distance; }
    }
    __forceinline void *Get(int wanted, bool inlineForward, bool inlineBegin)
    {
        int size = count;
        if (dirty)
        {
            if (wanted <= (size + 1) / 2)
            {
                std::bidirectional_iterator_tag category;
                if (inlineBegin && inlineForward)
                    FUN_005c9010((RHUnk005c9010Iterator &)SetCurrentUnk004e1fc0(BeginUnk004e1fc0()), wanted, category);
                else
                {
                    if (inlineBegin)
                        *(RHScriptListIterator *)&cursor = RHScriptListIterator(
                            (RHScriptListNode *)*(RHScriptNode *volatile *)&head->next);
                    else
                        *(RHScriptListIterator *)&cursor = RHScriptListIterator(
                            (RHScriptListNode *)((RHUnk0046eb30 *)this)->FUN_0046eb80().node);
                    FUN_005c9010((RHUnk005c9010Iterator &)cursor, wanted, category);
                }
            }
            else
            {
                std::bidirectional_iterator_tag category;
                *(RHScriptListIterator *)&cursor = RHScriptListIterator(
                    (RHScriptListNode *)*(RHScriptNode *volatile *)&head);
                FUN_005c9010((RHUnk005c9010Iterator &)cursor, wanted - size, category);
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
                        std::bidirectional_iterator_tag category;
                        if (inlineForward)
                        {
                            RHScriptNode *first = *(RHScriptNode *volatile *)&head->next;
                            *(RHScriptListIterator *)&cursor = RHScriptListIterator((RHScriptListNode *)first);
                            FUN_005c9010((RHUnk005c9010Iterator &)cursor, wanted, category);
                        }
                        else
                        {
                            *(RHScriptListIterator *)&cursor = RHScriptListIterator(
                                (RHScriptListNode *)((RHUnk0046eb30 *)this)->FUN_0046eb80().node);
                            FUN_005c9010((RHUnk005c9010Iterator &)cursor, wanted, category);
                        }
                    }
                    else
                    {
                        std::bidirectional_iterator_tag category;
                        FUN_005c9010((RHUnk005c9010Iterator &)cursor, wanted - previous, category);
                    }
                }
                else if (wanted < (previous + size) / 2)
                {
                    if (inlineForward)
                        Advance(wanted - previous);
                    else
                    {
                        std::bidirectional_iterator_tag category;
                        FUN_005c9010((RHUnk005c9010Iterator &)cursor, wanted - previous, category);
                    }
                }
                else
                {
                    if (inlineForward)
                    {
                        cursor = head;
                        Advance(wanted - size);
                    }
                    else
                    {
                        std::bidirectional_iterator_tag category;
                        *(RHScriptListIterator *)&cursor = RHScriptListIterator(
                            (RHScriptListNode *)*(RHScriptNode *volatile *)&head);
                        FUN_005c9010((RHUnk005c9010Iterator &)cursor, wanted - size, category);
                    }
                }
                index = wanted;
            }
        }
        return cursor->data;
    }
    __forceinline void AdvanceCursor(int distance)
    {
        RHUnk005c9010Iterator &current = (RHUnk005c9010Iterator &)cursor;
        int n = distance;
        FUN_005c9010(current, n, std::_Iter_cat(*(std::list<void *>::iterator *)&cursor));
    }
    __forceinline void *At(int wanted)
    {
        int size = count;
        if (dirty)
        {
            if (wanted <= (size + 1) / 2)
            {
                cursor = ((RHUnk0046eb30 *)this)->FUN_0046eb80().node;
                AdvanceCursor(wanted);
            }
            else
            {
                std::list<void *>::iterator &current = *(std::list<void *>::iterator *)&cursor;
                current = ((std::list<void *> *)this)->end();
                RHAdvanceCursor(current, wanted - size);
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
                        cursor = ((RHUnk0046eb30 *)this)->FUN_0046eb80().node;
                        AdvanceCursor(wanted);
                    }
                    else
                    {
                        int distance = wanted - previous;
                        FUN_005c9010((RHUnk005c9010Iterator &)cursor, distance, std::_Iter_cat(*(std::list<void *>::iterator *)&cursor));
                    }
                }
                else if (wanted < (previous + size) / 2)
                {
                    int distance = wanted - previous;
                    FUN_005c9010((RHUnk005c9010Iterator &)cursor, distance, std::_Iter_cat(*(std::list<void *>::iterator *)&cursor));
                }
                else
                {
                    CurrentIterator() = EndUnk004e1fc0();
                    RHAdvanceCursor(*(std::list<void *>::iterator *)&cursor, wanted - size);
                }
                index = wanted;
            }
        }
        return cursor->data;
    }
    __forceinline RHScriptIter BeginUnk004e1fc0() { return RHScriptIter(head->next); }
    __forceinline RHScriptIter EndUnk004e1fc0() { return RHScriptIter(head); }
    __forceinline RHScriptNode *&SetCurrentUnk004e1fc0(RHScriptIter value)
    {
        cursor = value.node;
        return cursor;
    }
    __forceinline RHScriptIter &CurrentIterator() { return *(RHScriptIter *)&cursor; }
    __forceinline void *GoToUnk004e1fc0(int wanted, bool inlineForward = false, bool inlineEnd = false)
    {
        int size = count;
        if (dirty)
        {
            if (wanted <= (size + 1) / 2)
            {
                std::bidirectional_iterator_tag category;
                FUN_005c9010((RHUnk005c9010Iterator &)SetCurrentUnk004e1fc0(BeginUnk004e1fc0()), wanted, category);
            }
            else
            {
                std::bidirectional_iterator_tag category;
                FUN_005c9010((RHUnk005c9010Iterator &)SetCurrentUnk004e1fc0(EndUnk004e1fc0()), wanted - size, category);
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
                        std::bidirectional_iterator_tag category;
                        if (inlineForward || inlineEnd)
                            FUN_005c9010((RHUnk005c9010Iterator &)SetCurrentUnk004e1fc0(BeginUnk004e1fc0()), wanted, category);
                        else
                            FUN_005c9010((RHUnk005c9010Iterator &)(CurrentIterator() = ((RHUnk0046eb30 *)this)->FUN_0046eb80()), wanted, category);
                    }
                    else
                    {
                        std::bidirectional_iterator_tag category;
                        FUN_005c9010((RHUnk005c9010Iterator &)cursor, wanted - previous, category);
                    }
                }
                else if (wanted < (previous + size) / 2)
                {
                    if (inlineForward)
                        Advance(wanted - previous);
                    else
                    {
                        std::bidirectional_iterator_tag category;
                        FUN_005c9010((RHUnk005c9010Iterator &)cursor, wanted - previous, category);
                    }
                }
                else
                {
                    if (inlineForward || inlineEnd)
                    {
                        cursor = head;
                        Advance(wanted - size);
                    }
                    else
                    {
                        std::bidirectional_iterator_tag category;
                        FUN_005c9010((RHUnk005c9010Iterator &)SetCurrentUnk004e1fc0(EndUnk004e1fc0()), wanted - size, category);
                    }
                }
                index = wanted;
            }
        }
        return cursor->data;
    }
};

#include "RHFastFindArrayOps.h"

inline void RHScriptFXArray::InsertLast(void *const &value)
{
        void **position = last;
        if ((unsigned)(end - last) < 1)
        {
            unsigned grow = Size() > 1 ? Size() : 1;
            int size = Size() + grow;
            void **storage = std::_Allocate((ptrdiff_t)size, (void **)0);
            void **destination = storage;
            for (void **source = first; source != position; ++source, ++destination)
                RHSeqList::CopyData((RHSequenceElement **)destination, (RHSequenceElement *const *)source);
            Unk004fe450(destination, 1, value);
            ++destination;
            Unk004fe420(position, last, destination);
            Unk005008e0(first, last);
            operator delete(first);
            end = storage + size;
            last = storage + Size() + 1;
            first = storage;
        }
        else if ((unsigned)(last - position) < 1)
        {
            Unk004fe420(position, last, position + 1);
            Unk004fe450(last, 1 - (last - position), value);
            std::fill(position, last, value);
            ++last;
        }
        else
        {
            Unk004fe420(last - 1, last, last);
            std::copy_backward(position, last - 1, last);
            std::fill(position, position + 1, value);
            ++last;
        }
        dirty = true;
}

DECOMP_SIZE_ASSERT(RHEngine, 0x4d9c)
DECOMP_STATIC_ASSERT(offsetof(RHEngine, m_trajectoryValid) == 0x471a)
DECOMP_STATIC_ASSERT(offsetof(RHEngine, m_trajectoryObstructed) == 0x471b)
DECOMP_STATIC_ASSERT(offsetof(RHEngine, m_projectilePreview) == 0x4724)
DECOMP_STATIC_ASSERT(offsetof(RHEngine, m_4d85) == 0x4d85)
DECOMP_SIZE_ASSERT(RHEngineElementArray<RHElement>, 0x20)
DECOMP_STATIC_ASSERT(offsetof(RHEngineElementArray<RHElement>, m_changed) == 0x14)
DECOMP_STATIC_ASSERT(offsetof(RHEngine, m_elements) == 0x48d8)
DECOMP_STATIC_ASSERT(offsetof(RHEngine, m_48f8) == 0x48f8)
DECOMP_STATIC_ASSERT(offsetof(RHEngine, m_actors) == 0x4918)
DECOMP_STATIC_ASSERT(offsetof(RHEngine, m_pcs) == 0x4938)
DECOMP_STATIC_ASSERT(offsetof(RHEngine, m_npcs) == 0x4958)
DECOMP_STATIC_ASSERT(offsetof(RHEngine, m_mobiles) == 0x4978)
DECOMP_STATIC_ASSERT(offsetof(RHEngine, m_fx) == 0x4998)
DECOMP_STATIC_ASSERT(offsetof(RHEngine, m_groundFX) == 0x49b8)
DECOMP_STATIC_ASSERT(offsetof(RHEngine, m_activeElements) == 0x49d8)
DECOMP_STATIC_ASSERT(offsetof(RHEngine, m_teamHumans) == 0x4cc8)
DECOMP_STATIC_ASSERT(offsetof(RHEngine, m_discoveryRange) == 0x4cc0)
DECOMP_STATIC_ASSERT(offsetof(RHEngine, m_teamSoldiers) == 0x4d08)
DECOMP_STATIC_ASSERT(offsetof(RHEngine, m_soldiers) == 0x4d48)
#include "RHElementTarget.h"
DECOMP_SIZE_ASSERT(RHElementTarget, 0x18c)
#include "RHElementFXCore.h"
DECOMP_SIZE_ASSERT(RHElementFX, 0xfc)
DECOMP_SIZE_ASSERT(RHUnk005069a0, 0x14)
#include "RHUnk0057ee90.h"
DECOMP_SIZE_ASSERT(RHUnk0057ee90, 0x70)
DECOMP_SIZE_ASSERT(RHUnk005055b0, 0x44)
DECOMP_SIZE_ASSERT(RHUnk004bc5b0, 0x160)
DECOMP_SIZE_ASSERT(RHWaypoint, 0x7c)
DECOMP_SIZE_ASSERT(RHUnk0051d2c0, 0x20)
DECOMP_SIZE_ASSERT(RHHikingGuide, 0x24)
DECOMP_SIZE_ASSERT(RHUnk005f4fc0, 0x58)
DECOMP_SIZE_ASSERT(RHEngineExtendedMissionElementCalls, 0x04)
DECOMP_SIZE_ASSERT(RHEngineContinuationSectorCalls, 0x04)

bool FUN_005e0c90(SBFile &file, std::string &value);
void RHSerializeName(SBFile &file, const char *name);
#include "RHScriptActorArray.h"

#include "RHEngineWidenedCalls.h"
#include "RHPathFinderCore.h"
#include "RHElementObject.h"
#include "RHElementScrollCore.h"
#include "RHPortraitBar.h"

#include "RHSpriteLastFrameCalls.h"

void *FUN_004b3120(int type);

// GLOBAL: GAME 0x006c1058
RHElementActorNPC *g_unk0x006c1058 = 0;

// GLOBAL: GAME 0x006c105c
float g_unk0x006c105c = 0.0f;

// GLOBAL: GAME 0x006c1060
unsigned g_unk0x006c1060 = 0;

extern unsigned char *g_unk0x006c0bd4;

class RHUnk00523620Object
{
public:
    virtual void Unk00(); // vtable+0x00
    virtual void Unk04(); // vtable+0x04
    virtual void Unk08(unsigned flags); // vtable+0x08
    virtual void Unk0c(); // vtable+0x0c
    virtual void Unk10(); // vtable+0x10
    virtual void Unk14(); // vtable+0x14
    virtual void Unk18(); // vtable+0x18
};

class RHUnk00523620Owned
{
public:
    virtual void Unk00(unsigned flags); // vtable+0x00
};

class SBGeoVector2D;

// SIZE 0x08
class SBGeoVector2D;
#include "SBGeoPoint2D.h"
#include "RHGroundMark.h"
#include "RHSelectionMark.h"
#include "RHPatchClass.h"

DECOMP_SIZE_ASSERT(RHPatch, 0x1a0)

DECOMP_SIZE_ASSERT(SBGeoPoint2D, 0x08)

#include "RHPathRequest.h"

DECOMP_SIZE_ASSERT(RHpathRequest, 0x3c)

class RHUnk00452030;
extern RHUnk00452030 *g_unk0x6c07fc;
class RHUnk0048a970;
extern RHUnk0048a970 *g_unk0x6c0b3c;

#include "RHElementActorPC.h"
#include "RHElementActorSoldierCore.h"
#include "RHElementActorCivilianCore.h"

#include "RHElementBonusCore.h"

DECOMP_SIZE_ASSERT(RHElementBonus, 0x100)
class RHUnk005a3450;
typedef RHUnk005a3450 RHBonusProjection;


#include "RHSequenceConstructionCalls.h"
#include "RHSequenceManager.h"



#include "RHSequenceGenericCalls.h"
#include "RHSequenceElementGeneric.h"
#include "RHSequenceGenericConstruction.h"
#include "RHSequenceMovementConstruction.h"

DECOMP_SIZE_ASSERT(RHUnk00588530, 0x9c)

#include "RHActorCancelCalls.h"

#include "RHScriptEngineCalls.h"

class RHSequenceFilterCalls
{
public:
    virtual void Unk00() = 0; virtual void Unk04() = 0; virtual void Unk08() = 0;
    virtual void Unk0c() = 0; virtual void Unk10() = 0; virtual void Unk14() = 0;
    virtual bool Filter(void *value, void *sequence, int type) = 0;
};

#include "RHElementActorHumanCore.h"

#include "RHSequenceInteractionAction.h"

#include "RHMessenger.h"

#include "RHActorMessage.h"
#include "RHMouseMessage.h"

RHMessenger *RHUnk00546050();

DECOMP_STATIC_ASSERT(offsetof(RHEngine, m_0068) == 0x68)
DECOMP_STATIC_ASSERT(offsetof(RHEngine, m_0072) == 0x72)
DECOMP_STATIC_ASSERT(offsetof(RHEngine, m_0088) == 0x88)
DECOMP_STATIC_ASSERT(offsetof(RHEngine, m_008c) == 0x8c)
DECOMP_STATIC_ASSERT(offsetof(RHEngine, m_0090) == 0x90)
DECOMP_STATIC_ASSERT(offsetof(RHEngine, m_draw) == 0xdc)

class RHEngineSequenceDispatchCalls
{
public:
    virtual void Unk00() = 0; virtual void Unk01() = 0; virtual void Unk02() = 0; virtual void Unk03() = 0;
    virtual void Unk04() = 0; virtual void Unk05() = 0; virtual void Unk06() = 0; virtual void Unk07() = 0;
    virtual void Unk08() = 0; virtual void Unk09() = 0; virtual void Unk10() = 0; virtual void Unk11() = 0;
    virtual void Unk12() = 0; virtual void Unk13() = 0; virtual void Unk14() = 0; virtual void Unk15() = 0;
    virtual void Unk16() = 0; virtual void Unk17() = 0; virtual void Unk18() = 0; virtual void Unk19() = 0;
    virtual void Unk20() = 0; virtual void Unk21() = 0; virtual void Unk22() = 0; virtual void Unk23() = 0;
    virtual void Unk24() = 0; virtual void Unk25() = 0; virtual void Unk26() = 0; virtual void Unk27() = 0;
    virtual void Unk28() = 0; virtual void Unk29() = 0; virtual void Unk30() = 0; virtual void Unk31() = 0;
    virtual void Unk32() = 0; virtual void Unk33() = 0; virtual void Unk34() = 0; virtual void Unk35() = 0;
    virtual void Unk36() = 0; virtual void Unk37() = 0; virtual void Unk38() = 0; virtual void Unk39() = 0;
    virtual void Unk40() = 0; virtual void Unk41() = 0; virtual void Unk42() = 0; virtual void Unk43() = 0;
    virtual void Unk44() = 0; virtual void Unk45() = 0; virtual void Unk46() = 0; virtual void Unk47() = 0;
    virtual void Unk48() = 0; virtual void Unk49() = 0; virtual void Unk50() = 0; virtual void Unk51() = 0;
    virtual void Unk52() = 0; virtual void Unk53() = 0; virtual void Unk54() = 0; virtual void Unk55() = 0;
    virtual void Unk56() = 0; virtual void Unk57() = 0; virtual void Unk58() = 0; virtual void Unk59() = 0;
    virtual void Unk60() = 0; virtual void Unk61() = 0; virtual bool Test() = 0; virtual void Unk63() = 0;
    virtual void Unk64() = 0;
    virtual void Dispatch(int first, int second, int third) = 0;
    virtual void Unk66() = 0; virtual void Unk67() = 0; virtual void Unk68() = 0; virtual void Unk69() = 0;
    virtual void Unk70() = 0; virtual void Unk71() = 0; virtual void Unk72() = 0; virtual void Unk73() = 0;
    virtual void Unk74() = 0; virtual void Unk75() = 0; virtual void Unk76() = 0; virtual void Unk77() = 0;
    virtual void Unk78() = 0; virtual void Unk79() = 0; virtual void Unk80() = 0; virtual void Unk81() = 0;
    virtual void Unk82() = 0; virtual void Unk83() = 0; virtual void Unk84() = 0; virtual void Unk85() = 0;
    virtual void Unk86() = 0; virtual void Unk87() = 0; virtual void Unk88() = 0; virtual void Unk89() = 0;
    virtual bool Unk90() = 0; virtual void Unk91() = 0;
    virtual void Apply(RHSequence *node, int value, unsigned short layer, void *effect) = 0;
};

class RHUnk005883a0
{
public:
    RHUnk005883a0(unsigned short level, int command, void *actor, int style,
        const SBGeoPoint2D &destination, int first, int second, int flags);
    ~RHUnk005883a0();
    char data[0x9c];
};

struct RHbeamMe
{
    SBGeoPoint2D m_point;
    unsigned short m_8;
    unsigned short m_a;
    unsigned short m_c;
    char m_e;
    char m_f;
    unsigned short m_10;
    unsigned short m_12;
    unsigned short m_14;
    char m_16[2];
    int m_required;
    int m_1c;
    std::string m_text;
    RHbeamMe() {}
    ~RHbeamMe() {}
    RHbeamMe(const RHbeamMe &value)
        : m_point(value.m_point), m_8(value.m_8), m_a(value.m_a), m_c(value.m_c),
          m_e(value.m_e), m_10(value.m_10), m_12(value.m_12), m_14(value.m_14),
          m_required(value.m_required), m_1c(value.m_1c), m_text(value.m_text)
    {
    }
    RHbeamMe &operator=(const RHbeamMe &value);
};

DECOMP_SIZE_ASSERT(RHbeamMe, 0x30)

struct RHEngineBeamFlags
{
    unsigned char m_0 : 1;
    unsigned char m_1 : 1;
    unsigned char m_2 : 1;
    unsigned char m_3 : 1;
    unsigned char m_4 : 1;
    unsigned char m_5 : 1;
    unsigned char m_6 : 1;
    unsigned char m_7 : 1;
    unsigned char m_8 : 1;
    unsigned char m_9 : 1;
};

#include "RHEngineReinforcementCalls.h"

#include "SBGeoVector2D.h"

DECOMP_SIZE_ASSERT(SBGeoVector2D, 0x08)

void EmitRHEngineReset(RHEngine *engine)
{
    engine->FUN_004c04a0();
}

// SIZE 0x08
#define SBGEO_VECTOR2D_VIEW
#include "RHUnk005fc3b0.h"

#include "RHSpriteCore.h"

#include "RHUnk00613e90.h"

DECOMP_SIZE_ASSERT(RHUnk005fc3b0, 0x08)

void FUN_0048c5b0(void *actor, int value);

#include "SBDrawManagerCore.h"


#include "RHEngineBackgroundCalls.h"

class RHUnk0060fbf0;
class RHMobileUnk006100e0;

#include "RHSectorBuilding.h"

DECOMP_SIZE_ASSERT(SBGeoBoundingBox2D, 0x14)

class RHUnk004d5a90Actor
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50();
    virtual short v51();
    virtual short v52();
};

#include "RHUnk00408f50.h"
bool FUN_005f6400(const std::string &path);
std::string FUN_004e4b40(const std::string &first, const std::string &second);





#include "RHMapDescription.h"

DECOMP_SIZE_ASSERT(RHMapDescription, 0x1c)
DECOMP_SIZE_ASSERT(RHMapDescription::Entry, 0x48)


// GLOBAL: GAME 0x006c081c
unsigned g_unk0x006c081c = 0;

#define RHENGINE_POINTER_BODY(value) \
    int index; \
    if (file.m_bLoading == 1) \
    { \
        if (file.Access(&index, 4) < 0) \
        { \
            SBString *error = file.GetError(); \
            SBAssert(0, "P:\\Robin Hood\\RHengine.cpp", 0x8c6, \
                "Serialize failed reason is %s", error->m_chars ? error->m_chars : ""); \
            return false; \
        } \
        if (index == -1) \
        { \
            value = 0; \
            return true; \
        } \
        value = FUN_004622e0(index, &g_pEngine->m_elements); \
        return true; \
    } \
    else \
    { \
        if (!value) \
            index = -1; \
        else \
            index = *(int *)((char *)value + 0xc); \
        if (file.Access(&index, 4) < 0) \
        { \
            SBString *error = file.GetError(); \
            SBAssert(0, "P:\\Robin Hood\\RHengine.cpp", 0x8dc, \
                "Serialize failed reason is %s", error->m_chars ? error->m_chars : ""); \
            return false; \
        } \
        return true; \
    }

// FUNCTION: GAME 0x00404080
int RHUnkEngineScriptRef::FUN_00404080(int value)
{
    ((VMCore *)m_0)->FUN_006392e0(&value, 4);
    ((VMCore *)m_0)->FUN_00639300(&std::string("Initialize"));
    int result;
    ((VMCore *)m_0)->FUN_00639360(result);
    return result;
}

// FUNCTION: GAME 0x00404180
int RHUnkEngineScriptRef::FUN_00404180(int value)
{
    ((VMCore *)m_0)->FUN_006392e0(&value, 4);
    // STRING: GAME 0x006a6ca0
    ((VMCore *)m_0)->FUN_00639300(&std::string("Hourglass"));
    int result;
    ((VMCore *)m_0)->FUN_00639360(result);
    return result;
}

// FUNCTION: GAME 0x00404280
int RHUnkEngineScriptRef::FUN_00404280(int value)
{
    ((VMCore *)m_0)->FUN_006392e0(&value, 4);
    // STRING: GAME 0x006a6cac
    ((VMCore *)m_0)->FUN_00639300(&std::string("CheckVictoryCondition"));
    int result;
    ((VMCore *)m_0)->FUN_00639360(result);
    return result;
}

// FUNCTION: GAME 0x00404380
void RHUnkEngineScriptRef::FUN_00404380(int message, int argument1, int argument2)
{
    ((VMCore *)m_0)->FUN_006392e0(&message, 4);
    ((VMCore *)m_0)->FUN_006392e0(&argument1, 4);
    ((VMCore *)m_0)->FUN_006392e0(&argument2, 4);
    ((VMCore *)m_0)->FUN_00639300(&std::string("ProcessMessage"));
}

// FUNCTION: GAME 0x00404480
void RHUnkEngineScriptRef::FUN_00404480(int value)
{
    ((VMCore *)m_0)->FUN_006392e0(&value, 4);
    // STRING: GAME 0x006a6cc4
    ((VMCore *)m_0)->FUN_00639300(&std::string("Finalize"));
}

// FUNCTION: GAME 0x00404570
void RHUnkEngineScriptRef::FUN_00404570()
{
    // STRING: GAME 0x006a6cd0
    ((VMCore *)m_0)->FUN_00639300(&std::string("PostInitialize"));
}

// Parked: two-vector cleanup operands and carried-register scheduling differ.
// STUB: GAME 0x00452130
void *RHEngineReinforcementCalls::FUN_00452130(void *profile)
{
    std::vector<unsigned long> preferred;
    std::vector<unsigned long> fallback;
    std::vector<void *> &missions = *(std::vector<void *> *)((char *)this + 0x114);
    unsigned count = missions.size();
    for (unsigned long i = 0; i < count; ++i)
    {
        void *mission = missions[i];
        if (!*((char *)mission + 0x44))
        {
            void *description = *(void **)((char *)mission + 0x40);
            if (!*((char *)description + 0x35))
            {
                std::vector<unsigned long> &candidates = description == profile ? preferred : fallback;
                ((RHMissionArrayStorage *)&candidates)->FUN_004e5820(candidates.end(), i);
            }
        }
    }
    if (preferred.size())
        return missions[preferred[(unsigned)rand() % preferred.size()]];
    if (fallback.size())
        return missions[fallback[(unsigned)rand() % fallback.size()]];
    return 0;
}

// STRING: GAME 0x006aef80
static const char *g_rhengineFile = "P:\\Robin Hood\\RHengine.cpp";

// FUNCTION: GAME 0x004622e0
void *FUN_004622e0(int index, void *container)
{
    void **first = *(void ***)((char *)container + 4);
    unsigned count = !first ? 0 : *(void ***)((char *)container + 8) - first;
    for (unsigned i = 0; i < count; ++i)
    {
        void *value = first[i];
        if (value && *(int *)((char *)value + 0xc) == index)
            return first[i];
    }
    return 0;
}

// FUNCTION: GAME 0x00462a90
void RHUnk00462a90::FUN_00462a90(const char *value)
{
    m_8e = value[1];
}

// TEMPLATE: GAME 0x00486170 FOLDED
// ?deallocate@?$allocator@D@std@@QAEXPAXI@Z

// TEMPLATE: GAME 0x00486170 FOLDED
// ?FUN_00486170@RHUnk00486170@@QAEXPAXI@Z
void RHUnk00486170::FUN_00486170(void *value, unsigned count)
{
    operator delete(value);
}

class RHUnk00486180
{
public:
    RHUnk00486180 *FUN_00486180();
};

// FUNCTION: GAME 0x00486180
RHUnk00486180 *RHUnk00486180::FUN_00486180()
{
    *(int *)this = *(int *)*(int *)this;
    return this;
}

void EmitRHUnk00486180(RHUnk00486180 *a)
{
    a->FUN_00486180();
}

// FUNCTION: GAME 0x004936a0
void RHEngineReinforcementCalls::FUN_004936a0(int value)
{
    if ((char)value || *(unsigned *)((char *)**(void ***)((char *)g_unk0x6c07fc + 0x178) + 0x3c) != 8)
    {
        void *actor = *(void **)((char *)this + 0x4ec);
        if (*((char *)actor + 0xca9))
            ((RHEngineWidenedCalls *)g_unk0x6c0b3c)->FUN_0050efd0(actor);
    }
}

#define RHENGINE_OBJECT_CREATE(type, row, flag) \
    if (((RHElementObject *)this)->Create(flag, *(const RHElementObject *)FUN_004b3120(type)) == true) \
    { \
        unsigned &current = *(unsigned *)((char *)this + 0xb4); \
        if (current != row) \
        { \
            RHSprite *sprite = *(RHSprite **)((char *)this + 0x50); \
            current = row; \
            sprite->FUN_005bd450(); \
            (*(RHSprite **)((char *)this + 0x50))->FUN_005b76e0(row, 0); \
        } \
        return true; \
    } \
    return false;

// FUNCTION: GAME 0x004a49e0
SBGeoVector2D RHEngineReinforcementCalls::FUN_004a49e0()
{
    return ((RHSpritePositionCalls *)((char *)*(void **)((char *)this + 0x50) + 4))->FUN_004a4a10();
}

#include "RHPositionInterfaceCore.h"

DECOMP_STATIC_ASSERT(offsetof(RHElement, m_04) == 4)
DECOMP_STATIC_ASSERT(offsetof(RHElementActorHuman, m_1b8) == 0x1b8)
DECOMP_STATIC_ASSERT(offsetof(RHElementActorHuman, m_47c) == 0x47c)
DECOMP_SIZE_ASSERT(RHElementActorHuman, 0x49c)
DECOMP_STATIC_ASSERT(offsetof(RHPositionInterface, m_20) == 0x20)
DECOMP_STATIC_ASSERT(offsetof(RHPositionInterface, m_88) == 0x88)
DECOMP_STATIC_ASSERT(offsetof(RHPositionInterface, m_da) == 0xda)
DECOMP_STATIC_ASSERT(offsetof(RHPositionInterface, m_dc) == 0xdc)

// FUNCTION: GAME 0x004a4a10
SBGeoVector2D RHPositionInterface::FUN_004a4a10()
{
    return *(SBGeoVector2D *)((char *)((RHPositionInterface *)this)->Unk0055fa10(*(int *)((char *)this + 0x88)) + 8);
}

#include "RHFrameHolder.h"

#include "RHElementAle.h"

DECOMP_SIZE_ASSERT(RHElementAle, 0x100)

// FUNCTION: GAME 0x004a5fe0
RHElementAle::RHElementAle() : RHElementObject(0xb, false, 0xc)
{
}

// FUNCTION: GAME 0x004a6000
bool RHElementAle::Create()
{
    RHENGINE_OBJECT_CREATE(3, 0xc3, 1)
}

// FUNCTION: GAME 0x004a6060
char RHElementAle::FUN_004b9f40()
{
    return m_12;
}

// FUNCTION: GAME 0x004a6070
void *RHElementAle::Refresh(unsigned long surface, float scale, const SBGeoBoundingBox2D &box, unsigned long)
{
    RHspriteRenderingInfo info;
    SBGeoBoundingBox2D sourceBox;
    SBGeoBoundingBox2D destinationBox;
    if (!m_12)
        return 0;

    unsigned short frame = m_50->FUN_005bb5f0();
    if (frame != 0)
        m_14.FUN_0045abf0(frame, m_50->m_20, 9, 0);

    if (m_50->FUN_005b9b60(box, scale))
    {
        info.m_surface = m_54;
        info.m_color = m_98;
        info.m_masks = 1;
        info.m_05 = RHUnk00546050()->SpriteMaskMode();
        m_50->CreateTargetSprite(info);
        if (m_50->FUN_005ba130(box, scale, sourceBox, destinationBox))
            static_cast<SBDrawManager *>(m_60)->BlitAlphaKeying(m_54, &sourceBox, surface, &destinationBox,
                m_90, static_cast<const RHFrameHolder *>(m_68)->BlitOpacity(), 1);
    }
    return 0;
}

// FUNCTION: GAME 0x004a6310
bool RHUnk004a6310::FUN_004a6310(bool flag)
{
    RHENGINE_OBJECT_CREATE(4, 0xc4, flag)
}

#include "RHElementArrow.h"
#include "RHElementNet.h"
#include "RHElementStone.h"
#include "RHElementApple.h"
#include "RHElementWasp.h"
#include "RHElementWaspNest.h"

DECOMP_SIZE_ASSERT(RHElementArrow, 0x168)

// FUNCTION: GAME 0x004a65f0
RHElementArrow::RHElementArrow() : RHElementProjectile(1, 0), m_bow(0), m_160(1), m_161(0), m_162(0), m_163(0), m_164(0), m_166(false)
{
    m_b0 = 5;
}

// FUNCTION: GAME 0x004a6670
RHElementArrow::RHElementArrow(void *victim, RHBow *bow) : RHElementProjectile(1, victim), m_bow(bow), m_160(1), m_161(0), m_162(0), m_163(0), m_164(0)
{
    m_b0 = 5;
}

// FUNCTION: GAME 0x004a66d0
bool RHElementArrow::Create(bool flag)
{
    return RHElementObject::Create(flag, *(const RHElementObject *)FUN_004b3120(5));
}

// FUNCTION: GAME 0x004a7820
char RHElementBonus::FUN_004b9f40()
{
    ((RHEngineWidenedCalls *)m_50)->FUN_005b7f60(0);
    RefreshDiscovered();
    return true;
}

// FUNCTION: GAME 0x004a7b00
bool RHElementBonus::FUN_004a7b00() const
{
    int value = *(int *)((char *)this + 0xb0);
    if (value == 0x1a || value == 0x1b || value == 0x1c || value == 0x1d ||
        value == 0x1e || value == 0x1f || value == 0x20)
        return true;
    return false;
}

// VTABLE: GAME 0x0067839c
class RHUnk004a7d10 : public RHElementObject
{
public:
    RHUnk004a7d10();
    ~RHUnk004a7d10();
    virtual bool IsFocusable(const SBGeoPoint2D &, RHElementActorPC *, RHfocus) const;
    virtual char FUN_004b9f40();
    virtual unsigned V68() { return 0; }
};

// FUNCTION: GAME 0x004a7d10
RHUnk004a7d10::RHUnk004a7d10() : RHElementObject(3, false, 0)
{
}

// FUNCTION: GAME 0x004a7d30
bool RHUnk004a7d10::IsFocusable(const SBGeoPoint2D &, RHElementActorPC *, RHfocus) const
{
    return false;
}

// SYNTHETIC: GAME 0x004a7d40
// ??_GRHUnk004a7d10@@UAEPAXI@Z

// FUNCTION: GAME 0x004a7d60
RHUnk004a7d10::~RHUnk004a7d10()
{
}

// FUNCTION: GAME 0x004a7dd0
char RHUnk004a7d10::FUN_004b9f40()
{
    ((RHEngineWidenedCalls *)*(void **)((char *)this + 0x50))->FUN_005b7f60(0);
    return true;
}

void EmitRHUnk004a7d10(RHUnk004a7d10 *a, RHElementBonus *b)
{
    a->RHUnk004a7d10::IsFocusable(a->m_80, 0, (RHfocus)0);
    b->FUN_004a7b00();
}

#include "RHElementPurse.h"
#include "RHElementCoin.h"

DECOMP_SIZE_ASSERT(RHElementCoin, 0x160)
DECOMP_STATIC_ASSERT(offsetof(RHElementCoin, m_sourcePurse) == 0x15c)

// FUNCTION: GAME 0x004a7e90
RHElementCoin::RHElementCoin(RHElementActorHuman *victim) : RHElementProjectile(4, victim), m_sourcePurse(0)
{
    m_b0 = 8;
}

// FUNCTION: GAME 0x004a8040
bool RHElementCoin::Serialize(SBFile &file)
{
    g_pEngine->FUN_004c43b0(file, reinterpret_cast<void *&>(m_sourcePurse));
    if (file.m_bLoading && m_sourcePurse)
        m_sourcePurse->AddChild(this);
    return RHElementProjectile::Serialize(file);
}

void EmitRHUnk004a7e90(void *storage, void *victim)
{
    new (storage) RHElementCoin(static_cast<RHElementActorHuman *>(victim));
    ((RHElementArrow *)storage)->RHElementArrow::RHElementArrow(victim, 0);
    ((RHElementArrow *)storage)->RHElementArrow::RHElementArrow();
}

// FUNCTION: GAME 0x004a7d70
bool RHUnk004a7d70::FUN_004a7d70(bool flag)
{
    RHENGINE_OBJECT_CREATE(13, 0xbe, flag)
}

// FUNCTION: GAME 0x004a7ed0
bool RHElementCoin::Create(bool flag)
{
    RHENGINE_OBJECT_CREATE(8, 0xc4, flag)
}

// FUNCTION: GAME 0x004a7f30
unsigned RHElementCoin::V68()
{
    return 3;
}

// FUNCTION: GAME 0x004a7f40
void RHElementCoin::GetRepulsiveObjects(RHRepulsivePointList &, RHRepulsiveLineList &, RHElementActor *)
{
}

// FUNCTION: GAME 0x004a7f50
void RHElementCoin::FUN_004b8230()
{
    *(int *)((char *)*(RHEngineWidenedCalls **)((char *)this + 0x50) + 0xe0) = *(int *)((char *)*(RHEngineWidenedCalls **)((char *)this + 0x50) + 0xe8);
    *(short *)((char *)*(RHEngineWidenedCalls **)((char *)this + 0x50) + 0xde) = *(short *)((char *)*(RHEngineWidenedCalls **)((char *)this + 0x50) + 0xe4);
    FUN_0048c5b0(this, 2);
}

#include "RHSoundCore.h"

// FUNCTION: GAME 0x004a7f80
char RHElementCoin::FUN_004b9f40()
{
    if (*((char *)this + 0x132))
    {
        RHElementProjectile::FUN_004b9f40();
        (*(RHEngineWidenedCalls **)((char *)this + 0x50))->FUN_005b7f60(3);
        return true;
    }
    RHSprite *sprite = *(RHSprite **)((char *)this + 0x50);
    if (*(unsigned *)((char *)sprite + 0x1dc) != 0xc5 && *(unsigned *)((char *)this + 0xb4) != 0xc5)
    {
        *(unsigned *)((char *)this + 0xb4) = 0xc5;
        sprite->FUN_005bd450();
        (*(RHSprite **)((char *)this + 0x50))->FUN_005b76e0(0xc5, 0);
    }
    (*(RHEngineWidenedCalls **)((char *)this + 0x50))->FUN_005b7f60(8);
    return true;
}

// FUNCTION: GAME 0x004a7ff0
bool RHElementCoin::FUN_004b26a0(const SBGeoPoint2D *first, unsigned short second, RHElementActorPC *third)
{
    if (m_sourcePurse && !m_sourcePurse->m_fd)
        return m_sourcePurse->FUN_004b26a0(first, second, third);
    return RHElementObject::FUN_004b26a0(first, second, third);
}

// FUNCTION: GAME 0x004ba970
int RHElementStone::FUN_004b8da0() const
{
    return 0x1fc;
}

class RHUnk6c1040;
extern RHUnk6c1040 *g_unk0x6c1040;

// FUNCTION: GAME 0x004ba980
bool RHElementStone::HitTarget(void *target)
{
    m_50->FUN_005b76e0(0xc5, 0);
    if (((RHScriptBatchCalls *)target)->Unk004baea0() & 0x20)
    {
        RHUnk00585ea0 *action = new RHUnk00585ea0(1, 0x98, target, InteractionTarget());
        RHSequenceManager::Instance()->Unk0058a940("", 0, action);
        return true;
    }
    return false;
}

// FUNCTION: GAME 0x004b0980
bool RHUnk004b0980::FUN_004b0980(bool flag)
{
    RHENGINE_OBJECT_CREATE(9, 0xc4, flag)
}

class RHUnk004b09e0
{
public:
    char FUN_004b09e0();
};

// FUNCTION: GAME 0x004b09e0
char RHUnk004b09e0::FUN_004b09e0()
{
    return *(char *)((char *)this + 0x1c4) ? 0x0a : 0x28;
}

void EmitRHUnk004b09e0(RHUnk004b09e0 *a)
{
    a->FUN_004b09e0();
}

// FUNCTION: GAME 0x004b91a0
bool RHUnk004b91a0::FUN_004b91a0(bool flag)
{
    RHENGINE_OBJECT_CREATE(7, 0xc4, flag)
}

// FUNCTION: GAME 0x004ba900
bool RHElementStone::FUN_004ba900(bool flag)
{
    if (((RHElementObject *)this)->Create(flag, *(const RHElementObject *)FUN_004b3120(6)) == true)
    {
        unsigned &current = *(unsigned *)((char *)this + 0xb4);
        if (current != 0xc4)
        {
            RHSprite *sprite = *(RHSprite **)((char *)this + 0x50);
            current = 0xc4;
            sprite->FUN_005bd450();
            m_50->FUN_005b76e0(0xc4, 0);
        }
        (*(RHUnk005bd5b0 **)((char *)this + 0x50))->Unk(false);
        return true;
    }
    return false;
}

// FUNCTION: GAME 0x004be080
bool RHUnk004be080::FUN_004be080(bool flag)
{
    RHENGINE_OBJECT_CREATE(11, 0xc4, flag)
}

#undef RHENGINE_OBJECT_CREATE

// SIZE 0x0c
struct RHEngineSpritePoint
{
    RHEngineSpritePoint();
    undefined4 m_00; // 0x00
    undefined4 m_04; // 0x04
    undefined4 m_08; // 0x08
};

// SIZE 0x18 (partial layout)
struct RHEngineSpritePosition
{
    undefined4 m_00; // 0x00
    unsigned m_04; // 0x04
    undefined4 m_08; // 0x08
    RHEngineSpritePoint m_point; // 0x0c
    void Assign(const RHEngineSpritePoint &point)
    {
        m_point = point;
        m_04 = 1;
    }
};

DECOMP_SIZE_ASSERT(RHEngineSpritePoint, 0x0c)
DECOMP_SIZE_ASSERT(RHEngineSpritePosition, 0x18)

inline void RHSetWaspState(RHUnk004bc5b0 *wasp, unsigned type, unsigned row)
{
    unsigned current = wasp->m_b4;
    wasp->m_b0 = type;
    if (current != row)
    {
        RHSprite *sprite = static_cast<RHSprite *>(wasp->m_sprite);
        wasp->m_b4 = row;
        sprite->FUN_005bd450();
        ((RHSprite *)wasp->m_sprite)->FUN_005b76e0(row, 0);
    }
}

// FUNCTION: GAME 0x004bc5b0
bool RHUnk004bc5b0::FUN_004bc5b0(bool flag)
{
    if (!((RHElementObject *)this)->Create(flag, *(const RHElementObject *)FUN_004b3120(10)))
        return false;
    if (m_parent)
    {
        ((RHElement *)this)->CopyPositionMapEtc((const RHElement *)m_parent, false);
        RHEngineSpritePosition *sprite = (RHEngineSpritePosition *)((char *)m_sprite + 4);
        sprite->Assign(*(RHEngineSpritePoint *)((char *)m_parent->m_sprite + 0x10));
        *(unsigned *)((char *)m_sprite + 8) = 7;
    }
    RHSetWaspState(this, 10, 0xbe);
    return true;
}

inline unsigned RHEngineIndexedPointerCount(RHEngine *engine, void **first)
{
    if (first == 0)
        return 0;
    return *(void ***)((char *)engine + 0x48e0) - first;
}

#include "RHScriptStaticStorage.h"
#define g_unk0x6c0fe8 RHScriptStaticStorage::mlistUnk6c0fe8

#include <stddef.h>

DECOMP_SIZE_ASSERT(RHUnk00522470, 0x28)
DECOMP_SIZE_ASSERT(RHUnk00564020, 0x18)
DECOMP_STATIC_ASSERT(offsetof(RHUnk00522470, x) == 0x04)
DECOMP_STATIC_ASSERT(offsetof(RHUnk00522470, y) == 0x08)
DECOMP_STATIC_ASSERT(offsetof(RHUnk00522470, m_10) == 0x10)
DECOMP_STATIC_ASSERT(offsetof(RHUnk00522470, m_layer) == 0x20)
DECOMP_STATIC_ASSERT(offsetof(RHUnk00522470, area) == 0x24)
DECOMP_STATIC_ASSERT(offsetof(RHUnk00564020, head) == 0x04)
DECOMP_STATIC_ASSERT(offsetof(RHUnk00564020, count) == 0x08)
DECOMP_STATIC_ASSERT(offsetof(RHUnk00564020, current) == 0x0c)
DECOMP_STATIC_ASSERT(offsetof(RHUnk00564020, dirty) == 0x10)
DECOMP_STATIC_ASSERT(offsetof(RHUnk00564020, index) == 0x14)

// FUNCTION: GAME 0x004be3a0
void SerializeLocation(SBFile &file, void *&value)
{
    unsigned char type = 0;
    RHUnk00522470 *location;
    bool present;
    if (file.m_bLoading) {
        file.Access(&present, 1);
        if (present) {
            location = new RHUnk00522470;
            file.Access(&type, 1);
            file.Access(&location->x, 4);
            file.Access(&location->y, 4);
            unsigned short layer;
            file.Access(&layer, 2);
            location->m_layer = layer;
            unsigned char flags;
            file.Access(&flags, 1);
            location->m_10 = flags;
            void *area;
            ((RHUnkPathGeometry *)g_unk0x6c0a9c)->Unk004fbec0(file, area);
            location->area = area;
        } else {
            location = 0;
        }
        value = location;
        RHScriptNode *head = (RHScriptNode *)g_unk0x6c0fe8.head;
        RHScriptNode *node = ((RHUnk0046eb30 *)&g_unk0x6c0fe8)->Unk0059f720(head, head->prev);
        head->prev = node;
        node->prev->next = node;
        void (*construct)(RHUnk00522470 **, RHUnk00522470 *const &) = &std::_Construct;
        construct((RHUnk00522470 **)&node->data, location);
        ++g_unk0x6c0fe8.count;
        g_unk0x6c0fe8.dirty = true;
    } else {
        location = (RHUnk00522470 *)value;
        present = location != 0;
        file.Access(&present, 1);
        if (present) {
            file.Access(&type, 1);
            file.Access(&location->x, 4);
            file.Access(&location->y, 4);
            unsigned short layer = location->m_layer;
            file.Access(&layer, 2);
            unsigned char flags = location->m_10;
            file.Access(&flags, 1);
            void *area = location->area;
            ((RHUnkPathGeometry *)g_unk0x6c0a9c)->Unk004fbec0(file, area);
        }
    }
}

// TEMPLATE: GAME 0x0059fb00 FOLDED
// ?_Construct@std@@YAXPAPAVRHUnk00522470@@ABQAV2@@Z

// FUNCTION: GAME 0x004be5c0
void FUN_004be5c0(SBFile &file, void *&value)
{
    bool loading = file.m_bLoading;
    RHEngine *engine = g_pEngine;
    unsigned identifier;
    if (!loading) {
        void *saved = value;
        void **first = *(void ***)((char *)engine + 0x48dc);
        for (unsigned short i = 0; i < RHEngineIndexedPointerCount(engine, first); ++i) {
            if ((*(void **volatile *)((char *)engine + 0x48dc))[i] == saved) {
                identifier = *(unsigned *)((char *)saved + 0x0c);
                file.Access(&identifier, 4);
                return;
            }
        }
        identifier = 0xffffffff;
        file.Access(&identifier, 4);
        return;
    }
    file.Access(&identifier, 4);
    if (identifier == 0xffffffff) {
        value = 0;
        return;
    }
    void **first = *(void **volatile *)((char *)engine + 0x48dc);
    for (unsigned short i = 0; i < RHEngineIndexedPointerCount(engine, first); ++i) {
        if (*(unsigned *)((char *)(*(void ***)((char *)engine + 0x48dc))[i] + 0x0c) == identifier) {
            value = (*(void ***)((char *)engine + 0x48dc))[i];
            return;
        }
    }
    value = 0;
}

// FUNCTION: GAME 0x004bf6d0
RHUnk004bf6d0::~RHUnk004bf6d0()
{
}

#include "RHMissionStatCore.h"
#include "RHMission.h"
#include "RHMissionProfile.h"

// SYNTHETIC: GAME 0x004bf740
// RHMissionStat::~RHMissionStat

void EmitRHMissionStatDestructor(RHMissionStat *value)
{
    value->~RHMissionStat();
}

class RHEngineMissionCalls
{
public:
    void FUN_004c1ab0(SBFile &file, RHMission *mission, std::string &background, unsigned *version);
    void FUN_004c3680(SBFile &file);
    void FUN_004c3930(SBFile &file, int protoLevel);
    void FUN_004c1ee0(SBFile &file);
    void FUN_004c20a0(SBFile &file);
    void FUN_004c2830(SBFile &file);
};



#include "RHShadowPolygon.h"
#include "RHviewParameters.h"

#include "RHPlayerProfileManagerStorage.h"
#include "SBDrawManagerCore.h"

SBGeoPoint2D RHUnk005758d0(const SBGeoPoint2D &point);
SBGeoVector2D FUN_005fc580(const SBGeoVector2D &point, float factor);

// STUB: GAME 0x004c0040
bool RHEngine::FUN_004c0040()
{
    float height = *(float *)(((RHUnk0055dbb0 *)g_unk0x006c0e48)->FUN_0055dbb0() + 0x58);
    float profileWidth = *(float *)(((RHUnk0055dbb0 *)g_unk0x006c0e48)->FUN_0055dbb0() + 0x54);
    *(float *)((char *)this + 0x4728) = profileWidth;
    *(float *)((char *)this + 0x472c) = height;
    (*(SBDrawManager **)((char *)this + 0xdc))->FUN_005e5160(*(unsigned long *)((char *)this + 0x48cc));
    float width = *(float *)((char *)this + 0x4728);
    *(unsigned long *)((char *)this + 0x48cc) = (*(SBDrawManager **)((char *)this + 0xdc))->Unk005e4ed0(
        (int)width, (int)*(float *)((char *)this + 0x472c), 0, false);
    if (*(float *)((char *)this + 0x4748) != g_unk0x006785d8)
        *(SBGeoPoint2D *)((char *)this + 0x4748) = RHUnk005758d0(*(SBGeoPoint2D *)((char *)this + 0x4750));
    if (*(unsigned char *)((char *)this + 0x48c0) == 4) {
        *(bool *)((char *)this + 0x4768) = false;
        if (*(bool *)((char *)this + 0x4790) == true) {
            (*(SBDrawManager **)((char *)this + 0xdc))->FUN_005e6440(*(unsigned long *)((char *)this + 0x478c), 0, 0, 0, 0);
            (*(SBDrawManager **)((char *)this + 0xdc))->FUN_005e5160(*(unsigned long *)((char *)this + 0x4788));
            *(unsigned long *)((char *)this + 0x4788) = 0;
            *(bool *)((char *)this + 0x4790) = false;
        } else {
            (*(SBDrawManager **)((char *)this + 0xdc))->FUN_005e6440(*(unsigned long *)((char *)this + 0x478c), 0, 0, 0, 0);
            (*(SBDrawManager **)((char *)this + 0xdc))->FUN_005e5160(*(unsigned long *)((char *)this + 0x478c));
            *(unsigned long *)((char *)this + 0x478c) = 0;
            *(bool *)((char *)this + 0x4791) = false;
        }
        *(bool *)((char *)this + 0x48d0) = false;
        *(SBGeoPoint2D *)((char *)this + 0x4740) = *(SBGeoPoint2D *)((char *)this + 0x4738);
        *(float *)((char *)this + 0x4760) = m_475c;
    }
    *(bool *)((char *)this + 0x48d0) = false;
    unsigned scale;
    memcpy(&scale, &m_475c, sizeof(scale));
    if (scale == 0x3f000000 && !FUN_004c7cf0()) {
        ++*(unsigned short *)((char *)this + 0x4898);
        m_475c = 1.0f;
    }
    *(SBGeoPoint2D *)((char *)this + 0x4738) = RHUnk005758d0(((SBGeoPoint2D *)((char *)this + 0x4738))->Unk005fc190(FUN_005fc580(
        *(SBGeoVector2D *)(((RHUnk0055dbb0 *)g_unk0x006c0e48)->FUN_0055dbb0() + 0x54), 0.5f)));
    float screenHeight = *(float *)(((RHUnk0055dbb0 *)g_unk0x006c0e48)->FUN_0055dbb0() + 0x58);
    float screenWidth = *(float *)(((RHUnk0055dbb0 *)g_unk0x006c0e48)->FUN_0055dbb0() + 0x54);
    (*(RHShadowPolygon **)((char *)this + 0x43f4))->FUN_0058c630((int)screenWidth, (int)screenHeight);
    return true;
}

// FUNCTION: GAME 0x004c02d0
bool RHEngine::FUN_004c02d0()
{
    char *profile = ((RHUnk0055dbb0 *)g_unk0x006c0e48)->FUN_0055dbb0();
    (*(RHShadowPolygon **)((char *)this + 0x43f4))->FUN_0058c6f0(*(bool *)(profile + 0x52));
    for (unsigned short i = 0;; i++)
    {
        void **first = *(void **volatile *)((char *)this + 0x48dc);
        if (i >= (first == 0 ? 0 : *(void ***)((char *)this + 0x48e0) - first))
            break;
        ((RHUnk00462a90 *)(*(void ***)((char *)this + 0x48dc))[i])->FUN_00462a90(profile + 0x50);
    }
    return true;
}

// FUNCTION: GAME 0x004c0340
bool RHEngine::FUN_004c0340(SBGeoPoint2D &point)
{
    bool top = false;
    bool left = top;
    if (point.m_x < 0.0f) {
        point.m_x = 0.0f;
        left = true;
    }
    if (point.m_y < 0.0f) {
        point.m_y = 0.0f;
        top = true;
    }
    float right = *(volatile float *)((char *)this + 0x4730);
    if (point.m_x + *(volatile float *)((char *)this + 0x4728) /
        *(float *)((char *)this + 0x475c) > right) {
        if (left == true)
            point = SBGeoPoint2D(0.0f, 0.0f);
        else {
            float maximum = *(volatile float *)((char *)this + 0x4730);
            point.m_x = maximum -
                *(float *)((char *)this + 0x4728) / *(float *)((char *)this + 0x475c);
        }
    }
    float bottom = *(volatile float *)((char *)this + 0x4734);
    if (point.m_y + (*(volatile float *)((char *)this + 0x472c) - 80.0f) /
        *(float *)((char *)this + 0x475c) > bottom) {
        if (top == true)
            point = SBGeoPoint2D(0.0f, 0.0f);
        else {
            point.m_y = *(volatile float *)((char *)this + 0x4734) -
                (*(float *)((char *)this + 0x472c) - 80.0f) /
                *(float *)((char *)this + 0x475c);
        }
    }
    return top | left;
}

// FUNCTION: GAME 0x004c04a0
bool RHEngine::FUN_004c04a0()
{
    SBGeoVector2D point;
    m_groundMark.LoadFromResource();
    ((RHUnk00581c40 *)((char *)this + 0x4608))->LoadFromResource();
    ((RHTitbits *)((char *)this + 0x4668))->LoadFromResource();
    return true;
}

#include "RHBonusInfo.h"
#include "RHUnkSectorScript.h"

extern char g_unk0x6c0691;
extern char g_unk0x006c069b;

static __forceinline void RHEngineLoadingStep(unsigned long status, float increment)
{
    g_unk0x6c0a50.m_elapsed += increment;
    g_unk0x6c0a50.m_status = status;
    g_unk0x6c0a50.Refresh();
}

class RHMissionPathText : public std::string
{
public:
    explicit RHMissionPathText(const char *text) : std::basic_string<char>(text) {}
};

static inline bool MissingMissionScript(RHUnkSectorScript &scripts, const char *name)
{
    return !scripts.Unk00639a30((const std::string &)RHProfileText(name));
}

// Parked: chunk dispatch, finalization and placement are recovered; the frame,
// string temporaries and loading-step code layout differ.
// FUNCTION: GAME 0x004c0510
bool RHEngine::InitializeFromMission(RHMission *mission)
{
    RHUnk005f4fc0 protoFile, missionFile;
    std::string protoPath, missionPath, background;
    SBGeoVector2D view;
    std::vector<RHbeamMe> beamMes;
    SBArray<int> &values = m_4c58;
    values.EraseAll();
    values.m_changed = true;
    m_missionPath = mission->m_profile->m_14;
    m_protoPath = mission->m_profile->m_04.Text();
    {
        // STRING: GAME 0x006af388
        const RHMissionPathText extension(".rhp");
        protoPath = RHMissionPathText((g_unk0x006c0580.m_70 + RHMissionPathText("\\") + m_protoPath + extension).c_str());
    }
    {
        const RHMissionPathText extension(".rhm");
        missionPath = RHMissionPathText((g_unk0x006c0580.m_70 + RHMissionPathText("\\") + m_missionPath + extension).c_str());
    }
    bool protoOpenFailed = protoFile.FUN_005f5090(RHMissionPathText(protoPath.c_str()), 1) != 0;
    if (protoOpenFailed)
    {
        SBAssert(1, "P:\\Robin Hood\\RHengine.cpp", 0x37f,
            // STRING: GAME 0x006af340
            "STRENGSTENS UNTERSAGT : Unable to open proto-level file !");
        return false;
    }
    FUN_005e1d50(protoFile, 0x4d455548, 2);
    bool missionOpenFailed = missionFile.FUN_005f5090(RHMissionPathText(missionPath.c_str()), 1) != 0;
    if (missionOpenFailed)
    {
        SBAssert(1, "P:\\Robin Hood\\RHengine.cpp", 0x389,
            "STRENGSTENS UNTERSAGT : Unable to open mission file !");
        return false;
    }
    FUN_005e1d50(missionFile, 0x44555459, 2);
    CreateMasters();
    unsigned protoVersion;
    unsigned missionVersion;
    ((RHEngineMissionCalls *)this)->FUN_004c1ab0(missionFile, mission, background, &missionVersion);
    g_unk0x6c0a50.Initialize(mission, m_4ad0, 80.0f);
    FUN_005ede40(m_draw, "Loading background");
    g_unk0x6c0a50.m_status = 7;
    g_unk0x6c0a50.Refresh();
    InitializeBackgroundFromMapFile(background, m_4ad0);
    switch (m_4ad0)
    {
    case 2:
        m_shadowColor = m_draw->Unk(0x55, 0x4d, 0x5a);
        break;
    case 4:
        m_shadowColor = m_draw->Unk(0, 0, 0);
        break;
    default:
        m_shadowColor = m_draw->Unk(0x2d, 0x2d, 0x23);
        break;
    }
    typedef void (*Assert)(int, const char *, int, const char *, ...);
    while (*(unsigned *)((char *)&protoFile + 0xc) < *(unsigned *)((char *)&protoFile + 8))
    {
        switch (FUN_005e1d00(protoFile))
        {
        case 0x30303720:
            FUN_005ede40(m_draw, "Loading bond info from file");
            RHEngineLoadingStep(0xe, 1.0f);
            m_grid.FUN_004ed9b0(protoFile);
            break;
        case 0x20415a20:
            FUN_005ede40(m_draw, "Loading lifts from file");
            RHEngineLoadingStep(0x11, 1.0f);
            m_grid.InitializeLiftsFromProtoStream(protoFile);
            break;
        case 0x4441524b:
            RHEngineLoadingStep(0x10, 1.0f);
            ((RHEngineGridCalls *)&m_grid)->FUN_004ebab0(protoFile);
            break;
        case 0x46414345:
            FUN_005ede40(m_draw, "Loading mask and sector info from file");
            RHEngineLoadingStep(0xa, 1.0f);
            m_grid.InitializeMaskFromProtoStream(protoFile);
            break;
        case 0x4641524d:
            FUN_005ede40(m_draw, "Loading buildings from file");
            RHEngineLoadingStep(0x12, 1.0f);
            m_grid.InitializeBuildingsFromProtoStream(protoFile);
            break;
        case 0x464c494d:
            FUN_005ede40(m_draw, "Loading elements");
            RHEngineLoadingStep(9, 1.0f);
            ((RHEngineMissionCalls *)this)->FUN_004c3680(protoFile);
            break;
        case 0x4c4f5544:
            FUN_005ede40(m_draw, "Loading sound sources data from file");
            RHEngineLoadingStep(0xf, 1.0f);
            m_45e0->InitializeSoundSourcesFromProtoStream(protoFile, m_4ad0);
            break;
        case 0x53544154:
            FUN_005ede40(m_draw, "Loading motion info from file");
            RHEngineLoadingStep(0xb, 10.0f);
            FUN_004c3630(protoFile);
            break;
        case 0x53504f4b:
            FUN_005ede40(m_draw, "Loading misc info from file");
            RHEngineLoadingStep(0xd, 1.0f);
            FUN_004c38d0(protoFile, &protoVersion);
            if (missionVersion != protoVersion)
                SBAssert(0, "P:\\Robin Hood\\RHengine.cpp", 0x3bb,
                    "ACHTUNG : Proto-level and mission do not match (This may cause crashes) !");
            break;
        case 0x50505050:
            RHEngineLoadingStep(0x11, 1.0f);
            m_grid.InitializeJumpStuffFromProtoStream(protoFile);
            break;
        case 0x54455854:
            FUN_005ede40(m_draw, "Loading material from file");
            RHEngineLoadingStep(0x10, 1.0f);
            m_grid.FUN_004eb830(protoFile);
            break;
        case 0x574f4157:
            FUN_005ede40(m_draw, "Loading sight info from file");
            RHEngineLoadingStep(0xc, 1.0f);
            m_grid.InitializeSightObstaclesFromProtoStream(protoFile);
            break;
        case 0x5455504f:
            FUN_005ede40(m_draw, "Loading background patch");
            RHEngineLoadingStep(8, 1.0f);
            ((RHEngineMissionCalls *)this)->FUN_004c3930(protoFile, 1);
            break;
        case 0x42474e44:
            break;
        default:
        {
            FUN_005e2300(protoFile);
            Assert report = &SBAssert;
            report(0, "P:\\Robin Hood\\RHengine.cpp", 0x41d,
                // STRING: GAME 0x006af168
                "ACHTUNG : Unknown chunk skipped in proto-level file");
            break;
        }
        }
    }
    while (*(unsigned *)((char *)&missionFile + 0xc) < *(unsigned *)((char *)&missionFile + 8))
    {
        switch (FUN_005e1d00(missionFile))
        {
        case 0x43415645:
            FUN_005ede40(m_draw, "Loading building tenants");
            RHEngineLoadingStep(9, 1.0f);
            InitializeBuildingTenantsFromMissionStream(missionFile);
            break;
        case 0x424f595a:
            g_unk0x6c0a50.m_status = 9;
            g_unk0x6c0a50.Refresh();
            InitializeActorsFromMissionStream(missionFile, beamMes);
            break;
        case 0x47554c50:
            RHEngineLoadingStep(0x14, 1.0f);
            m_grid.InitializeScriptStuffFromMissionStream(missionFile);
            break;
        case 0x4849524e:
            RHEngineLoadingStep(0x1b, 1.0f);
            m_grid.InitializeTacticalInfosFromMissionStream(missionFile);
            break;
        case 0x5241494c:
            RHEngineLoadingStep(0x1b, 1.0f);
            m_hikingGuide.FUN_0051cd10(missionFile);
            break;
        case 0x54494e47:
            RHEngineLoadingStep(9, 1.0f);
            ((RHEngineMissionCalls *)this)->FUN_004c1ee0(missionFile);
            break;
        case 0x534b524f:
            ((RHEngineMissionCalls *)this)->FUN_004c20a0(missionFile);
            break;
        case 0x504f5546:
        case 0x5455504f:
            FUN_005ede40(m_draw, "Loading background patch");
            RHEngineLoadingStep(8, 1.0f);
            ((RHEngineMissionCalls *)this)->FUN_004c3930(missionFile, 0);
            break;
        case 0x5a4f5247:
            RHEngineLoadingStep(0x1c, 1.0f);
            ((RHEngineMissionCalls *)this)->FUN_004c2830(missionFile);
            break;
        default:
        {
            FUN_005e2300(missionFile);
            Assert report = &SBAssert;
            report(0, "P:\\Robin Hood\\RHengine.cpp", 0x459,
                // STRING: GAME 0x006af0e0
                "ACHTUNG : Unknown chunk skipped in mission file");
            break;
        }
        }
    }
    FUN_005e20c0(missionFile);
    FUN_005e20c0(protoFile);
    m_grid.Finalize();
    FUN_004c2720(beamMes);
    ((RHUnk00556470 *)m_pathFinder)->FUN_00556470();
    if (g_unk0x6c0691)
    {
        if (MissingMissionScript(*(RHUnkSectorScript *)this, "StartUp"))
            SBAssert(1, "P:\\Robin Hood\\RHengine.cpp", 0x471,
                "AUF WIEDERSEHEN : Structural error in RHD, a Level is missing its startup script.");
    }
    unsigned short actors = (unsigned short)m_actors.size();
    for (unsigned short index = 0; index < actors; ++index)
    {
        RHElementActor *actor = m_actors[index];
        char *position = *(char **)((char *)actor + 0x50);
        unsigned short layer = *(unsigned short *)(position + 0xde);
        if (layer > *(unsigned short *)((char *)this + 0x3fb8))
            SBAssert(1, "P:\\Robin Hood\\RHengine.cpp", 0x481,
                "AUF WIEDERSEHEN : Character at (%f,%f) lying on wrong layer (%d) !",
                (double)*(float *)(position + 0x24), (double)*(float *)(position + 0x28), layer);
        else
        {
            const SBGeoBoundingBox2D &box = ((RHPositionInterface *)(position + 4))->GetMoveBoxMap();
            if (m_grid.FUN_004f5750(const_cast<SBGeoBoundingBox2D &>(box), layer))
                continue;
            position = *(char **)((char *)actor + 0x50);
            SBAssert(0, "P:\\Robin Hood\\RHengine.cpp", 0x485,
                "VERBOTEN : Character at (%f,%f) lying in an obstacle !",
                (double)*(float *)(position + 0x24), (double)*(float *)(position + 0x28));
        }
    }
    for (unsigned short element = 0; element < (int)m_elements.size(); ++element)
    {
        RHElement *value = m_elements[element];
        RHBonusInfo *info = *(RHBonusInfo **)((char *)value + 0x50);
        info->m_4.FUN_0055f290();
        (*(RHBonusInfo **)((char *)value + 0x50))->FUN_005bd560(0, true);
        ((RHUnk00462a90 *)value)->FUN_00462a90(
            ((RHUnk0055dbb0 *)g_unk0x006c0e48)->FUN_0055dbb0() + 0x50);
    }
    for (unsigned short refresh = 0; refresh < (int)m_elements.size(); ++refresh)
    {
        RHElement **elements = m_elements.First();
        char *settings = ((RHUnk0055dbb0 *)g_unk0x006c0e48)->FUN_0055dbb0() + 0x50;
        ((RHUnk00462a90 *)elements[refresh])->FUN_00462a90(settings);
    }
    {
        float screenHeight = *(float *)(((RHUnk0055dbb0 *)g_unk0x006c0e48)->FUN_0055dbb0() + 0x58);
        float screenWidth = *(float *)(((RHUnk0055dbb0 *)g_unk0x006c0e48)->FUN_0055dbb0() + 0x54);
        m_shadow->FUN_0058c590(
            *(bool *)(((RHUnk0055dbb0 *)g_unk0x006c0e48)->FUN_0055dbb0() + 0x52),
            (unsigned short)(long)screenWidth, (unsigned short)(long)screenHeight);
    }
    view = m_viewSize.Unk005fc190(SBGeoVector2D(0.0f, -80.0f));
    *(unsigned *)((char *)this + 0x48d4) = m_elements.size();
    if (g_unk0x006c069b == 1)
    {
        ((RHUnk005055b0 *)m_frameHolder)->FUN_00505520(1);
        ((RHUnk005055b0 *)m_frameHolder)->FUN_00505520(2);
    }
    else
    {
        switch (m_4ad0)
        {
        case 2:
            ((RHUnk005055b0 *)m_frameHolder)->FUN_00505520(1);
            ((RHUnk005055b0 *)m_frameHolder)->FUN_005052c0();
            m_frameHolder->SetBlitOpacity(10);
            m_frameHolder->SetValue4a(40);
            break;
        default:
            ((RHUnk005055b0 *)m_frameHolder)->FUN_00505520(1);
            ((RHUnk005055b0 *)m_frameHolder)->FUN_00505520(2);
            goto standardRange;
        case 4:
            ((RHUnk005055b0 *)m_frameHolder)->FUN_00505520(2);
            ((RHUnk005055b0 *)m_frameHolder)->FUN_00505640();
        standardRange:
            m_frameHolder->SetBlitOpacity(40);
            m_frameHolder->SetValue4a(60);
        }
        ((RHUnk005055b0 *)m_frameHolder)->FUN_005055b0();
    }
    g_unk0x6c0a50.m_elapsed = 80.0f;
    g_unk0x6c0a50.Refresh();
    ((RHUnk00523620 *)&g_unk0x6c0a50)->FUN_00523620();
    RHElementActorPC *selected = 0;
    for (unsigned short pc = 0; pc < (int)m_pcs.size(); ++pc)
    {
        RHElementActorPC *candidate = m_pcs.First()[pc];
        if (candidate->m_4e8 && (!selected ||
            *(unsigned short *)((char *)selected->m_5fc + 0x8c) <
                *(unsigned short *)((char *)candidate->m_5fc + 0x8c)))
            selected = candidate;
    }
    if (selected)
    {
        FUN_004c8120(selected);
        m_0068->RHUnk005460c0(RHUnk00549250(0xd, selected));
    }
    return true;
}

// FUNCTION: GAME 0x004c1be0
void RHEngine::InitializeActorsFromMissionStream(SBFile &file, std::vector<RHbeamMe> &beamMes)
{
    FUN_005e1d50(file, 0x424f595a, 3);
    unsigned short count;
    file.Access(&count, 2);
    for (unsigned short i = 0; i < count; ++i)
    {
        g_unk0x6c0a50.m_status = 9;
        g_unk0x6c0a50.m_elapsed += 20.0f / (int)count;
        g_unk0x6c0a50.Refresh();
        switch (FUN_005e1d00(file))
        {
        case 0x4f494c45:
            InitializeCiviliansFromMissionStream(file);
            break;
        case 0x424f5247:
            InitializeSoldiersFromMissionStream(file);
            break;
        case 0x424f4f4d:
            FUN_004c2150(file);
            break;
        case 0x53434f54:
            InitializeBeamMeFromMissionStream(file, beamMes);
            break;
        case 0x544f544f:
            FUN_004e35f0(file);
            break;
        case 0x4d454f57:
            {
                FUN_005e2300(file);
                typedef void (*Assert)(int, const char *, int, const char *, ...);
                Assert report = &SBAssert;
                report(0, "P:\\Robin Hood\\RHengine.cpp", 0x544,
                    // STRING: GAME 0x006af3b0
                    "ACHTUNG : Unimplemented chunk skipped");
            }
            break;
        default:
            SBAssert(1, "P:\\Robin Hood\\RHengine.cpp", 0x548,
                // STRING: GAME 0x006af390
                "Unknow sub chunk in actor chunk");
            break;
        }
    }
    FUN_005e20c0(file);
}

// FUNCTION: GAME 0x004c1ab0
void RHEngineMissionCalls::FUN_004c1ab0(SBFile &file, RHMission *mission,
    std::string &background, unsigned *version)
{
    FUN_005e1d50(file, 0x464f4f54, 4);
    file.Access(version, 4);
    unsigned &type = *(unsigned *)((char *)this + 0x4ad0);
    file.Access(&type, 4);
    switch (type)
    {
    case 1:
    case 8:
    case 16:
    case 32:
    case 64:
    case 128:
        *(unsigned short *)((char *)this + 0x4cc0) = 400;
        break;
    case 2:
    case 4:
        *(unsigned short *)((char *)this + 0x4cc0) = 300;
        break;
    }
    FUN_005e0c90(file, background);
    unsigned value;
    file.Access(&value, 4);
    ((RHEngine *)this)->LoadDynRes(**(unsigned **)mission);
    FUN_005e20c0(file);
}

// FUNCTION: GAME 0x004c1d20
void RHEngine::InitializeCiviliansFromMissionStream(SBFile &file)
{
    FUN_005e1d50(file, 0x4f494c45, 3);
    unsigned short count;
    file.Access(&count, 2);
    for (unsigned short i = 0; i < count; ++i)
    {
        RHElementActorCivilian *actor = new RHElementActorCivilian;
        actor->InitializeFromMissionStream(file);
        *(unsigned *)((char *)this + 0x4a68) += actor->m_4f0;
        AddElement(actor, true, true);
    }
    FUN_005e20c0(file);
}

// FUNCTION: GAME 0x004c1df0
void RHEngine::InitializeSoldiersFromMissionStream(SBFile &file)
{
    FUN_005e1d50(file, 0x424f5247, 4);
    unsigned short count;
    file.Access(&count, 2);
    for (unsigned short i = 0; i < count; ++i)
    {
        RHElementActorSoldier *actor = new RHElementActorSoldier;
        actor->InitializeFromMissionStream(file);
        AddElement(actor, true, true);
        *(unsigned *)((char *)this + 0x4a68) += actor->m_4f0;
        if (actor->DetectionCamp() == 1)
            ++*(unsigned *)((char *)this + 0x4a70);
    }
    FUN_005e20c0(file);
}

// FUNCTION: GAME 0x004c1f90
void RHEngine::InitializeBuildingTenantsFromMissionStream(SBFile &file)
{
    void *buildings = (char *)g_unk0x6c0a9c + 0x40c0;
    FUN_005e1d50(file, 0x43415645, 3);
    unsigned short count;
    file.Access(&count, 2);
    for (unsigned short i = 0; i < count; ++i)
    {
        void *building = (*(void ***)((char *)buildings + 4))[i];
        unsigned short tenants;
        file.Access(&tenants, 2);
        for (unsigned short j = 0; j < tenants; ++j)
        {
            unsigned short index;
            file.Access(&index, 2);
            void *actor = m_elements[index];
            if ((*(unsigned *)((char *)actor + 4) & 7) == 4)
                ((RHEngineBuildingCalls *)building)->FUN_0057e680(actor);
            else
                SBAssert(0, "P:\\Robin Hood\\RHengine.cpp", 0x5d9,
                    // STRING: GAME 0x006af3d8
                    "VERBOTEN : A building occupant is not a human !");
        }
        char flag;
        file.Access(&flag, 1);
        *((char *)building + 0x118) = flag;
    }
    FUN_005e20c0(file);
}

// FUNCTION: GAME 0x004c20a0
void RHEngineMissionCalls::FUN_004c20a0(SBFile &file)
{
    FUN_005e1d50(file, 0x534b524f, 4);
    unsigned short count;
    file.Access(&count, 2);
    for (unsigned short i = 0; i < count; ++i)
    {
        RHElementScroll *actor = new RHElementScroll;
        actor->InitializeFromMissionStream(file);
        ((RHEngine *)this)->AddElement(actor, true, true);
    }
    FUN_005e20c0(file);
}

// FUNCTION: GAME 0x004c2150
void RHEngine::FUN_004c2150(SBFile &file)
{
    FUN_005e1d50(file, 0x424f4f4d, 5);
    unsigned short count;
    file.Access(&count, 2);
    for (unsigned short i = 0; i < count; ++i)
    {
        RHElementTarget *actor = new RHElementTarget;
        actor->InitializeFromMissionStream(file);
        AddElement(actor, true, true);
    }
    FUN_005e20c0(file);
}

#include "RHSectorCore.h"

static __forceinline RHSector *BeamSector(RHFastFindGrid &grid, unsigned short sector)
{
    return sector == 0xffff ? grid.m_4184 : grid.m_sectors[sector];
}

// FUNCTION: GAME 0x004c2200
void RHEngine::InitializeBeamMeFromMissionStream(SBFile &file, std::vector<RHbeamMe> &beamMes)
{
    unsigned index = 0;
    RHbeamMe beamMe;
    RHMissionProtoName unused;
    FUN_005e1d50(file, 0x53434f54, 4);
    unsigned short count;
    file.Access(&count, 2);
    for (unsigned short i = 0; i < count; ++i)
    {
        short x, y;
        file.Access(&x, 2);
        file.Access(&y, 2);
        beamMe.m_point.Set((float)x, (float)y);
        unsigned type, actor, value;
        file.Access(&type, 4);
        beamMe.m_10 = (unsigned short)type;
        file.Access(&actor, 4);
        beamMe.m_1c = actor;
        file.Access(&beamMe.m_c, 2);
        file.Access(&beamMe.m_a, 2);
        file.Access(&beamMe.m_8, 2);
        if (beamMe.m_8 > m_grid.LayerCount())
            SBAssert(1, "P:\\Robin Hood\\RHengine.cpp", 0x654,
                // STRING: GAME 0x006af44c
                "AUF WIEDERSEHEN : Beam-me at (%f,%f) lying on wrong layer (%d) !",
                beamMe.m_point.m_x, beamMe.m_point.m_y, beamMe.m_8);
        if (!(BeamSector(m_grid, beamMe.m_a)->SectorFlag() & 1) ||
            !(BeamSector(m_grid, beamMe.m_a)->BaseFlag() & 1))
            SBAssert(1, "P:\\Robin Hood\\RHengine.cpp", 0x659,
                // STRING: GAME 0x006af408
                "AUF WIEDERSEHEN : Beam-me at (%f,%f) lying on wrong sector (%d) !",
                beamMe.m_point.m_x, beamMe.m_point.m_y, beamMe.m_a);
        file.Access(&value, 4);
        beamMe.m_e = (char)(value < 9 ? value : m_grid.DefaultMaterial());
        unsigned char flag;
        RHEngineBeamFlags &flags = *(RHEngineBeamFlags *)&beamMe.m_14;
        file.Access(&flag, 1);
        flags.m_0 = flag;
        file.Access(&flag, 1);
        flags.m_1 = flag;
        file.Access(&flag, 1);
        flags.m_2 = flag;
        file.Access(&flag, 1);
        flags.m_3 = flag;
        file.Access(&flag, 1);
        flags.m_4 = flag;
        file.Access(&flag, 1);
        flags.m_5 = flag;
        file.Access(&flag, 1);
        flags.m_6 = flag;
        file.Access(&flag, 1);
        flags.m_7 = flag;
        file.Access(&flag, 1);
        flags.m_8 = flag;
        file.Access(&flag, 1);
        flags.m_9 = flag;
        beamMe.m_12 = (unsigned short)index++;
        unsigned char hasText;
        file.Access(&hasText, 1);
        if (hasText)
            FUN_005e0c90(file, beamMe.m_text);
        else
        {
            beamMe.m_text.assign("");
        }
        unsigned char required;
        file.Access(&required, 1);
        beamMe.m_required = required;
        beamMes.push_back(beamMe);
    }
    FUN_005e20c0(file);
    *(unsigned *)((char *)this + 0x4a4c) = beamMes.size();
}

#include "RHCampaignCore.h"

// FUNCTION: GAME 0x004c2720
void RHEngine::FUN_004c2720(std::vector<RHbeamMe> &beamMes)
{
    *(int *)((char *)this + 0x4a44) = g_unk0x6c0f30.First() == 0 ? 0 : g_unk0x6c0f30.Last() - g_unk0x6c0f30.First();
    *(unsigned *)((char *)this + 0x4a48) = g_unk0x006c081c;
    ((RHCampaign *)g_unk0x6c07fc)->FUN_00450c10(m_elements, beamMes);
    int index = *(int *)((char *)this + 0x4a44) + m_mobiles.size();
    for (; index < (int)m_elements.VolatileSize(); ++index)
        AddElement(m_elements[index], false, false);
    unsigned count = m_pcs.size();
    for (unsigned slot = 0; slot < *(unsigned *)((char *)this + 0x4a4c); ++slot)
    {
        unsigned pc = 0;
        for (; pc < count; ++pc)
        {
            void *actor = m_pcs[pc];
            if (*(unsigned short *)((char *)actor + 0x4ea) == slot)
            {
                FUN_00570850(actor);
                break;
            }
        }
        if (pc == count)
            FUN_00570850(0);
    }
}

// FUNCTION: GAME 0x004c2830
void RHEngineMissionCalls::FUN_004c2830(SBFile &file)
{
    FUN_005e1d50(file, 0x5a4f5247, 2);
    unsigned short count;
    file.Access(&count, 2);
    while (count)
    {
        RHElementBonus *actor = RHElementBonus::CreateBonusFromMissionStream(file);
        ((RHEngine *)this)->AddElement((RHElement *)actor, true, true);
        if (*(unsigned *)((char *)actor + 0xb0) == 0x17)
            *(unsigned *)((char *)this + 0x4a64) += *(unsigned short *)((char *)actor + 0xae);
        --count;
    }
    FUN_005e20c0(file);
}

// FUNCTION: GAME 0x004c28c0
void RHEngine::InitializeBackgroundFromMapFile(const std::string &name, unsigned long)
{
    std::string mapPath, minimapPath, ambiance;
    SBPictureSixteen minimap, map;
    RHUnk005f4fc0 file;
    switch (m_4ad0)
    {
    case 1:
        // STRING: GAME 0x006af5a0
        ambiance = "\\Day\\";
        break;
    case 2:
        // STRING: GAME 0x006af598
        ambiance = "\\Fog\\";
        break;
    case 4:
        // STRING: GAME 0x006af590
        ambiance = "\\Night\\";
        break;
    case 8:
        // STRING: GAME 0x006af584
        ambiance = "\\Attack\\";
        break;
    case 16:
        // STRING: GAME 0x006af578
        ambiance = "\\Custom1\\";
        break;
    case 32:
        // STRING: GAME 0x006af56c
        ambiance = "\\Custom2\\";
        break;
    case 64:
        // STRING: GAME 0x006af560
        ambiance = "\\Custom3\\";
        break;
    case 128:
        // STRING: GAME 0x006af554
        ambiance = "\\Custom4\\";
        break;
    }
    {
        // STRING: GAME 0x006af54c
        const std::string extension(".map");
        mapPath = std::string((g_unk0x006c0580.m_70 + ambiance + name + extension).c_str());
    }
    if (!FUN_005f6400(mapPath))
    {
        mapPath = std::string((g_unk0x006c0580.m_70 + "\\Day\\" + name + std::string(".map")).c_str());
        if (!FUN_005f6400(mapPath))
        {
            mapPath = std::string((g_unk0x006c0580.m_70 + "\\" + name + std::string(".map")).c_str());
            if (!FUN_005f6400(mapPath))
                SBAssert(1, "P:\\Robin Hood\\RHengine.cpp", 0x73d,
                    // STRING: GAME 0x006af4f4
                    "STRENG VERBOTEN : Unable to find map file %s in directory %s (ambiance %s), file error",
                    name.c_str(), g_unk0x006c0580.m_70.c_str(), ambiance.c_str());
        }
    }
    map.LoadFromFile(mapPath);
    RHEngineLoadingStep(7, 10.0f);
    m_mapSize.Set((float)map.GetWidth(), (float)map.GetHeight());
    m_48c4 = reinterpret_cast<void *>(m_draw->Unk005e4ed0((int)m_mapSize.GetX(), (int)m_mapSize.GetY(), 0, false));
    extern float g_unk0x00677680;
    ((RHEngineBackgroundCalls *)&m_grid)->FUN_004e7fa0(
        (int)(m_mapSize.GetX() * g_unk0x00677680), (int)(m_mapSize.GetY() * g_unk0x00677680));
    if (m_draw->m_depth == 16)
        map.Unk00611e10(3, 0);
    else
        map.Unk00611e10(2, 0);
    map.Unk00613530(m_draw, reinterpret_cast<unsigned long>(m_48c4));
    RHEngineLoadingStep(7, 5.0f);
    // STRING: GAME 0x006af4ec
    minimapPath = std::string((g_unk0x006c0580.m_70 + ambiance + name + std::string(".min")).c_str());
    if (!FUN_005f6400(minimapPath))
    {
        mapPath = std::string((g_unk0x006c0580.m_70 + "\\Day\\" + name + std::string(".min")).c_str());
        if (!FUN_005f6400(minimapPath))
        {
            mapPath = std::string((g_unk0x006c0580.m_70 + "\\" + name + std::string(".min")).c_str());
            if (!FUN_005f6400(minimapPath))
                SBAssert(1, "P:\\Robin Hood\\RHengine.cpp", 0x76b,
                    // STRING: GAME 0x006af490
                    "STRENG VERBOTEN : Unable to find mini-map file %s in directory %s (ambiance %s), file error",
                    name.c_str(), g_unk0x006c0580.m_70.c_str(), ambiance.c_str());
        }
    }
    minimap.LoadFromFile(minimapPath);
    m_48c8 = m_draw->Unk005e4ed0(minimap.GetWidth(), minimap.GetHeight(), 0, false);
    minimap.Unk00613530(m_draw, m_48c8);
    RHEngineLoadingStep(7, 5.0f);
}

// FUNCTION: GAME 0x004c3630
void RHEngine::FUN_004c3630(SBFile &file)
{
    FUN_005e1d50(file, 0x53544154, 2);
    m_grid.InitializeMotionObstaclesFromProtoStream(file, m_pathFinder);
    m_pathFinder->InitializeGraphFromProtoStream(file);
    FUN_005e20c0(file);
}

// FUNCTION: GAME 0x004c3680
void RHEngineMissionCalls::FUN_004c3680(SBFile &file)
{
    FUN_005e1d50(file, 0x464c494d, 2);
    unsigned short count;
    file.Access(&count, 2);
    for (unsigned short i = 0; i < count; ++i)
    {
        RHElementFX *actor = new RHElementFX(1);
        actor->InitializeFromProtoStream(file);
        *(unsigned short *)((char *)actor + 0x10) = 0x1001;
        ((RHEngine *)this)->AddElement((RHElement *)actor, true, true);
    }
    FUN_005e20c0(file);
}

// FUNCTION: GAME 0x004c38d0
void RHEngine::FUN_004c38d0(SBFile &file, unsigned *value)
{
    FUN_005e1d50(file, 0x53504f4b, 3);
    file.Access(value, 4);
    file.Access((char *)this + 0x4aa8, 1);
    unsigned scalar;
    file.Access(&scalar, 4);
    *(unsigned *)((char *)this + 0x42a4) = scalar;
    FUN_005e20c0(file);
}

// FUNCTION: GAME 0x004c3930
void RHEngineMissionCalls::FUN_004c3930(SBFile &file, int protoLevel)
{
    FUN_005e1d50(file, (char)protoLevel ? 0x5455504f : 0x504f5546, 3);
    unsigned short count;
    file.Access(&count, 2);
    for (unsigned short i = 0; i < count; ++i)
    {
        RHPatch *value = new RHPatch;
        RHFastFindGrid *grid = (RHFastFindGrid *)((char *)this + 0x11c);
        value->FUN_0054eea0(file, grid);
        ((RHFastFindGrid *)grid)->FUN_004efd10(value,
            *(unsigned short *)((char *)value + 0x13c), true);
        ((RHEngine *)this)->AddElement(
            *(RHElement **)((char *)value + 0x18), true, true);
    }
    FUN_005e20c0(file);
}

// FUNCTION: GAME 0x004c3a10
bool RHEngine::SerializeElementPointer(SBFile &file, RHElement *&element)
{
    RHENGINE_POINTER_BODY((*(void **)&element))
}

// FUNCTION: GAME 0x004c3af0
bool RHEngine::FUN_004c3af0(SBFile &file, void *&value)
{
    RHENGINE_POINTER_BODY(value)
}

// FUNCTION: GAME 0x004c3bd0
bool RHEngine::FUN_004c3bd0(SBFile &file, void *&value)
{
    RHENGINE_POINTER_BODY(value)
}

// FUNCTION: GAME 0x004c3cb0
bool RHReconnaissanceEngine::Unk004c3cb0(SBFile &file, void *&value)
{
    RHENGINE_POINTER_BODY(value)
}

// FUNCTION: GAME 0x004c3d90
bool RHEngine::FUN_004c3d90(SBFile &file, void *&value)
{
    RHENGINE_POINTER_BODY(value)
}

// FUNCTION: GAME 0x004c3e70
bool RHEngine::SerializeNestedB(SBFile &file, void *storage)
{
    RHENGINE_POINTER_BODY((*(void **)storage))
}

// FUNCTION: GAME 0x004c3f50
bool RHEngine::FUN_004c3f50(SBFile &file, void *&value)
{
    RHENGINE_POINTER_BODY(value)
}

// FUNCTION: GAME 0x004c4030
bool RHEngine::FUN_004c4030(SBFile &file, void *&value)
{
    RHENGINE_POINTER_BODY(value)
}

// FUNCTION: GAME 0x004c4110
bool RHEngine::FUN_004c4110(SBFile &file, RHElementObject *&value)
{
    int index;
    if (file.m_bLoading == 1)
    {
        if (file.Access(&index, 4) < 0)
        {
            SBString *error = file.GetError();
            SBAssert(0, "P:\\Robin Hood\\RHengine.cpp", 0x8c6,
                "Serialize failed reason is %s", error->m_chars ? error->m_chars : "");
            return false;
        }
        if (index == -1)
        {
            value = 0;
            return true;
        }
        value = static_cast<RHElementObject *>(FUN_004622e0(index, &g_pEngine->m_elements));
        return true;
    }
    else
    {
        if (!value)
            index = -1;
        else
            index = value->m_0c;
        if (file.Access(&index, 4) < 0)
        {
            SBString *error = file.GetError();
            SBAssert(0, "P:\\Robin Hood\\RHengine.cpp", 0x8dc,
                "Serialize failed reason is %s", error->m_chars ? error->m_chars : "");
            return false;
        }
        return true;
    }
}

// FUNCTION: GAME 0x004c41f0
bool RHEngine::FUN_004c41f0(SBFile &file, void *&value)
{
    RHENGINE_POINTER_BODY(value)
}

// FUNCTION: GAME 0x004c42d0
bool RHEngine::FUN_004c42d0(SBFile &file, void *&value)
{
    RHENGINE_POINTER_BODY(value)
}

// FUNCTION: GAME 0x004c43b0
bool RHEngine::FUN_004c43b0(SBFile &file, void *&value)
{
    RHENGINE_POINTER_BODY(value)
}

// FUNCTION: GAME 0x004c4490
bool RHEngine::FUN_004c4490(SBFile &file, void *&value)
{
    RHENGINE_POINTER_BODY(value)
}

#undef RHENGINE_POINTER_BODY

#include "RHCampaignValueCalls.h"
#include "RHGame.h"
#include "RHProfileFileCore.h"
#include "RHArtificialIntelligenceCore.h"

class RHUnk0048a970;
extern RHUnk0048a970 *g_unk0x6c0b3c;

#include "RHEngineSerializationCalls.h"

extern unsigned long g_unk0x006c0bcc;
extern RHMinimap *g_unk0x6c0c50;

void FUN_005a5cd0();

struct RHUnk004e4660Entry
{
    unsigned short frames;
    SBGeoPoint2D position;
};

DECOMP_SIZE_ASSERT(RHUnk004e4660Entry, 0x0c)
DECOMP_STATIC_ASSERT(offsetof(RHUnk004e4660Entry, position) == 4)

class RHEngineSerializedElement
{
public:
    virtual ~RHEngineSerializedElement();
    virtual void Unk04();
    virtual void Unk08();
    virtual void Unk0c();
    virtual void Unk10();
    virtual void Unk14();
    virtual void Unk18();
    virtual void Unk1c();
    virtual void Unk20();
    virtual void Unk24();
    virtual void Unk28();
    virtual void Unk2c();
    virtual void Unk30();
    virtual void Unk34();
    virtual void Unk38();
    virtual void Unk3c();
    virtual bool Serialize(SBFile &file);
};

// GLOBAL: GAME 0x006c0a86
char g_unk0x006c0a86 = 0;

#define RHENGINE_ACCESS(storage, size, line) \
    if (file.Access(storage, size) < 0) \
    { \
        SBString *error = file.GetError(); \
        SBAssert(0, "P:\\Robin Hood\\RHengine.cpp", line, \
            "Serialize failed reason is %s", error->m_chars ? error->m_chars : ""); \
        return false; \
    }

template<int line>
static __forceinline bool RHSerializeFailedRequest(SBFile &file, RHpathRequest &request)
{
    RHENGINE_ACCESS(&request.m_28, 4, line)
    RHENGINE_ACCESS(&request.m_2c, 1, line + 1)
    RHENGINE_ACCESS(&request.m_34, 1, line + 2)
    RHENGINE_ACCESS(&request.m_30, 4, line + 3)
    RHENGINE_ACCESS(&request.m_2d, 1, line + 4)
    RHENGINE_ACCESS(&request.m_4, 2, line + 5)
    RHENGINE_ACCESS(&request.m_24, 2, line + 6)
    RHENGINE_ACCESS(&request.m_0, 2, line + 7)
    RHENGINE_ACCESS(&request.m_2, 2, line + 8)
    RHENGINE_ACCESS(&request.m_failedFrame, 4, line + 9)
    request.m_10.Serialize(file);
    request.m_8.Serialize(file);
    g_pEngine->FUN_004c3af0(file, request.m_1c);
    g_pEngine->SerializeElementPointer(file, request.m_20);
    RHSequenceManager::Instance()->PreSerializePointer(file,
        reinterpret_cast<RHSequenceElement **>(&request.m_18), false);
    return true;
}

// FUNCTION: GAME 0x004c3740
void RHEngine::FUN_004c3740()
{
    RHUnk00546050();
    ((RHFastFindGrid *)g_unk0x6c0a9c)->FUN_004fc660();
    if (g_unk0x6c0691 == 1)
    {
        ((RHUnkEngineScriptRef *)((char *)this + 0x64))->FUN_00404080(0);
        FUN_004ba000();
    }
    RHUnk00546050()->RHUnk005460c0(RHUnk5490f0(0x21));
    FUN_004e36d0();
    FUN_004d1f50();
    FUN_00413e40();
    ((RHSound *)*(void **)((char *)this + 0x45e0))->FUN_005a8650(
        ((SBGeoPoint2D *)((char *)this + 0x4738))->Unk005fc190(
            FUN_005fc580(
                ((SBGeoPoint2D *)((char *)this + 0x4728))->Unk005fc190(SBGeoVector2D(0.0f, -80.0f)),
                0.5f).FUN_005fc5d0(*(float *)((char *)this + 0x475c))),
        *(float *)((char *)this + 0x475c));
}

// Parked: 39.37%; partial scalar and element serialization.
// STUB: GAME 0x004c4570
bool RHEngine::FUN_004c4570(SBFile &file)
{
    char *engine = (char *)this;
    g_unk0x006c0a86 = 0;
    if (file.m_version >= 13)
    {
        RHENGINE_ACCESS(engine + 0x4d98, 4, 0x9bf)
    }
    if (file.m_version >= 12)
    {
        RHENGINE_ACCESS(engine + 0x4d85, 1, 0x9c4)
    }
    else
        engine[0x4d85] = 1;
    if (file.m_version == 2 || file.m_version >= 11)
    {
        RHENGINE_ACCESS(engine + 0x4d84, 1, 0x9cd)
    }
    if (!file.m_bLoading)
        ((RHEngineSerializationCalls *)(engine + 0x43f8))->FUN_0058a430();
    else
        m_49f8.Clear();
    if (m_scroll.m_11 == true || m_scroll.m_10 == true)
    {
        if (m_4768)
        {
            if (m_scroll.m_10 == true)
            {
                m_draw->FUN_005e5160(m_scroll.m_zoomSurfaces[0]);
                m_scroll.m_zoomSurfaces[0] = 0;
            }
            else
            {
                m_draw->FUN_005e6440(m_scroll.m_zoomSurfaces[1], 0, 0, 0, 0);
                m_draw->FUN_005e5160(m_scroll.m_zoomSurfaces[1]);
                m_scroll.m_zoomSurfaces[1] = 0;
            }
            m_48d0 = false;
        }
        m_scroll.m_10 = false;
        m_scroll.m_11 = false;
        m_48c0 = 5;
        m_4768 = false;
        m_lastViewOrigin = m_viewOrigin;
        m_4760 = m_475c;
    }
    ((SBGeoPoint2D *)(engine + 0x4738))->Serialize(file);
    RHENGINE_ACCESS(engine + 0x475c, 4, 0x9fb)
    ((SBGeoPoint2D *)(engine + 0x4748))->Serialize(file);
    RHENGINE_ACCESS(engine + 0x4758, 2, 0x9fe)
    RHENGINE_ACCESS(engine + 0x45b0, 4, 0x9ff)
    RHENGINE_ACCESS(engine + 0x45b4, 2, 0xa00)
    RHENGINE_ACCESS(engine + 0x4764, 4, 0xa01)
    RHENGINE_ACCESS(engine + 0x4760, 4, 0xa02)
    RHENGINE_ACCESS(engine + 0x4780, 0x140, 0xa04)
    m_scroll.m_10 = m_scroll.m_11 = false;
    m_scroll.m_12 = m_scroll.m_13 = false;
    if (file.m_bLoading == true)
        m_scroll.m_zoomSurfaces[0] = m_scroll.m_zoomSurfaces[1] = 0;
    RHENGINE_ACCESS(engine + 0x4a94, 4, 0xa14)
    RHENGINE_ACCESS(&g_unk0x006c081c, 4, 0xa15)
    RHENGINE_ACCESS(&g_unk0x006c0bcc, 4, 0xa16)
    RHENGINE_ACCESS(engine + 0xd0, 1, 0xa19)
    RHENGINE_ACCESS(engine + 0x4a50, 1, 0xa1c)
    RHENGINE_ACCESS(engine + 0x4a51, 1, 0xa1d)
    if (file.m_bLoading)
    {
        engine[0x4a52] = 0;
        engine[0x4a53] = 0;
        engine[0x4a54] = 0;
    }
    RHENGINE_ACCESS(engine + 0x4750, 8, 0xa26)
    RHENGINE_ACCESS(engine + 0x4719, 1, 0xa29)
    FUN_005e0c90(file, *(std::string *)(engine + 0xb4));
    m_shortBriefings.Serialize(file);
    m_45e0->Serialize(file);
    m_0068->Serialize(file);
    reinterpret_cast<RHGame *>(g_unk0x6c0b3c)->Serialize(file);
    FUN_004c6040(file);
    m_grid.Serialize(file);
    if (file.m_version >= 42)
    {
        if (file.m_bLoading)
            m_4a1c.RemoveAll();
        m_0068->SerializeLockUser(file);
    }
    if (!m_hikingGuide.FUN_0051d020(file))
        SBAssert(1, "P:\\Robin Hood\\RHengine.cpp", 0xa4a,
            "Serialization of pathes failed!");
    m_projectilePreview->Serialize(file);
    SerializeNestedB(file, &m_471c);
    FUN_004c3af0(file, reinterpret_cast<void *&>(m_4720));
    if (!file.m_bLoading)
    {
        unsigned short requests = m_failedPathRequests.size();
        RHENGINE_ACCESS(&requests, 2, 0xa57)
        for (unsigned short i = 0; i < requests; ++i)
        {
            m_failedPathRequests.GoTo(i);
            if (!RHSerializeFailedRequest<0xa5d>(file, **m_failedPathRequests.m_current))
                return false;
        }
    }
    else
    {
        m_failedPathRequests.RemoveAll();
        unsigned short requests;
        RHENGINE_ACCESS(&requests, 2, 0xa78)
        for (unsigned short i = 0; i < requests; ++i)
        {
            RHpathRequest *request = new RHpathRequest;
            if (!RHSerializeFailedRequest<0xa7d>(file, *request))
            {
                delete request;
                return false;
            }
            m_failedPathRequests.InsertLastWithConstruct(request);
        }
    }
    g_unk0x6c0c50->Serialize(file);
    unsigned count;
    RHElement *element;
    if (!file.m_bLoading)
    {
        count = m_49f8.m_count;
        RHENGINE_ACCESS(&count, 4, 0xa99)
        for (unsigned i = 0; i < count; ++i)
        {
            m_49f8.Unk005c8e40(i);
            element = reinterpret_cast<RHElement *>(m_49f8.CurrentValue());
            SerializeElementPointer(file, element);
        }
    }
    else
    {
        m_49f8.Clear();
        RHENGINE_ACCESS(&count, 4, 0xaa5)
        for (unsigned i = 0; i < count; ++i)
        {
            SerializeElementPointer(file, element);
            RHElementActor *actor = reinterpret_cast<RHElementActor *>(element);
            if (m_49f8.Unk004b8f80(actor, true) == -1)
            {
                m_49f8.insert(m_49f8.InlineEnd(), actor);
                m_49f8.m_valid = true;
            }
        }
    }
    if (!file.m_bLoading)
    {
        count = m_4a1c.size();
        RHENGINE_ACCESS(&count, 4, 0xab2)
        for (unsigned i = 0; i < count; ++i)
        {
            reinterpret_cast<RHSectorActorList *>(&m_4a1c)->Unk005c8e40(i);
            element = *m_4a1c.m_current;
            SerializeElementPointer(file, element);
        }
    }
    else
    {
        m_4a1c.RemoveAll();
        RHENGINE_ACCESS(&count, 4, 0xabd)
        for (unsigned i = 0; i < count; ++i)
        {
            SerializeElementPointer(file, element);
            if (m_4a1c.FindForward(element) == -1)
                m_4a1c.InsertLastWithConstruct(element);
        }
    }
    FUN_004c3af0(file, reinterpret_cast<void *&>(m_followedActor));
    FUN_004c3af0(file, reinterpret_cast<void *&>(m_focusElement));
    m_sequenceManager.Serialize(file);
    m_groundMark.Serialize(file);
    m_titbits.Serialize(file);
    if (file.m_version < 27)
    {
        static_cast<RHProfileFile &>(file).FUN_005f5370(16, 1);
        if (file.m_version < 23)
            static_cast<RHProfileFile &>(file).FUN_005f5370(38, 1);
    }
    if (g_unk0x6c0691 == 1)
    {
        if (file.m_bLoading)
        {
            RHScriptStaticStorage::mlistUnk6c0fe8.ClearNodes();
            RHScriptStaticStorage::mlistUnk6c0fe8.dirty = true;
        }
        SerializeMemberVariable(file);
    }
    if (!file.m_bLoading)
    {
        count = m_4c58.size();
        RHENGINE_ACCESS(&count, 4, 0xb21)
        for (unsigned i = 0; i < count; ++i)
        {
            RHENGINE_ACCESS(&m_4c58[i], 4, 0xb25)
        }
    }
    else
    {
        RHENGINE_ACCESS(&count, 4, 0xb2a)
        m_4c58.resize(count, 0);
        m_4c58.m_changed = true;
        for (unsigned i = 0; i < count; ++i)
        {
            RHENGINE_ACCESS(&m_4c58[i], 4, 0xb2e)
        }
    }
    RHSequenceElement *sequence;
    if (!file.m_bLoading)
    {
        count = m_4c34.size();
        RHENGINE_ACCESS(&count, 4, 0xb36)
        for (unsigned i = 0; i < count; ++i)
        {
            m_4c34.SeekForRemoval(i, true);
            sequence = reinterpret_cast<RHSequenceElement *>(*m_4c34.m_current);
            m_sequenceManager.SerializeSequenceElementPointer(file, &sequence);
        }
    }
    else
    {
        m_4c34.RemoveAll();
        RHENGINE_ACCESS(&count, 4, 0xb41)
        for (unsigned i = 0; i < count; ++i)
        {
            m_sequenceManager.SerializeSequenceElementPointer(file, &sequence);
            m_4c34.InsertLastInline(reinterpret_cast<RHSequenceElementCalls *>(sequence));
        }
    }
    if (!file.m_bLoading)
    {
        if (m_45ac && reinterpret_cast<RHEngineSequenceStateCalls *>(&m_sequenceManager)->FUN_0058a7d0(m_45ac) == true)
        {
            bool present = true;
            RHENGINE_ACCESS(&present, 1, 0xb4f)
            m_sequenceManager.SerializeSequenceElementPointer(file, reinterpret_cast<RHSequenceElement **>(&m_45ac));
        }
        else
        {
            bool present = false;
            m_45ac = 0;
            RHENGINE_ACCESS(&present, 1, 0xb56)
        }
    }
    else
    {
        bool present;
        RHENGINE_ACCESS(&present, 1, 0xb5b)
        if (present != true || !m_sequenceManager.SerializeSequenceElementPointer(file,
            reinterpret_cast<RHSequenceElement **>(&m_45ac)))
            m_45ac = 0;
    }
    RHArtificialIntelligence::SerializeAllAI(file);
    if (file.m_bLoading)
    {
        m_sequenceManager.SetAllPreSerializedPointers();
        unsigned short elements = m_elements.size();
        for (unsigned i = 0; i < elements; ++i)
        {
            RHElement *actor = m_elements[i];
            if ((actor->m_04 & 7) == 4)
                reinterpret_cast<RHElementActorHuman *>(actor)->FUN_0047ef70();
        }
    }
    m_pathFinder->Serialize(file);
    SerializeNestedB(file, &m_4a40);
    m_missionStat.Serialize(file);
    m_48d0 = false;
    m_4aac.Destroy();
    m_4aac.m_dirty = true;
    if (file.m_bLoading)
    {
        m_008c = 0;
        m_0089 = m_0088 = m_008a = m_trajectoryValid = false;
        m_0090 = 0;
        m_mouseMessagesEnabled = m_0072 = m_0073 = m_0074 = false;
        m_moveLayer = 0;
        m_moveSector = 0;
        m_movePatch = 0;
        m_4718 = false;
        m_00d2[0] = true;
        char *profile = RHPlayerProfileManagerStorage::mInstance.FUN_0055dbb0();
        m_viewOrigin = RHUnk005758d0(m_viewOrigin.Unk005fc190(
            FUN_005fc580(*reinterpret_cast<SBGeoVector2D *>(profile + 0x54), 0.5f).FUN_005fc5d0(m_475c)));
        if (m_4748.m_x != g_unk0x006785d8)
            m_4748 = RHUnk005758d0(m_4750);
        SBGeoPoint2D cursor;
        FUN_004dee70(&cursor.m_x);
        FUN_004debf0(cursor);
    }
    if (file.m_bLoading)
    {
        FUN_005a5cd0();
        void **first = *(void ***)(engine + 0x4160);
        unsigned short count = first ? (unsigned short)(*(void ***)(engine + 0x4164) - first) : 0;
        for (unsigned short i = 0; i < count; ++i)
            static_cast<RHUnk005a3450 *>(first[i])->FUN_005a5c50();
    }
    if (file.m_bLoading && file.m_version < 6)
    {
        m_4d88.Set(0, 0, 0);
        m_4d94 = 0;
    }
    else
    {
        m_4d88.Serialize(file);
        SerializeNestedB(file, &m_4d94);
    }
    SBGeoPoint2D cursor;
    FUN_004dee70(&cursor.m_x);
    FUN_004debf0(cursor);
    return true;
}

// Parked: 19.63%; partial element construction cases.
bool FUN_004d17e0(const void *first, const void *second);
void FUN_004e6f70(void **first, void **last, bool (*compare)(void *, void *), void **value);
void FUN_004e70a0(void **position, void *value, bool (*compare)(void *, void *));
class RHMission;
typedef bool (*RHMissionComparison)(const RHMission *, const RHMission *);
void FUN_004e7210(RHMission **first, RHMission **last, RHMissionComparison compare, int depth);

// STUB: GAME 0x004c6040
bool RHEngine::FUN_004c6040(SBFile &file)
{
    char *engine = (char *)this;
    void **first = *(void ***)(engine + 0x48dc);
    void **last = *(void ***)(engine + 0x48e0);
    bool (*compare)(void *, void *) = (bool (*)(void *, void *))FUN_004d17e0;
    if (last - first > 16)
    {
        FUN_004e6f70(first, last, compare, (void **)0);
        FUN_004e7210((RHMission **)first, (RHMission **)(first + 16), (RHMissionComparison)compare, 0);
        for (void **position = first + 16; position != last; ++position)
            FUN_004e70a0(position, *position, compare);
    }
    else
        FUN_004e7210((RHMission **)first, (RHMission **)last, (RHMissionComparison)compare, 0);
    unsigned count = first ? last - first : 0;
    if (!file.m_bLoading)
    {
        g_unk0x006c0a86 = 1;
        RHENGINE_ACCESS(&count, 4, 0xc0a)
        for (unsigned index = 0; index < count; ++index)
        {
            void *element = first[index];
            unsigned short type = *(unsigned short *)((char *)element + 0x10);
            unsigned id = *(unsigned *)((char *)element + 0xc);
            RHENGINE_ACCESS(&type, 2, 0xc12)
            RHENGINE_ACCESS(&id, 4, 0xc13)
            if (type == 1)
            {
                int description = g_unk0x6c07fc->FUN_00453d60(
                    *(void **)((char *)element + 0x5f8));
                RHENGINE_ACCESS(&description, 4, 0xc1a)
            }
        }
        for (unsigned serializeIndex = 0; serializeIndex < count; ++serializeIndex)
        {
            void *element = first[serializeIndex];
            unsigned short type = *(unsigned short *)((char *)element + 0x10);
            unsigned id = *(unsigned *)((char *)element + 0xc);
            RHENGINE_ACCESS(&type, 2, 0xc25)
            RHENGINE_ACCESS(&id, 4, 0xc26)
            if (type == 1)
            {
                int description = g_unk0x6c07fc->FUN_00453d60(
                    *(void **)((char *)element + 0x5f8));
                RHENGINE_ACCESS(&description, 4, 0xc2d)
            }
            if (!((RHEngineSerializedElement *)element)->Serialize(file))
                return false;
        }
        return true;
    }
    ((RHEngineSerializationCalls *)g_unk0x6c0b3c)->FUN_0050f000();
    unsigned cutoff = *(unsigned *)(engine + 0x4a48);
    for (int removed = (int)count - 1; removed >= 0; --removed)
    {
        void *element = (*(void ***)(engine + 0x48dc))[removed];
        if (*(unsigned *)((char *)element + 0xc) >= cutoff)
        {
            RemoveElement((RHElement *)element, false, false);
            if (element)
                delete (RHEngineSerializedElement *)element;
        }
    }
    unsigned serializedCount;
    RHENGINE_ACCESS(&serializedCount, 4, 0xc50)
    for (unsigned created = 0; created < serializedCount; ++created)
    {
        unsigned short type;
        unsigned id, description;
        RHENGINE_ACCESS(&type, 2, 0xc54)
        RHENGINE_ACCESS(&id, 4, 0xc55)
        if (type == 1)
        {
            RHENGINE_ACCESS(&description, 4, 0xc5a)
        }
        void *element = 0;
        first = *(void ***)(engine + 0x48dc);
        if (id < cutoff)
            for (unsigned existing = 0; existing < count; ++existing)
                if (*(unsigned *)((char *)first[existing] + 0xc) == id)
                {
                    element = first[existing];
                    break;
                }
        if (element)
            continue;
        switch (type)
        {
        case 1:
            element = new RHElementActorPC((*(RHPCDescription ***)((char *)g_unk0x6c07fc + 0x108))[description]);
            *(unsigned short *)((char *)element + 0x10) = 1;
            ((RHElementActorPC *)element)->Initialize();
            break;
        case 0x3001:
            element = new RHElementArrow;
            ((RHElementArrow *)element)->Create(true);
            break;
        case 0x3002:
            element = new RHElementApple(0);
            ((RHUnk004a6310 *)element)->FUN_004a6310(true);
            break;
        case 0x3003:
            element = new RHElementPurse(0);
            ((RHUnk004b91a0 *)element)->FUN_004b91a0(true);
            break;
        case 0x3004:
            element = new RHElementStone(0);
            ((RHElementStone *)element)->FUN_004ba900(true);
            break;
        case 0x3005:
            element = new RHElementWaspNest;
            ((RHUnk004be080 *)element)->FUN_004be080(true);
            break;
        case 0x3006:
            element = new RHElementWasp;
            ((RHUnk004bc5b0 *)element)->FUN_004bc5b0(true);
            break;
        case 0x3007:
            element = new RHElementNet(0);
            ((RHUnk004b0980 *)element)->FUN_004b0980(true);
            break;
        case 0x3008:
            element = new RHElementCoin(0);
            ((RHElementCoin *)element)->Create(true);
            break;
        case 0x3009:
            element = new RHElementAle;
            ((RHElementAle *)element)->Create();
            break;
        case 0x300a:
            element = new RHUnk004a7d10;
            ((RHUnk004a7d70 *)element)->FUN_004a7d70(true);
            break;
        case 0x4001: element = new RHElementBonus(12, false, 1); break;
        case 0x4002: element = new RHElementBonus((RHElementBonus::BonusType)10, false, 1); break;
        case 0x4003: element = new RHElementBonus(1, false, 1); break;
        case 0x4004: element = new RHElementBonus(11, false, 1); break;
        case 0x4006: element = new RHElementBonus(13, false, 1); break;
        case 0x4007: element = new RHElementBonus(17, false, 1); break;
        case 0x4008: element = new RHElementBonus(16, false, 1); break;
        case 0x4009: element = new RHElementBonus(4, false, 1); break;
        case 0x400a: element = new RHElementBonus(5, false, 1); break;
        case 0x400b: element = new RHElementBonus(19, false, 1); break;
        case 0x400c: element = new RHElementScroll; break;
        case 0x400d: element = new RHElementBonus((RHElementBonus::BonusType)9, false, 1); break;
        case 0x400e: element = new RHElementBonus((RHElementBonus::BonusType)12, false, 1); break;
        case 0x400f: element = new RHElementBonus((RHElementBonus::BonusType)13, false, 1); break;
        case 0x4010: element = new RHElementBonus((RHElementBonus::BonusType)14, false, 1); break;
        case 0x4011: element = new RHElementBonus((RHElementBonus::BonusType)15, false, 1); break;
        case 0x4012: element = new RHElementBonus((RHElementBonus::BonusType)16, false, 1); break;
        case 0x4013: element = new RHElementBonus((RHElementBonus::BonusType)17, false, 1); break;
        case 0x4014: element = new RHElementBonus((RHElementBonus::BonusType)18, false, 1); break;
        default: return false;
        }
        *(unsigned *)((char *)element + 0xc) = id;
        AddElement((RHElement *)element, false, true);
    }
    g_unk0x006c0a86 = 1;
    first = *(void ***)(engine + 0x48dc);
    count = first ? *(void ***)(engine + 0x48e0) - first : 0;
    for (unsigned restored = 0; restored < serializedCount; ++restored)
    {
        unsigned short type;
        unsigned id, description;
        RHENGINE_ACCESS(&type, 2, 0xd3a)
        RHENGINE_ACCESS(&id, 4, 0xd3b)
        if (type == 1)
        {
            RHENGINE_ACCESS(&description, 4, 0xd40)
        }
        void *element = 0;
        for (int found = (int)count - 1; found >= 0; --found)
            if (*(unsigned *)((char *)first[found] + 0xc) == id)
            {
                element = first[found];
                break;
            }
        if (!element || !((RHEngineSerializedElement *)element)->Serialize(file))
            return false;
    }
    reinterpret_cast<RHGame *>(g_unk0x6c0b3c)->FUN_0050f010();
    return true;
}

#undef RHENGINE_ACCESS

#include "RHMinimapVisibilityCalls.h"
#include "RHMenuDialogue.h"
#include "RHWidgetPortraitClass.h"
#include "RHSequenceElement.h"

class RHMenuDebriefing { public: static void DisplayAll(); };
class RHMenuPopupScroll { public: static void FUN_0053a2d0(); };
class RHMenuIngame { public: static void FUN_0052dc20(); };
class RHUnk0048a970 { public: void Unk(int); };

std::wstring FUN_005e23d0(unsigned long id);
extern unsigned char g_cacheLogging;
extern bool g_unk0x006c0695;

static __forceinline SBList<RHSequenceElementCalls *>::iterator &SeekTickSequence(
    SBList<RHSequenceElementCalls *> &list, int wanted)
{
    int size = list.size();
    if (list.m_dirty)
    {
        if (wanted <= (size + 1) / 2)
        {
            std::bidirectional_iterator_tag category;
            FUN_005c9010((RHUnk005c9010Iterator &)list.SetCurrent(list.begin()), wanted, category);
        }
        else
        {
            std::bidirectional_iterator_tag category;
            FUN_005c9010((RHUnk005c9010Iterator &)list.SetCurrent(list.end()), wanted - size, category);
        }
        list.m_dirty = false;
        list.m_index = wanted;
    }
    else if (wanted != list.m_index)
    {
        int previous = list.m_index;
        if (wanted < previous)
        {
            if (wanted < (previous + 1) / 2)
            {
                std::bidirectional_iterator_tag category;
                FUN_005c9010((RHUnk005c9010Iterator &)list.SetCurrent(list.begin()), wanted, category);
            }
            else
                RHAdvanceCursor(list.m_current, wanted - previous);
        }
        else if (wanted < (previous + size) / 2)
            RHAdvanceCursor(list.m_current, wanted - previous);
        else
        {
            list.m_current = list.end();
            std::advance(list.m_current, wanted - size);
        }
        list.m_index = wanted;
    }
    return list.m_current;
}

// STUB: GAME 0x004c6ef0
int RHEngine::FUN_004c6ef0()
{
    SBGeoBoundingBox2D view;
    RHGame *game = (RHGame *)g_unk0x6c0b3c;
    char active = FUN_004e3cd0();
    game->FUN_0050ec40(active);
    game->FUN_0050ebe0(active);
    if (active && m_4a50)
    {
        unsigned count = m_pcs.size();
        for (unsigned i = 0; i < count; ++i)
        {
            if (m_pcs[i]->m_5e8)
                ((RHWidgetPortrait *)m_pcs[i]->m_4ec)->FUN_005d9160();
        }
    }
    if (m_4be0)
    {
        ((RHUnk0048a970 *)this)->Unk(m_4be0);
        m_4be0 = 0;
    }
    extern unsigned short g_unk0x006c08f2;
    if (g_unk0x006c08f2 > 0)
        --g_unk0x006c08f2;
    if (m_4a51 && !active)
    {
        m_4a51 = false;
        game->FUN_0050ea80(FUN_005e23d0(235), 42, true);
        game->FUN_0050eb80(false);
    }
    if (m_4a52 == 1)
    {
        ((RHUnk0054b150 *)g_unk0x6c0c50)->FUN_0054b150(false, true);
        if (g_unk0x6c0691 == 1)
            FUN_00404480(0);
        return 2;
    }
    if (m_4a53 == 1)
    {
        ((RHUnk0054b150 *)g_unk0x6c0c50)->FUN_0054b150(false, true);
        FUN_004e3260();
        return 1;
    }
    if (m_4a54 == 1)
    {
        ((RHUnk0054b150 *)g_unk0x6c0c50)->FUN_0054b150(false, true);
        if (g_unk0x6c0691 == 1)
            FUN_00404480(1);
        return 3;
    }
    if (m_4be5[0])
    {
        RHMenuDialogue::DisplayAll();
        m_4be5[0] = 0;
    }
    if (m_4be5[1])
    {
        RHMenuDebriefing::DisplayAll();
        m_4be5[1] = 0;
    }
    if (m_4be5[2])
    {
        RHMenuPopupScroll::FUN_0053a2d0();
        m_4be5[2] = 0;
    }
    if (m_4be5[3])
    {
        RHMenuIngame::FUN_0052dc20();
        m_4be5[3] = 0;
    }
    if (m_frameCount % 25 == 0)
    {
        if (g_cacheLogging)
            m_frameHolder->FUN_00506160((SBFile &)m_cacheLog);
        if (g_unk0x6c0691 == 1)
        {
            FUN_00404180(m_frameCount / 25);
            unsigned seconds = m_frameCount / 25;
            if (seconds % 3 == 0 || m_4a56[0] == 1)
            {
                m_4a56[0] = 0;
                switch (FUN_00404280(seconds))
                {
                case 1:
                    if (!m_4a50)
                    {
                        RHMission *mission = ((RHCampaign *)g_unk0x6c07fc)->m_178;
                        ((RHScriptBatchCalls *)this)->Unk004e3220(
                            mission->m_profile->m_34 != 3 && mission->m_profile->m_34 != 6);
                    }
                    break;
                case 2:
                    ((RHUnk0054b150 *)g_unk0x6c0c50)->FUN_0054b150(false, true);
                    FUN_004e3260();
                    return 1;
                }
            }
        }
    }
    ++m_frameCount;
    if (((char *)this)[0x4790] == 1 || ((char *)this)[0x4791] == 1 || m_00d0 == 1)
        return 0;
    if (!g_unk0x006c0695)
    {
        unsigned short count = (unsigned short)m_pcs.size();
        unsigned short i;
        for (i = 0; i < count; ++i)
            if (m_pcs[i]->m_4e8 && !m_pcs[i]->m_5e8)
                break;
        if (i == count)
        {
            ((RHUnk0054b150 *)g_unk0x6c0c50)->FUN_0054b150(false, true);
            FUN_004e3260();
            return 1;
        }
        if (m_4a40)
        {
            FUN_004c8120((void *)m_4a40);
            ((RHUnk0054b150 *)g_unk0x6c0c50)->FUN_0054b150(false, true);
            FUN_004e3260();
            return 1;
        }
        for (unsigned short j = 0; j < (int)m_npcs.size(); ++j)
        {
            if (((RHElement *)m_npcs[j])->m_kind5 == 4 &&
                ((RHElement *)m_npcs[j])->IsDead() == 1 && !((char *)m_npcs[j])[0x490])
            {
                ((RHUnk0054b150 *)g_unk0x6c0c50)->FUN_0054b150(false, true);
                FUN_004c8120(m_npcs[j]);
                FUN_004e3260();
                return 1;
            }
        }
    }
    for (unsigned short i = 0; i < (int)m_pcs.size(); ++i)
        if (m_pcs[i]->FUN_0049fbc0())
            m_0068->RHUnk005460c0(RHUnk00549250(40, m_pcs[i]));
    if ((unsigned char)m_frameCount == 0)
        ((RHEngineSerializationCalls *)&m_sequenceManager)->FUN_0058a430();
    view.SetMin(m_viewOrigin);
    view.SetMax(m_viewOrigin.Unk005fc190(operator*(1.0f / m_475c,
        ((SBGeoPoint2D &)m_viewSize).Unk005fc190(SBGeoVector2D(0, -80)))));
    ProcessPathRequests(view);
    FUN_004d9420();
    bool wasSwordfighting = false;
    if (FUN_004e1890())
    {
        wasSwordfighting = true;
        m_draw->FUN_005e61e0(0, &SBGeoBoundingBox2D(20, 70, 70, 120), 31, 0);
    }
    for (unsigned short k = 0; k < (int)m_elements.size(); ++k)
        if (!m_elements[k]->FUN_004b9f40())
            RemoveElement(m_elements[k], false, true);
    m_sequenceManager.FUN_0058ba60();
    if (!FUN_004e1890() && wasSwordfighting && ((char *)m_0068)[0x1f])
        FUN_004de170(true, true, true);
    m_titbits.Update();
    unsigned remaining = m_49f8.m_count;
    while ((unsigned short)remaining > 0)
    {
        remaining += 0xffff;
        unsigned short index = (unsigned short)remaining;
        if (static_cast<RHElementActorPC *>(((RHEngineSequenceList &)m_49f8).At(index))->GetLifePoints() > 0 &&
            !static_cast<RHElementActorPC *>(m_49f8.Get(index))->m_1ce)
            continue;
        SBList<RHElementActor *> &actors = (SBList<RHElementActor *> &)m_49f8;
        actors.SeekForRemoval(index, false);
        RHUnk00546050()->RHUnk005460c0(RHUnk00549250(18, m_49f8.CurrentValue()));
    }
    unsigned short count = (unsigned short)m_4c34.size();
    for (unsigned short s = 0; s < count; ++s)
    {
        RHSequenceElementGeneric *sequence = (RHSequenceElementGeneric *)*SeekTickSequence(m_4c34, s);
        if (sequence->Unk00587160(2) == 1)
        {
            sequence->SetState(0, 1);
            m_4c34.erase(SeekTickSequence(m_4c34, s));
            m_4c34.m_dirty = true;
            --s;
            --count;
        }
        else
            sequence->FUN_00586f10(2, (unsigned long)sequence->Unk00587160(2) - 1);
    }
    return 0;
}

// FUNCTION: GAME 0x004c7c90
bool RHEngine::FUN_004c7c90()
{
    char *engine = (char *)this;
    return engine[0x4768] == 0 && engine[0x48c0] != 4 &&
        engine[0x4790] == 0 && engine[0x4791] == 0;
}

// FUNCTION: GAME 0x004c7cc0
int RHEngine::FUN_004c7cc0()
{
    return !FUN_004c7c90();
}



// FUNCTION: GAME 0x004c7cd0
bool RHEngine::FUN_004c7cd0()
{
    return *(float *)((char *)this + 0x475c) < 2.0f;
}

// FUNCTION: GAME 0x004c7cf0
bool RHEngine::FUN_004c7cf0()
{
    char *engine = (char *)this;
    if ((double)*(float *)(engine + 0x475c) > 0.5)
    {
        double inverse = 2.0f / *(float *)(engine + 0x475c);
        if (*(float *)(engine + 0x4728) * inverse <= *(float *)(engine + 0x4730) &&
            (*(float *)(engine + 0x472c) - 80.0f) * inverse <=
            *(float *)(engine + 0x4734))
            return true;
    }
    return false;
}

extern char g_unk0x006c069b;

// FUNCTION: GAME 0x004c7d50
unsigned RHEngine::FUN_004c7d50()
{
    if (g_unk0x006c069b == 1)
        return 0;
    switch (*(unsigned *)((char *)this + 0x4ad0))
    {
    case 2:
        return 2;
    case 4:
        return 1;
    default:
        return 0;
    }
}

// FUNCTION: GAME 0x004c7d80
bool RHEngine::FUN_004c7d80(const SBGeoPoint2D &point, int focus, RHElement **result)
{
    *result = 0;
    if (m_49f8.m_count != 0)
    {
        RHElement **actors = m_48f8.First();
        unsigned count = actors == 0
            ? 0 : (unsigned)(m_48f8.end() - actors);
        for (unsigned index = count - 1; index != (unsigned)-1; --index)
        {
            RHSectorActorNode *context = m_49f8.m_head->m_next;
            if (m_48f8[index]->IsFocusable(point, static_cast<RHElementActorPC *>(context->m_data), (RHfocus)focus) == true)
            {
                if (result)
                    *result = m_48f8[index];
                return true;
            }
        }
    }
    return false;
}

// FUNCTION: GAME 0x004c7e10
bool RHEngine::FUN_004c7e10(const SBGeoPoint2D &point, int focus, RHElementActorPC **result)
{
    unsigned size = (const volatile int &)m_49f8.m_count;
    RHElementActor *context;
    if (size) {
        RHSectorActorNode *head = (RHSectorActorNode *volatile &)m_49f8.m_head;
        context = head->m_next->m_data;
    }
    else
        context = 0;
    RHElementActorPC **actors = m_pcs.First();
    unsigned count = actors == 0
        ? 0 : (unsigned)(m_pcs.end() - actors);
    for (unsigned index = count - 1; index != (unsigned)-1; --index)
    {
        RHElementActorPC *actor = m_pcs[index];
        if (actor->IsFocusable(point, static_cast<RHElementActorPC *>(context), (RHfocus)focus) == true)
        {
            if (result)
                *result = m_pcs[index];
            return true;
        }
    }
    return false;
}

// FUNCTION: GAME 0x004c7eb0
bool RHEngine::FUN_004c7eb0(const SBGeoPoint2D &point, int focus, RHElementActorNPC **result)
{
    unsigned size = (const volatile int &)m_49f8.m_count;
    RHElementActor *context;
    if (size) {
        RHSectorActorNode *head = (RHSectorActorNode *volatile &)m_49f8.m_head;
        context = head->m_next->m_data;
    }
    else
        context = 0;
    RHElementActorNPC **actors = m_npcs.First();
    unsigned count = actors == 0
        ? 0 : (unsigned)(m_npcs.end() - actors);
    for (unsigned index = count - 1; index != (unsigned)-1; --index)
    {
        RHElementActorNPC *actor = m_npcs[index];
        if (actor->IsFocusable(point, static_cast<RHElementActorPC *>(context), (RHfocus)focus) == true)
        {
            if (result)
                *result = m_npcs[index];
            return true;
        }
    }
    return false;
}

#include "RHPCSelectionQueryCalls.h"

// FUNCTION: GAME 0x004c7f50
char RHEngine::FUN_004c7f50(void *actor)
{
    return (char)((RHUnk00493a80 *)actor)->FUN_00493a80();
}

// STUB: GAME 0x004c7f60
void RHEngine::FUN_004c7f60(const void *point)
{
    char *engine = (char *)this;
    SBGeoVector2D offset;
    SBGeoPoint2D position(*(const SBGeoPoint2D *)point);
    engine[0x72] = 0;
    engine[0x73] = 0;
    engine[0x48d0] = 0;
    offset = ((SBGeoVector2D *)(engine + 0x4728))->FUN_005fc5d0(*(float *)(engine + 0x475c) * 2.0f);
    position = position.FUN_005fc200(offset);
    position.FUN_005fc330();
    if (position.m_x < 0.0f)
        position.m_x = 0.0f;
    if (position.m_y < 0.0f)
        position.m_y = 0.0f;
    double width = *(float *)(engine + 0x4730);
    if (width - (double)*(float *)(engine + 0x4728) / *(float *)(engine + 0x475c) <= position.m_x)
        position.m_x = *(volatile float *)(engine + 0x4730) -
            *(float *)(engine + 0x4728) / *(float *)(engine + 0x475c);
    double height = *(float *)(engine + 0x4734);
    if (height - (double)(*(float *)(engine + 0x472c) - 80.0f) / *(float *)(engine + 0x475c) <= position.m_y)
        position.m_y = *(volatile float *)(engine + 0x4734) -
            (*(volatile float *)(engine + 0x472c) - 80.0f) / *(float *)(engine + 0x475c);
    FUN_004db7f0(position);
    *(unsigned short *)(engine + 0x4782) = 0;
    *(unsigned short *)(engine + 0x4784) = 0;
}

// FUNCTION: GAME 0x004c8120
void RHEngine::FUN_004c8120(void *actor)
{
    FUN_004c7f60((char *)*(void **)((char *)actor + 0x50) + 0x24);
}

std::wstring FUN_005e23d0(unsigned long id);

// FUNCTION: GAME 0x004c8140
void RHEngine::FUN_004c8140()
{
    RHUnk00452030 *campaign = g_unk0x6c07fc;
    unsigned short buffer[0x80];
    swprintf(buffer, FUN_005e23d0(0xf4).c_str(), campaign->Get(1));
    ((RHTitbits *)((char *)this + 0x4668))->RenderText(buffer, SBGeoPoint2D(0.0f, 0.0f));
    swprintf(buffer, FUN_005e23d0(0xf5).c_str(), campaign->Get(0));
    ((RHTitbits *)((char *)this + 0x4668))->RenderText(buffer, SBGeoPoint2D(0.0f, 15.0f));
}

#include "SBDrawManagerCore.h"

SBGeoVector2D FUN_005fc580(const SBGeoVector2D &point, float factor);

// Parked: the second extent call stores EH state 7 after loading the receiver; the target stores it first.
#include "RHFastFindSeekArray.h"

// STUB: GAME 0x004c94c0
void RHEngine::FUN_004c94c0()
{
    SBGeoVector2D extent(m_viewSize.Unk005fc190(SBGeoVector2D(0.0f, -80.0f)));
    SBGeoBoundingBox2D view;
    view.FUN_00609050(m_viewOrigin, m_viewOrigin.Unk005fc190(extent.FUN_005fc5d0(m_475c)));

    if (m_4a55)
    {
        for (unsigned index = 0; (unsigned short)index < (int)RHArtificialIntelligence::marraySeekPoints.size(); ++index)
        {
            RHSeekPoint *seek = RHArtificialIntelligence::marraySeekPoints[(unsigned short)index];
            RHMalignityPosition position = seek->Position();
            SBGeoBoundingBox2D mark(position.x - 5.0f, position.y - 5.0f,
                position.x + 5.0f, position.y + 5.0f);
            if (view.FUN_006084a0(mark))
            {
                SBGeoPoint2D screenPoint;
                RHUnk005fc3b0 offset;
                SBGeoPoint2D vertices[3];
                unsigned short count = (unsigned short)seek->m_18.m_values.size();
                FUN_004deeb0(mark.Min(), screenPoint);
                mark.SetMin(screenPoint);
                FUN_004deeb0(mark.Max(), screenPoint);
                mark.SetMax(screenPoint);
                m_draw->FUN_005ecdc0(0, mark, 0xf456, 0);
                if (count > 0)
                {
                    unsigned i = 0;
                    unsigned remaining = count;
                    do
                    {
                        unsigned short direction = seek->m_18.m_values[i];
                        offset.Unk005fcd40((unsigned char)direction, 1.0f);
                        offset.SBGeoVector2D::operator=(FUN_005fc580(offset, 10.0f));
                        vertices[0] = offset.Unk005fc190(SBGeoVector2D(mark.FUN_00608f40()));

                        const unsigned char clockwise = (direction + 7) & 0xf;
                        offset.Unk005fcd40(clockwise, 1.0f);
                        offset.SBGeoVector2D::operator=(FUN_005fc580(offset, 10.0f));
                        vertices[1] = offset.Unk005fc190(SBGeoVector2D(mark.FUN_00608f40()));

                        const unsigned char counterclockwise = (direction - 7) & 0xf;
                        offset.Unk005fcd40(counterclockwise, 1.0f);
                        offset.SBGeoVector2D::operator=(FUN_005fc580(offset, 10.0f));
                        vertices[2] = offset.Unk005fc190(SBGeoVector2D(mark.FUN_00608f40()));

                        SBGeoPoint2D *vertex = vertices;
                        int next = 1;
                        for (int edges = 3; edges != 0; --edges, ++next, ++vertex)
                            m_draw->FUN_005ecbd0(0, *vertex, vertices[next % 3], 0x7ff);
                    } while (++i, --remaining);
                }
            }
        }
    }
}

// STUB: GAME 0x004c9b30
bool RHEngine::FUN_004c9b30(unsigned long destination)
{
    SBGeoBoundingBox2D source;
    SBGeoBoundingBox2D target;
    source.FUN_00609050(*(SBGeoPoint2D *)((char *)this + 0x4738), ((SBGeoPoint2D *)((char *)this + 0x4738))->Unk005fc190(FUN_005fc580(((SBGeoPoint2D *)((char *)this + 0x4728))->Unk005fc190(SBGeoVector2D(0.0f, -80.0f)),
        1.0f / *(float *)((char *)this + 0x475c))));
    target.FUN_00609050(SBGeoPoint2D(0.0f, 0.0f), ((SBGeoPoint2D *)((char *)this + 0x4728))->Unk005fc190(SBGeoVector2D(0.0f, -80.0f)));
    (*(SBDrawManager **)((char *)this + 0xdc))->FUN_005e6440(*(unsigned long *)((char *)this + 0x48c4), &source, destination, &target, 0);
    return true;
}

// STUB: GAME 0x004c9da0
void RHEngine::PerformOrientation()
{
    unsigned count = m_49f8.m_count;
    if (*(char *)((char *)m_0068 + 0x20) != 0 || count == 0 ||
        *(void **)((char *)m_0068 + 0x9c) == 0)
        return;
    SBGeoPoint2D screen;
    FUN_004dee70((float *)&screen);
    switch (*(unsigned short *)((char *)m_0068 + 0xa2))
    {
    case 1:
    {
        RHUnk00613e90 point;
        SBGeoPoint2D origin;
        RHElement *target;
        if (FUN_004c7d80(screen, 4, &target) == true)
        {
            if ((*(unsigned *)((char *)target + 4) & 7) == 4)
                ((RHElementActorHuman *)target)->FUN_00479320(point);
            else
                point = *(RHUnk00613e90 *)((char *)*(void **)((char *)target + 0x50) + 0x10);
        }
        else
            g_unk0x6c0a9c->Convert2DTo3D(point, screen, 8);
        origin = SBGeoPoint2D(point.x, point.y);
        RHSectorActorList &selection = m_49f8;
        for (unsigned index = 0; index < count; ++index)
        {
            selection.Unk005c8e40(index);
            RHElementActor *element = selection.CurrentValue();
            int order = element->m_134 == 0 ? 0x11b : element->m_134->m_24;
            if ((element->m_144 == 4 || element->m_144 == 5) &&
                (order == 0x59 || order == 0x5c || order == 0x114 || order == 0x117) &&
                *(int *)((char *)element + 0x1c0) == 0)
            {
                SBGeoVector2D direction(element->FUN_004237d0(), origin);
                if (direction.m_x != 0.0f || direction.m_y != 0.0f)
                {
                    element->m_50->SetHeading(
                        ((RHUnk005fc3b0 *)&direction)->FUN_005fcc50(0.57357645f));
                    element->m_50->Turn();
                }
                ((RHElementActorHuman *)element)->FUN_0047b660(point);
            }
        }
        break;
    }
    case 4:
    case 5:
    case 0xb:
    case 0x11:
    case 0x13:
    {
        RHUnk00613e90 point;
        RHElement *target;
        if (FUN_004c7d80(screen,
            (*(unsigned short *)((char *)m_0068 + 0xa2) != 0xb) + 7, &target) == true)
            point = *(RHUnk00613e90 *)((char *)*(void **)((char *)target + 0x50) + 0x10);
        else
            g_unk0x6c0a9c->Convert2DTo3D(point, screen, 4);
        RHSectorActorList &selection = m_49f8;
        for (unsigned index = 0; index < count; ++index)
        {
            selection.Unk005c8e40(index);
            RHElementActor *element = selection.CurrentValue();
            if ((element->m_134 == 0 || element->m_134->m_24 != 0x7c) &&
                (element->m_134 == 0 || element->m_134->m_24 != 0xdc) &&
                (element->m_134 == 0 || element->m_134->m_24 != 0xa8) &&
                (element->m_134 == 0 || element->m_134->m_24 != 0xf3) &&
                (element->m_134 == 0 || element->m_134->m_24 != 0xda))
            {
                SBGeoVector2D direction =
                    SBGeoPoint2D(point.x, point.y).Unk005fc110(element->FUN_004237d0());
                if (direction.m_x != 0.0f || direction.m_y != 0.0f)
                {
                    element->m_50->SetHeading(
                        ((RHUnk005fc3b0 *)&direction)->FUN_005fcc50(0.57357645f));
                    element->m_50->Turn();
                }
            }
        }
        break;
    }
    case 10:
    {
        RHUnk00613e90 point;
        g_unk0x6c0a9c->Convert2DTo3D(point, screen, 8);
        RHSectorActorList &selection = m_49f8;
        for (unsigned index = 0; index < count; ++index)
        {
            selection.Unk005c8e40(index);
            RHElementActor *element = selection.CurrentValue();
            SBGeoVector2D direction = screen.Unk005fc110(element->m_50->m_20);
            if (direction.m_x != 0.0f || direction.m_y != 0.0f)
            {
                int style = element->m_50->m_88;
                if (style == 0xf &&
                    (element->m_144 == 0 || element->m_144 == 1) &&
                    (element->m_134 == 0 || element->m_134->m_24 != 0xc8) &&
                    (element->m_134 == 0 || element->m_134->m_24 != 0xb7))
                {
                    unsigned char heading =
                        ((RHUnk005fc3b0 *)&direction)->FUN_005fcc50(1.0f);
                    element->m_50->SetHeading((heading - 8) & 0xf);
                }
                else if (style != 0xf && style != 0xe)
                {
                    element->m_50->SetHeading(
                        ((RHUnk005fc3b0 *)&direction)->FUN_005fcc50(1.0f));
                    element->m_50->Turn();
                }
            }
        }
        break;
    }
    case 0x12:
        RHUnk00613e90 point;
        g_unk0x6c0a9c->Convert2DTo3D(point, screen, 8);
        RHSectorActorList &selection = m_49f8;
        for (unsigned index = 0; index < count; ++index)
        {
            selection.Unk005c8e40(index);
            RHElementActor *element = selection.CurrentValue();
            SBGeoVector2D direction = screen.Unk005fc110(element->m_50->m_20);
            if ((direction.m_x != 0.0f || direction.m_y != 0.0f) &&
                element->m_50->m_88 == 1 &&
                (element->m_144 == 0 || element->m_144 == 1))
            {
                element->m_50->SetHeading(
                    ((RHUnk005fc3b0 *)&direction)->FUN_005fcc50(1.0f));
                element->m_50->Turn();
            }
        }
        break;
    }
}

// FUNCTION: GAME 0x004cab20
bool __stdcall FUN_004cab20(unsigned short first, unsigned short second, const std::list<unsigned> &pairs)
{
    unsigned key = first < second
        ? ((unsigned)first << 16) | second
        : ((unsigned)second << 16) | first;
    for (std::list<unsigned>::const_iterator it = pairs.begin(); it != pairs.end(); ++it)
        if (*it == key)
            return false;
    return true;
}

#include "RHSequenceElementCalls.h"
#include "RHSequencePropertyScalarCalls.h"
#include "RHSequencePropertyPointCalls.h"
#include "RHMinimapVisibilityCalls.h"

class RHMinimap;
extern RHMinimap *g_unk0x6c0c50;
extern RHTitbits *g_unk0x6c10e8;
extern char g_unk0x6c0691;
void FUN_0053a1a0(RHSequenceElement *element);

namespace VMCoreCustomDependencies
{
    void FUN_00576c30(bool value);
}

DECOMP_SIZE_ASSERT(RHSequenceElementCalls, 0x64)
DECOMP_SIZE_ASSERT(RHHumanMap, 0x10)
DECOMP_SIZE_ASSERT(RHHumanMapNode, 0x14)
DECOMP_SIZE_ASSERT(RHHumanMapIterator, 0x04)
DECOMP_SIZE_ASSERT(RHUnk00586f70, 0x74)
DECOMP_SIZE_ASSERT(RHActorSequencePointCalls, 0x74)
DECOMP_SIZE_ASSERT(RHUnk0054b150, 0x128)
DECOMP_SIZE_ASSERT(RHElementScroll, 0x170)
DECOMP_SIZE_ASSERT(RHUnk5490f0, 0x10)
DECOMP_SIZE_ASSERT(RHUnk00549250, 0x14)
DECOMP_STATIC_ASSERT(offsetof(RHSequenceElementCalls, m_10) == 0x10)
DECOMP_STATIC_ASSERT(offsetof(RHSequenceElementCalls, m_48) == 0x48)
DECOMP_STATIC_ASSERT(offsetof(RHUnk00586f70, m_64) == 0x64)
DECOMP_STATIC_ASSERT(offsetof(RHActorSequencePointCalls, m_64) == 0x64)
DECOMP_STATIC_ASSERT(offsetof(RHUnk0054b150, m_120) == 0x120)
DECOMP_STATIC_ASSERT(offsetof(RHUnk0054b150, m_124) == 0x124)
DECOMP_STATIC_ASSERT(offsetof(RHElementScroll, RHUnk00404860::m_0) == 0x160)
DECOMP_STATIC_ASSERT(offsetof(RHElementScroll, m_12) == 0x12)
DECOMP_STATIC_ASSERT(offsetof(RHElementScroll, m_50) == 0x50)
DECOMP_STATIC_ASSERT(offsetof(RHElementScroll, m_member) == 0xbc)
DECOMP_STATIC_ASSERT(offsetof(RHElementScroll, m_bound) == 0x158)

// FUNCTION: GAME 0x004ca410
void RHEngine::FUN_004ca410(RHSequenceElementCalls *element)
{
    RHMessenger *messenger = RHUnk00546050();
    char *engine = (char *)this;
    switch (element->m_10)
    {
    case 4:
        messenger->RHUnk005460c0(RHUnk5490f0(28));
        element->Slot0c(0, 1);
        break;
    case 5:
        messenger->RHUnk005460c0(RHUnk5490f0(29));
        element->Slot0c(0, 1);
        break;
    case 79:
    {
        bool enabled = ((RHUnk00586f70 *)element)->FUN_005870c0(12);
        void *actor = element->m_48;
        if (enabled)
            messenger->RHUnk005460c0(RHUnk00549250(27, actor, ((RHSequenceElement *)element)->Unk00587160(11)));
        else
            messenger->RHUnk005460c0(RHUnk00549250(26, actor, ((RHSequenceElement *)element)->Unk00587160(11)));
        element->Slot0c(0, 1);
        break;
    }
    case 80:
    {
        char *actor = (char *)element->m_48;
        bool enabled = ((RHUnk00586f70 *)element)->FUN_005870c0(13);
        actor[0x4e8] = enabled;
        RHUnk00546050()->RHUnk005460c0(RHUnk00549250(enabled ? 11 : 12, actor));
        element->Slot0c(0, 1);
        break;
    }
    case 9:
    {
        RHUnk0054b150 *minimap = (RHUnk0054b150 *)g_unk0x6c0c50;
        minimap->FUN_0054b150(((RHUnk00586f70 *)element)->FUN_005870c0(22), false);
        element->Slot0c(0, 1);
        break;
    }
    case 6:
        if (*(RHSequenceElementCalls **)(engine + 0x45ac))
            (*(RHSequenceElementCalls **)(engine + 0x45ac))->Slot0c(0, 1);
        *(RHSequenceElementCalls **)(engine + 0x45ac) = element;
        SelectFollowElement(0);
        if (engine[0xd1] == 1)
        {
            *(SBGeoPoint2D *)(engine + 0x4738) = RHUnk005758d0(((RHActorSequencePointCalls *)element)->FUN_005871b0(8));
            element->Slot0c(0, 1);
            *(RHSequenceElementCalls **)(engine + 0x45ac) = 0;
        }
        else
        {
            FUN_004d2330(6);
            *(SBGeoPoint2D *)(engine + 0x4750) = ((RHActorSequencePointCalls *)element)->FUN_005871b0(8);
            *(SBGeoPoint2D *)(engine + 0x4748) = RHUnk005758d0(*(SBGeoPoint2D *)(engine + 0x4750));
            *(short *)(engine + 0x4758) = (short)((RHSequenceElement *)element)->Unk00587160(10);
            *(float *)(engine + 0x45b0) = 2.0f;
            *(short *)(engine + 0x45b4) = 0;
        }
        break;
    case 7:
        if (*(RHSequenceElementCalls **)(engine + 0x45ac))
        {
            (*(RHSequenceElementCalls **)(engine + 0x45ac))->Slot0c(0, 1);
            *(RHSequenceElementCalls **)(engine + 0x45ac) = 0;
        }
        SelectFollowElement(0);
        *(SBGeoPoint2D *)(engine + 0x4738) = RHUnk005758d0(((RHActorSequencePointCalls *)element)->FUN_005871b0(8));
        engine[0x48d0] = 0;
        element->Slot0c(0, 1);
        break;
    case 8:
        if (*(RHSequenceElementCalls **)(engine + 0x45ac))
        {
            (*(RHSequenceElementCalls **)(engine + 0x45ac))->Slot0c(0, 1);
            *(RHSequenceElementCalls **)(engine + 0x45ac) = 0;
        }
        *(float *)(engine + 0x4764) = ((RHSequenceElementGeneric *)element)->FUN_00587110(9);
        *(RHSequenceElementCalls **)(engine + 0x45ac) = element;
        break;
    case 12:
        if (!engine[0xd1])
            RHMenuDialogue::Display((RHSequenceElement *)element);
        element->Slot0c(0, 1);
        RHUnk00546050()->RHUnk005460c0(RHUnk5490f0(46));
        break;
    case 175:
    {
        int value = ((RHSequenceElement *)element)->Unk00587160(41);
        ((RHSequenceElement *)element)->Unk00587160(42);
        ((RHElementScroll *)((RHSequenceElement *)element)->Unk00587160(40))->FUN_004ba4e0(value);
        element->Slot0c(0, 1);
        break;
    }
    case 16:
        if (!engine[0xd1])
            FUN_0053a1a0((RHSequenceElement *)element);
        element->Slot0c(0, 1);
        RHUnk00546050()->RHUnk005460c0(RHUnk5490f0(46));
        break;
    case 11:
    {
        RHScriptNode *head = *(RHScriptNode **)(engine + 0x4c38);
        RHScriptNode *previous = head->prev;
        RHScriptNode *node = (RHScriptNode *)operator new(12);
        node->next = head ? head : node;
        node->prev = previous ? previous : node;
        head->prev = node;
        node->prev->next = node;
        void **payload = &node->data;
        if (payload)
            *payload = element;
        unsigned count = *(unsigned *)(engine + 0x4c3c);
        engine[0x4c44] = 1;
        *(unsigned *)(engine + 0x4c3c) = count + 1;
        break;
    }
    case 17:
    case 18:
        element->Slot0c(0, 1);
        VMCoreCustomDependencies::FUN_00576c30(((RHUnk00586f70 *)element)->FUN_005870c0(39));
        break;
    case 13:
    {
        if (*(RHSequenceElementCalls **)(engine + 0x45ac))
        {
            (*(RHSequenceElementCalls **)(engine + 0x45ac))->Slot0c(0, 1);
            *(RHSequenceElementCalls **)(engine + 0x45ac) = 0;
        }
        RHElementActor *actor = *(RHElementActor **)((char *)element + 0x64);
        SelectFollowElement(actor);
        g_unk0x6c10e8->FUN_005c3680();
        element->Slot0c(0, 1);
        break;
    }
    case 14:
        if (*(RHSequenceElementCalls **)(engine + 0x45ac))
        {
            (*(RHSequenceElementCalls **)(engine + 0x45ac))->Slot0c(0, 1);
            *(RHSequenceElementCalls **)(engine + 0x45ac) = 0;
        }
        SelectFollowElement(0);
        element->Slot0c(0, 1);
        break;
    case 15:
        if (g_unk0x6c0691)
            ((RHUnkEngineScriptRef *)(engine + 0x64))->FUN_00404380(
                ((RHSequenceElement *)element)->Unk00587160(3),
                ((RHSequenceElement *)element)->Unk00587160(4),
                ((RHSequenceElement *)element)->Unk00587160(5));
        element->Slot0c(0, 1);
        break;
    }
}

// FUNCTION: GAME 0x004cab80
void __stdcall FUN_004cab80(unsigned short first, unsigned short second, std::list<unsigned> &pairs)
{
    unsigned key = first < second
        ? ((unsigned)first << 16) | second
        : ((unsigned)second << 16) | first;
    pairs.push_back(key);
}

struct RHUnk004cc030Value
{
    unsigned short actorIndex;
    float distance;
};

struct RHUnk004cc030Node
{
    RHUnk004cc030Node *next;
    RHUnk004cc030Node *previous;
    RHUnk004cc030Value value;
};

class RHUnk004cc030
{
public:
    void *FUN_004e6a90(unsigned flags);
    char m_00;
    char m_01[3];
    SBGeoPoint2D point;
    char enabled;
    char padding[3];
    RHUnk004cc030Node *head;
    unsigned count;
    RHUnk004cc030();
    RHUnk004cc030(const RHUnk004cc030 &other);
    ~RHUnk004cc030();
    void AddCandidate(unsigned short actorIndex, float distance)
    {
        RHUnk004cc030Node *node = new RHUnk004cc030Node;
        node->value.actorIndex = actorIndex;
        node->value.distance = distance;
        node->next = head;
        node->previous = head->previous;
        head->previous->next = node;
        head->previous = node;
        ++count;
    }
};

inline RHUnk004cc030::RHUnk004cc030(const RHUnk004cc030 &other)
    : m_00(other.m_00), point(other.point), enabled(other.enabled)
{
    RHUnk004cc030Node *sentinel = (RHUnk004cc030Node *)operator new(sizeof(RHUnk004cc030Node));
    sentinel->next = sentinel;
    sentinel->previous = sentinel;
    head = sentinel;
    count = 0;
    RHUnk004cc030Node *position = sentinel->next;
    RHUnk004cc030Node *last = other.head;
    for (RHUnk004cc030Node *source = last->next; source != last; source = source->next)
    {
        RHUnk004cc030Node *previous = position->previous;
        RHUnk004cc030Node *node = (RHUnk004cc030Node *)operator new(sizeof(RHUnk004cc030Node));
        node->next = position != 0 ? position : node;
        node->previous = previous != 0 ? previous : node;
        position->previous = node;
        node->previous->next = node;
        new (&node->value) RHUnk004cc030Value(source->value);
        ++count;
    }
}

// Parked: 74.07%; constructor frame/argument-slot layout differs after local-node source shape.
// FUNCTION: GAME 0x004cc030
RHUnk004cc030::RHUnk004cc030() : point()
{
    char flag;
    enabled = flag;
    RHUnk004cc030Node *node = new RHUnk004cc030Node;
    node->next = node;
    node->previous = node;
    head = node;
    count = 0;
}

// Parked: 30.99%; cleanup semantics are present, but compiler emits an EH frame and different node/cursor register schedule.
// FUNCTION: GAME 0x004cc0a0
RHUnk004cc030::~RHUnk004cc030()
{
    RHUnk004cc030Node *sentinel = head;
    RHUnk004cc030Node *node = sentinel->next;
    while (node != sentinel)
    {
        RHUnk004cc030Node *removed = node;
        node = node->next;
        removed->previous->next = removed->next;
        removed->next->previous = removed->previous;
        operator delete(removed);
        --count;
    }
    operator delete(*(RHUnk004cc030Node *volatile *)((char *)this + 0x10));
    head = 0;
    count = 0;
}

// FUNCTION: GAME 0x004e6a90
void *RHUnk004cc030::FUN_004e6a90(unsigned flags)
{
    this->~RHUnk004cc030();
    if (flags & 1)
        operator delete(this);
    return this;
}

// Parked: selector/list branches beyond coordinate validation remain unresolved.
// STUB: GAME 0x004cc100
unsigned short RHEngine::ChooseMousePointerForNoAction(bool &immediate, const SBGeoPoint2D &position)
{
    m_4718 = true;
    bool active = FUN_004e1890();
    void *game = *(void **)((char *)this + 0x68);
    if (*(char *)((char *)game + 0x1f) && active)
        return 0x40;
    if (*(char *)((char *)this + 0x74))
        return 0x11;
    SBGeoPoint2D point(position);
    short x = (short)point.m_x;
    short y = (short)point.m_y;
    if (x < 0 || y < 0 || (int)x >= (int)*(unsigned short *)((char *)this + 0x3fb4) * 0x40 ||
        (int)y >= (int)*(unsigned short *)((char *)this + 0x3fb6) * 0x40)
        return 0x23;
    RHEngineSequenceList &sequences = *(RHEngineSequenceList *)((char *)this + 0x49f8);
    unsigned count = *(unsigned *)((char *)this + 0x4a00) & 0xffff;
    for (unsigned index = 0; index < count; ++index)
    {
        ((RHTitbitList *)&sequences)->At(index);
        void *actor = sequences.cursor->data;
        void *sprite = *(void **)((char *)actor + 0x50);
        void *order = *(void **)((char *)sprite + 0xe0);
        if (order && *(void **)((char *)order + 0x64) == &immediate)
        {
            m_4718 = false;
            return *(unsigned short *)((char *)order + 8);
        }
    }
    if (count == 0)
        return 0x11;
    return 0x11;
}

#include "RHSectorGateCalls.h"

DECOMP_STATIC_ASSERT(offsetof(RHSectorGateCalls, m_b4) == 0xb4)

// FUNCTION: GAME 0x004cc970
unsigned short RHEngine::FUN_004cc970(bool &first, const SBGeoPoint2D &, RHSectorGateCalls *third)
{
    char *object = (char *)third;
    first = false;
    if (!object)
        return *(char *)(*(char **)((char *)this + 0xcc) + 0xc) != 0 ? 0x10f : 0x10e;
    bool found = false;
    if (*(char *)(object + 0x8c) && *(char *)(object + 0xb4))
    {
        unsigned count = *(unsigned *)((char *)this + 0x4a00);
        for (unsigned short firstIndex = 0; firstIndex < (unsigned short)count; ++firstIndex)
        {
            RHEngineSequenceList &actors = *(RHEngineSequenceList *)((char *)this + 0x49f8);
            ((RHTitbitList *)&actors)->At(firstIndex);
            RHElementActor *actor = (RHElementActor *)actors.cursor->data;
            char *sprite = *(char **)((char *)actor + 0x50);
            if (*(void **)(sprite + 0xe0) == *(void **)(object + 0x10) &&
                third->FUN_0057deb0(actor, false))
                found = true;
        }
        for (unsigned short secondIndex = 0; secondIndex < (unsigned short)count; ++secondIndex)
        {
            RHEngineSequenceList &actors = *(RHEngineSequenceList *)((char *)this + 0x49f8);
            ((RHTitbitList *)&actors)->At(secondIndex);
            RHElementActor *actor = (RHElementActor *)actors.cursor->data;
            char *sprite = *(char **)((char *)actor + 0x50);
            if (*(void **)(sprite + 0xe0) == *(void **)(object + 0xc) &&
                third->FUN_0057deb0(actor, true))
                found = true;
        }
        if (found)
            return 0x10e;
    }
    else if (*(char *)(object + 0x8c))
    {
        if (*(char *)(object + 0x8f))
        {
            if ((unsigned char)FUN_004e34f0())
                return 0x60;
        }
        else
        {
            if ((unsigned char)FUN_004e34f0())
                return 0x61;
        }
    }
    else
        return 0x10e;
    return 0x10f;
}

inline bool RHEngine::SelectFocusedElement(RHElement *target)
{
    if (target ? m_49f8.Unk004b8f80(static_cast<RHElementActor *>(target), true) != -1 : m_49f8.m_count != 0)
        return false;
    RHUnk00546050()->RHUnk005460c0(RHUnk00549250(6, 0, 1));
    RHMessenger *messenger = RHUnk00546050();
    messenger->m_savedAction = messenger->m_action;
    messenger->m_flag21 = messenger->m_flag20;
    messenger->m_savedPosition = messenger->m_position;
    if (m_0068->m_flag14)
        m_0068->RHUnk005460c0(RHUnk00549250(0x10, target));
    else
        m_0068->RHUnk005460c0(RHUnk00549250(0xe, target));
    m_008c = target;
    return true;
}

static inline void RHEngineQueueFocusedAction(RHEngine &engine, RHElementActorPC *pc, RHElement *target)
{
    RHUnk00613e90 position;
    int id = engine.m_titbits.AddTitbit(position, 0, (RHtitbitKind)3, target,
        target->m_elementType == 12 ? 0x35 : 0x31, pc, false, -1);
    pc->SetQuickActionSequence(3, engine.m_0068->Value26(), id, target, 1);
}

// STUB: GAME 0x004ccad0
void RHEngine::FUN_004ccad0(const SBGeoPoint2D &point, bool queued)
{
    bool mode = FUN_004e1890();
    SBGeoVector2D offset;
    SBGeoPoint2D destination;
    SBGeoPoint2D origin;
    m_008c = 0;
    unsigned count = m_48f8.size();
    unsigned short selectionCount = (unsigned short)m_49f8.m_count;
    RHElementActorPC *selected = m_49f8.m_count == 1 ?
        static_cast<RHElementActorPC *>(m_49f8.m_head->m_next->m_data) : 0;
    bool handled = false;
    for (short index = count - 1; index != -1; --index)
    {
        RHElement *target = m_48f8[index];
        if (!selectionCount)
        {
            if (target->IsFocusable(point, 0, RHfocusSelect) == true && SelectFocusedElement(target))
                return;
        }
        else if (!mode && selectionCount == 1)
        {
            if (queued && (target->m_04 & 7) == 4)
            {
                if (target->IsFocusable(point, selected, RHfocusQuickAction))
                {
                    RHEngineQueueFocusedAction(*this, selected, target);
                    m_0068->RHUnk005460c0(RHUnk00549250(6, 0));
                    m_008c = target;
                    return;
                }
            }
            else if (target->IsFocusable(point, selected, RHfocusSelect) == true)
            {
                if (SelectFocusedElement(target))
                    return;
            }
            else if (target->IsFocusable(point, selected, RHfocusInteract) == true ||
                     target->IsFocusable(point, selected, RHfocusGroupInteract) == true)
            {
                target->FUN_004b26a0(&point, 1, selected);
                m_008c = target;
                return;
            }
        }
        else
        {
            for (short i = 0; i < (int)selectionCount; ++i)
            {
                m_49f8.Unk005c8e40(i);
                RHElementActorPC *pc = static_cast<RHElementActorPC *>(m_49f8.CurrentValue());
                if (!mode && queued && (target->m_04 & 7) == 4)
                {
                    if (!target->IsFocusable(point, pc, RHfocusQuickAction))
                        continue;
                    RHEngineQueueFocusedAction(*this, pc, target);
                }
                else if (target->IsFocusable(point, pc, RHfocusSelect) == true)
                {
                    if (SelectFocusedElement(target))
                        return;
                    continue;
                }
                else
                {
                    if (!target->IsFocusable(point, pc, RHfocusGroupInteract))
                        continue;
                    target->FUN_004b26a0(&point, 1, pc);
                }
                m_008c = target;
                handled = true;
                if (mode && target->m_kind5 != 0x14)
                    return;
            }
            if (mode && handled)
                return;
        }
    }
    if (handled)
    {
        if (queued)
            m_0068->RHUnk005460c0(RHUnk00549250(6, 0));
        return;
    }
    if (m_49f8.m_count > 0)
    {
        if (m_movePatch)
        {
            if (m_movePatch->m_c)
                static_cast<RHElementActorPC *>(m_49f8.m_head->m_next->m_data)->HeroSpeaking(0xe, 0, 0xff);
            else
                PerformGroupMove(m_movePatch->m_140, queued, 6, true);
        }
        else if (m_4a98 == 1 && m_moveSector)
            PerformGroupMove(point, queued, 6, true);
    }
}

static inline unsigned char RHEngineActorSectorFlag13(const RHElementActor *actor)
{
    RHSector *sector = *(RHSector **)(*(char **)((char *)actor + 0x50) + 0xe0);
    return (unsigned char)((unsigned)sector->m_30 >> 13) & 1;
}

DECOMP_STATIC_ASSERT(offsetof(RHSector, m_30) == 0x30)
DECOMP_SIZE_ASSERT(RHScriptNode, 0x0c)
DECOMP_STATIC_ASSERT(offsetof(RHScriptNode, next) == 0)
DECOMP_STATIC_ASSERT(offsetof(RHScriptNode, data) == 8)
DECOMP_STATIC_ASSERT(offsetof(RHEngineSequenceList, count) == 8)
DECOMP_STATIC_ASSERT(offsetof(RHEngineSequenceList, cursor) == 0x0c)
DECOMP_SIZE_ASSERT(RHUnk00584d60, 0x64)
DECOMP_SIZE_ASSERT(RHUnk005866a0, 0x74)
DECOMP_SIZE_ASSERT(RHSequence, 0x3c)

// FUNCTION: GAME 0x004cd400
void RHEngine::FUN_004cd400(void *, void *)
{
    for (unsigned short index = 0; (int)index < *(int *)((char *)this + 0x4a00); ++index)
    {
        RHElementActor *actor = (RHElementActor *)((RHEngineSequenceList *)((char *)this + 0x49f8))->GetByCursor(index);
        switch (*(unsigned *)(*(char **)((char *)actor + 0x50) + 0x8c))
        {
        case 11:
            if (((RHEngineBuildingActorCalls *)actor)->v29() != 1 ||
                RHEngineActorSectorFlag13(actor))
            {
                RHUnk00584d60 *action = new RHUnk00584d60(1, 0x66, actor);
                m_sequenceManager.Unk0058a940("", 0, action);
            }
            else
                ((RHElementActor *)actor)->FUN_0046bcb0(8);
            break;
        case 16:
            if (((RHEngineBuildingActorCalls *)actor)->v29() != 1 ||
                RHEngineActorSectorFlag13(actor))
            {
                RHUnk00584d60 *action = new RHUnk00584d60(1, 0x60, actor);
                m_sequenceManager.Unk0058a940("", 0, action);
            }
            else
                ((RHElementActor *)actor)->FUN_0046bcb0(8);
            break;
        case 14:
        case 15:
            if (((RHEngineBuildingActorCalls *)actor)->v29() != 1 ||
                RHEngineActorSectorFlag13(actor))
                break;
            ((RHElementActor *)actor)->FUN_0046bcb0(8);
            break;
        case 1:
            switch (*(unsigned *)((char *)actor + 0x144))
            {
            case 4:
            case 5:
            case 6:
                break;
            case 12:
            case 14:
            {
                RHUnk00584d60 *action = new RHUnk00584d60(1, 0x6b, actor);
                m_sequenceManager.Unk0058a940("", 0, action);
                break;
            }
            default:
                ((RHElementActor *)actor)->FUN_0046bcb0(8);
                break;
            }
            break;
        default:
            ((RHElementActor *)actor)->FUN_0046bcb0(8);
            break;
        }
    }
}

static inline RHElementActorPC *RHEngineSelectedAt(RHEngine *engine, int index)
{
    RHEngineSeqList &selected = *(RHEngineSeqList *)((char *)engine + 0x49f8);
    selected.GoTo(index);
    return (RHElementActorPC *)selected.cursor->data;
}

// STUB: GAME 0x004cd600
void RHEngine::FUN_004cd600(const SBGeoPoint2D &point, bool queued)
{
    if (!m_49f8.m_count)
        return;
    struct Kind3 { unsigned value : 3; };
    struct Kind4 { unsigned value : 4; };
    SBGeoVector2D offset;
    bool handled = false;
    unsigned count = m_49f8.m_count;
    if (*(RHElement **)((char *)this + 0x8c))
    {
        if ((unsigned short)count > 0)
        {
            unsigned index = 0;
            RHEngineSeqList &selected = *(RHEngineSeqList *)((char *)this + 0x49f8);
            unsigned remaining = (unsigned short)count;
            do
            {
                selected.GoTo(index);
                RHElementActorPC *actor = (RHElementActorPC *)selected.cursor->data;
                if (queued && ((Kind3 *)&(*(RHElement **)((char *)this + 0x8c))->m_04)->value == 4)
                {
                    RHUnk00613e90 position;
                    RHElement *target = *(RHElement **)((char *)this + 0x8c);
                    int id = ((RHTitbits *)((char *)this + 0x4668))->AddTitbit(
                        position, 0, (RHtitbitKind)3, target,
                        ((Kind4 *)&target->m_04)->value == 12 ? 0x35 : 0x31,
                        actor, true, -1);
                    char *messenger = *(char **)((char *)this + 0x68);
                    actor->SetQuickActionSequence(3,
                        *(unsigned short *)(messenger + 0x26), id,
                        *(void **)((char *)this + 0x8c), 8);
                    (*(RHMessenger **)((char *)this + 0x68))->RHUnk005460c0(RHUnk00549250(6, 0));
                }
                else
                {
                    const SBGeoPoint2D *position = &point;
                    (*(RHElement **)((char *)this + 0x8c))->FUN_004b26a0(position, 8, actor);
                }
            } while (++index, --remaining);
        }
    }
    else
    {
        void **first = *(void ***)((char *)this + 0x48fc);
        unsigned size = first == 0 ? 0 : *(void ***)((char *)this + 0x4900) - first;
        for (short index = size - 1; index != -1; --index)
        {
            RHElement *target = index[*(RHElement ***)((char *)this + 0x48fc)];
            if ((unsigned short)count > 0)
            {
                unsigned selectedIndex = 0;
                unsigned remaining = (unsigned short)count;
                do
                {
                    RHElementActorPC *actor = RHEngineSelectedAt(this, selectedIndex);
                    if (queued && ((Kind3 *)&target->m_04)->value == 4)
                    {
                        if (target->IsFocusable(point, actor, (RHfocus)16))
                        {
                            RHUnk00613e90 position;
                            int id = ((RHTitbits *)((char *)this + 0x4668))->AddTitbit(
                                position, 0, (RHtitbitKind)3, target,
                                ((Kind4 *)&target->m_04)->value == 12 ? 0x35 : 0x31,
                                actor, true, -1);
                            char *messenger = *(char **)((char *)this + 0x68);
                            actor->SetQuickActionSequence(3,
                                *(unsigned short *)(messenger + 0x26), id, target, 8);
                            (*(RHMessenger **)((char *)this + 0x68))->RHUnk005460c0(RHUnk00549250(6, 0));
                            handled = true;
                        }
                    }
                    else if (target->IsFocusable(point, actor, (RHfocus)3))
                    {
                        target->FUN_004b26a0(&point, 8, actor);
                        handled = true;
                    }
                } while (++selectedIndex, --remaining);
            }
        }
        if (!handled)
        {
            if (queued)
            {
                if (*(void **)((char *)this + 0xcc))
                    PerformGroupMove(m_movePatch->m_140, queued, 10, true);
                else if (*(char *)((char *)this + 0x4a98) == 1 && *(void **)((char *)this + 0xc8))
                    PerformGroupMove(point, queued, 10, true);
            }
            else if (*(char *)((char *)this + 0x4a98) && *(void **)((char *)this + 0xc8))
            {
                if ((unsigned short)count > 0)
                {
                    unsigned index = 0;
                    unsigned remaining = (unsigned short)count;
                    do
                    {
                        ((RHElementActor *)((RHEngineSequenceList *)((char *)this + 0x49f8))->GoToUnk004e1fc0(index, false, true))->FUN_0046bb80();
                    } while (++index, --remaining);
                }
            }
        }
    }
}

// FUNCTION: GAME 0x004cdab0
bool RHEngine::FUN_004cdab0(const SBGeoPoint2D &destination)
{
    SBGeoVector2D offset;
    unsigned count = *(unsigned *)((char *)this + 0x4a00);
    if ((unsigned short)count != 0)
    {
        for (unsigned short index = 0; index < (unsigned short)count; ++index)
        {
            void *actor = ((RHEngineSequenceList *)((char *)this + 0x49f8))->GetByCursor(index);
            RHUnk00588530 *action;
            if (index == 0)
            {
                action = new RHUnk00588530(1, 0x18, actor, 10, destination,
                    *(void **)((char *)this + 0xc8), *(unsigned short *)((char *)this + 0xc4), 0.0f, 0);
                offset = destination.Unk005fc110(*(SBGeoPoint2D *)(*(char **)((char *)actor + 0x50) + 0x24));
            }
            else
            {
                action = new RHUnk00588530(1, 0x18, actor, 10,
                    ((SBGeoPoint2D *)(*(char **)((char *)actor + 0x50) + 0x24))->Unk005fc190(offset),
                    *(void **)((char *)this + 0xc8), *(unsigned short *)((char *)this + 0xc4), 0.0f, 0);
            }
            m_sequenceManager.Unk0058a940("", 0, action);
        }
    }
    else if (*(bool *)((char *)this + 0x4b3b))
    {
        RHUnk00613e90 point;
        ((RHFastFindGrid *)((char *)this + 0x11c))->Convert2DTo3D(point, destination, 8);
        point.z += 45.0f;
        *(RHUnk00613e90 *)((char *)this + 0x4bd0) = point;
    }
    return true;
}

#include "RHUnk00608f10.h"

// FUNCTION: GAME 0x004cdcc0
void RHEngine::FUN_004cdcc0()
{
    SBGeoBoundingBox2D box;
    box.Unk00607dc0(*(SBGeoPoint2D *)((char *)this + 0x78));
    box.Unk00607dc0(*(SBGeoPoint2D *)((char *)this + 0x80));
    char additive = *((char *)*(void **)((char *)this + 0x68) + 0x14);
    if (additive == 0)
        (*(RHMessenger **)((char *)this + 0x68))->RHUnk005460c0(RHUnk00549250(0x12, 0));
    unsigned count = m_pcs.size();
    unsigned bound = *(volatile unsigned *)&count;
    unsigned index = 0;
    if (bound > 0)
    {
        do
        {
            RHElementActorPC *pc = m_pcs[index];
            if (*(char *)((char *)pc + 0x4e8)
                && (unsigned char)((RHUnk00608f10 *)&box)->FUN_00608f10(((RHElement *)pc)->FUN_004622d0()))
                (*(RHMessenger **)((char *)this + 0x68))->RHUnk005460c0(RHUnk00549250(0x10, pc));
            bound = *(volatile unsigned *)&count;
            ++index;
        }
        while (index < bound);
    }
    *(bool *)((char *)this + 0x72) = false;
    *(bool *)((char *)this + 0x74) = false;
    FUN_004de170(false, false, true);
}

// STUB: GAME 0x004cde00
void RHEngine::FUN_004cde00()
{
    SBGeoBoundingBox2D box;
    box.Unk00607dc0(*(SBGeoPoint2D *)((char *)this + 0x78));
    box.Unk00607dc0(*(SBGeoPoint2D *)((char *)this + 0x80));
    unsigned count = m_pcs.size();
    for (unsigned index = 0; index < count; ++index)
    {
        RHElementActorPC *pc = m_pcs[index];
        if (*(bool *)((char *)pc + 0x4e8))
        {
            bool contained;
            if (pc)
            {
                int selectedCount = *(int *)((char *)this + 0x4a00);
                RHSectorActorList &selected = *(RHSectorActorList *)((char *)this + 0x49f8);
                selected.m_searchValue = (RHElementActor *)pc;
                selected.m_searchValid = true;
                RHSectorActorIter &cursor = selected.m_cur;
                cursor = RHSectorActorIter((RHSectorActorNode *)((RHUnk0046eb30 *)&selected)->FUN_0046eb80().node);
                int found = 0;
                for (; found < selectedCount; ++found, cursor++)
                {
                    RHSectorActorNode *node = cursor.m_p;
                    RHElementActor *key = selected.m_searchValue;
                    RHElementActor *value = *(RHElementActor *volatile *)&node->m_data;
                    if (value == key)
                        break;
                }
                if (found < selectedCount)
                {
                    selected.m_searchIndex = found;
                    selected.m_valid = false;
                    selected.m_index = found;
                }
                else
                {
                    selected.m_valid = true;
                    selected.m_searchIndex = -1;
                }
                contained = *(volatile int *)&selected.m_searchIndex != -1;
            }
            else
                contained = *(int *)((char *)this + 0x4a00) != 0;
            if (contained
                && (unsigned char)((RHUnk00608f10 *)&box)->FUN_00608f10(((RHElement *)pc)->FUN_004622d0()))
                (*(RHMessenger **)((char *)this + 0x68))->RHUnk005460c0(RHUnk00549250(0x12, pc));
        }
    }
    *(bool *)((char *)this + 0x73) = false;
    *(bool *)((char *)this + 0x74) = false;
}

// STUB: GAME 0x004cdfc0
void RHEngine::PerformDirectorWork()
{
    SBGeoPoint2D point;
    SBGeoVector2D step, remaining;
    if (m_followedActor && m_4719 == true && m_followedActor->m_elementType == 4 &&
        (m_followedActor->IsDead() || static_cast<RHElementActorHuman *>(m_followedActor)->IsUnconscious()))
    {
        m_followedActor = 0;
        m_4719 = false;
    }
    if (m_followedActor && m_4719 == true)
    {
        if (m_followTicks == 0)
        {
            SBGeoVector2D predicted, motion;
            m_4774 = FUN_005fc580(m_followedActor->m_50->m_20.Unk005fc190(-1.0f * m_viewOrigin),
                m_475c).Unk005fc190(-1.0f * m_476c);
            if (m_followedActor->m_50->IncrementMapValid())
                motion = m_followedActor->m_50->m_6c;
            else
                motion.Set(0.0f, 0.0f);
            predicted = FUN_005fc580(m_followedActor->m_50->m_20.Unk005fc190(motion)
                .Unk005fc190(-1.0f * m_viewOrigin), m_475c).Unk005fc190(-1.0f * m_476c);
            if (motion.Unk005fc6d0(1.0f) == 0.0f)
            {
                m_4774 = FUN_005fc580(m_4774, 1.0f / 30.0f);
                m_followTicks = 15;
            }
            else
            {
                if (fabs(m_4774.m_x) > fabs(predicted.m_x))
                    m_4774.m_x = 0.0f;
                if (fabs(m_4774.m_y) > fabs(predicted.m_y))
                    m_4774.m_y = 0.0f;
                if (fabs(m_4774.m_x) >= 1.0 || fabs(m_4774.m_y) >= 1.0)
                {
                    m_followTicks = 15;
                    if (fabs(m_4774.m_x) > 1.0)
                    {
                        float x = m_4774.m_x;
                        m_4774.m_x = m_followedActor->GetAverageSpeed() * x / fabs(x);
                    }
                    if (fabs(m_4774.m_y) > 1.0)
                    {
                        float y = m_4774.m_y;
                        m_4774.m_y = m_followedActor->GetAverageSpeed() * y / fabs(y);
                    }
                }
            }
            m_4774.m_x = (float)floor(m_4774.m_x);
            m_4774.m_y = (float)floor(m_4774.m_y);
        }
        if (m_followTicks > 0)
        {
            SBGeoPoint2D screen;
            screen = FUN_005fc580(m_followedActor->m_50->m_20.Unk005fc190(-1.0f * m_viewOrigin), m_475c);
            --m_followTicks;
            SBGeoVector2D &scroll = m_scroll.m_138;
            scroll = m_4774;
            float anchorX = m_476c.m_x;
            if ((float)floor(screen.m_x) == (float)floor(anchorX))
                scroll.m_x = 0.0f;
            float anchorY = m_476c.m_y;
            if ((float)floor(screen.m_y) == (float)floor(anchorY))
                scroll.m_y = 0.0f;
            if (FUN_004cec60() == true || scroll.Unk005fc6d0(1.0f) > 0.0f)
            {
                FUN_004db8c0(2);
                return;
            }
        }
        else
        {
            FUN_004db8c0(1);
            return;
        }
    }

    if (m_4764 == m_475c)
    {
        m_4764 = -1.0f;
        if (m_45ac)
        {
            m_45ac->Slot0c(0, 1);
            m_45ac = 0;
        }
    }
    if (m_4764 != -1.0f && m_4764 != m_475c && !m_4768)
    {
        if (m_4764 > m_475c)
        {
            if (FUN_004c7cd0())
                m_0068->RHUnk005460c0(RHUnk5490f0(5, 1));
            else
                m_4764 = m_475c;
        }
        else
        {
            if (FUN_004c7cf0())
                m_0068->RHUnk005460c0(RHUnk5490f0(6, 1));
            else
                m_4764 = m_475c;
        }
    }
    if (m_scroll.m_13 == true)
    {
        m_scroll.m_13 = false;
        m_0068->RHUnk005460c0(RHUnk5490f0(6));
    }
    if (m_scroll.m_12 == true)
    {
        RHMessenger *messenger = RHUnk00546050();
        m_scroll.m_12 = false;
        messenger->RHUnk005460c0(RHUnk5490f0(5));
    }

    if (m_4748.m_x == g_unk0x006785d8)
        return;
    if (m_4748.FUN_005fc0e0(m_viewOrigin))
    {
        remaining = m_4748.Unk005fc110(m_viewOrigin);
        if (!m_4758)
            step = FUN_005fc580(remaining.GetNormalized(1.0f), m_45b0);
        else
            step = FUN_005fc580(remaining.GetNormalized(1.0f), m_4758);
        if (remaining.Unk005fc6d0(1.0f) < step.Unk005fc6d0(1.0f))
            step = remaining;
        SBGeoVector2D &scroll = m_scroll.m_138;
        scroll = step;
        scroll.m_x = (int)scroll.m_x;
        scroll.m_y = (int)scroll.m_y;
        if (FUN_004cec60())
        {
            if (m_45b0 == 1.0f)
                m_45b4 = 0;
            else if (++m_45b4 > 31)
                m_45b4 = 31;
            m_45b0 = m_scroll.m_offsetsY[m_45b4];
            if (scroll.m_x != 0.0f || scroll.m_y != 0.0f)
                FUN_004db8c0(2);
            return;
        }
    }
    m_4748.Set(-1.0f, -1.0f);
    m_45b0 = 1.0f;
    m_48d0 = false;
    m_scroll.m_138.Set(0.0f, 0.0f);
    if (m_45ac)
    {
        m_45ac->Slot0c(0, 1);
        m_45ac = 0;
    }
}

// FUNCTION: GAME 0x004cec60
bool RHEngine::FUN_004cec60()
{
    char *engine = (char *)this;
    SBGeoVector2D offset;
    bool result = true;
    const double width = (unsigned short)(*(float *)(engine + 0x4728) / m_475c);
    float right = *(float *)(engine + 0x48b8);
    right += *(float *)(engine + 0x4738);
    if (right + width > *(float *)(engine + 0x4730))
    {
        result = false;
        *(unsigned short *)(engine + 0x4782) = 0;
        *(float *)(engine + 0x48b8) = *(float *)(engine + 0x4730) - *(float *)(engine + 0x4738) - width;
    }
    float horizontal = *(float *)(engine + 0x48b8);
    if (horizontal + *(float *)(engine + 0x4738) < 0.0f)
    {
        *(float *)(engine + 0x48b8) = -*(float *)(engine + 0x4738);
        result = false;
        *(unsigned short *)(engine + 0x4782) = 0;
    }
    int bottom = (int)((*(float *)(engine + 0x472c) - 80.0f) / m_475c) +
        (int)*(float *)(engine + 0x473c) + (int)*(float *)(engine + 0x48bc);
    if ((double)bottom > *(float *)(engine + 0x4734))
    {
        *(unsigned short *)(engine + 0x4784) = 0;
        result = false;
        float height = *(volatile float *)(engine + 0x4734);
        height -= (int)((*(volatile float *)(engine + 0x472c) - 80.0f) / m_475c);
        height -= (int)*(volatile float *)(engine + 0x473c);
        *(float *)(engine + 0x48bc) = height;
    }
    if (*(float *)(engine + 0x473c) + *(float *)(engine + 0x48bc) < 0.0f)
    {
        *(unsigned short *)(engine + 0x4784) = 0;
        result = false;
        *(float *)(engine + 0x48bc) = -*(volatile float *)(engine + 0x473c);
    }
    return result;
}

static inline const SBGeoVector2D &RHEngineVectorArgument(const SBGeoVector2D &value)
{
    return value;
}

// STUB: GAME 0x004cede0
void RHEngine::FUN_004cede0()
{
    RHUnk005fc3b0 movement;
    SBGeoVector2D size;
    SBGeoBoundingBox2D source;
    SBGeoBoundingBox2D destination;
    SBGeoPoint2D &camera = *(SBGeoPoint2D *)((char *)this + 0x4738);
    movement.FUN_005fc430(camera.Unk005fc110(*(SBGeoPoint2D *)((char *)this + 0x4740)));
    movement.FUN_005fc4d0(m_475c);
    if (movement.m_x > 0.0f)
    {
        destination.SetValue0(0.0f);
        destination.SetValue8(*(float *)((char *)this + 0x4728) - movement.m_x);
        source.SetValue0(movement.m_x);
        source.SetValue8(*(float *)((char *)this + 0x4728));
    }
    else
    {
        destination.SetValue0(-movement.m_x);
        destination.SetValue8(*(float *)((char *)this + 0x4728));
        source.SetValue0(0.0f);
        source.SetValue8(*(float *)((char *)this + 0x4728) + movement.m_x);
    }
    if (movement.m_y > 0.0f)
    {
        destination.SetValue4(0.0f);
        destination.SetValueC(*(volatile float *)((char *)this + 0x472c) - 80.0f - movement.m_y);
        source.SetValue4(movement.m_y);
        source.SetValueC(*(float *)((char *)this + 0x472c) - 80.0f);
    }
    else
    {
        destination.SetValue4(-movement.m_y);
        destination.SetValueC(*(volatile float *)((char *)this + 0x472c) - 80.0f);
        source.SetValue4(0.0f);
        source.SetValueC(*(float *)((char *)this + 0x472c) + movement.m_y - 80.0f);
    }
    (*(SBDrawManager **)((char *)this + 0xdc))->FUN_005e6440(
        *(unsigned long *)((char *)this + 0x48cc), &source,
        *(unsigned long *)((char *)this + 0x48cc), &destination, 0);
    SBGeoPoint2D &viewport = *(SBGeoPoint2D *)((char *)this + 0x4728);
    size = RHEngineVectorArgument(SBGeoVector2D(viewport.Unk005fc190(SBGeoVector2D(0.0f, -80.0f))));
    if (movement.m_y < 0.0f)
    {
        destination.FUN_00609050(SBGeoPoint2D(0.0f, 0.0f), SBGeoPoint2D(size.m_x, -movement.m_y));
        source.FUN_00609050(camera, camera.Unk005fc190(FUN_005fc580(
            RHEngineVectorArgument(SBGeoPoint2D(size.m_x, -movement.m_y)), 1.0f / m_475c)));
        (*(SBDrawManager **)((char *)this + 0xdc))->FUN_005e6440(
            *(unsigned long *)((char *)this + 0x48c4), &source,
            *(unsigned long *)((char *)this + 0x48cc), &destination, 0);
    }
    if (movement.m_y > 0.0f)
    {
        destination.FUN_00609050(size.Unk005fc190(SBGeoVector2D(-size.m_x, -movement.m_y)), size);
        source.FUN_00609050(camera.Unk005fc190(FUN_005fc580(
            SBGeoVector2D(0.0f, size.m_y - movement.m_y), 1.0f / m_475c)),
            camera.Unk005fc190(FUN_005fc580(size, 1.0f / m_475c)));
        (*(SBDrawManager **)((char *)this + 0xdc))->FUN_005e6440(
            *(unsigned long *)((char *)this + 0x48c4), &source,
            *(unsigned long *)((char *)this + 0x48cc), &destination, 0);
    }
    if (movement.m_x < 0.0f)
    {
        destination.FUN_00609050(SBGeoPoint2D(0.0f, 0.0f), SBGeoPoint2D(-movement.m_x, size.m_y));
        source.FUN_00609050(camera, camera.Unk005fc190(FUN_005fc580(
            RHEngineVectorArgument(SBGeoPoint2D(-movement.m_x, size.m_y)), 1.0f / m_475c)));
        (*(SBDrawManager **)((char *)this + 0xdc))->FUN_005e6440(
            *(unsigned long *)((char *)this + 0x48c4), &source,
            *(unsigned long *)((char *)this + 0x48cc), &destination, 0);
    }
    if (movement.m_x > 0.0f)
    {
        destination.FUN_00609050(size.Unk005fc190(SBGeoVector2D(-movement.m_x, -size.m_y)), size);
        source.FUN_00609050(camera.Unk005fc190(FUN_005fc580(
            SBGeoVector2D(size.m_x - movement.m_x, 0.0f), 1.0f / m_475c)),
            camera.Unk005fc190(FUN_005fc580(size, 1.0f / m_475c)));
        (*(SBDrawManager **)((char *)this + 0xdc))->FUN_005e6440(
            *(unsigned long *)((char *)this + 0x48c4), &source,
            *(unsigned long *)((char *)this + 0x48cc), &destination, 0);
    }
    (*(SBDrawManager **)((char *)this + 0xdc))->FUN_005e6440(
        *(unsigned long *)((char *)this + 0x48cc), 0, 0, 0, 0);
}


static inline double RHEngineZoomProgress(float current, double remaining)
{
    return current + remaining;
}

static inline void RHEngineZoomCenter(SBGeoPoint2D &point, float divisor,
    float firstX, float secondX, float firstY, float secondY)
{
    point.m_x = firstX * 0.5f - secondX / divisor;
    point.m_y = (firstY - 80.0f) * 0.5f - (secondY - 80.0f) / divisor;
}

// STUB: GAME 0x004cf610
bool RHEngine::FUN_004cf610()
{
    SBGeoBoundingBox2D source;
    SBGeoBoundingBox2D target;
    SBGeoPoint2D center;
    SBGeoVector2D firstOffset;
    SBGeoVector2D secondOffset;
    SBGeoBoundingBox2D bounds;
    *(bool *)((char *)this + 0x471a) = false;
    float progress = RHEngineZoomProgress(*(unsigned short *)((char *)this + 0x4794),
        (*(unsigned short *)((char *)this + 0x4796) -
        *(unsigned short *)((char *)this + 0x4794)) * 0.5) /
        *(unsigned short *)((char *)this + 0x4796);
    RHEngineZoomCenter(center, 2.0f / progress,
        *(float *)((char *)this + 0x4728), *(float *)((char *)this + 0x4728),
        *(float *)((char *)this + 0x472c), *(float *)((char *)this + 0x472c));
    firstOffset = FUN_005fc580(FUN_005fc580(*(SBGeoVector2D *)((char *)this + 0x48b0), m_475c * 2.0f), 1.0f - progress);
    center.FUN_005fc1e0(firstOffset);
    secondOffset = FUN_005fc580(FUN_005fc580(-*(SBGeoVector2D *)((char *)this + 0x48a8), m_475c * 2.0f), 1.0f - progress);
    center.FUN_005fc1e0(secondOffset);
    source.FUN_00609050(center, center.Unk005fc190(FUN_005fc580(
        ((SBGeoPoint2D *)((char *)this + 0x4728))->Unk005fc190(SBGeoVector2D(0.0f, -80.0f)), progress)));
    target.FUN_00609050(SBGeoPoint2D(0.0f, 0.0f),
        ((SBGeoPoint2D *)((char *)this + 0x4728))->Unk005fc190(SBGeoVector2D(0.0f, -80.0f)));
    (*(SBDrawManager **)((char *)this + 0xdc))->FUN_005e6440(
        *(unsigned long *)((char *)this + 0x4788), &source, 0, &target, 0);
    bounds.SetMin(((SBGeoPoint2D *)((char *)this + 0x4738))->Unk005fc190(
        SBGeoVector2D(center).FUN_005fc5d0(m_475c)));
    bounds.SetMax(bounds.m_p0.Unk005fc190(FUN_005fc580(
        ((SBGeoPoint2D *)((char *)this + 0x4728))->Unk005fc190(SBGeoVector2D(0.0f, -80.0f)),
        1.0f / ((1.0f / progress) * m_475c))));
    ++*(unsigned short *)((char *)this + 0x4794);
    if (*(unsigned short *)((char *)this + 0x4794) == *(unsigned short *)((char *)this + 0x4796))
        return false;
    return true;
}


static inline void RHEngineZoomDownCenter(SBGeoPoint2D &center,
    const SBGeoVector2D &first, const SBGeoVector2D &second, float progress)
{
    center = FUN_005fc580(first, 0.5f).Unk005fc190(-FUN_005fc580(second, 1.0f / (2.0f / progress)));
}

// STUB: GAME 0x004cfce0
bool RHEngine::FUN_004cfce0()
{
    SBGeoBoundingBox2D bounds;
    SBGeoPoint2D center;
    SBGeoVector2D offset;
    SBGeoBoundingBox2D source;
    SBGeoBoundingBox2D target;
    float progress = ((*(unsigned short *)((char *)this + 0x4796) -
        *(unsigned short *)((char *)this + 0x4794)) +
        *(unsigned short *)((char *)this + 0x4794) * 0.5) /
        *(unsigned short *)((char *)this + 0x4796);
    float ratio = progress * 2.0f;
    float scale = m_475c / ratio;
    *(bool *)((char *)this + 0x471a) = false;
    RHEngineZoomDownCenter(center,
        SBGeoVector2D(((SBGeoPoint2D *)((char *)this + 0x4728))->Unk005fc190(SBGeoVector2D(0.0f, -80.0f))),
        SBGeoVector2D(((SBGeoPoint2D *)((char *)this + 0x4728))->Unk005fc190(SBGeoVector2D(0.0f, -80.0f))), progress);
    offset = FUN_005fc580(-*(SBGeoVector2D *)((char *)this + 0x48a8), (1.0f - progress) * m_475c);
    center.FUN_005fc1e0(offset);
    source.FUN_00609050(center, center.Unk005fc190(FUN_005fc580(
        SBGeoVector2D(((SBGeoPoint2D *)((char *)this + 0x4728))->Unk005fc190(
        SBGeoVector2D(0.0f, -80.0f))), progress)));
    target.FUN_00609050(SBGeoPoint2D(0.0f, 0.0f),
        ((SBGeoPoint2D *)((char *)this + 0x4728))->Unk005fc190(SBGeoVector2D(0.0f, -80.0f)));
    (*(SBDrawManager **)((char *)this + 0xdc))->FUN_005e6440(
        *(unsigned long *)((char *)this + 0x4788), &source, 0, &target, 0);
    const float &selectedScale = *(float *)((char *)this + 0x489c +
        *(unsigned short *)((char *)this + 0x4898) * 4);
    float &x = bounds.FirstX();
    float &y = bounds.FirstY();
    x = *(float *)((char *)this + 0x4738) +
        (*(float *)((char *)this + 0x4728) / selectedScale * 0.5f -
        *(float *)((char *)this + 0x4728) / scale * 0.5f);
    y = *(float *)((char *)this + 0x473c) +
        ((*(float *)((char *)this + 0x472c) - 80.0f) / selectedScale * 0.5f -
        (*(float *)((char *)this + 0x472c) - 80.0f) / scale * 0.5f);
    float currentScale = m_475c / ratio;
    bounds.SetValue8(x + (unsigned short)(*(float *)((char *)this + 0x4728) / currentScale));
    bounds.SetValueC(y + (unsigned short)((*(float *)((char *)this + 0x472c) - 80.0f) / currentScale));
    bounds.Translate(FUN_005fc580(*(SBGeoVector2D *)((char *)this + 0x48a8), ratio - 1.0f));
    ++*(unsigned short *)((char *)this + 0x4794);
    if (*(unsigned short *)((char *)this + 0x4794) == *(unsigned short *)((char *)this + 0x4796))
        return false;
    return true;
}

#include "SBGeoSegment2D.h"
#include "SBGeoIntersection2D.h"

DECOMP_SIZE_ASSERT(SBGeoSegment2D, 0x10)
DECOMP_SIZE_ASSERT(RHUnk0060fbf0, 0x0c)

// FUNCTION: GAME 0x004d0400
void RHEngine::FUN_004d0400()
{
    if (FUN_004e1890())
    {
        *(bool *)((char *)this + 0x72) = false;
        *(bool *)((char *)this + 0x73) = false;
        return;
    }
    if (!*(bool *)((char *)this + 0x74))
    {
        if (((SBGeoPoint2D *)((char *)this + 0x78))->Unk005fc110(
            *(SBGeoPoint2D *)((char *)this + 0x80)).Unk005fc6d0(1.0f) > 1600.0f)
            *(bool *)((char *)this + 0x74) = true;
    }
    if (*(bool *)((char *)this + 0x74))
    {
        unsigned short color = *(bool *)((char *)this + 0x72) ? 0x737 : 0x373;
        SBGeoBoundingBox2D selection;
        SBGeoSegment2D segment(SBGeoPoint2D(0.0f, 0.0f), SBGeoPoint2D(0.0f, 0.0f));
        RHUnk0060fbf0 clipped;
        SBGeoBoundingBox2D view;
        view.FUN_00609050(SBGeoPoint2D(0.0f, 0.0f), *(SBGeoPoint2D *)((char *)this + 0x4728));
        selection.Unk00607dc0(operator*(m_475c, ((SBGeoPoint2D *)((char *)this + 0x78))->Unk005fc110(
            *(SBGeoPoint2D *)((char *)this + 0x4738))));
        selection.Unk00607dc0(operator*(m_475c, ((SBGeoPoint2D *)((char *)this + 0x80))->Unk005fc110(
            *(SBGeoPoint2D *)((char *)this + 0x4738))));
        segment.First() = SBGeoPoint2D(selection.m_p0.m_x, selection.m_p0.m_y);
        segment.Second() = SBGeoPoint2D(selection.m_p1.m_x, selection.m_p0.m_y);
        clipped.FUN_0060fca0(view.FUN_006093f0(segment.Line()));
        if (clipped.FUN_0063b9a0() == 4)
        {
            const SBGeoPoint2D &first = *(SBGeoPoint2D *)clipped.FUN_0053bf20();
            (*(SBDrawManager **)((char *)this + 0xdc))->FUN_005ecbd0(0,
                first, *((SBGeoPoint2D *)clipped.FUN_0053bf20() + 1), color);
        }
        segment.First() = SBGeoPoint2D(selection.m_p1.m_x, selection.m_p0.m_y);
        segment.Second() = SBGeoPoint2D(selection.m_p1.m_x, selection.m_p1.m_y);
        clipped.FUN_0060fca0(view.FUN_006093f0(segment.Line()));
        if (clipped.FUN_0063b9a0() == 4)
        {
            const SBGeoPoint2D &first = *(SBGeoPoint2D *)clipped.FUN_0053bf20();
            (*(SBDrawManager **)((char *)this + 0xdc))->FUN_005ecbd0(0,
                first, *((SBGeoPoint2D *)clipped.FUN_0053bf20() + 1), color);
        }
        segment.First() = SBGeoPoint2D(selection.m_p1.m_x, selection.m_p1.m_y);
        segment.Second() = SBGeoPoint2D(selection.m_p0.m_x, selection.m_p1.m_y);
        clipped.FUN_0060fca0(view.FUN_006093f0(segment.Line()));
        if (clipped.FUN_0063b9a0() == 4)
        {
            const SBGeoPoint2D &first = *(SBGeoPoint2D *)clipped.FUN_0053bf20();
            (*(SBDrawManager **)((char *)this + 0xdc))->FUN_005ecbd0(0,
                first, *((SBGeoPoint2D *)clipped.FUN_0053bf20() + 1), color);
        }
        segment.First() = SBGeoPoint2D(selection.m_p0.m_x, selection.m_p1.m_y);
        segment.Second() = SBGeoPoint2D(selection.m_p0.m_x, selection.m_p0.m_y);
        clipped.FUN_0060fca0(view.FUN_006093f0(segment.Line()));
        if (clipped.FUN_0063b9a0() == 4)
        {
            const SBGeoPoint2D &first = *(SBGeoPoint2D *)clipped.FUN_0053bf20();
            (*(SBDrawManager **)((char *)this + 0xdc))->FUN_005ecbd0(0,
                first, *((SBGeoPoint2D *)clipped.FUN_0053bf20() + 1), color);
        }
    }
}

extern bool g_unk0x006c068d;

#include "RHDrawManagerCore.h"
#include "RHActorDirectionCalls.h"
#include "RHSectorDoorCore.h"

extern bool g_mouseEnabled;
extern char g_consoleAttributes;

DECOMP_STATIC_ASSERT(offsetof(RHEngine, m_selectionMark) == 0x4608)
DECOMP_STATIC_ASSERT(offsetof(RHEngine, m_groundMark) == 0x4624)
DECOMP_STATIC_ASSERT(offsetof(RHEngine, m_48f8) == 0x48f8)
DECOMP_STATIC_ASSERT(offsetof(RHEngine, m_49f8) == 0x49f8)
DECOMP_STATIC_ASSERT(offsetof(RHElementActorHuman, m_260) + offsetof(RHHumanList, count) == 0x268)

// STUB: GAME 0x004d0a10
void RHEngine::PerformRefreshAllElements(unsigned long surface)
{
    SBGeoBoundingBox2D view;
    RHUnk005fc3b0 extent;
    SBGeoPoint2D mouse;
    RHSector *deferredSector = 0;
    RHElement *deferredReveal = 0;
    if (m_mouseMessagesEnabled)
    {
        FUN_004dee70(&mouse.m_x);
        UpdateMouse(mouse);
        PerformOrientation();
    }
    MarkPCInMissionTeam();
    extent.FUN_005fc430(SBGeoVector2D(m_viewSize.Unk005fc190(SBGeoVector2D(0.0f, -80.0f))));
    view.FUN_00609050(m_viewOrigin, m_viewOrigin.Unk005fc190(extent.FUN_005fc5d0(m_475c)));
    FUN_004d1630()->FUN_004d1640(surface,
        SBGeoBoundingBox2D(m_viewOrigin, m_viewOrigin.Unk005fc190(
            SBGeoVector2D(m_viewSize.Unk005fc190(SBGeoVector2D(-1.0f, -79.0f))).FUN_005fc5d0(m_475c))),
        m_475c);
    m_titbits.PrepareRefresh();
    const unsigned short groundCount = static_cast<unsigned short>(m_groundFX.size());
    for (unsigned groundIndex = 0; groundIndex < groundCount; ++groundIndex)
    {
        void *change = m_groundFX[groundIndex]->Refresh(surface, m_475c, view, 0);
        PerformProcessChange(static_cast<const RHChange *>(change), view, 1.0f);
    }
    if (m_4b3b)
        DisplayFreeShadowPolygon(view, m_475c);
    else if (m_focusElement)
        m_focusElement->ShowDetectionPolygon(view, m_475c, surface, true);

    const unsigned short selectedBeforePreview = static_cast<unsigned short>(m_49f8.m_count);
    for (unsigned sectorIndex = 0; sectorIndex < selectedBeforePreview; ++sectorIndex)
    {
        m_49f8.Unk005c8e40(sectorIndex);
        RHSector *sector = static_cast<RHSector *>(m_49f8.CurrentValue()->m_50->m_dc);
        if (sector->m_30 & 0x2000)
            sector->FUN_0057d390(m_draw, surface, view, m_475c, 0xfda0);
    }

    if (m_0068->m_flag14)
        FUN_004da7a0(surface, view, m_475c);
    else if (!m_0074 && !m_0068->m_flag1f)
    {
        const unsigned short action = m_0068->m_action;
        const int positionKind = (action == 10 || action == 18) && m_49f8.m_count != 0
            ? (*m_49f8.begin())->m_50->m_88 : 0;
        if (action == 0 || (action == 10 && (positionKind == 14 || positionKind == 15)) ||
            (action == 18 && positionKind == 20))
        {
            if (m_moveSector && g_mouseEnabled)
            {
                if ((m_moveSector->m_30 & 0x1000) && m_4718)
                {
                    RHUnk0051aa00 *gate = static_cast<RHSectorDoor *>(m_moveSector)->m_gate;
                    RHSector *sector = m_moveSector;
                    if (gate->m_88 == 1 || gate->m_88 == 2)
                    {
                        sector = gate->FirstSector();
                        if (!(sector->m_30 & 0x2000))
                            sector = gate->SecondSector();
                        if (!(sector->m_30 & 0x2000))
                            sector = 0;
                    }
                    if (sector)
                    {
                        RHPatch *patch = static_cast<RHPatch *>(m_grid.GetPatch(gate));
                        if (patch)
                        {
                            deferredSector = sector;
                            deferredReveal = patch->m_18;
                        }
                        else if (gate->m_88 == 1 || gate->m_88 == 2)
                            sector->FUN_0057d390(m_draw, surface, view, m_475c, 0xfda0);
                        else
                            sector->DisplayAlpha(0x60d0, 0x60, false);
                    }
                }
                if ((m_moveSector->m_30 & 0x8000) &&
                    FUN_004e2150(reinterpret_cast<RHUnk0051e5e0 *>(m_moveSector), SBGeoPoint2D(0.0f, 0.0f)))
                    m_moveSector->DisplayAlpha(0xa5ff50, 0x40, false);
            }
            if (m_movePatch)
            {
                m_movePatch->m_19c = true;
                const unsigned gateCount = m_movePatch->m_158.m_values.size();
                for (unsigned gateIndex = 0; gateIndex < gateCount; ++gateIndex)
                {
                    RHUnk0051aa00 *gate = m_movePatch->m_158.m_values[gateIndex];
                    if (gate)
                    {
                        RHSector *sector = gate->FirstSector();
                        if (sector == m_moveSector)
                            sector = gate->SecondSector();
                        sector->FUN_0057d390(m_draw, surface, view, m_475c, 0xfda0);
                    }
                }
            }
        }
    }

    const unsigned short selectedCount = static_cast<unsigned short>(m_49f8.m_count);
    for (unsigned markIndex = 0; markIndex < selectedCount; ++markIndex)
    {
        m_49f8.Unk005c8e40(markIndex);
        RHElementActorHuman *actor = static_cast<RHElementActorHuman *>(m_49f8.CurrentValue());
        RHSprite *sprite = actor->m_50;
        RHSector *sector = static_cast<RHSector *>(sprite->m_dc);
        if (!(sector->m_30 & 0x2000) && sprite->m_88 != 9)
        {
            RHUnk005fc3b0 offset;
            sprite = actor->m_50;
            if (sprite->m_88 == 16)
                offset.Set(0.0f, -50.0f);
            const int opponentCount = actor->m_260.count;
            const unsigned short layer = sprite->m_da;
            const bool mask = m_0068->SpriteMaskMode();
            m_selectionMark.FUN_00581ee0(surface, m_475c, view,
                sprite->m_20.Unk005fc190(offset), layer, mask, opponentCount != 0);
        }
    }
    m_groundMark.RefreshMark(surface, m_475c, view);
    for (unsigned chainIndex = 0; chainIndex < selectedCount; ++chainIndex)
    {
        m_49f8.Unk005c8e40(chainIndex);
        m_titbits.RefreshTitbitChain(static_cast<RHElementActorPC *>(m_49f8.CurrentValue()));
    }

    FUN_004d1d00();
    const unsigned displayCount = m_48f8.size();
    for (unsigned displayIndex = 0; displayIndex < displayCount; ++displayIndex)
    {
        RHElement *element = m_48f8[displayIndex];
        if ((element->m_04 & 7) == 4)
            m_titbits.FUN_005c73e0(surface, m_475c, view,
                *reinterpret_cast<const float *>(&element->m_50->m_1c4));

        const RHChange *change;
        RHElementActor *actor = static_cast<RHElementActor *>(element);
        if (element->m_elementType == 12 && (actor ?
            m_49f8.Unk004b8f80(actor, true) != -1 : m_49f8.m_count != 0))
            change = static_cast<const RHChange *>(element->Refresh(surface, m_475c, view, 0x80000000));
        else
        {
            change = static_cast<const RHChange *>(element->Refresh(surface, m_475c, view, 0));
            if (deferredSector && deferredReveal == element)
            {
                deferredSector->DisplayAlpha(0x60d0, 0x60, false);
                deferredSector = 0;
            }
        }
        PerformProcessChange(change, view, 1.0f);
    }
    m_titbits.FUN_005c73e0(surface, m_475c, view, 1000000.0f);

    const unsigned short playerCount = static_cast<unsigned short>(m_pcs.size());
    for (unsigned playerIndex = 0; playerIndex < playerCount; ++playerIndex)
        m_pcs[playerIndex]->FUN_004913f0(view, m_475c);

    if (m_trajectoryValid && (reinterpret_cast<RHElementObject *>(m_projectilePreview)->m_b0 != 5 ||
        m_trajectoryObstructed) && !RHUnk00546050()->Flag20())
        FUN_004d7dd0(surface, view, m_475c);

    DisplayNoises(view, m_475c);
    unsigned scaleBits;
    memcpy(&scaleBits, &m_475c, sizeof(scaleBits));
    FUN_004d4230(view, scaleBits);
    const unsigned patchCount = m_grid.m_patches.size();
    for (unsigned patchIndex = 0; patchIndex < patchCount; ++patchIndex)
        static_cast<RHPatch *>(m_grid.m_patches[patchIndex])->m_19c = false;

    void *surfaceHandle = reinterpret_cast<void *>(surface);
    if (m_4b32)
        FUN_004d53f0(surfaceHandle, view, m_475c);
    if (m_4b33)
        DisplayActorInfo(surface, view, m_475c);
    if (g_consoleAttributes)
        FUN_004d7460(surfaceHandle, &view, m_475c);
    FUN_004e3e70();
    if (m_4b36)
        FUN_004d7800(surface, view, m_475c);
    if (m_4b2d)
    {
        const unsigned short layerCount = m_grid.m_layerCount;
        for (unsigned short layer = 0; layer < layerCount; ++layer)
        {
            memcpy(&scaleBits, &m_475c, sizeof(scaleBits));
            FUN_004d40a0(surfaceHandle, view, scaleBits, layer, 2, 0xdff0);
        }
    }
    if (m_4b2e)
    {
        RHSprite *sprite = g_pEngine->m_pcs[0]->m_50;
        const RHUnk00560410 *position = reinterpret_cast<const RHUnk00560410 *>(
            reinterpret_cast<const char *>(sprite) + 4);
        const unsigned short layer = position->FUN_00560410(sprite->m_88);
        FUN_004d2d60(surface, view, m_475c, layer, false, true, true);
    }
    if (m_4b2c)
        FUN_004d2db0(surface, view, m_475c);
    if (m_4b37)
    {
        FUN_004d7820(surface, view, m_475c);
        for (unsigned short layer = 0; layer < m_grid.m_layerCount; ++layer)
            DisplaySectors(surface, view, m_475c, layer, 0x20, 0x7d0);
    }
    if (m_4b3a)
        FUN_004d7490(surface, view, m_475c);
    if (m_4b3d)
        FUN_004dae10(surface, view, m_475c);
    if (g_unk0x006c068d)
        DisplayThunderBolts(surface, view, m_475c);
    if (m_4b38)
    {
        DisplaySectors(surface, view, m_475c, 0, 0x10000, 0xffff);
        memcpy(&scaleBits, &m_475c, sizeof(scaleBits));
        FUN_004d40a0(surfaceHandle, view, scaleBits, 0, 0x1000, 0xfa00);
    }
    if (m_4b3e)
        FUN_004d52d0(surface, view, m_475c);
    FUN_004debe0();
    if (m_0068->CanAdvanceSequence() && FUN_004e1890())
        m_0068->DisplayMouseWay(0xffff);
}

DECOMP_SIZE_ASSERT(RHDrawManager, 0x20)
DECOMP_STATIC_ASSERT(offsetof(RHDrawManager, m_14) == 0x14)
DECOMP_STATIC_ASSERT(offsetof(RHDrawManager, m_18) == 0x18)
DECOMP_STATIC_ASSERT(offsetof(RHDrawManager, m_drawManager) == 0x1c)

// FUNCTION: GAME 0x004d1630
RHDrawManager *FUN_004d1630()
{
    return RHDrawManager::mpDrawManager;
}

// FUNCTION: GAME 0x004d1640
void RHDrawManager::FUN_004d1640(unsigned long surface, SBGeoBoundingBox2D box, float scale)
{
    m_18 = surface;
    FUN_00607da0(box);
    m_14 = scale;
}

// Parked: event dispatch and nested list ownership are only partially reconstructed.
class RHUnk004d17c0
{
public:
    SBGeoPoint2D FUN_004d17c0();
};

class RHSoundSource;
#include "SBThreadedInput.h"

#include "RHKeyConfig.h"

struct RHChange
{
    void *m_00;
    int m_04;
    unsigned short m_08;
    char m_0a[0x1a];
    char m_24;
    char m_25[3];
    int m_28;
    unsigned short m_2c;
    char m_2e[2];
    int m_30;
};

DECOMP_STATIC_ASSERT(offsetof(RHChange, m_04) == 4)
DECOMP_STATIC_ASSERT(offsetof(RHChange, m_08) == 8)
DECOMP_STATIC_ASSERT(offsetof(RHChange, m_24) == 0x24)
DECOMP_STATIC_ASSERT(offsetof(RHChange, m_28) == 0x28)
DECOMP_STATIC_ASSERT(offsetof(RHChange, m_2c) == 0x2c)
DECOMP_STATIC_ASSERT(offsetof(RHChange, m_30) == 0x30)

static inline void RHEnginePlayEventSound(RHEngine *engine, unsigned short id, const SBGeoPoint2D &point, unsigned kind)
{
    ((RHSound *)*(void **)((char *)engine + 0x45e0))->FUN_005a8070(id, point, kind);
}

// FUNCTION: GAME 0x004d16b0
unsigned short RHEngine::PerformProcessChange(const RHChange *node, const SBGeoBoundingBox2D &, float)
{
    unsigned visited = 0;
    while (node)
    {
        unsigned type = (unsigned)node->m_04;
        ++visited;
        unsigned saved = visited;
        switch (type)
        {
        case 1:
            SBThreadedInput::SetCursor(node->m_08, true);
            break;
        case 4:
            if (node->m_24)
            {
                unsigned kind = node->m_30;
                RHEnginePlayEventSound(this, node->m_2c, ((RHUnk004d17c0 *)node)->FUN_004d17c0(), kind);
                visited = *(volatile unsigned *)&saved;
            }
            else
            {
                ((RHSound *)*(void **)((char *)this + 0x45e0))->FUN_005a8880(
                    (RHSoundSource *)node->m_28);
                ((RHSound *)*(void **)((char *)this + 0x45e0))->FUN_005a87f0(
                    (RHSoundSource *)node->m_28);
            }
            break;
        case 5:
            if (!node->m_24)
                ((RHSound *)*(void **)((char *)this + 0x45e0))->FUN_005a88a0(
                    (void *)node->m_28);
            break;
        }
        node = (const RHChange *)((RHKeyConfig *)node)->GetKeys();
    }
    return visited;
}

// FUNCTION: GAME 0x004d17c0
SBGeoPoint2D RHUnk004d17c0::FUN_004d17c0()
{
    return *(SBGeoPoint2D *)((char *)this + 0x34);
}

// FUNCTION: GAME 0x004d17e0
bool FUN_004d17e0(const void *first, const void *second)
{
    return *(const unsigned *)((const char *)first + 0xc) < *(const unsigned *)((const char *)second + 0xc);
}

// FUNCTION: GAME 0x004d1800
int FUN_004d1800(RHElementActor *first, RHElementActor *second)
{
    return first->FUN_00462a30(second);
}

// FUNCTION: GAME 0x004d1810
bool FUN_004d1810(const void *first, const void *second)
{
    float firstValue = *(const float *)((const char *)first + 0xf8);
    float secondValue = *(const float *)((const char *)second + 0xf8);
    return firstValue < secondValue;
}

// Parked: the in-place range sort still differs in vector-growth and comparator call shape.
// FUNCTION: GAME 0x004d1840
bool RHEngine::FUN_004d1840()
{
    void **first = *(void ***)((char *)this + 0x48dc);
    void **last = *(void ***)((char *)this + 0x48e0);
    std::sort(first, last, (bool (*)(void *, void *))FUN_004d17e0);
    return true;
}

struct RHMinimapSortElement;
bool FUN_00549ae0(const RHMinimapSortElement *a, const RHMinimapSortElement *b);

// FUNCTION: GAME 0x004d1aa0
bool RHEngine::FUN_004d1aa0()
{
    void **first = *(void ***)((char *)this + 0x48dc);
    void **last = *(void ***)((char *)this + 0x48e0);
    std::sort(first, last, (bool (*)(void *, void *))FUN_00549ae0);
    return true;
}

#include "SBResourceManager.h"

void FUN_004e6690(void **first, void **last, bool (*compare)(void *, void *), int);

class RHEnginePendingDisplayElements : public std::vector<RHElement *>
{
    typedef std::vector<RHElement *> Elements;
public:
    RHEnginePendingDisplayElements(const RHEngineElementArray<RHElement> &source,
        const std::allocator<RHElement *> &allocator) : Elements(allocator)
    {
        reinterpret_cast<SBResourceScalarArray &>(*this).FUN_006069e0(
            reinterpret_cast<const SBResourceScalarArray &>(source));
    }
    ~RHEnginePendingDisplayElements()
    {
        void (Elements::*destroy)(RHElement **, RHElement **) = &RHEnginePendingDisplayElements::_Destroy;
        RHElement **first = std::copy(end(), end(), begin());
        (this->*destroy)(first, end());
        _Last = first;
    }
    RHElement **CheckedPosition(unsigned index)
    {
        unsigned (Elements::*count)() const = &Elements::size;
        void (Elements::*rangeError)() const = &RHEnginePendingDisplayElements::_Xran;
        if ((this->*count)() <= index)
            (this->*rangeError)();
        return begin() + index;
    }
    RHElement **m_search;
    bool m_changed;
    bool m_searching;
    int m_index;
    RHElement *m_value;
};

DECOMP_SIZE_ASSERT(RHEnginePendingDisplayElements, 0x20)
DECOMP_STATIC_ASSERT(offsetof(RHEnginePendingDisplayElements, m_changed) == 0x14)

// STUB: GAME 0x004d1d00
void RHEngine::FUN_004d1d00()
{
    FUN_004e6690(reinterpret_cast<void **>(m_activeElements.begin()),
        reinterpret_cast<void **>(m_activeElements.end()),
        reinterpret_cast<bool (*)(void *, void *)>(FUN_004d1800), 0);
    RHEngineElementArray<RHElement> &display = m_48f8;
    typedef std::vector<RHElement *> Elements;
    void (Elements::*insert)(RHElement **, unsigned, RHElement *const &) = &Elements::insert;
    reinterpret_cast<RHMissionArrayStorage &>(display).FUN_004609a0(display.begin(), display.end());
    display.m_changed = true;

    unsigned effectCount = m_fx.size();
    unsigned pendingCount = m_activeElements.size();
    if (effectCount == 0)
    {
        for (unsigned index = 0; index < pendingCount; ++index)
        {
            (display.*insert)(display.end(), 1, m_activeElements[index]);
            display.m_changed = true;
        }
    }
    else
    {
        std::allocator<RHElement *> allocator;
        RHEnginePendingDisplayElements pending(m_activeElements, allocator);
        for (unsigned effectIndex = 0; effectIndex < effectCount; ++effectIndex)
        {
            RHElement *effect = m_fx[effectIndex];
            if (effect->m_12)
            {
                for (unsigned index = 0; index < pendingCount; ++index)
                {
                    RHElement *element = pending[index];
                    if (element->m_12 && static_cast<RHElementFX *>(effect)->IsElementBehind(element))
                    {
                        (display.*insert)(display.end(), 1, element);
                        display.m_changed = true;
                        reinterpret_cast<RHShadowPointerVector &>(pending).FUN_0059fc80(
                            reinterpret_cast<void **>(pending.CheckedPosition(index)));
                        --pendingCount;
                        pending.m_changed = true;
                        --index;
                    }
                }
                (display.*insert)(display.end(), 1, effect);
                display.m_changed = true;
            }
        }
        for (unsigned index = 0; index < pendingCount; ++index)
        {
            (display.*insert)(display.end(), 1, pending[index]);
            display.m_changed = true;
        }
    }
}

// FUNCTION: GAME 0x004d1f50
void RHEngine::FUN_004d1f50()
{
    void **first = *(void ***)((char *)this + 0x499c);
    void **last = *(void ***)((char *)this + 0x49a0);
    std::sort(first, last, FUN_004d1810);
}

// FUNCTION: GAME 0x004d21b0
void RHEngine::FUN_004d21b0(bool enabled, bool queued)
{
    unsigned short action = *(unsigned short *)((char *)RHUnk00546050() + 0x26);
    unsigned count = *(unsigned *)((char *)this + 0x4a00);
    if ((unsigned short)count > 0)
    {
        RHEngineSequenceList &actors = *(RHEngineSequenceList *)((char *)this + 0x49f8);
        unsigned i = 0;
        count &= 0xffff;
        do
        {
            ((RHTitbitList *)&actors)->At(i);
            void *actor = actors.cursor->data;
            if (enabled)
            {
                if (!queued)
                    ((RHScriptBatchCalls *)actor)->Unk0046b9e0();
                else
                {
                    RHEngineSpritePoint position;
                    int id = ((RHTitbits *)((char *)this + 0x4668))->AddTitbit(
                        *(const RHUnk00613e90 *)&position, 0, (RHtitbitKind)3, (RHElement *)actor, 5,
                        (RHElementActorPC *)actor, false, -1);
                    ((RHElementActorPC *)actor)->SetQuickActionSequence(1, action, id);
                }
            }
            else
            {
                if (!queued)
                    ((RHElementActor *)actor)->FUN_0046bab0();
                else
                {
                    RHEngineSpritePoint position;
                    int id = ((RHTitbits *)((char *)this + 0x4668))->AddTitbit(
                        *(const RHUnk00613e90 *)&position, 0, (RHtitbitKind)3, (RHElement *)actor, 4,
                        (RHElementActorPC *)actor, false, -1);
                    ((RHElementActorPC *)actor)->SetQuickActionSequence(2, action, id);
                }
            }
            ++i;
            --count;
        } while (count != 0);
    }
    if (queued)
        RHUnk00546050()->RHUnk005460c0(RHUnk00549250(6, 0));
}

// TEMPLATE: GAME 0x00613e90 FOLDED
// ??0RHEngineSpritePoint@@QAE@XZ
RHEngineSpritePoint::RHEngineSpritePoint()
{
}

class RHEngineActionCalls
{
public:
    int FUN_004d2300(void *actor, unsigned index);
};

// FUNCTION: GAME 0x004d2300
int RHEngineActionCalls::FUN_004d2300(void *actor, unsigned index)
{
    unsigned short slot = (unsigned short)index;
    if (*(void **)((char *)actor + 0x514 + slot * 4) ||
        *(void **)((char *)actor + 0x52c + slot * 4))
        return true;
    return false;
}

// FUNCTION: GAME 0x004d2330
bool RHEngine::FUN_004d2330(int type)
{
    if (type != 0x11)
        return false;
    return true;
}

// FUNCTION: GAME 0x004d23b0
bool RHEngine::TurnPathFinderOn()
{
    return (*(RHPathFinder **)((char *)this + 0x45b8))->TurnOn();
}

// FUNCTION: GAME 0x004d23c0
void RHEngine::TurnPathFinderOff()
{
    (*(RHPathFinder **)((char *)this + 0x45b8))->FUN_00554750();
}

#include "RHActorTranslationSequenceCalls.h"
#include "RHMalignityActorCalls.h"
#include "RHOrderCore.h"
#include "SBGeoPolyLine2DList.h"

DECOMP_STATIC_ASSERT(offsetof(RHEngine, m_pathFinder) == 0x45b8)
DECOMP_STATIC_ASSERT(offsetof(RHEngine, m_failedPathRequests) == 0x45bc)
DECOMP_STATIC_ASSERT(offsetof(RHEngine, m_45e0) == 0x45e0)
DECOMP_STATIC_ASSERT(offsetof(RHEngine, m_0) == 0x64)
DECOMP_STATIC_ASSERT(offsetof(RHEngine, m_debriefing) == 0x4a58)
DECOMP_STATIC_ASSERT(offsetof(RHEngine, m_moveLayer) == 0xc4)
DECOMP_STATIC_ASSERT(offsetof(RHEngine, m_moveSector) == 0xc8)
DECOMP_STATIC_ASSERT(offsetof(RHEngine, m_sequenceManager) == 0x43f8)
DECOMP_STATIC_ASSERT(offsetof(RHEngine, m_titbits) == 0x4668)
DECOMP_STATIC_ASSERT(offsetof(RHEngine, m_viewOrigin) == 0x4738)
DECOMP_STATIC_ASSERT(offsetof(RHEngine, m_475c) == 0x475c)
DECOMP_STATIC_ASSERT(offsetof(RHEngine, m_frameCount) == 0x4a94)
DECOMP_STATIC_ASSERT(offsetof(RHActorTranslationSequenceCalls, m_orders) == 0x18)
DECOMP_STATIC_ASSERT(offsetof(RHActorTranslationSequenceCalls, m_58) == 0x58)
DECOMP_STATIC_ASSERT(offsetof(RHpathRequest, m_failedFrame) == 0x38)

typedef SBList<RHpathRequest *> RHEngineFailedPathRequests;
DECOMP_SIZE_ASSERT(RHEngineFailedPathRequests, 0x24)
DECOMP_SIZE_ASSERT(RHEngineFailedPathRequests::iterator, 4)
DECOMP_STATIC_ASSERT(offsetof(RHEngineFailedPathRequests, m_current) == 0x0c)
DECOMP_STATIC_ASSERT(offsetof(RHEngineFailedPathRequests, m_dirty) == 0x10)
DECOMP_STATIC_ASSERT(offsetof(RHEngineFailedPathRequests, m_index) == 0x14)

static __forceinline void SeekFailedPath(RHEngineFailedPathRequests &requests, int wanted)
{
    typedef std::list<RHpathRequest *> List;
    typedef List::iterator Iterator;
    void (__cdecl *advance)(Iterator &, int, std::bidirectional_iterator_tag) = &std::_Advance;
    std::bidirectional_iterator_tag category;
    int count = requests.size();
    if (requests.m_dirty)
    {
        if (wanted <= (count + 1) / 2)
        {
            requests.m_current = requests.begin();
            advance(requests.m_current, wanted, category);
        }
        else
        {
            requests.m_current = requests.end();
            advance(requests.m_current, wanted - count, category);
        }
        requests.m_dirty = false;
        requests.m_index = wanted;
    }
    else if (wanted != requests.m_index)
    {
        int previous = requests.m_index;
        if (wanted < previous)
        {
            if (wanted < (previous + 1) / 2)
            {
                Iterator (List::*begin)() = &List::begin;
                requests.m_current = (requests.*begin)();
                advance(requests.m_current, wanted, category);
            }
            else
                advance(requests.m_current, wanted - previous, category);
        }
        else if (wanted < (previous + count) / 2)
            advance(requests.m_current, wanted - previous, category);
        else
        {
            requests.m_current = requests.end();
            advance(requests.m_current, wanted - count, category);
        }
        requests.m_index = wanted;
    }
}

template<> void SBList<RHpathRequest *>::GoTo(int wanted)
{
    SeekFailedPath(*this, wanted);
}

// STUB: GAME 0x004d23d0
void RHEngine::ProcessPathRequests(const SBGeoBoundingBox2D &bounds)
{
    SBGeoPolyLine2DList path;
    RHpathRequest *request;
    if (m_pathFinder->ProcessPathRequests(&request, path, bounds))
    {
        RHActorTranslationSequenceCalls *sequence = static_cast<RHActorTranslationSequenceCalls *>(request->m_18);
        RHElementActor *actor = static_cast<RHElementActor *>(request->m_1c);
        if (path.GetPathPointCount() > 0)
        {
            sequence->m_10 = 0x16;
            unsigned short count = (unsigned short)path.GetPathPointCount();
            unsigned short first = request->m_34 == 0;
            RHOrder *order = 0;
            for (unsigned short index = first; index < count; ++index)
            {
                if (index == first)
                {
                    order = (int)sequence->m_orders.size() > 0 ? sequence->m_orders.back() : 0;
                    if (order)
                    {
                        order->FUN_0054e730();
                        order->m_24 = request->m_28;
                    }
                    else
                    {
                        order = new RHOrder;
                        order->m_24 = request->m_28;
                        sequence->FUN_00585970(order);
                        if (request->m_28 == 0x123)
                            order = 0;
                    }
                }
                else
                {
                    order = new RHOrder;
                    order->m_24 = request->m_28;
                    sequence->FUN_00585970(order);
                    if (request->m_28 == 0x123)
                        order = 0;
                }
                if (order)
                {
                    order->m_29 = request->m_2c;
                    order->m_14 = path.FUN_00610cb0(index);
                }
            }
            if (count > 1 && order)
            {
                order->m_4 = request->m_30;
                order->m_30 = request->m_20;
            }
            actor->PostProcessPath(reinterpret_cast<RHSequenceElementMovement *>(sequence));
            delete request;
        }
        else
        {
            request->m_failedFrame = m_frameCount;
            typedef std::list<RHpathRequest *> Requests;
            Requests::iterator (Requests::*insert)(Requests::iterator, RHpathRequest *const &) = &Requests::insert;
            (m_failedPathRequests.*insert)(m_failedPathRequests.end(), request);
            m_failedPathRequests.m_dirty = true;
        }
    }

    unsigned short count = (unsigned short)m_failedPathRequests.size();
    for (unsigned short index = 0; index < count; ++index)
    {
        m_failedPathRequests.GoTo(index);
        request = *m_failedPathRequests.m_current;
        if (request->m_failedFrame + 100 < m_frameCount)
        {
            RHElementActor *actor = static_cast<RHElementActor *>(request->m_1c);
            if (actor->Type() == 12)
                static_cast<RHElementActorPC *>(actor)->HeroSpeaking(14, 0, 255);
            RHActorTranslationSequenceCalls *sequence = static_cast<RHActorTranslationSequenceCalls *>(request->m_18);
            sequence->m_10 = 0x16;
            if (sequence->m_58 == 2)
                sequence->SetState(5, true);
            delete request;
            SeekFailedPath(m_failedPathRequests, index);
            typedef std::list<RHpathRequest *> Requests;
            Requests::iterator (Requests::*erase)(Requests::iterator) = &Requests::erase;
            (m_failedPathRequests.*erase)(m_failedPathRequests.m_current);
            --index;
            --count;
            m_failedPathRequests.m_dirty = true;
        }
    }
}

#include "RHPathRequestLookup.h"
#include "RHScriptIndexedList.h"
#include "RHManagerListIndex.h"
#include <stddef.h>

DECOMP_SIZE_ASSERT(RHPathRequestList, 0x24)
DECOMP_SIZE_ASSERT(RHPathRequestNode, 0x0c)
DECOMP_SIZE_ASSERT(RHpathRequest, 0x3c)
DECOMP_STATIC_ASSERT(offsetof(RHPathRequestList, _Head) == 4)
DECOMP_STATIC_ASSERT(offsetof(RHPathRequestList, _Size) == 8)
DECOMP_STATIC_ASSERT(offsetof(RHPathRequestList, cursor) == 0x0c)
DECOMP_STATIC_ASSERT(offsetof(RHPathRequestList, valid) == 0x10)
DECOMP_STATIC_ASSERT(offsetof(RHPathRequestList, index) == 0x14)
DECOMP_STATIC_ASSERT(offsetof(RHPathRequestNode, _Value) == 8)
DECOMP_STATIC_ASSERT(offsetof(RHpathRequest, m_1c) == 0x1c)

#include "RHSequenceTimedCalls.h"
#include "RHElementAreaShape.h"
#include "RHPathSectorStateList.h"
class RHUnk6c1040;
extern RHUnk6c1040 *g_unk0x6c1040;

DECOMP_SIZE_ASSERT(RHPathSectorStateList, 0x24)
DECOMP_STATIC_ASSERT(offsetof(RHPathSectorStateList, m_current) == 0x0c)
DECOMP_STATIC_ASSERT(offsetof(RHPathSectorStateList, m_dirty) == 0x10)

// Parked: unwind states 1/3 call the owner/lifetime list destructors, not the native folded 00564020/004e52a0 bodies.
// STUB: GAME 0x004d28e0
void RHEngine::PerformPathFinderStateChange(unsigned short layer, unsigned short sector, unsigned long state, bool mode)
{
    SBGeoBoundingBox2D box;
    RHPathSectorStateOwner<true> sectors;
    m_pathFinder->FUN_00554750();
    m_pathFinder->FUN_00556230(layer, sector, state, sectors);
    m_pathFinder->TurnOn();
    if (mode)
    {
        unsigned sectorCount = sectors.size();
        unsigned actorCount = m_actors.size();
        for (unsigned i = 0; i < actorCount; ++i)
        {
            RHElementActor *actor = m_actors[i];
            RHSprite *sprite = actor->m_50;
            if (sprite->Layer() != layer)
                continue;
            void *actorArea = sprite->m_dc;
            RHSector *registeredSector = sector == 0xffff ? m_grid.m_4184 : m_grid.m_sectors[sector];
            if (actorArea == registeredSector)
            {
                actor->FUN_0046bbf0();
                ((RHMobileUnk00607da0 *)&box)->FUN_00607da0((const RHMobileUnk00607da0 &)actor->m_50->GetMoveBoxMap());
                for (unsigned j = 0; j < sectorCount; ++j)
                {
                    sectors.Seek(j);
                    RHSector *value = *sectors.m_current;
                    if ((unsigned char)((RHUnk00608f10 *)&value->m_3c)->FUN_00608f10(&box)
                        && value->FUN_0060c650(box))
                    {
                        actor->m_a6 = 1;
                        RHUnk005861c0 *order = new RHUnk005861c0(1, 0x26, actor, 1000, 1000);
                         RHSequenceManager::Instance()->Unk0058a940("", 0, order);
                    }
                }
            }
        }
    }
}

// FUNCTION: GAME 0x004d2b70
void RHEngine::FUN_004d2b70(void *actor)
{
    typedef RHManagerListSeek<RHpathRequest *, true, true, true> Requests;
    unsigned short count = reinterpret_cast<Requests &>(m_failedPathRequests).Count();
    for (unsigned short index = 0; index < count; ++index)
    {
        if (reinterpret_cast<Requests &>(m_failedPathRequests)[index]->m_1c == actor)
        {
            delete reinterpret_cast<Requests &>(m_failedPathRequests)[index];
            reinterpret_cast<Requests &>(m_failedPathRequests).Remove(index);
            --index;
            --count;
        }
    }
}

// FUNCTION: GAME 0x004d2d10
RHpathRequest::~RHpathRequest()
{
}

// FUNCTION: GAME 0x004d2d60
void RHEngine::FUN_004d2d60(unsigned, const SBGeoBoundingBox2D &bounds, float scale,
    unsigned short layer, bool, bool second, bool third)
{
    if (second)
        (*(RHPathFinder **)((char *)this + 0x45b8))->FUN_005596d0(bounds, scale, layer);
    if (third)
        (*(RHPathFinder **)((char *)this + 0x45b8))->FUN_00559e00(bounds, scale, layer);
}

void EmitRHEngine004d2d60(RHEngine *engine, const SBGeoBoundingBox2D &bounds)
{
    engine->FUN_004d2d60(0, bounds, 1.0f, 0, false, true, true);
}

// FUNCTION: GAME 0x004d2db0
void RHEngine::FUN_004d2db0(int, const SBGeoBoundingBox2D &bounds, float scale)
{
    SBGeoPoint2D first;
    SBGeoPoint2D second;
    SBGeoPoint2D point;
    SBGeoBoundingBox2D box;
    SBGeoSegment2D segment(SBGeoPoint2D(0.0f, 0.0f), SBGeoPoint2D(0.0f, 0.0f));
    RHUnk0060fbf0 clipped;
    unsigned short count = (unsigned short)m_grid.m_gates.size();
    for (unsigned short index = 0; index < count; ++index)
    {
        RHUnk0051a5e0 *entry = static_cast<RHUnk0051a5e0 *>(m_grid.m_gates[index]);
        if (entry->m_kind != 1)
            continue;
        RHUnk0051aa00 *record = static_cast<RHUnk0051aa00 *>(entry);
        if (record->m_88 == 0)
        {
            segment.First() = record->m_18;
            segment.Second() = record->m_20;
            clipped.FUN_0060fca0(bounds.FUN_006093f0(segment.Line()));
            if (clipped.FUN_0063b9a0() == 4)
            {
                first = static_cast<const SBGeoSegment2D *>(clipped.FUN_0053bf20())->
                    First().Unk005fc110(bounds.Min());
                second = static_cast<const SBGeoSegment2D *>(clipped.FUN_0053bf20())->
                    Second().Unk005fc110(bounds.Min());
                if (scale != 1.0f)
                {
                    first.m_x *= scale;
                    first.m_y *= scale;
                    second.m_x *= scale;
                    second.m_y *= scale;
                }
                m_draw->FUN_005ecbd0(0, first, second, 0xff);
            }
            point = record->m_18;
            box.FUN_00609050(point.FUN_005fc200(SBGeoVector2D(2.0f, 2.0f)),
                point.Unk005fc190(SBGeoVector2D(2.0f, 2.0f)));
            if ((unsigned char)((RHUnk00608f10 *)&bounds)->FUN_00608f10(&box))
            {
                ((RHMobileUnk00607da0 *)&box)->FUN_00607da0(
                    (const RHMobileUnk00607da0 &)bounds.FUN_006092c0(box));
                {
                    SBGeoVector2D offset(bounds.Min());
                    box -= offset;
                }
                if (scale != 1.0f)
                {
                    box.m_flag = true;
                    box.m_p0.m_x *= scale;
                    box.m_p0.m_y *= scale;
                    box.m_p1.m_x *= scale;
                    box.m_p1.m_y *= scale;
                }
                m_draw->FUN_005e61e0(0, &box, 0xcc0, 0);
            }
            point = record->m_20;
            box.FUN_00609050(point.FUN_005fc200(SBGeoVector2D(2.0f, 2.0f)),
                point.Unk005fc190(SBGeoVector2D(2.0f, 2.0f)));
            if ((unsigned char)((RHUnk00608f10 *)&bounds)->FUN_00608f10(&box))
            {
                ((RHMobileUnk00607da0 *)&box)->FUN_00607da0(
                    (const RHMobileUnk00607da0 &)bounds.FUN_006092c0(box));
                {
                    SBGeoVector2D offset(bounds.Min());
                    box -= offset;
                }
                if (scale != 1.0f)
                {
                    box.m_flag = true;
                    box.m_p0.m_x *= scale;
                    box.m_p0.m_y *= scale;
                    box.m_p1.m_x *= scale;
                    box.m_p1.m_y *= scale;
                }
                m_draw->FUN_005e61e0(0, &box, 0xfa00, 0);
            }
        }
        else
        {
            segment.First() = record->m_18;
            segment.Second() = record->m_94;
            clipped.FUN_0060fca0(bounds.FUN_006093f0(segment.Line()));
            if (clipped.FUN_0063b9a0() == 4)
            {
                first = static_cast<const SBGeoSegment2D *>(clipped.FUN_0053bf20())->
                    First().Unk005fc110(bounds.Min());
                second = static_cast<const SBGeoSegment2D *>(clipped.FUN_0053bf20())->
                    Second().Unk005fc110(bounds.Min());
                if (scale != 1.0f)
                {
                    first.m_x *= scale;
                    first.m_y *= scale;
                    second.m_x *= scale;
                    second.m_y *= scale;
                }
                m_draw->FUN_005ecbd0(0, first, second, 0xff);
            }
            segment.First() = record->m_94;
            segment.Second() = record->m_20;
            clipped.FUN_0060fca0(bounds.FUN_006093f0(segment.Line()));
            if (clipped.FUN_0063b9a0() == 4)
            {
                first = static_cast<const SBGeoSegment2D *>(clipped.FUN_0053bf20())->
                    First().Unk005fc110(bounds.Min());
                second = static_cast<const SBGeoSegment2D *>(clipped.FUN_0053bf20())->
                    Second().Unk005fc110(bounds.Min());
                if (scale != 1.0f)
                {
                    first.m_x *= scale;
                    first.m_y *= scale;
                    second.m_x *= scale;
                    second.m_y *= scale;
                }
                m_draw->FUN_005ecbd0(0, first, second, 0xff);
            }
            point = record->m_18;
            box.FUN_00609050(point.FUN_005fc200(SBGeoVector2D(2.0f, 2.0f)),
                point.Unk005fc190(SBGeoVector2D(2.0f, 2.0f)));
            if ((unsigned char)((RHUnk00608f10 *)&bounds)->FUN_00608f10(&box))
            {
                ((RHMobileUnk00607da0 *)&box)->FUN_00607da0(
                    (const RHMobileUnk00607da0 &)bounds.FUN_006092c0(box));
                {
                    SBGeoVector2D offset(bounds.Min());
                    box -= offset;
                }
                if (scale != 1.0f)
                {
                    box.m_flag = true;
                    box.m_p0.m_x *= scale;
                    box.m_p0.m_y *= scale;
                    box.m_p1.m_x *= scale;
                    box.m_p1.m_y *= scale;
                }
                m_draw->FUN_005e61e0(0, &box, 0xcc0, 0);
            }
            point = record->m_94;
            box.FUN_00609050(point.FUN_005fc200(SBGeoVector2D(2.0f, 2.0f)),
                point.Unk005fc190(SBGeoVector2D(2.0f, 2.0f)));
            if ((unsigned char)((RHUnk00608f10 *)&bounds)->FUN_00608f10(&box))
            {
                ((RHMobileUnk00607da0 *)&box)->FUN_00607da0(
                    (const RHMobileUnk00607da0 &)bounds.FUN_006092c0(box));
                {
                    SBGeoVector2D offset(bounds.Min());
                    box -= offset;
                }
                if (scale != 1.0f)
                {
                    box.m_flag = true;
                    box.m_p0.m_x *= scale;
                    box.m_p0.m_y *= scale;
                    box.m_p1.m_x *= scale;
                    box.m_p1.m_y *= scale;
                }
                m_draw->FUN_005e61e0(0, &box, 0xffff, 0);
            }
            point = record->m_20;
            box.FUN_00609050(point.FUN_005fc200(SBGeoVector2D(2.0f, 2.0f)),
                point.Unk005fc190(SBGeoVector2D(2.0f, 2.0f)));
            if ((unsigned char)((RHUnk00608f10 *)&bounds)->FUN_00608f10(&box))
            {
                ((RHMobileUnk00607da0 *)&box)->FUN_00607da0(
                    (const RHMobileUnk00607da0 &)bounds.FUN_006092c0(box));
                {
                    SBGeoVector2D offset(bounds.Min());
                    box -= offset;
                }
                if (scale != 1.0f)
                {
                    box.m_flag = true;
                    box.m_p0.m_x *= scale;
                    box.m_p0.m_y *= scale;
                    box.m_p1.m_x *= scale;
                    box.m_p1.m_y *= scale;
                }
                m_draw->FUN_005e61e0(0, &box, 0xfa00, 0);
            }
        }
    }
}

extern RHTitbits *g_unk0x6c10e8;

#include <list>

struct RHEngineDrawEntry
{
    RHnoise noise;
};

template<class T> class RHEngineDrawList
{
public:
    struct Node { Node *next; Node *previous; T value; };
    char allocator[4];
    Node *head;
    unsigned count;
    Node *cursor;
    bool dirty;
    void Add(const T &value)
    {
        Node *position = head;
        Node *previous = position->previous;
        Node *node = (Node *)operator new(sizeof(Node));
        node->next = position ? position : node;
        node->previous = previous ? previous : node;
        position->previous = node;
        node->previous->next = node;
        if (&node->value)
            new (&node->value) T(value);
        ++count;
        dirty = true;
    }
};

class RHEngineFoundRoot : public RHSpriteListRoot
{
public:
    RHEngineFoundRoot(const char &allocator) : RHSpriteListRoot(allocator) {}
    RHScriptIter Begin() { return RHScriptIter(((RHScriptNode *)head)->next); }
    RHScriptIter End() { return RHScriptIter((RHScriptNode *)head); }
    RHScriptIter Erase(RHScriptIter first, RHScriptIter last)
    {
        while (first.node != last.node)
            ((RHUnk0046eb30 *)this)->erase(first++);
        return first;
    }
    ~RHEngineFoundRoot()
    {
        Erase(Begin(), End());
        operator delete(head);
        head = 0;
        count = 0;
    }
};

class RHEngineFoundSectors : public RHEngineFoundRoot
{
public:
    explicit RHEngineFoundSectors(const char &allocator) : RHEngineFoundRoot(allocator), m_dirty(true) {}
    ~RHEngineFoundSectors()
    {
        typedef std::list<RHSector *> List;
        typedef List::iterator Iterator;
        Iterator (Iterator::*increment)(int) = &Iterator::operator++;
        std::list<RHSector *>::_Nodeptr sentinel =
            reinterpret_cast<std::list<RHSector *>::_Nodeptr>(head);
        Iterator last(sentinel);
        for (Iterator position(sentinel->_Next); position != last;)
        {
            Iterator previous = position++;
            std::list<RHSector *>::_Nodeptr node = (previous.*increment)(0)._Mynode();
            node->_Prev->_Next = node->_Next;
            node->_Next->_Prev = node->_Prev;
            operator delete(node);
            --count;
        }
    }
    SBListUnique<RHSector *> &List() { return reinterpret_cast<SBListUnique<RHSector *> &>(*this); }

    std::list<RHSector *>::iterator m_current;
    bool m_dirty;
    int m_index;
    bool m_searching;
    int m_found;
    RHSector *m_value;
};

DECOMP_SIZE_ASSERT(RHEngineFoundSectors, 0x24)
DECOMP_STATIC_ASSERT(offsetof(RHEngineFoundSectors, m_current) == 0x0c)
DECOMP_STATIC_ASSERT(offsetof(RHEngineFoundSectors, m_value) == 0x20)

// FUNCTION: GAME 0x004d3d00
void RHEngine::DisplaySectors(unsigned long surface, const SBGeoBoundingBox2D &bounds, float scale, unsigned short layer, unsigned long mask, unsigned short color)
{
    std::allocator<RHSector *> allocator;
    RHEngineFoundSectors found(reinterpret_cast<const char &>(allocator));
    SBGeoBoundingBox2D box(bounds);
    box.SetValue8(box.Value8() - 1.0f);
    box.SetValueC(box.ValueC() - 1.0f);
    m_grid.FUN_004e8ae0(found.List(), layer, box, mask);
    unsigned count = found.count;
    for (unsigned short index = 0; index < (unsigned short)count; ++index)
    {
        found.List().At(index)->FUN_0057cee0(m_draw, surface, box, scale, color);
    }
}

#include "RHUnk005a3450.h"

class RHEngineFoundObstacleStorage
{
protected:
    RHEngineFoundObstacleStorage() : allocator(std::allocator<RHUnk005a3450 *>())
    {
        RHScriptNode *sentinel = static_cast<RHScriptNode *>(operator new(sizeof(RHScriptNode)));
        sentinel->next = sentinel;
        sentinel->prev = sentinel;
        head = sentinel;
        count = 0;
    }
    void ClearNodes(RHScriptNode *sentinel)
    {
        RHUnk0046eb30 &list = reinterpret_cast<RHUnk0046eb30 &>(*this);
        RHScriptIter last(sentinel);
        for (RHScriptIter position(sentinel->next); position.node != last.node;)
            list.erase(position++);
    }
    ~RHEngineFoundObstacleStorage()
    {
        ClearNodes(head);
        operator delete(head);
    }

    std::allocator<RHUnk005a3450 *> allocator;
    RHScriptNode *head;
    unsigned count;
};

class RHEngineFoundObstacles : public RHEngineFoundObstacleStorage
{
public:
    RHEngineFoundObstacles();
    ~RHEngineFoundObstacles() { ClearNodes(head); }
    RHObstaclePointerList &List() { return reinterpret_cast<RHObstaclePointerList &>(*this); }

    RHScriptIter m_current;
    bool m_dirty;
    int m_index;
    bool m_searching;
    int m_found;
    RHUnk005a3450 *m_value;
};

// TEMPLATE: GAME 0x0040f060 FOLDED
// ??0RHEngineFoundObstacles@@QAE@XZ
RHEngineFoundObstacles::RHEngineFoundObstacles() : m_dirty(true) {}

DECOMP_SIZE_ASSERT(RHEngineFoundObstacles, 0x24)
DECOMP_STATIC_ASSERT(offsetof(RHEngineFoundObstacles, m_current) == 0x0c)

// TEMPLATE: GAME 0x00424410 FOLDED
// ?insert@?$list@PAVRHUnk005a3450@@V?$allocator@PAVRHUnk005a3450@@@std@@@std@@QAE?AViterator@12@V312@ABQAVRHUnk005a3450@@@Z

// STUB: GAME 0x004d3e90
void RHEngine::FUN_004d3e90(unsigned long surface, const SBGeoBoundingBox2D &bounds, float scale, unsigned, unsigned fifth, unsigned sixth)
{
    RHEngineFoundObstacles foundStorage;
    RHObstaclePointerList &found = foundStorage.List();
    SBGeoBoundingBox2D box(bounds);
    box.SetValue8(box.Value8() - 1.0f);
    box.SetValueC(box.ValueC() - 1.0f);
    m_grid.FUN_004eec20(found, 0, box, fifth);
    unsigned short actors = (unsigned short)g_pEngine->m_actors.size();
    for (unsigned short index = 0; index < actors; ++index)
    {
        RHElementActor *actor = g_pEngine->m_actors[index];
        if ((*(unsigned *)((char *)actor + 4) & 7) == 4)
        {
            int state = actor->m_144;
            if (state == 0xc || state == 0xe || state == 0xd)
            {
                RHUnk005a3450 *source = &static_cast<RHElementActorHuman *>(actor)->m_294;
                if (found.Find(source, true) == -1)
                {
                    found.InsertLast(source);
                }
            }
        }
    }
    unsigned count = found.size();
    for (unsigned short slot = 0; slot < (unsigned short)count; ++slot)
    {
        found.At(slot)->FUN_005a5060(
            *(SBDrawManager **)((char *)this + 0xdc), surface, box, scale, *(volatile unsigned *)&sixth);
    }
}

#include "RHArtificialIntelligenceTripleList.h"

class RHArtificialIntelligenceList
{
public:
    RHArtificialIntelligenceElement *&FUN_00423c20(int wanted);
};

void *FUN_0048f170(void *value);

class RHEngineQueryTarget
{
public:
    virtual void Unk00() = 0;
    virtual void Unk04(void *sound, SBGeoBoundingBox2D box, void *third, unsigned short volume) = 0;
};

class RHEngineQueryList : public RHEngineFoundRoot
{
public:
    RHEngineQueryList(const char &allocator) : RHEngineFoundRoot(allocator), m_changed(true) {}
    static RHScriptNode *&Next(RHScriptNode *node) { return node->next; }
    static RHScriptNode *&Prev(RHScriptNode *node) { return node->prev; }
    ~RHEngineQueryList()
    {
        RHScriptNode *last = (RHScriptNode *)head;
        RHScriptNode *node = last->next;
        while (node != last)
        {
            RHScriptNode *removed = node;
            node = node->next;
            FUN_0048f170(removed);
            Next(Prev(removed)) = Next(removed);
            Prev(Next(removed)) = Prev(removed);
            operator delete(removed);
            --count;
        }
    }
    RHScriptNode *m_current;
    bool m_changed;
    undefined m_11[3];
    int m_index;
    bool m_searching;
    undefined m_19[3];
    int m_found;
    void *m_value;
};

DECOMP_SIZE_ASSERT(RHEngineQueryList, 0x24)

// FUNCTION: GAME 0x004d40a0
void RHEngine::FUN_004d40a0(void *, const SBGeoBoundingBox2D &second, unsigned third, unsigned fourth, unsigned fifth, unsigned short sixth)
{
    char allocator;
    RHEngineQueryList found(allocator);
    SBGeoBoundingBox2D box(second);
    box.SetValue8(box.Value8() - 1.0f);
    box.SetValueC(box.ValueC() - 1.0f);
    ((RHFastFindGrid *)((char *)this + 0x11c))->FUN_004ed070(*(RHFastFindUniqueList *)&found, (unsigned short)fourth, box, fifth);
    unsigned count = found.count;
    for (unsigned short index = 0; index < (unsigned short)count; ++index)
    {
        ((RHEngineQueryTarget *)((RHArtificialIntelligenceList *)&found)->FUN_00423c20(index))->Unk04(
            *(void **)((char *)this + 0xdc), box, (void *)third, sixth);
    }
}

// FUNCTION: GAME 0x004d4230
void RHEngine::FUN_004d4230(const SBGeoBoundingBox2D &bounds, unsigned)
{
    if (*(bool *)((char *)this + 0x4be4))
    {
        float bottom = bounds.m_p1.m_y;
        float right = bounds.m_p1.m_x;
        float top = bounds.m_p0.m_y;
        float left = bounds.m_p0.m_x;
        DisplaySectors(0, SBGeoBoundingBox2D(left, top, right - 1.0f, bottom - 1.0f), m_475c, 0, 8, 0xf000);
    }
}

#include "SBDrawViewport.h"

extern float g_unk0x006ae594;

// GLOBAL: GAME 0x006c0a8c
unsigned short g_unk0x006c0a8c;

DECOMP_SIZE_ASSERT(RHnoise, 0x1c)
DECOMP_STATIC_ASSERT(offsetof(RHnoise, m_14) == 0x14)
DECOMP_STATIC_ASSERT(offsetof(RHnoise, m_16) == 0x16)
DECOMP_STATIC_ASSERT(offsetof(RHEngine, m_focusElement) == 0xd4)
DECOMP_STATIC_ASSERT(offsetof(RHEngine, m_grid) == 0x11c)
DECOMP_SIZE_ASSERT(RHFastFindGrid, 0x41d4)
DECOMP_STATIC_ASSERT(offsetof(RHEngine, m_noiseRadii) == 0x4c10)
DECOMP_STATIC_ASSERT(offsetof(RHEngine, m_4c78) == 0x4c78)
DECOMP_STATIC_ASSERT(offsetof(RHElementActorHuman, m_1d0) == 0x1d0)
DECOMP_STATIC_ASSERT(offsetof(RHSprite, m_f8) == 0xfc)

bool FUN_005ed2f0(SBDrawManager *draw, unsigned short x, unsigned short y, const char *format, ...);

// STUB: GAME 0x004d4300
void RHEngine::DisplayNoises(const SBGeoBoundingBox2D &bounds, float scale)
{
    SBGeoPoint2D point;
    RHUnk005fc3b0 heading;
    RHUnk005fc3b0 previousHeading;
    SBGeoSegment2D segment(SBGeoPoint2D(0.0f, 0.0f), SBGeoPoint2D(0.0f, 0.0f));
    RHUnk0060fbf0 clipped;
    SBGeoBoundingBox2D screen;
    if (!m_4b34)
        return;

    {
        SBGeoVector2D offset(bounds.Min());
        screen.FUN_00607da0(bounds - offset);
    }
    DisplaySectors(0, SBGeoBoundingBox2D(bounds.Value0(), bounds.Value4(),
                 bounds.Value8() - 1.0f, bounds.ValueC() - 1.0f), m_475c, 0, 0x10, 0xaf);

    unsigned short playerCount = (unsigned char)g_pEngine->m_pcs.size();
    for (unsigned short playerIndex = 0; playerIndex < playerCount; ++playerIndex)
    {
        RHElementActorPC *actor = g_pEngine->m_pcs[(unsigned char)playerIndex];
        point = actor->m_50->m_20;
        {
            SBGeoVector2D offset(bounds.Min());
            point.FUN_005fc250(offset);
        }
        point.m_x *= scale;
        point.m_y *= scale;
        int terrain = actor->m_50->m_f8;
        const char *label;
        switch (terrain)
        {
        case 0:
            // STRING: GAME 0x006af5fc
            label = "ground";
            break;
        case 1:
            label = "wood";
            break;
        case 2:
            label = "stone";
            break;
        case 3:
            // STRING: GAME 0x006af5e4
            label = "grass";
            break;
        case 4:
            // STRING: GAME 0x006af5dc
            label = "leaves";
            break;
        case 5:
            // STRING: GAME 0x006af5d4
            label = "water";
            break;
        case 6:
            // STRING: GAME 0x006af5cc
            label = "bush";
            break;
        case 7:
            // STRING: GAME 0x006af5c8
            label = "ice";
            break;
        default:
            label = 0;
            break;
        }
        if (label)
            FUN_005ed2f0(m_draw, (unsigned short)(point.m_x + 10.0f),
                (unsigned short)(point.m_y - 40.0f), label);
        if (terrain == 5)
        {
            float width = actor->FUN_00464150();
            float height = width * 0.57357645f;
            RHDrawManager::mpDrawManager->DrawSegment(SBGeoSegment2D(
                SBGeoPoint2D(point.m_x, point.m_y - height), SBGeoPoint2D(point.m_x - width, point.m_y)), 0x1f);
            RHDrawManager::mpDrawManager->DrawSegment(SBGeoSegment2D(
                SBGeoPoint2D(point.m_x, point.m_y - height), SBGeoPoint2D(width + point.m_x, point.m_y)), 0x1f);
            RHDrawManager::mpDrawManager->DrawSegment(SBGeoSegment2D(
                SBGeoPoint2D(point.m_x, height + point.m_y), SBGeoPoint2D(point.m_x - width, point.m_y)), 0x1f);
            RHDrawManager::mpDrawManager->DrawSegment(SBGeoSegment2D(
                SBGeoPoint2D(point.m_x, height + point.m_y), SBGeoPoint2D(width + point.m_x, point.m_y)), 0x1f);
        }
        DisplayNoise(reinterpret_cast<RHnoise *>(actor->m_1d0), g_unk0x006c0a8c, bounds, scale);
    }

    g_unk0x006c0a8c += 7;
    if (g_unk0x006c0a8c >= 20)
        g_unk0x006c0a8c -= 20;

    unsigned count = m_4bec.size();
    for (unsigned short index = 0; index < (unsigned short)count; ++index)
    {
        RHProfileListCursor &noise = reinterpret_cast<RHProfileListCursor &>(m_4bec);
        RHProfileListCursor &radius = reinterpret_cast<RHProfileListCursor &>(m_noiseRadii);
        noise.GoTo(index);
        RHEngineDrawEntry *entry = *m_4bec.m_current;
        float limit = entry->noise.m_14 * g_unk0x006ae594;
        radius.GoTo(index);
        if (*m_noiseRadii.m_current <= limit)
        {
            radius.GoTo(index);
            DisplayNoise(&entry->noise, *m_noiseRadii.m_current, bounds, scale);
            radius.GoTo(index);
            *m_noiseRadii.m_current += 0x43;
        }
        else
        {
            noise.GoTo(index);
            delete *m_4bec.m_current;
            m_4bec.erase(m_4bec.m_current);
            m_4bec.m_dirty = true;
            radius.GoTo(index);
            m_noiseRadii.erase(m_noiseRadii.m_current);
            m_noiseRadii.m_dirty = true;
            --count;
            --index;
        }
    }

    if ((unsigned short)g_pEngine->m_npcs.size() > 0)
    {
        RHElementActorNPC *actor = m_focusElement && (m_focusElement->RHElement::m_04 & 15) == 4
            ? static_cast<RHElementActorNPC *>(m_focusElement) : g_pEngine->m_npcs[0];
        point = actor->m_50->m_20;
        point.FUN_005fc250(SBGeoVector2D(bounds.Min()));
        point.m_x *= scale;
        point.m_y *= scale;
        unsigned short hearing = actor->FUN_0048a830();
        if (hearing)
        {
            float horizontal = (unsigned short)(hearing * scale);
            float vertical = (unsigned short)(horizontal * 0.57357645f);
            previousHeading.Unk005fcd40(15, 1.0f);
            previousHeading.m_x *= horizontal;
            previousHeading.m_y *= vertical;
            for (unsigned index = 0; (unsigned short)index < 16; ++index)
            {
                heading.Unk005fcd40((unsigned char)index, 1.0f);
                heading.m_x *= horizontal;
                heading.m_y *= vertical;
                {
                    const SBGeoPoint2D &next = point.Unk005fc190(heading);
                    segment.SetEnds(point.Unk005fc190(previousHeading), next);
                }
                clipped.FUN_0060fca0(screen.FUN_006093f0(segment.Line()));
                if (clipped.FUN_0063b9a0() == 4)
                {
                    segment = *static_cast<const SBGeoSegment2D *>(clipped.FUN_0053bf20());
                    m_draw->FUN_005ecbd0(0, segment.First(), segment.Second(), 0);
                }
                previousHeading = heading;
            }
        }
    }
}

// FUNCTION: GAME 0x004d4ef0
void RHEngine::DisplayNoise(RHnoise *noise, unsigned short startRadius, const SBGeoBoundingBox2D &bounds, float scale)
{
    SBGeoVector2D first;
    SBGeoVector2D second;
    SBGeoSegment2D segment(SBGeoPoint2D(0, 0), SBGeoPoint2D(0, 0));
    SBGeoPoint2D center;
    RHUnk0060fbf0 intersection;
    SBGeoBoundingBox2D view;
    SBDrawViewport viewport;
    {
        SBGeoVector2D offset(bounds.Min());
        view.FUN_00607da0(bounds - offset);
    }
    {
        const float y = noise->m_y;
        center.m_x = noise->m_x;
        center.m_y = y;
        SBGeoVector2D offset(bounds.Min());
        center.FUN_005fc250(offset);
    }
    center.m_x *= scale;
    center.m_y *= scale;
    if (!m_draw->FUN_005e5a00(0, viewport, 0))
        return;
    unsigned short radius = (unsigned short)(noise->m_14 * g_unk0x006ae594);
    for (; startRadius < radius; startRadius += 20)
        RHDrawManager::mpDrawManager->DrawEllipse(viewport, SBGeoPoint2D(noise->m_x, noise->m_y), startRadius, 0xffff);
    for (short height = radius - 1; height > 1 - radius && height > -noise->m_16; height -= 20)
    {
        unsigned short width = (unsigned short)sqrt((double)(int)((unsigned)radius * radius - height * height));
        RHDrawManager::mpDrawManager->DrawEllipse(viewport, SBGeoPoint2D(noise->m_x, noise->m_y - height), width, 10);
    }
    m_draw->FUN_005e5ea0(viewport);
}

// FUNCTION: GAME 0x004d52d0
void RHEngine::FUN_004d52d0(unsigned long surface, const SBGeoBoundingBox2D &bounds, float scale)
{
    unsigned count = m_grid.m_layerCount;
    for (unsigned index = 0; index < count; ++index)
        DisplaySectors(surface, bounds, scale, (unsigned short)index, 0x4000, 0xffff);
}

// FUNCTION: GAME 0x004d5320
void RHEngine::FUN_004d5320(const void *value)
{
    if (*(char *)((char *)this + 0x4b34))
    {
        RHEngineDrawEntry *entry = (RHEngineDrawEntry *)operator new(sizeof(RHEngineDrawEntry));
        *entry = *(const RHEngineDrawEntry *)value;
        ((RHEngineDrawList<void *> *)((char *)this + 0x4bec))->Add(entry);
        ((RHEngineDrawList<unsigned short> *)((char *)this + 0x4c10))->Add(0);
    }
}

// STUB: GAME 0x004d53f0
void RHEngine::FUN_004d53f0(void *surface, const SBGeoBoundingBox2D &bounds, float scale)
{
    SBGeoPoint2D point;
    SBGeoPoint2D corner;
    SBGeoPoint2D first;
    SBGeoPoint2D last;
    SBGeoSegment2D segment(SBGeoPoint2D(0.0f, 0.0f), SBGeoPoint2D(0.0f, 0.0f));
    SBGeoBoundingBox2D box;
    RHUnk0060fbf0 clipped;

    unsigned scaleBits;
    memcpy(&scaleBits, &scale, sizeof(scaleBits));
    unsigned short layerCount = m_grid.m_layerCount;
    for (unsigned layer = 0; (unsigned short)layer < layerCount; ++layer)
        FUN_004d40a0(surface, bounds, scaleBits, layer, 4, 0xdff0);

    unsigned short count = (unsigned short)m_elements.size();
    for (unsigned index = 0; index < count; ++index)
    {
        RHElement *element = m_elements[index];
        unsigned kind = element->m_04 & 3;
        if (!element->m_12 || !(kind == 0 || (element->m_04 & 15) == 9 || kind == 2 ||
            (kind == 3 && static_cast<RHElementObject *>(element)->m_b0 != 10)))
            continue;

        RHSprite *sprite = element->m_50;
        point = sprite->m_20;
        point.m_x -= 3.0f;
        point.m_y -= 3.0f;
        corner.Set(point.m_x + 6.0f, point.m_y + 6.0f);
        box.FUN_00609050(point, corner);
        if (bounds.m_flag && box.m_flag && !(bounds.Value0() > box.Value8() ||
            bounds.Value8() < box.Value0() || bounds.Value4() > box.ValueC() || bounds.ValueC() < box.Value4()))
        {
            box = bounds.FUN_006092c0(box);
            box -= SBGeoVector2D(bounds.Min());
            if (scale != 1.0f)
            {
                box.SetValue0(box.Value0() * scale);
                box.SetValue4(box.Value4() * scale);
                box.SetValue8(box.Value8() * scale);
                box.SetValueC(box.ValueC() * scale);
            }
            m_draw->FUN_005e61e0(0, &box, 0xf800, 0);
        }

        point = SBGeoPoint2D(sprite->m_c.x, sprite->m_c.y);
        point.m_x -= 2.0f;
        point.m_y -= 2.0f;
        corner.Set(point.m_x + 4.0f, point.m_y + 4.0f);
        box.FUN_00609050(point, corner);
        if (bounds.m_flag && box.m_flag && !(bounds.Value0() > box.Value8() ||
            bounds.Value8() < box.Value0() || bounds.Value4() > box.ValueC() || bounds.ValueC() < box.Value4()))
        {
            box = bounds.FUN_006092c0(box);
            box -= SBGeoVector2D(bounds.Min());
            if (scale != 1.0f)
            {
                box.SetValue0(box.Value0() * scale);
                box.SetValue4(box.Value4() * scale);
                box.SetValue8(box.Value8() * scale);
                box.SetValueC(box.ValueC() * scale);
            }
            m_draw->FUN_005e61e0(0, &box, 0, 0);
        }

        point.Set(sprite->m_c.x, sprite->m_c.y);
        corner = point;
        corner.m_y -= sprite->m_c.z;
        segment.First() = point;
        segment.Second() = corner;
        clipped.FUN_0060fca0(bounds.FUN_006093f0(segment.Line()));
        if (clipped.FUN_0063b9a0() == 4)
        {
            const RHMobileUnk006100e0 *line = static_cast<const RHMobileUnk006100e0 *>(clipped.FUN_0053bf20());
            first = line->Unk005fc110(bounds.Min());
            last = line->Second().Unk005fc110(bounds.Min());
            if (scale != 1.0f)
            {
                first.m_x *= scale;
                first.m_y *= scale;
                last.m_x *= scale;
                last.m_y *= scale;
            }
            m_draw->FUN_005ecbd0(0, first, last, 0xff);
        }
    }
}

#include "RHRepulsivePoint.h"
#include "RHRepulsivePointList.h"

extern float g_unk0x006777c4;

DECOMP_SIZE_ASSERT(RHRepulsivePointList, 0x24)
DECOMP_SIZE_ASSERT(RHRepulsiveLineList, 0x24)
DECOMP_SIZE_ASSERT(SBDrawViewport, 0x18)

// STUB: GAME 0x004d5e90
void RHEngine::DisplayActorInfo(unsigned long, const SBGeoBoundingBox2D &bounds, float scale)
{
    RHRepulsiveLineList lines;
    RHRepulsivePointList points;
    SBGeoPoint2D origin;
    SBGeoPoint2D corner;
    SBGeoPoint2D first;
    SBGeoPoint2D second;
    SBGeoSegment2D segment(SBGeoPoint2D(0.0f, 0.0f), SBGeoPoint2D(0.0f, 0.0f));
    SBGeoBoundingBox2D box;
    RHUnk0060fbf0 clipped;
    SBDrawViewport viewport;

    unsigned short count = (unsigned short)m_elements.size();
    for (unsigned index = 0; (unsigned short)index < count; ++index)
    {
        RHElement *element = m_elements[(unsigned short)index];
        if (!element->m_12)
            continue;
        unsigned kind = element->m_04 & 3;
        if (kind == 2 || (kind != 0 && kind != 3 && element->m_elementType != 5 && element->m_elementType != 9))
            continue;

        if ((element->m_04 & 7) == 4)
        {
            RHUnk00613e90 pose;
            element->FUN_004621d0(pose);
            float groundY = pose.y - pose.z;
            origin.m_x = pose.x - 2.0f;
            origin.m_y = groundY - 2.0f;
            corner.m_x = origin.m_x + g_unk0x006777c4;
            corner.m_y = origin.m_y + g_unk0x006777c4;
            box.FUN_00609050(origin, corner);
            if ((unsigned char)bounds.FUN_00608f10(&box))
            {
                box.FUN_00607da0(bounds.FUN_006092c0(box));
                {
                    SBGeoVector2D offset(bounds.Min());
                    box -= offset;
                }
                if (scale != 1.0f)
                {
                    box.m_flag = true;
                    box.m_p0.m_x *= scale;
                    box.m_p0.m_y *= scale;
                    box.m_p1.m_x *= scale;
                    box.m_p1.m_y *= scale;
                }
                m_draw->FUN_005e61e0(0, &box, 0xaffa, 0);
            }

            static_cast<RHElementActor *>(element)->FUN_00478c20(pose, 0);
            groundY = pose.y - pose.z;
            origin.m_x = pose.x - 1.0f;
            origin.m_y = groundY - 1.0f;
            corner.m_x = origin.m_x + 2.0f;
            corner.m_y = origin.m_y + 2.0f;
            box.FUN_00609050(origin, corner);
            if ((unsigned char)bounds.FUN_00608f10(&box))
            {
                box.FUN_00607da0(bounds.FUN_006092c0(box));
                {
                    SBGeoVector2D offset(bounds.Min());
                    box -= offset;
                }
                if (scale != 1.0f)
                {
                    box.m_flag = true;
                    box.m_p0.m_x *= scale;
                    box.m_p0.m_y *= scale;
                    box.m_p1.m_x *= scale;
                    box.m_p1.m_y *= scale;
                }
                m_draw->FUN_005e61e0(0, &box, 0xfc00, 0);
            }
        }

        unsigned movement = element->m_04 & 3;
        if (movement != 1 && movement != 2 && movement != 3)
        {
            const RHSprite &position = *element->m_50;
            const SBGeoPoint2D &endpoint = position.m_20;
            segment.SetEnds(position.m_3c, endpoint);
            clipped.FUN_0060fca0(bounds.FUN_006093f0(segment.Line()));
            if (clipped.FUN_0063b9a0() == 4)
            {
                first = static_cast<const RHMobileUnk006100e0 *>(clipped.FUN_0053bf20())->Unk005fc110(bounds.Min());
                second = static_cast<const RHMobileUnk006100e0 *>(clipped.FUN_0053bf20())->Second().Unk005fc110(bounds.Min());
                if (scale != 1.0f)
                {
                    first.m_x *= scale;
                    first.m_y *= scale;
                    second.m_x *= scale;
                    second.m_y *= scale;
                }
                m_draw->FUN_005ecbd0(0, first, second, 0xffff);
            }
        }

        segment.SetEnds(element->m_50->GetMoveBoxMap().Min(),
            SBGeoPoint2D(element->m_50->GetMoveBoxMap().Value8(), element->m_50->GetMoveBoxMap().Value4()));
        clipped.FUN_0060fca0(bounds.FUN_006093f0(segment.Line()));
        if (clipped.FUN_0063b9a0() == 4)
        {
            first = static_cast<const RHMobileUnk006100e0 *>(clipped.FUN_0053bf20())->Unk005fc110(bounds.Min());
            second = static_cast<const RHMobileUnk006100e0 *>(clipped.FUN_0053bf20())->Second().Unk005fc110(bounds.Min());
            if (scale != 1.0f)
            {
                first.m_x *= scale;
                first.m_y *= scale;
                second.m_x *= scale;
                second.m_y *= scale;
            }
            m_draw->FUN_005ecbd0(0, first, second, element->m_12 ? 0xffff : 0xfa00);
        }

        segment.SetEnds(SBGeoPoint2D(element->m_50->GetMoveBoxMap().Value8(), element->m_50->GetMoveBoxMap().Value4()),
            element->m_50->GetMoveBoxMap().Max());
        clipped.FUN_0060fca0(bounds.FUN_006093f0(segment.Line()));
        if (clipped.FUN_0063b9a0() == 4)
        {
            first = static_cast<const RHMobileUnk006100e0 *>(clipped.FUN_0053bf20())->Unk005fc110(bounds.Min());
            second = static_cast<const RHMobileUnk006100e0 *>(clipped.FUN_0053bf20())->Second().Unk005fc110(bounds.Min());
            if (scale != 1.0f)
            {
                first.m_x *= scale;
                first.m_y *= scale;
                second.m_x *= scale;
                second.m_y *= scale;
            }
            m_draw->FUN_005ecbd0(0, first, second, element->m_12 ? 0xffff : 0xfa00);
        }

        segment.SetEnds(element->m_50->GetMoveBoxMap().Max(),
            SBGeoPoint2D(element->m_50->GetMoveBoxMap().Value0(), element->m_50->GetMoveBoxMap().ValueC()));
        clipped.FUN_0060fca0(bounds.FUN_006093f0(segment.Line()));
        if (clipped.FUN_0063b9a0() == 4)
        {
            first = static_cast<const RHMobileUnk006100e0 *>(clipped.FUN_0053bf20())->Unk005fc110(bounds.Min());
            second = static_cast<const RHMobileUnk006100e0 *>(clipped.FUN_0053bf20())->Second().Unk005fc110(bounds.Min());
            if (scale != 1.0f)
            {
                first.m_x *= scale;
                first.m_y *= scale;
                second.m_x *= scale;
                second.m_y *= scale;
            }
            m_draw->FUN_005ecbd0(0, first, second, element->m_12 ? 0xffff : 0xfa00);
        }

        segment.SetEnds(SBGeoPoint2D(element->m_50->GetMoveBoxMap().Value0(), element->m_50->GetMoveBoxMap().ValueC()),
            element->m_50->GetMoveBoxMap().Min());
        clipped.FUN_0060fca0(bounds.FUN_006093f0(segment.Line()));
        if (clipped.FUN_0063b9a0() == 4)
        {
            first = static_cast<const RHMobileUnk006100e0 *>(clipped.FUN_0053bf20())->Unk005fc110(bounds.Min());
            second = static_cast<const RHMobileUnk006100e0 *>(clipped.FUN_0053bf20())->Second().Unk005fc110(bounds.Min());
            if (scale != 1.0f)
            {
                first.m_x *= scale;
                first.m_y *= scale;
                second.m_x *= scale;
                second.m_y *= scale;
            }
            m_draw->FUN_005ecbd0(0, first, second, element->m_12 ? 0xffff : 0xfa00);
        }

        points.RemoveAll();
        lines.RemoveAll();
        if ((element->m_04 & 3) != 0 || !static_cast<RHElementActor *>(element)->m_110)
        {
            if (!m_draw->FUN_005e5a00(0, viewport, 0))
                return;
            element->GetRepulsiveObjects(points, lines, 0);
            if ((unsigned short)points.Count() != 0)
            {
                unsigned current = 0;
                unsigned remaining = (unsigned short)points.Count();
                do
                {
                    RHUnk00520ae0 *point = points.At(current);
                    float innerRadius = point->m_24;
                    float outerRadius = point->m_30;
                    RHDrawManager::mpDrawManager->DrawCircle(viewport, *point, (unsigned short)outerRadius, 0xffff);
                    RHDrawManager::mpDrawManager->DrawCircle(viewport, *point, (unsigned short)innerRadius, 0xdddd);
                    ++current;
                } while (--remaining != 0);
            }
            m_draw->FUN_005e5ea0(viewport);
        }

        origin = element->FUN_00462920();
        origin.m_x -= 2.0f;
        origin.m_y -= 2.0f;
        corner.m_x = origin.m_x + g_unk0x006777c4;
        corner.m_y = origin.m_y + g_unk0x006777c4;
        box.FUN_00609050(origin, corner);
        if ((unsigned char)bounds.FUN_00608f10(&box))
        {
            box.FUN_00607da0(bounds.FUN_006092c0(box));
            {
                SBGeoVector2D offset(bounds.Min());
                box -= offset;
            }
            if (scale != 1.0f)
            {
                box.m_flag = true;
                box.m_p0.m_x *= scale;
                box.m_p0.m_y *= scale;
                box.m_p1.m_x *= scale;
                box.m_p1.m_y *= scale;
            }
            m_draw->FUN_005e61e0(0, &box, 0xffff, 0);
        }

        segment.SetEnds(element->m_50->m_20,
            element->m_50->m_20.Unk005fc190(10.0f * element->FUN_004135b0()));
        clipped.FUN_0060fca0(bounds.FUN_006093f0(segment.Line()));
        if (clipped.FUN_0063b9a0() == 4)
        {
            first = static_cast<const RHMobileUnk006100e0 *>(clipped.FUN_0053bf20())->Unk005fc110(bounds.Min());
            second = static_cast<const RHMobileUnk006100e0 *>(clipped.FUN_0053bf20())->Second().Unk005fc110(bounds.Min());
            if (scale != 1.0f)
            {
                first.m_x *= scale;
                first.m_y *= scale;
                second.m_x *= scale;
                second.m_y *= scale;
            }
            m_draw->FUN_005ecbd0(0, first, second, 0);
        }
    }
}

// FUNCTION: GAME 0x004d7460
void RHEngine::FUN_004d7460(void *, void *, float)
{
    char *actor = *(char **)((char *)this + 0xd4);
    if (actor != 0 && (*(unsigned *)(actor + 4) & 0xf) == 4)
        ((RHUnk00422c40 *)(actor + 0x49c + (*(int **)(actor + 0x49c))[1]))->FUN_00422c40();
}

#include "SBUIInputFieldDraw.h"

DECOMP_STATIC_ASSERT(offsetof(RHElementActorNPC, m_50) == 0x50)

// STUB: GAME 0x004d7490
void RHEngine::FUN_004d7490(unsigned long, SBGeoBoundingBox2D &view, float scale)
{
    typedef int CompanyOffsetIsValid[offsetof(RHElementActorSoldier, m_unkA3c) == 0xa3c ? 1 : -1];

    SBGeoPoint2D position;
    SBGeoBoundingBox2D labelBox;
    RHTitbits *titbits = g_unk0x6c10e8;
    SBUIInputFieldDrawUnk draw;

    unsigned short count = m_soldiers.size();
    if (count > 0)
    {
        unsigned remaining = count;
        unsigned index = 0;
        do
        {
            RHElementActorSoldier *soldier = m_soldiers[index++];
            position = *(const SBGeoPoint2D *)((const char *)soldier->RHElement::m_50 + 0x24);
            labelBox.m_flag = true;
            labelBox.m_p0.m_x = position.m_x - 20.0f;
            labelBox.m_p1.m_x = position.m_x + 20.0f;
            labelBox.m_p0.m_y = position.m_y;
            labelBox.m_p1.m_y = position.m_y + 20.0f;
            if (view.FUN_006084a0(labelBox))
            {
                labelBox -= SBGeoVector2D(view.m_p0);
                if (scale != 1.0f)
                    labelBox.FUN_006091d0(scale);
                unsigned short buffer[6];
                unsigned short company = soldier->Company();
                // STRING: GAME 0x006af604
                swprintf(buffer, L"%d", (unsigned)company);
                std::wstring label(buffer);
                titbits->RenderText(label, labelBox, 2);
            }
        } while (--remaining);
    }
}

// STUB: GAME 0x004d5ba0
void RHEngine::FUN_004d5ba0(void *actor, float alpha, int first, int second, int third, int fourth)
{
    SBGeoPoint2D start;
    SBGeoPoint2D end;
    SBGeoPoint2D point;
    SBGeoVector2D extent;
    SBGeoBoundingBox2D box;

    point = (*(const SBGeoPoint2D *)((const char *)(*(const void **)((char *)actor + 0x50)) + 0x24))
        .Unk005fc190(SBGeoVector2D(-10.0f, (float)(unsigned short)first));
    point.m_x = (float)(unsigned short)(int)point.m_x;
    point.m_y = (float)(unsigned short)(int)point.m_y;
    extent.m_x = 20.0f;
    extent.m_y = 0.0f;
    float factor = alpha;

    int index = 0;
    int count = 3;
    do
    {
        unsigned short color;
        switch (index)
        {
        case 0:
            start = point;
            end = point.Unk005fc190(extent);
            end.m_y += 3.0f;
            color = m_draw->Unk(0, 0, 0);
            break;
        case 1:
            end = point.Unk005fc190(factor * extent);
            end.m_y += 1.0f;
            color = m_draw->Unk(second, third, fourth);
            break;
        case 2:
            start.m_y += 1.0f;
            end.m_y += 2.0f;
            color = m_draw->Unk((unsigned char)second / 2, (unsigned char)third / 2,
                (unsigned char)fourth / 2);
            break;
        }
        box.FUN_00609050(start, end);
        RHDrawManager::mpDrawManager->FillBox(box, color);
        ++index;
    } while (--count);
}

// FUNCTION: GAME 0x004d5a90
void RHEngine::FUN_004d5a90(void *actor)
{
    RHUnk004d5a90Actor *value = (RHUnk004d5a90Actor *)actor;
    float alpha;
    if ((float)value->v51() / (float)value->v52() > 1.0f)
        alpha = 1.0f;
    else
        alpha = (float)value->v51() / (float)value->v52();
    FUN_004d5ba0(actor, alpha, 8, 0xff, 0, 0);
    if ((*(unsigned *)((char *)actor + 4) & 0x1f) != 4)
    {
        float percent = (float)(100 - *(unsigned short *)((char *)actor + 0x1cc)) * 0.01f;
        FUN_004d5ba0(actor, 0.0f > percent ? 0.0f : percent, 0xc, 3, 0xcd, 0xff);
    }
}

// FUNCTION: GAME 0x004d7800
void RHEngine::FUN_004d7800(unsigned long surface, const SBGeoBoundingBox2D &bounds, float scale)
{
    FUN_004d3e90(surface, bounds, scale, 0, 2, 0xffff);
}

// FUNCTION: GAME 0x004d7820
void RHEngine::FUN_004d7820(unsigned long surface, const SBGeoBoundingBox2D &bounds, float scale)
{
    FUN_004d3e90(surface, bounds, scale, 0, 4, 0xffff);
    void *pc = *(void **)((char *)this + 0xd4);
    if (pc)
    {
        RHUnk005a3450 *obstacle = *(RHUnk005a3450 **)(*(char **)((char *)pc + 0x50) + 0xec);
        if (obstacle)
            obstacle->FUN_005a5060(*(SBDrawManager **)((char *)this + 0xdc), surface, bounds, scale, 0xfa00);
    }
}

extern float g_unk0x006777c4;

static __forceinline void SetDebugEndpoints(SBGeoSegment2D &segment, const SBGeoPoint2D &first, const SBGeoPoint2D &second)
{
    segment.First() = first;
    segment.Second() = second;
}

// STUB: GAME 0x004d7f40
void RHEngine::DisplayFreeShadowPolygon(const SBGeoBoundingBox2D &bounds, float scale)
{
    SBGeoPoint2D first;
    SBGeoPoint2D second;
    RHUnk00613e90 impact;
    SBGeoSegment2D segment(SBGeoPoint2D(0, 0), SBGeoPoint2D(0, 0));
    RHUnk0060fbf0 clipped;
    RHShadowPolygon *&shadow = *reinterpret_cast<RHShadowPolygon **>((char *)this + 0x43f4);
    RHUnk00613e90 &probe = *reinterpret_cast<RHUnk00613e90 *>((char *)this + 0x4bd0);
    RHviewParameters &view = *reinterpret_cast<RHviewParameters *>((char *)this + 0x4b40);
    RHFastFindGrid &grid = *reinterpret_cast<RHFastFindGrid *>((char *)this + 0x11c);
    SBDrawManager *&draw = m_draw;
    shadow->DisplayDebug(bounds, scale, 0, probe, view, 0);
    SetDebugEndpoints(segment, SBGeoPoint2D(probe.x, probe.y),
                      SBGeoPoint2D(probe.x, probe.y - probe.z));
    clipped.FUN_0060fca0(bounds.FUN_006093f0(segment.Line()));
    if (clipped.FUN_0063b9a0() == 4)
    {
        void *blocker;
        unsigned color;
        float x = probe.x;
        float y = probe.y;
        if (!grid.FUN_004f2d10(RHUnk00613e90(x, y, 1000.0f), probe.z, impact, blocker, 2))
        {
            if (blocker)
                static_cast<RHUnk005a3450 *>(blocker)->FUN_005a5060(draw, 0, bounds, scale, 0xfa00);
            color = 0xfa00;
        }
        else
            color = 0xffff;
        first = static_cast<const SBGeoSegment2D *>(clipped.FUN_0053bf20())->First().Unk005fc110(bounds.Min());
        second = static_cast<const SBGeoSegment2D *>(clipped.FUN_0053bf20())->Second().Unk005fc110(bounds.Min());
        if (scale != 1.0f)
        {
            first.m_x *= scale;
            first.m_y *= scale;
            second.m_x *= scale;
            second.m_y *= scale;
        }
        draw->FUN_005ecbd0(0, first, second, color);
        if ((unsigned short)color == 0xffff && !grid.FUN_004f2d10(probe, -1.0f, impact, blocker, 2))
        {
            SBGeoBoundingBox2D marker(
                SBGeoPoint2D(impact.y - g_unk0x006777c4, impact.y - impact.z - g_unk0x006777c4),
                SBGeoPoint2D(impact.y + g_unk0x006777c4, impact.y - impact.z + g_unk0x006777c4));
            if (bounds.FUN_006084a0(marker))
            {
                marker -= SBGeoVector2D(bounds.Min());
                if (scale != 1.0f)
                {
                    marker.SetValue0(marker.Value0() * scale);
                    marker.SetValue8(marker.Value8() * scale);
                    marker.SetValue4(marker.Value4() * scale);
                    marker.SetValueC(marker.ValueC() * scale);
                }
                draw->FUN_005e61e0(0, &marker, 0xff, 0);
            }
        }
    }
    if (m_showSightRadius)
        shadow->FUN_0058ea70();
}

class RHUnk004d96d0
{
public:
    SBGeoVector2D FUN_004d96d0() const;
};

class RHUnk004d96a0
{
public:
    SBGeoVector2D FUN_004d96a0() const;
};

#include "RHElementMobileCore.h"
#include "sbgeo_00610600.h"

// FUNCTION: GAME 0x004c1ee0
void RHEngineMissionCalls::FUN_004c1ee0(SBFile &file)
{
    FUN_005e1d50(file, 0x54494e47, 3);
    unsigned short count;
    file.Access(&count, 2);
    for (unsigned short i = 0; i < count; ++i)
    {
        RHElementMobile *actor = new RHElementMobile;
        actor->InitializeFromMissionStream(file);
        ((RHEngine *)this)->AddElement(actor, true, true);
    }
    FUN_005e20c0(file);
}

DECOMP_SIZE_ASSERT(RHElementMobile, 0x270)
DECOMP_STATIC_ASSERT(offsetof(RHElementMobile, m_children) == 0xac)

// TEMPLATE: GAME 0x004582d0 FOLDED
// ?insert@?$vector@PAVRHElement@@V?$allocator@PAVRHElement@@@std@@@std@@QAEXPAPAVRHElement@@IABQAV3@@Z

// TEMPLATE: GAME 0x004582d0 FOLDED
// ?insert@?$vector@PAVRHElementActorPC@@V?$allocator@PAVRHElementActorPC@@@std@@@std@@QAEXPAPAVRHElementActorPC@@IABQAV3@@Z

// TEMPLATE: GAME 0x004582d0 FOLDED
// ?insert@?$vector@PAVRHElementActorHuman@@V?$allocator@PAVRHElementActorHuman@@@std@@@std@@QAEXPAPAVRHElementActorHuman@@IABQAV3@@Z

// TEMPLATE: GAME 0x004582d0 FOLDED
// ?insert@?$vector@PAVRHElementActorNPC@@V?$allocator@PAVRHElementActorNPC@@@std@@@std@@QAEXPAPAVRHElementActorNPC@@IABQAV3@@Z

// TEMPLATE: GAME 0x004582d0 FOLDED
// ?insert@?$vector@PAVRHElementActorSoldier@@V?$allocator@PAVRHElementActorSoldier@@@std@@@std@@QAEXPAPAVRHElementActorSoldier@@IABQAV3@@Z

// TEMPLATE: GAME 0x004582d0 FOLDED
// ?insert@?$vector@PAVRHElementMobile@@V?$allocator@PAVRHElementMobile@@@std@@@std@@QAEXPAPAVRHElementMobile@@IABQAV3@@Z

// TEMPLATE: GAME 0x004fe420 FOLDED
// ?_Ucopy@?$vector@PAVRHElement@@V?$allocator@PAVRHElement@@@std@@@std@@IAEPAPAVRHElement@@PBQAV3@0PAPAV3@@Z

// TEMPLATE: GAME 0x004fe450 FOLDED
// ?_Ufill@?$vector@PAVRHElement@@V?$allocator@PAVRHElement@@@std@@@std@@IAEXPAPAVRHElement@@IABQAV3@@Z

// TEMPLATE: GAME 0x005008e0 FOLDED
// ?_Destroy@?$vector@PAVRHElement@@V?$allocator@PAVRHElement@@@std@@@std@@IAEXPAPAVRHElement@@0@Z

// LIBRARY: GAME 0x0059fbc0 FOLDED
// ?size@?$vector@PAVRHElement@@V?$allocator@PAVRHElement@@@std@@@std@@QBEIXZ

template<class T>
static __forceinline void AppendEngineElement(RHEngineElementArray<T> &elements, T *const &element)
{
    typedef std::vector<unsigned long> PointerWords;
    PointerWords &words = reinterpret_cast<PointerWords &>(elements);
    unsigned long *(PointerWords::*insert)(unsigned long *, const unsigned long &) = &PointerWords::insert;
    (words.*insert)(words.end(), reinterpret_cast<const unsigned long &>(element));
    elements.m_changed = true;
}

// STUB: GAME 0x004d8460
void RHEngine::AddElement(RHElement *element, bool initialize, bool registerElement)
{
    if (registerElement)
        AppendEngineElement(m_elements, element);
    if (initialize)
        FUN_00570850(element);
    if ((element->m_04 & 3) == 1)
    {
        if ((element->m_04 & 15) == 1 && element->m_50->m_c.z == 0.0f)
        {
            AppendEngineElement(m_groundFX, static_cast<RHElementFX *>(element));
        }
        else if (static_cast<RHElementFX *>(element)->m_d4.FUN_00610f30() == 0)
        {
            RHElement *effect = element;
            m_activeElements.Add(effect);
        }
        else
            AppendEngineElement(m_fx, static_cast<RHElementFX *>(element));
        return;
    }
    RHEngineElementArray<RHElement> &activeElements = m_activeElements;
    typedef std::vector<unsigned long> PointerWords;
    PointerWords &words = reinterpret_cast<PointerWords &>(activeElements);
    unsigned long *(PointerWords::*insert)(unsigned long *, const unsigned long &) = &PointerWords::insert;
    (words.*insert)(words.end(), reinterpret_cast<const unsigned long &>(element));
    RHElement *registered = *static_cast<RHElement *volatile *>(&element);
    activeElements.m_changed = true;
    unsigned kind = registered->m_04 & 3;
    if (kind == 0)
    {
        AppendEngineElement(m_actors, static_cast<RHElementActor *>(registered));
        if ((element->m_04 & 15) == 12)
        {
            RHElementActorPC *pc = static_cast<RHElementActorPC *>(element);
            m_pcs.AddChild(pc);
            m_teamHumans[0].AddChild(pc);
            return;
        }
        if ((element->m_04 & 15) == 4)
        {
            m_npcs.AddChild(static_cast<RHElementActorNPC *>(element));
            if (element->m_kind5 == 20)
            {
                RHElementActorSoldier *soldier = static_cast<RHElementActorSoldier *>(element);
                m_soldiers.AddChild(soldier);
                m_teamHumans[soldier->DetectionCamp()].AddChild(soldier);
                m_teamSoldiers[soldier->DetectionCamp()].AddChild(soldier);
            }
        }
    }
    else if (kind == 2)
    {
        RHElementMobile *mobile = static_cast<RHElementMobile *>(registered);
        m_mobiles.AddChild(mobile);
        const unsigned mobileCount = mobile->m_children.size();
        for (unsigned mobileIndex = 0; mobileIndex < mobileCount; ++mobileIndex)
        {
            m_elements.AddChild((RHElement *)mobile->m_children[mobileIndex]);
            RHElement *child = (RHElement *)mobile->m_children[mobileIndex];
            activeElements.InsertCount(activeElements.end(), 1, child);
            activeElements.m_changed = true;
        }
    }
}

// STUB: GAME 0x004d88e0
bool RHEngine::RemoveElement(RHElement *element, bool uninitialize, bool deferred)
{
    *(char *)((char *)element + 0x12) = 0;
    if (deferred)
        return true;
    m_elements.Remove(element);
    if (uninitialize)
        FUN_00570900(element);
    if ((unsigned char)(*(unsigned *)((char *)element + 4) & 3) == 1)
    {
        if ((unsigned char)(*(unsigned *)((char *)element + 4) & 15) == 1 &&
            *(float *)(*(char **)((char *)element + 0x50) + 0x18) == 0.0f)
            m_groundFX.Remove((RHElementFX *)element);
        else
            m_fx.Remove((RHElementFX *)element);
    }
    else
    {
        m_activeElements.Remove(element);
        if ((*(unsigned *)((char *)element + 4) & 3) == 0)
        {
            m_actors.Remove((RHElementActor *)element);
            if ((*(unsigned *)((char *)element + 4) & 15) == 12)
            {
                m_pcs.Remove((RHElementActorPC *)element);
                m_teamHumans[0].Remove((RHElementActorHuman *)element);
            }
            else if ((*(unsigned *)((char *)element + 4) & 15) == 4)
            {
                m_npcs.Remove((RHElementActorNPC *)element);
                if ((unsigned char)(*(unsigned *)((char *)element + 4) & 31) == 20)
                {
                    RHElementActorSoldier *soldier = (RHElementActorSoldier *)element;
                    RHEngineElementArray<RHElementActorSoldier> &soldiers = m_soldiers;
                    unsigned count = soldiers.VolatileSize();
                    for (unsigned index = 0; index < count; ++index)
                    {
                        if (soldiers[index] == soldier)
                        {
                            soldiers.EraseIndex(index);
                            break;
                        }
                    }
                    int team = ((RHEngineExtendedMissionElementCalls *)soldier)->Unk130();
                    RHEngineElementArray<RHElementActorHuman> &humans = m_teamHumans[team];
                    RHElementActorHuman *human = static_cast<RHElementActorHuman *>(element);
                    unsigned humanCount = humans.VolatileSize();
                    for (unsigned humanIndex = 0; humanIndex < humanCount; ++humanIndex)
                    {
                        if (humans[humanIndex] == human)
                        {
                            typedef std::vector<RHElementActorHuman *> Values;
                            RHElementActorHuman **(Values::*eraseOne)(RHElementActorHuman **) = &Values::erase;
                            (humans.*eraseOne)(&humans.at(humanIndex));
                            humans.m_changed = true;
                            break;
                        }
                    }
                    m_teamSoldiers[team].Remove(soldier);
                }
            }
        }
        else if ((*(unsigned *)((char *)element + 4) & 3) == 2)
        {
            RHElementMobile *mobile = (RHElementMobile *)element;
            m_mobiles.Remove(mobile);
            unsigned count = mobile->m_children.size();
            for (unsigned index = 0; index < count; ++index)
            {
                RHElement *child = (RHElement *)mobile->m_children[index];
                m_activeElements.Remove(child);
                m_elements.Remove(child);
            }
        }
    }
    return true;
}

// FUNCTION: GAME 0x004d8fd0
void RHEngine::FUN_004d8fd0(RHPCDescription *description)
{
    RHElementActorPC *actor = GetPC(description);
    RHUnk00546050()->RHUnk005460c0(RHUnk00549250(18, actor));
    *(char *)((char *)actor + 0x4e8) = 0;
    RHUnk00546050()->RHUnk005460c0(RHUnk00549250(12, actor));
    RemoveElement((RHElement *)actor, false, true);
}

class RHEngineFollowDispatch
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
    virtual void V24() = 0;
    virtual void V28() = 0;
    virtual void V2c() = 0;
    virtual void V30() = 0;
    virtual void V34() = 0;
    virtual void V38() = 0;
    virtual void V3c() = 0;
    virtual void V40() = 0;
    virtual void V44() = 0;
    virtual bool V48() = 0;
};

SBGeoVector2D operator*(float factor, const SBGeoVector2D &point);

// FUNCTION: GAME 0x004d90b0
void RHEngine::SelectFollowElement(RHElementActor *actor)
{
    SBGeoPoint2D offset;
    if (actor)
    {
        SBGeoBoundingBox2D view;
        SBGeoPoint2D &camera = *(SBGeoPoint2D *)((char *)this + 0x4738);
        float &zoom = *(float *)((char *)this + 0x475c);
        view.SetMin(camera);
        view.SetMax(camera.Unk005fc190(operator*(1.0f / zoom,
            ((SBGeoPoint2D *)((char *)this + 0x4728))->Unk005fc190(SBGeoVector2D(0.0f, -80.0f)))));
        if (!((RHEngineFollowDispatch *)actor)->V48() && !*((char *)actor + 0x1ce))
        {
            *(RHElementActor **)((char *)this + 0xd8) = actor;
            offset = FUN_005fc580(((SBGeoPoint2D *)(*(char **)((char *)actor + 0x50) + 0x24))->Unk005fc110(camera), zoom);
            if (!view.FUN_00608400(*(SBGeoPoint2D *)(*(char **)((char *)actor + 0x50) + 0x24)))
                FUN_004c8120(actor);
            offset = FUN_005fc580(((SBGeoPoint2D *)(*(char **)((char *)actor + 0x50) + 0x24))->Unk005fc110(camera), zoom);
            *(SBGeoPoint2D *)((char *)this + 0x476c) = offset;
            *((char *)this + 0x4719) = true;
            m_followTicks = 0;
        }
    }
    else
        *((char *)this + 0x4719) = false;
}

#include "RHSequenceTimedCalls.h"
class RHUnk6c1040;
extern RHUnk6c1040 *g_unk0x6c1040;

// FUNCTION: GAME 0x004d9330
void RHEngine::SelectViewElement(RHElementActor *actor, bool flag)
{
    if (g_unk0x006c068d && actor)
    {
        RHUnk005861c0 *element = new RHUnk005861c0(1, 0x26, actor, 10000, 0);
        RHSequenceManager::Instance()->Unk0058a940("", 0, element);
        return;
    }
    if (!actor && flag != true)
    {
        m_0068->RHUnk005460c0(RHUnk5490f0(27));
        return;
    }
    m_focusElement = actor;
}

#include "RHElementAreaShape.h"

// FUNCTION: GAME 0x004d9420
void RHEngine::FUN_004d9420()
{
    struct Kind3 { unsigned value : 3; };
    struct Kind2 { unsigned value : 2; };
    SBGeoVector2D direction;
    RHElement *actor;
    for (short index = (short)(m_elements.size() - 1); index > 0; --index)
    {
        RHElement *element = m_elements[index];
        bool isActor = ((Kind3 *)((char *)element + 4))->value == 4;
        if (isActor)
            actor = element;
        for (short otherIndex = index - 1; otherIndex >= 0; --otherIndex)
        {
            RHElement *other = m_elements[otherIndex];
            if (!isActor)
            {
                if (((Kind3 *)((char *)other + 4))->value != 4)
                    continue;
                actor = other;
                other = element;
            }
            if (((Kind2 *)((char *)other + 4))->value == 2
                && !*(bool *)((char *)other + 0xa8)
                && ((SBGeoBoundingBox2D *)((char *)other + 0x128))->FUN_00608400(*(SBGeoPoint2D *)(*(char **)((char *)actor + 0x50) + 0x24))
                && ((RHElementAreaShape *)((char *)other + 0xf0))->FUN_0060c660(*(SBGeoPoint2D *)(*(char **)((char *)actor + 0x50) + 0x24)))
            {
                direction = ((RHUnk004d96a0 *)other)->FUN_004d96a0();
                ((RHUnk005fc3b0 *)&direction)->FUN_005fcc50(1.0f);
                ((RHUnk005fc3b0 *)&direction)->FUN_005fc680((const RHUnk005fc3b0 &)((SBGeoPoint2D *)(*(char **)((char *)actor + 0x50) + 0x24))->Unk005fc110(*(SBGeoPoint2D *)(*(char **)((char *)other + 0x50) + 0x24)), 1.0f);
                RHUnk005861c0 *sequence;
                char *position = *(char **)((char *)other + 0x50) + 4;
                if (((SBGeoPoint2D *)(position + 0x20))->FUN_005fc0e0(*(SBGeoPoint2D *)(position + 0x3c)))
                    sequence = new RHUnk005861c0(1, 0x2b, actor, other, (unsigned short)50, (unsigned short)50);
                else
                    sequence = new RHUnk005861c0(1, 0x2b, actor, other, (unsigned short)10, (unsigned short)10);
                RHSequenceManager::Instance()->Unk0058a940("", 0, sequence);
            }
        }
    }
}

// FUNCTION: GAME 0x004d96a0
SBGeoVector2D RHUnk004d96a0::FUN_004d96a0() const
{
    return ((RHUnk004d96d0 *)((char *)*(void **)((char *)this + 0x50) + 4))->FUN_004d96d0();
}

// FUNCTION: GAME 0x004d96d0
SBGeoVector2D RHUnk004d96d0::FUN_004d96d0() const
{
    return ((SBGeoPoint2D *)((char *)this + 0x20))->Unk005fc110(*(SBGeoPoint2D *)((char *)this + 0x3c));
}

#include "RHFastFindPointerArray.h"
#include "RHSectorCore.h"
#include "RHPatchClass.h"

// FUNCTION: GAME 0x004da7a0
void RHEngine::FUN_004da7a0(unsigned long, const SBGeoBoundingBox2D &view, float)
{
    const unsigned gateCount = m_grid.m_gates.size();
    for (unsigned index = 0; index < gateCount; ++index)
    {
        char *gate = (char *)m_grid.m_gates[index];
        if (*(int *)(gate + 4) == 1 && *(int *)(gate + 0x88) != 5 &&
            *(int *)(gate + 0x88) != 4 && *(RHSector **)(gate + 0xac) &&
            ((RHUnkSectorPoints *)((char *)*(RHSector **)(gate + 0xac) + 4))->Unk0060ce80() > 2)
            (*(RHSector **)(gate + 0xac))->DisplayAlpha(0x60d0, 0x60, false);
    }
    const unsigned patchCount = m_grid.m_patches.size();
    for (unsigned patchIndex = 0; patchIndex < patchCount; ++patchIndex)
        ((RHPatch *)m_grid.m_patches[patchIndex])->m_19c = 1;
    const unsigned sectorCount = m_grid.m_sectors.size();
    for (unsigned sectorIndex = 0; sectorIndex < sectorCount; ++sectorIndex)
    {
        RHSector *sector = (RHSector *)((unsigned short)sectorIndex == 0xffff
            ? *(void **)((char *)this + 0x42a0)
            : m_grid.m_sectors[(unsigned short)sectorIndex]);
        if (sector && (sector->m_30 & 0x8000) == 0x8000 &&
            (unsigned char)((RHUnk00608f10 *)&sector->m_3c)->FUN_00608f10((void *)&view))
            sector->DisplayAlpha(0xa5ff50, 0x40, false);
    }
}

#include "RHConsole.h"

// GLOBAL: GAME 0x006c068d
bool g_unk0x006c068d = false;

#include "SBGeoPolyLine2DList.h"

// STUB: GAME 0x004dae10
void RHEngine::FUN_004dae10(unsigned long surface, const SBGeoBoundingBox2D &view, float scale)
{
    unsigned count = m_fx.size();
    for (unsigned index = 0; index < count; ++index)
    {
        RHElementFX *element = m_fx[index];
        SBGeoPolyLine2DList line(*(RHMobileUnk00611360 *)((char *)element + 0xd4));
        unsigned short color = *(bool *)((char *)element + 0x12) ? 0xffff : 0xfa00;
        RHDrawManager::mpDrawManager->DrawPolyLine(line, color);
    }
}

// STUB: GAME 0x004daf70
void RHEngine::DisplayThunderBolts(unsigned long surface, const SBGeoBoundingBox2D &view, float scale)
{
    SBGeoPoint2D target;
    SBGeoPoint2D previous;
    SBGeoPoint2D next;
    SBGeoSegment2D segment(SBGeoPoint2D(0.0f, 0.0f), SBGeoPoint2D(0.0f, 0.0f));
    SBGeoVector2D origin;
    RHUnk0060fbf0 clipped;
    SBGeoPoint2D first;
    SBGeoPoint2D second;
    SBGeoBoundingBox2D clipBox;
    origin = view.Min();
    clipBox.SetMin(view.Min().Unk005fc190(SBGeoVector2D(4.0f, 4.0f)));
    clipBox.SetMax(view.Max().FUN_005fc200(SBGeoVector2D(4.0f, 4.0f)));

    unsigned short count = (unsigned short)m_4aac.size();
    for (unsigned short index = 0; index < count; ++index)
    {
        m_4aac.GoTo(index);
        RHUnk004e4660Entry *bolt = *m_4aac.m_current;
        target = bolt->position;
        for (unsigned short pass = 1; pass <= 2; ++pass)
        {
            previous.Set(target.m_x, 0.0f);
            previous.m_x += (rand() & 0x7f) - 64;
            unsigned short height = (unsigned short)target.m_y;
            unsigned short segments = pass == 1 ? height / 15 : height / 30;
            unsigned short step = height / segments;
            if (segments <= 1)
                continue;
            int part = 1;
            int remaining = segments - 1;
            do
            {
                if (part < segments - 1)
                {
                    next.Set(target.m_x, (float)(step * part));
                    next.m_x += (rand() & 0x3f) - 32;
                    next.m_y += (rand() & 0x1f) - 16;
                }
                else
                    next = target;
                segment.SetEnds(previous, next);
                clipped.FUN_0060fca0(clipBox.FUN_006093f0(segment.Line()));
                if (clipped.FUN_0063b9a0() == 4)
                {
                    segment = *static_cast<const SBGeoSegment2D *>(clipped.FUN_0053bf20());
                    first = segment.First().FUN_005fc200(origin);
                    second = segment.Second().FUN_005fc200(origin);
                    if (scale != 1.0f)
                    {
                        first.m_x *= scale;
                        first.m_y *= scale;
                        second.m_x *= scale;
                        second.m_y *= scale;
                    }
                    m_draw->FUN_005ecbd0(surface, first, second, 0xffff);
                    if (pass == 2)
                        m_draw->FUN_005ecbd0(surface, first.Unk005fc190(SBGeoVector2D(1.0f, 0.0f)),
                            second.Unk005fc190(SBGeoVector2D(1.0f, 0.0f)), 0xffff);
                }
                previous = next;
                ++part;
            } while (--remaining != 0);
        }
        if (bolt->frames-- == 0)
        {
            m_4aac.Seek(index);
            delete *m_4aac.m_current;
            m_4aac.erase(m_4aac.m_current);
            m_4aac.m_dirty = true;
            --count;
            --index;
        }
    }
}

// FUNCTION: GAME 0x004db7a0
bool RHEngine::FUN_004db7a0()
{
    g_unk0x006c068d = !g_unk0x006c068d;
    return g_unk0x006c068d;
}

#include "SBPictureTargaCore.h"

class RHEnginePictureSurfaceCalls
{
public:
    virtual void V00() = 0;
    virtual void V04() = 0;
    virtual void V08() = 0;
    virtual void V0c() = 0;
    virtual void V10() = 0;
    virtual void V14(void *surface, unsigned flags) = 0;
};

// FUNCTION: GAME 0x004da2f0
bool RHEngine::FUN_004da2f0()
{
    SBPictureTarga picture;
    RHEnginePictureSurfaceCalls *destination = (RHEnginePictureSurfaceCalls *)((char *)this + 0xe4);
    destination->V14(*(void **)((char *)this + 0xdc), 0);
    ((SBPicture *)destination)->FUN_00612300(SBGeoVector2D(160.0f, 120.0f), 1);
    return true;
}

// FUNCTION: GAME 0x004db7b0
int RHEngine::FUN_004db7b0(void *actor)
{
    void *state = *(void **)((char *)actor + 0x50);
    return *(int *)((char *)state + 0x8c) == 5 || *(int *)((char *)state + 0x8c) == 4
        || ((unsigned char)(*(unsigned int *)((char *)*(void **)((char *)state + 0xe0) + 0x30) >> 13) & 1) != 0;
}

// FUNCTION: GAME 0x004db7f0
void RHEngine::FUN_004db7f0(SBGeoPoint2D &point)
{
    *(float *)((char *)this + 0x4738) = (float)floor(point.m_x);
    float y = (float)floor(point.m_y);
    *(float *)((char *)this + 0x473c) = y;
    if (*(unsigned int *)((char *)this + 0x475c) == 0x3f000000)
    {
        if ((int)*(float *)((char *)this + 0x4738) & 1)
            *(float *)((char *)this + 0x4738) -= 1.0f;
        if ((int)y & 1)
            *(float *)((char *)this + 0x473c) = y - 1.0f;
    }
}

// FUNCTION: GAME 0x004db880
void RHEngine::FUN_004db880()
{
    std::vector<RHElementMobile *> &mobiles = *(std::vector<RHElementMobile *> *)((char *)this + 0x4978);
    unsigned int count = mobiles.size();
    for (unsigned int index = 0; index < count; ++index)
        mobiles[index]->InitializeSound();
}

// FUNCTION: GAME 0x004db8c0
void RHEngine::FUN_004db8c0(unsigned char value)
{
    unsigned char &current = *(unsigned char *)((char *)this + 0x48c0);
    if (value > current)
        current = value;
}

// FUNCTION: GAME 0x004db8e0
bool RHEngine::FUN_004db8e0(unsigned short index)
{
    RHUnk00546050();
    if (*(float *)((char *)this + 0x4748) == g_unk0x006785d8
        && !*((unsigned char *)this + 0x6d + index))
        return true;
    return false;
}

// FUNCTION: GAME 0x004db920
void RHEngine::FUN_004db920(const void *)
{
    RHMessenger *messenger;
    if (*(bool *)((char *)this + 0x4b3b)
        && !*((unsigned char *)(messenger = RHUnk00546050()) + 0x15)
        && !*((unsigned char *)messenger + 0x19))
    {
        if (*((unsigned char *)RHUnk00546050() + 0x14))
        {
            if (*(float *)((char *)this + 0x4bd8) > 1.0f)
                *(float *)((char *)this + 0x4bd8) -= 1.0f;
        }
        else
        {
            float position = *(float *)((char *)this + 0x4bd4);
            *(float *)((char *)this + 0x4bd4) = position + 1.0f;
        }
        return;
    }
    if (FUN_004db8e0(3))
    {
        *(bool *)((char *)this + 0x471a) = false;
        if (*(unsigned char *)((char *)this + 0x4781) == 1)
        {
            *(unsigned short *)((char *)this + 0x4784) = 0;
            *(unsigned char *)((char *)this + 0x4781) = 0;
        }
        else if (*(unsigned short *)((char *)this + 0x4784) < 31)
            ++*(unsigned short *)((char *)this + 0x4784);
        float speed = ((float *)((char *)this + 0x4818))[*(unsigned short *)((char *)this + 0x4784)]
            / *(float *)((char *)this + 0x475c);
        *(volatile float *)((char *)this + 0x48bc) = speed;
        *(volatile bool *)((char *)this + 0x70) = true;
        int distance = (int)*(float *)((char *)this + 0x48bc);
        float maximum = *(float *)((char *)this + 0x472c);
        distance = abs(distance);
        if (distance > (unsigned short)(maximum * *(float *)((char *)this + 0x475c)))
        {
            FUN_004db8c0(5);
            *(unsigned short *)((char *)this + 0x4782) = 0;
            *(unsigned short *)((char *)this + 0x4784) = 0;
        }
        else
            FUN_004db8c0(2);
    }
}

#include "SBGeoVectorRotation.h"

// FUNCTION: GAME 0x004dba50
void RHEngine::FUN_004dba50(const void *)
{
    RHMessenger *messenger;
    if (*(bool *)((char *)this + 0x4b3b)
        && !*((unsigned char *)(messenger = RHUnk00546050()) + 0x15)
        && !*((unsigned char *)messenger + 0x19))
    {
        if (*((unsigned char *)RHUnk00546050() + 0x14))
            ((RHEngineCameraRotationCalls *)((char *)this + 0x4b88))->FUN_005fc9a0(-0.01f, 1.0f);
        else
            *(float *)((char *)this + 0x4bd0) -= 1.0f;
        return;
    }
    if (FUN_004db8e0(1))
    {
        *(bool *)((char *)this + 0x471a) = false;
        if (*(unsigned char *)((char *)this + 0x4780) == 0)
        {
            *(unsigned short *)((char *)this + 0x4782) = 0;
            *(unsigned char *)((char *)this + 0x4780) = 1;
        }
        else if (*(unsigned short *)((char *)this + 0x4782) < 31)
            ++*(unsigned short *)((char *)this + 0x4782);
        *(float *)((char *)this + 0x48b8) = -(((float *)((char *)this + 0x4798))[*(unsigned short *)((char *)this + 0x4782)]
            / *(float *)((char *)this + 0x475c));
        *(bool *)((char *)this + 0x6e) = true;
        int distance = (int)*(float *)((char *)this + 0x48b8);
        float maximum = *(float *)((char *)this + 0x4728);
        distance = abs(distance);
        if (distance > (unsigned short)(maximum * *(float *)((char *)this + 0x475c)))
        {
            FUN_004db8c0(5);
            *(unsigned short *)((char *)this + 0x4782) = 0;
            *(unsigned short *)((char *)this + 0x4784) = 0;
        }
        else
            FUN_004db8c0(2);
    }
}

// FUNCTION: GAME 0x004dbb70
void RHEngine::FUN_004dbb70(const void *)
{
    RHMessenger *messenger;
    if (*(bool *)((char *)this + 0x4b3b)
        && !*((unsigned char *)(messenger = RHUnk00546050()) + 0x15)
        && !*((unsigned char *)messenger + 0x19))
    {
        if (*((unsigned char *)RHUnk00546050() + 0x14))
            ((RHEngineCameraRotationCalls *)((char *)this + 0x4b88))->FUN_005fc9a0(0.01f, 1.0f);
        else
        {
            float position = *(float *)((char *)this + 0x4bd0);
            *(float *)((char *)this + 0x4bd0) = position + 1.0f;
        }
        return;
    }
    if (FUN_004db8e0(2))
    {
        *(bool *)((char *)this + 0x471a) = false;
        if (*(unsigned char *)((char *)this + 0x4780) == 1)
        {
            *(unsigned short *)((char *)this + 0x4782) = 0;
            *(unsigned char *)((char *)this + 0x4780) = 0;
        }
        else if (*(unsigned short *)((char *)this + 0x4782) < 31)
            ++*(unsigned short *)((char *)this + 0x4782);
        *(float *)((char *)this + 0x48b8) = ((float *)((char *)this + 0x4798))[*(unsigned short *)((char *)this + 0x4782)]
            / *(float *)((char *)this + 0x475c);
        *(bool *)((char *)this + 0x6f) = true;
        int distance = (int)*(float *)((char *)this + 0x48b8);
        float maximum = *(float *)((char *)this + 0x4728);
        distance = abs(distance);
        if (distance > (unsigned short)(maximum * *(float *)((char *)this + 0x475c)))
        {
            FUN_004db8c0(5);
            *(unsigned short *)((char *)this + 0x4782) = 0;
            *(unsigned short *)((char *)this + 0x4784) = 0;
        }
        else
            FUN_004db8c0(2);
    }
}

// FUNCTION: GAME 0x004dbc90
void RHEngine::FUN_004dbc90(const void *)
{
    RHMessenger *messenger;
    if (*(bool *)((char *)this + 0x4b3b)
        && !*((unsigned char *)(messenger = RHUnk00546050()) + 0x15)
        && !*((unsigned char *)messenger + 0x19))
    {
        if (*((unsigned char *)RHUnk00546050() + 0x14))
        {
            float position = *(float *)((char *)this + 0x4bd8);
            *(float *)((char *)this + 0x4bd8) = position + 1.0f;
        }
        else
            *(float *)((char *)this + 0x4bd4) -= 1.0f;
        return;
    }
    if (FUN_004db8e0(0))
    {
        *(bool *)((char *)this + 0x471a) = false;
        if (*(unsigned char *)((char *)this + 0x4781) == 0)
        {
            *(unsigned short *)((char *)this + 0x4784) = 0;
            *(unsigned char *)((char *)this + 0x4781) = 1;
        }
        else if (*(unsigned short *)((char *)this + 0x4784) < 31)
            ++*(unsigned short *)((char *)this + 0x4784);
        *(volatile float *)((char *)this + 0x48bc) = -(((float *)((char *)this + 0x4818))[*(unsigned short *)((char *)this + 0x4784)]
            / *(float *)((char *)this + 0x475c));
        *(volatile bool *)((char *)this + 0x6d) = true;
        int distance = (int)*(float *)((char *)this + 0x48bc);
        float maximum = *(float *)((char *)this + 0x472c);
        distance = abs(distance);
        if (distance > (unsigned short)(maximum * *(float *)((char *)this + 0x475c)))
        {
            FUN_004db8c0(5);
            *(unsigned short *)((char *)this + 0x4782) = 0;
            *(unsigned short *)((char *)this + 0x4784) = 0;
        }
        else
            FUN_004db8c0(2);
    }
}

// FUNCTION: GAME 0x004dbdb0
void RHEngine::FUN_004dbdb0(const void *event)
{
    if (FUN_004c7cf0() && FUN_004c7c90())
    {
        *(bool *)((char *)this + 0x4793) = false;
        *(bool *)((char *)this + 0x4769) = *(const unsigned int *)((const char *)event + 8) > 0;
        if (*(unsigned short *)((char *)this + 0x4782) != 0
            || *(unsigned short *)((char *)this + 0x4784) != 0
            || *(unsigned char *)((char *)this + 0x48c0) == 3
            || *(unsigned char *)((char *)this + 0x48c0) == 4)
        {
            *(bool *)((char *)this + 0x4792) = false;
            *(bool *)((char *)this + 0x4793) = true;
        }
        else if (*(unsigned short *)((char *)this + 0x4898) > 0)
        {
            --*(unsigned short *)((char *)this + 0x4898);
            *(bool *)((char *)this + 0x4791) = true;
            FUN_004db8c0(3);
        }
    }
}

// FUNCTION: GAME 0x004dbe40
void RHEngine::FUN_004dbe40(const void *event)
{
    if (FUN_004c7cd0() && FUN_004c7c90())
    {
        *(bool *)((char *)this + 0x4792) = false;
        *(bool *)((char *)this + 0x4769) = *(const unsigned int *)((const char *)event + 8) > 0;
        if (*(unsigned short *)((char *)this + 0x4782) != 0
            || *(unsigned short *)((char *)this + 0x4784) != 0
            || *(unsigned char *)((char *)this + 0x48c0) == 3
            || *(unsigned char *)((char *)this + 0x48c0) == 4)
        {
            *(bool *)((char *)this + 0x4792) = true;
            *(bool *)((char *)this + 0x4793) = false;
        }
        else if (*(unsigned short *)((char *)this + 0x4898) < 2)
        {
            ++*(unsigned short *)((char *)this + 0x4898);
            *(bool *)((char *)this + 0x4790) = true;
            FUN_004db8c0(3);
        }
    }
}

// FUNCTION: GAME 0x004dbed0
void RHEngine::FUN_004dbed0(const void *event)
{
    unsigned int value = *(const unsigned int *)((const char *)event + 8);
    std::vector<RHEngineActorActionCalls *> &actors = *(std::vector<RHEngineActorActionCalls *> *)((char *)this + 0x4938);
    unsigned int count = actors.size();
    for (unsigned int index = 0; index < count; ++index)
        actors[index]->FUN_00490910(value);
}

// FUNCTION: GAME 0x004dbf20
bool RHEngine::FUN_004dbf20(void *actor, bool additive, bool notify)
{
    typedef RHScriptIter (RHTitbitList::*Erase)(RHScriptIter, RHScriptIter);
    if (!actor)
    {
        RHSectorActorList &selected = *(RHSectorActorList *)((char *)this + 0x49f8);
        (((RHTitbitList &)selected).*(Erase)&RHTitbitList::Clear)(
            ((RHUnk0046eb30 &)selected).FUN_0046eb80(), RHScriptIter(*(RHScriptNode **)((char *)this + 0x49fc)));
        selected.m_valid = 1;
        std::vector<RHElementActor *> &actors = *(std::vector<RHElementActor *> *)((char *)this + 0x4938);
        unsigned count = actors.size();
        for (unsigned index = 0; index < count; ++index)
        {
            RHElementActor *candidate = actors[index];
            if (!FUN_004c7f50(candidate))
                continue;
            if (((RHEngineSequenceDispatchCalls *)candidate)->Unk90())
            {
                if (selected.Unk004b8f80(candidate, true) == -1)
                {
                    selected.insert(selected.begin(), candidate);
                    selected.m_valid = 1;
                }
            }
            else if (selected.Unk004b8f80(candidate, true) == -1)
            {
                selected.insert(RHSectorActorIter(selected.m_head), candidate);
                selected.m_valid = 1;
            }
        }
        if (!*(unsigned *)((char *)this + 0x4a00))
            return false;
    }
    else
    {
        if (!FUN_004c7f50(actor))
            return false;
        if (!additive)
        {
            RHSectorActorList &selected = *(RHSectorActorList *)((char *)this + 0x49f8);
            RHScriptNode *head = *(RHScriptNode **)((char *)this + 0x49fc);
            (((RHTitbitList &)selected).*(Erase)&RHTitbitList::Clear)(RHScriptIter(head->next), RHScriptIter(head));
            selected.m_valid = 1;
        }
        bool front = ((RHEngineSequenceDispatchCalls *)actor)->Unk90();
        RHSectorActorList &selected = *(RHSectorActorList *)((char *)this + 0x49f8);
        if (front)
        {
            if (selected.Unk004b8f80((RHElementActor *const &)actor, true) == -1)
            {
                selected.insert(selected.begin(), (RHElementActor *const &)actor);
                selected.m_valid = 1;
            }
        }
        else if (selected.Unk004b8f80((RHElementActor *const &)actor, true) == -1)
        {
            selected.insert(RHSectorActorIter(selected.m_head), (RHElementActor *const &)actor);
            selected.m_valid = 1;
        }
        if (notify)
            ((RHEngineSequenceDispatchCalls *)actor)->Dispatch(0x0b, 0, 0xff);
    }
    unsigned count = *(unsigned *)((char *)this + 0x4a00);
    if (count > 1)
    {
        RHSectorActorList &selected = *(RHSectorActorList *)((char *)this + 0x49f8);
        for (unsigned index = 0; index < count; ++index)
        {
            selected.Unk005c8e40(index);
            actor = selected.m_cur.m_p->m_data;
            FUN_004dce20(actor);
        }
        (*(RHMessenger **)((char *)this + 0x68))->RHUnk005460c0(RHUnk00549250(0x16, 0, 0));
    }
    else if (count == 1)
    {
        actor = *((RHSectorActorList *)((char *)this + 0x49f8))->begin();
        int action = *(int *)((char *)actor + 0x500);
        (*(RHMessenger **)((char *)this + 0x68))->RHUnk005460c0(RHUnk00549250(0x16, actor, action));
    }
    return true;
}

inline void RHEngineSequenceList::Clear()
{
    RHScriptNode *last = head;
    RHScriptIter position(head->next);
    while (position.node != last)
    {
        RHScriptIter erased = position;
        position.node = position.node->next;
        ((RHUnk0046eb30 *)this)->erase(erased);
    }
    dirty = true;
}

// FUNCTION: GAME 0x004dc190
bool RHEngine::FUN_004dc190(void *actor)
{
    if (!actor)
    {
        RHEngineSequenceList &actors = *(RHEngineSequenceList *)((char *)this + 0x49f8);
        actors.Clear();
        return true;
    }
    RHSectorActorList &actors = m_49f8;
    actors.FindForward((RHElementActor *)actor);
    actors.Unk005c8e40(actors.m_searchIndex);
    RHSectorActorNode *removed = actors.m_cur.m_p;
    removed->m_prev->m_next = removed->m_next;
    removed->m_next->m_prev = removed->m_prev;
    ::operator delete(removed);
    int remaining = actors.m_count - 1;
    actors.m_valid = true;
    actors.m_count = remaining;
    return true;
}

// FUNCTION: GAME 0x004dc260
void RHEngine::FUN_004dc260(const void *)
{
    *(bool *)((char *)this + 0x6c) = false;
    (*(RHMessenger **)((char *)this + 0x68))->RHUnk005460c0(RHUnk00549250(42, 0));
}

DECOMP_SIZE_ASSERT(VMCoreCustom, 0x60)
DECOMP_SIZE_ASSERT(RHReceiverInterface, 4)
DECOMP_STATIC_ASSERT(offsetof(RHEngine, m_mouseMessagesEnabled) == 0x6c)
DECOMP_STATIC_ASSERT(offsetof(RHEngine, m_49f8) == 0x49f8)
DECOMP_STATIC_ASSERT(offsetof(RHMessage, m_type) == 4)
DECOMP_STATIC_ASSERT(offsetof(RHMessage, m_value) == 8)
DECOMP_STATIC_ASSERT(offsetof(RHUnk5490f0, m_unk0c) == 0xc)
DECOMP_STATIC_ASSERT(offsetof(RHUnk00549120, m_0c) == 0xc)
DECOMP_STATIC_ASSERT(offsetof(RHUnk00549250, m_0c) == 0xc)
DECOMP_STATIC_ASSERT(offsetof(RHUnk00549250, m_10) == 0x10)
DECOMP_STATIC_ASSERT(offsetof(RHElementActorPC, m_500) == 0x500)
DECOMP_STATIC_ASSERT(offsetof(RHElementActorPC, m_504) == 0x504)
DECOMP_STATIC_ASSERT(offsetof(RHElementActorPC, m_quickActionFirst) == 0x514)
DECOMP_STATIC_ASSERT(offsetof(RHElementActorPC, m_quickActionKinds) == 0x52c)
DECOMP_STATIC_ASSERT(offsetof(RHElementActorPC, m_5ec) == 0x5ec)
DECOMP_STATIC_ASSERT(offsetof(RHEngine, m_006d) == 0x6d)
DECOMP_STATIC_ASSERT(offsetof(RHEngine, m_4a1c) == 0x4a1c)
DECOMP_STATIC_ASSERT(offsetof(RHEngine, m_4a40) == 0x4a40)

// TEMPLATE: GAME 0x004e6c10 FOLDED
// ?clear@?$list@PAVRHElement@@V?$allocator@PAVRHElement@@@std@@@std@@QAEXXZ

// FUNCTION: GAME 0x004dc2c0
void RHEngine::ReceiveMessage(const RHMessage &message)
{
    switch (message.m_type)
    {
    case 0:
    {
        switch (static_cast<const RHUnk5490f0 &>(message).m_unk0c)
        {
        case 1: FUN_004db920(&message); break;
        case 2: FUN_004dbc90(&message); break;
        case 3: FUN_004dbb70(&message); break;
        case 4: FUN_004dba50(&message); break;
        case 5: FUN_004dbe40(&message); break;
        case 6: FUN_004dbdb0(&message); break;
        case 0x18: FUN_004dc260(&message); break;
        case 0x2e:
            m_0072 = false;
            m_0073 = false;
            m_0074 = false;
            m_0088 = false;
            m_0089 = false;
            break;
        case 0x1c:
        {
            m_trajectoryValid = false;
            m_4a1c.RemoveAll();
            RHUnk0046eb30 &saved = reinterpret_cast<RHUnk0046eb30 &>(m_4a1c);
            RHUnk0046eb30 &selected = reinterpret_cast<RHUnk0046eb30 &>(m_49f8);
            if (&selected != &saved)
            {
                typedef std::list<RHElement *> ElementList;
                void (ElementList::*clear)() = &ElementList::clear;
                (m_4a1c.*clear)();
                saved.Unk004e6dc0(selected, 0);
            }
            if (m_49f8.m_count > 0)
                m_0068->RHUnk005460c0(RHUnk00549250(0x16, *m_49f8.begin(), 0));
            m_0068->RHUnk005460c0(RHUnk00549250(0x12, 0));
            break;
        }
        case 0x1d:
        {
            unsigned count = m_4a1c.size();
            unsigned index = 0;
            if (index < count)
            {
                SBList<RHElement *> &saved = m_4a1c;
                do
                {
                    reinterpret_cast<RHProfileListCursor &>(saved).GoTo(index);
                    m_0068->RHUnk005460c0(RHUnk00549250(0x0f, *saved.m_current));
                    ++index;
                } while (index < count);
            }
            break;
        }
        case 0x0d:
        case 0x10:
            if (m_mouseMessagesEnabled)
            {
                SBGeoPoint2D point;
                FUN_004dee70((float *)&point);
                FUN_004debf0(point);
                UpdateMouse(point);
            }
            break;
        case 0x0f:
        {
            unsigned count = m_49f8.m_count;
            unsigned index = 0;
            if (index < count)
            {
                RHSectorActorList &selected = m_49f8;
                do
                {
                    selected.Unk005c8e40(index);
                    RHElementActorPC *pc = static_cast<RHElementActorPC *>(selected.CurrentValue());
                    pc->m_504 = pc->m_500;
                    ++index;
                } while (index < count);
            }
            break;
        }
        case 0x2d: FUN_004e3100(message.m_value); break;
        case 0x2a: FUN_004e3260(); break;
        }
        break;
    }
    case 1:
    {
        switch (static_cast<const RHUnk00549120 &>(message).m_0c)
        {
        case 3:
        {
            if (!m_mouseMessagesEnabled)
                break;
            SBGeoPoint2D point;
            FUN_004dee70(&point.m_x);
            FUN_004debf0(point);
            switch (message.m_value & 0x49)
            {
            case 1: FUN_004de290(); break;
            case 8: FUN_004de5e0(); break;
            case 0x40: FUN_004ddfb0(); break;
            }
            switch (message.m_value & 0x92)
            {
            case 2:
            case 0x10:
            {
                const RHMessenger &messenger = *m_0068;
                bool selectView = messenger.m_flag15 || messenger.m_flag19;
                if (selectView)
                    SelectViewElement(0, !messenger.m_flag19);
                else
                    FUN_004de840();
                break;
            }
            case 0x80:
                if (!FUN_004e1890())
                    FUN_004de1e0();
                break;
            }
            break;
        }
        case 1:
        {
            if (!m_mouseMessagesEnabled)
                break;
            SBGeoPoint2D point;
            FUN_004dee70(&point.m_x);
            FUN_004debf0(point);
            break;
        }
        }
        break;
    }
    case 2:
    {
        const RHUnk00549250 &actorMessage = static_cast<const RHUnk00549250 &>(message);
        int command = actorMessage.m_0c;
        RHElementActorPC *actor = static_cast<RHElementActorPC *>(actorMessage.m_10);
        switch (command)
        {
        case 0x11:
        case 0x13: FUN_004c8120(actor); break;
        case 0x0d:
        case 0x0e:
            m_0068->RHUnk005460c0(RHUnk00549250(0x12, 0));
            FUN_004dbf20(actor, false, command == 0x0e);
            break;
        case 0x0f:
        case 0x10: FUN_004dbf20(actor, true, command == 0x10); break;
        case 0x12: FUN_004dc190(actor); break;
        case 8: FUN_004dbed0(&message); break;
        case 0x17: FUN_004dce20(actor); break;
        case 0x16:
        {
            unsigned action = message.m_value;
            FUN_004dcfd0(actor, action);
            break;
        }
        case 0x19:
        case 0x1a: m_trajectoryValid = false; break;
        case 0x20:
            if (actor)
                actor->FUN_0049d6c0();
            else
            {
                unsigned count = m_49f8.m_count;
                unsigned index = 0;
                if (index < count)
                {
                    RHSectorActorList &selected = m_49f8;
                    do
                    {
                        selected.Unk005c8e40(index);
                        static_cast<RHElementActorPC *>(selected.CurrentValue())->FUN_0049d6c0();
                        ++index;
                    } while (index < count);
                }
            }
            break;
        case 0x21:
            if (actor)
                reinterpret_cast<RHHumanActorCalls *>(actor)->FUN_0049d780();
            else
            {
                unsigned count = m_49f8.m_count;
                unsigned index = 0;
                if (index < count)
                {
                    RHSectorActorList &selected = m_49f8;
                    do
                    {
                        selected.Unk005c8e40(index);
                        reinterpret_cast<RHHumanActorCalls *>(selected.CurrentValue())->FUN_0049d780();
                        ++index;
                    } while (index < count);
                }
            }
            break;
        case 0x26:
        {
            SBGeoPoint2D point;
            FUN_004dee70((float *)&point);
            FUN_004cdab0(point);
            break;
        }
        case 0x25:
        {
            bool queued = m_0068->Flag20();
            FUN_004d21b0(message.m_value != 0, queued);
            break;
        }
        case 1:
        {
            m_trajectoryValid = false;
            m_0068->RHUnk005460c0(RHUnk00549250(6, 0, 1));
            m_006d[4] = false;
            unsigned action = message.m_value;
            if (!actor)
            {
                unsigned count = PCCount();
                for (unsigned index = 0; index < count; ++index)
                {
                    RHElementActorPC *pc = m_pcs[index];
                    if (pc->m_quickActionFirst[(unsigned short)action] || pc->m_quickActionKinds[(unsigned short)action])
                    {
                        pc->StartQuickAction(action);
                        m_006d[4] = true;
                    }
                }
            }
            else if (actor->m_quickActionFirst[(unsigned short)action] || actor->m_quickActionKinds[(unsigned short)action])
            {
                actor->StartQuickAction(action);
                m_006d[4] = true;
            }
            break;
        }
        case 3:
        {
            m_trajectoryValid = false;
            m_0068->RHUnk005460c0(RHUnk00549250(6, 0, 1));
            unsigned action = message.m_value;
            if (!actor)
            {
                unsigned count = PCCount();
                for (unsigned index = 0; index < count; ++index)
                {
                    RHElementActorPC *pc = m_pcs[index];
                    if (pc->m_quickActionFirst[(unsigned short)action] || pc->m_quickActionKinds[(unsigned short)action])
                        pc->AbortQuickAction(action);
                }
            }
            else if (actor->m_quickActionFirst[(unsigned short)action] || actor->m_quickActionKinds[(unsigned short)action])
                actor->AbortQuickAction(action);
            break;
        }
        case 4:
        {
            m_trajectoryValid = false;
            m_0068->RHUnk005460c0(RHUnk00549250(6, 0, 1));
            if (!actor)
            {
                unsigned count = PCCount();
                for (unsigned index = 0; index < count; ++index)
                {
                    RHElementActorPC *pc = m_pcs[index];
                    for (unsigned action = 0; action < 3; ++action)
                        if (pc->m_quickActionFirst[(unsigned short)action] || pc->m_quickActionKinds[(unsigned short)action])
                            pc->AbortQuickAction((unsigned short)action);
                }
            }
            else
            {
                for (unsigned action = 0; action < 3; ++action)
                    if (actor->m_quickActionFirst[(unsigned short)action] || actor->m_quickActionKinds[(unsigned short)action])
                        actor->AbortQuickAction((unsigned short)action);
            }
            break;
        }
        case 0x0a:
        {
            unsigned animation = message.m_value;
            if (!actor)
            {
                unsigned count = PCCount();
                for (unsigned index = 0; index < count; ++index)
                    m_titbits.SetBlinking(m_pcs[index], animation, true);
            }
            else
                m_titbits.SetBlinking(actor, animation, true);
            break;
        }
        case 0x0c:
        {
            bool selected;
            if (actor)
                selected = m_49f8.FindForward(actor) != -1;
            else
                selected = m_49f8.m_count != 0;
            if (selected)
                m_0068->RHUnk005460c0(RHUnk00549250(0x12, actor));
            break;
        }
        case 0x23:
        case 0x24:
        {
            RHUnk005866a0 *sequence = new RHUnk005866a0(1, 0x67, actor);
            sequence->Unk00586ed0(0x0b, message.m_value);
            sequence->Unk00586ed0(0x19, command == 0x23 ? 1 : 5);
            RHSequenceManager::Instance()->Unk0058a940("", 0, sequence);
            break;
        }
        case 0x14:
            if (actor->IsVIP())
                m_4a40 = reinterpret_cast<unsigned>(actor);
            break;
        case 0x27:
            m_45e0->PlayJingle(0);
            *reinterpret_cast<int *>(actor->m_5ec) = 100;
            break;
        case 0x28: FUN_004e2390(actor); break;
        }
        break;
    }
    }
}

// FUNCTION: GAME 0x004dce20
void RHEngine::FUN_004dce20(void *actor)
{
    if (!*(void **)((char *)actor + 0x268))
    {
        RHUnk00584d60 *action;
        switch (*(int *)((char *)actor + 0x500))
        {
        case 1:
            if (*(int *)((char *)actor + 0x144) != 4 && *(int *)((char *)actor + 0x144) != 5)
                break;
            ((RHElementActor *)actor)->FUN_0046bcb0(7);
            action = new RHUnk00584d60(1, 0x20, actor);
            m_sequenceManager.Unk0058a940("", 0, action);
            break;
        case 10:
        {
            int posture = *(int *)(*(char **)((char *)actor + 0x50) + 0x8c);
            if (posture != 0xe && posture != 0xf)
                break;
            action = new RHUnk00584d60(1, 0x5e, actor);
            m_sequenceManager.Unk0058a940("", 0, action);
            break;
        }
        case 18:
            if (*(int *)(*(char **)((char *)actor + 0x50) + 0x8c) != 0x14)
                break;
            action = new RHUnk00584d60(1, 0x62, actor);
            m_sequenceManager.Unk0058a940("", 0, action);
            break;
        case 15:
            if (*(int *)((char *)actor + 0x144) != 0x11)
                break;
            action = new RHUnk00584d60(1, 0x64, actor);
            m_sequenceManager.Unk0058a940("", 0, action);
            break;
        }
    }
    *(bool *)((char *)this + 0x471a) = false;
    ((RHElementActorPC *)actor)->FUN_0049d680(0);
}

// FUNCTION: GAME 0x004dcfd0
void RHEngine::FUN_004dcfd0(void *actor, unsigned short action)
{
    typedef RHScriptIter (RHTitbitList::*Erase)(RHScriptIter, RHScriptIter);
    SBGeoPoint2D point;
    bool locked = *(bool *)(*(char **)((char *)this + 0x68) + 0x20);
    if (actor)
    {
        bool selected = ((RHSectorActorList *)((char *)this + 0x49f8))->FindValue((RHElementActor *)actor) != -1;
        if (!selected)
        {
            ((RHElementActorPC *)actor)->FUN_0049d680(action);
            return;
        }
    }
    char *object = *(char **)((char *)this + 0x4724);
    *(int *)((char *)this + 0x471c) = 0;
    *(int *)((char *)this + 0x4720) = 0;
    *(bool *)((char *)this + 0x471a) = false;
    int payloadCount = *(int *)(object + 0x140);
    if ((unsigned short)payloadCount > 0)
    {
        RHSectorActorList &items = *(RHSectorActorList *)(object + 0x138);
        int index = 0;
        unsigned remaining = (unsigned short)payloadCount;
        do
        {
            items.Unk005c8e40(index);
            ::operator delete(items.CurrentValue());
            ++index;
        } while (--remaining != 0);
    }
    RHSectorActorList &payloads = *(RHSectorActorList *)(object + 0x138);
    (((RHTitbitList &)payloads).*(Erase)&RHTitbitList::Clear)(
        ((RHUnk0046eb30 &)payloads).FUN_0046eb80(), RHScriptIter((RHScriptNode *)payloads.m_head));
    payloads.m_valid = 1;
    unsigned count = *(unsigned *)((char *)this + 0x4a00);
    for (unsigned selectedIndex = 0; selectedIndex < count; ++selectedIndex)
    {
        RHSectorActorList &selected = *(RHSectorActorList *)((char *)this + 0x49f8);
        selected.Unk005c8e40(selectedIndex);
        void *member = selected.m_cur.m_p->m_data;
        if (*(int *)((char *)member + 0x500) != action)
        {
            if (!locked)
                FUN_004dce20(member);
            ((RHElementActorPC *)member)->FUN_0049d680(action);
        }
    }
    if (!locked && action != 2 && action != 3 && action != 8 && action != 0 && action != 16)
    {
        if (action == 1)
        {
            for (unsigned index = 0; index < count; ++index)
            {
                RHSectorActorList &selected = *(RHSectorActorList *)((char *)this + 0x49f8);
                selected.Unk005c8e40(index);
                void *member = selected.m_cur.m_p->m_data;
                int posture = *(int *)((char *)member + 0x144);
                if (posture != 4 && posture != 5 && posture != 6)
                    static_cast<RHElementActor *>(member)->FUN_0046bcb0(8);
            }
        }
        else
        {
            for (unsigned index = 0; index < count; ++index)
            {
                RHEngineSequenceList &selected = *(RHEngineSequenceList *)((char *)this + 0x49f8);
                ((RHElementActor *)selected.At(index))->FUN_0046bcb0(8);
            }
        }
    }
    switch (action)
    {
    case 1:
        if (!locked)
            FUN_004defa0(0);
        (*(RHElementObject **)((char *)this + 0x4724))->FUN_004b2390(5);
        break;
    case 17:
        (*(RHElementObject **)((char *)this + 0x4724))->FUN_004b2390(9);
        break;
    case 19:
        (*(RHElementObject **)((char *)this + 0x4724))->FUN_004b2390(11);
        break;
    case 11:
        (*(RHElementObject **)((char *)this + 0x4724))->FUN_004b2390(4);
        break;
    case 4:
        (*(RHElementObject **)((char *)this + 0x4724))->FUN_004b2390(7);
        break;
    case 5:
        (*(RHElementObject **)((char *)this + 0x4724))->FUN_004b2390(6);
        break;
    case 15:
        (*(RHElementObject **)((char *)this + 0x4724))->FUN_004b2390(2);
        break;
    case 6:
    case 7:
        m_4d85 = true;
        *(int *)((char *)this + 0x4d94) = 0;
        *(int *)((char *)this + 0x4d88) = 0;
        *(int *)((char *)this + 0x4d8c) = 0;
        *(int *)((char *)this + 0x4d90) = 0;
        break;
    }
    *(bool *)((char *)this + 0x72) = false;
    *(bool *)((char *)this + 0x73) = false;
    *(bool *)((char *)this + 0x74) = false;
    if (action && !*(bool *)(*(char **)((char *)this + 0x68) + 0x21))
        FUN_004de170(false, false, true);
}

#include "RHSectorLift.h"
#include "RHElementActorNPC.h"

DECOMP_STATIC_ASSERT(offsetof(RHElementActorNPC, m_6e5) == 0x6e5)

static inline bool AllowsRangedAction(const RHSector *sector)
{
    return !(sector->LiftFlag() & 1) ||
        (static_cast<const RHSectorLift *>(sector)->m_f0 != 3 &&
         static_cast<const RHSectorLift *>(sector)->m_f0 != 2);
}

static inline void HighlightMouseTarget(RHElement *element)
{
    element->m_92 = true;
    element->m_a0 = 0;
    element->m_a4 = 2;
}

// STUB: GAME 0x004dd410
void RHEngine::UpdateMouse(const SBGeoPoint2D &point)
{
    unsigned short cursor = 0x11;
    unsigned short level = 0x28;
    unsigned short color = 0;
    SBGeoPoint2D position;
    unsigned short action = RHUnk00546050()->m_action;
    RHUnk00546050();
    bool immediate = true;
    RHElement *target;
    RHElementActorNPC *npc;
    RHElementActorPC *pc;
    if (m_0068->m_flag15 || m_0068->m_flag19)
    {
        cursor = 0xb5;
        if (FUN_004c7eb0(point, 2, &npc))
            SelectViewElement(npc, false);
        else if (m_4bdc && FUN_004c7e10(point, 1, &pc))
            SelectViewElement(pc, false);
    }
    else if (m_0068->m_flag1a)
    {
        cursor = 0xb5;
        if (FUN_004c7eb0(point, 2, &npc))
            SelectFollowElement(npc);
    }
    else
    {
        bool locked = m_0068->Flag20();
        switch (action)
        {
        case 0:
            cursor = ChooseMousePointerForNoAction(immediate, point);
            FUN_004e3c20(point);
            break;
        case 1:
        {
            if (!m_49f8.m_count)
                break;
            cursor = 0x35;
            RHElementActorPC *selected = static_cast<RHElementActorPC *>(m_49f8.m_head->m_next->m_data);
            RHSector *sector = static_cast<RHSector *>(selected->m_50->m_dc);
            if (locked)
            {
                level = 0;
                color = 0;
                m_trajectoryValid = false;
                if (FUN_004c7d80(point, 4, &target) == true)
                {
                    cursor = 0x34;
                    HighlightMouseTarget(target);
                }
                break;
            }
            level = 0x32;
            color = g_unk0x6c11d0->Unk(0xff, 0, 0);
            if ((sector->BaseFlag() & 0x2000) || !AllowsRangedAction(sector))
                goto clearTrajectory;
            if (selected->CalculateShootingLevel(0, point, action, m_4ad0 == 4) < 0x28)
                level = 0x28;
            else
                level = selected->CalculateShootingLevel(0, point, action, m_4ad0 == 4);
            color = 0;
            if (FUN_004c7d80(point, 4, &target) != true)
                goto clearTrajectory;
            int shot;
            int result = selected->FUN_0047b760(target, &shot);
            if (result != 0)
            {
                m_trajectoryValid = false;
                if (result == 2)
                {
                    cursor = 0x113;
                    level = 0x32;
                    color = g_unk0x6c11d0->Unk(0xff, 0, 0);
                }
                break;
            }
            if (shot == 1)
            {
                RHUnk00613e90 destination;
                IsValidTrajectory(point, destination, target);
            }
            else
                m_trajectoryValid = false;

            if (target->m_elementType == 4)
            {
                npc = static_cast<RHElementActorNPC *>(target);
                HighlightMouseTarget(target);
                if (target->m_kind5 == 4)
                {
                    cursor = shot == 1 ? 0xa7 : 0x3f;
                    level = 0x32;
                    color = g_unk0x6c11d0->Unk(0, 0x90, 0xff);
                }
                else if (npc->IsVIP())
                {
                    cursor = shot == 1 ? 0xa6 : 0x3e;
                    level = 0x32;
                    color = g_unk0x6c11d0->Unk(0xaa, 0, 0xff);
                }
                else if (selected->DetectionCamp() != npc->DetectionCamp())
                    cursor = shot == 1 ? 0xa8 : 0x34;
                if (cursor != 0x35)
                    npc->m_6e5 = true;
            }
            else if (target->m_elementType == 9)
            {
                cursor = shot == 1 ? 0xa8 : 0x34;
                HighlightMouseTarget(target);
            }
            break;
        }
        case 2:
        case 3:
            cursor = 0x5f;
            if (FUN_004c7d80(point, 6, &target) && target->m_elementType == 4)
            {
                HighlightMouseTarget(target);
                cursor = 0x5e;
            }
            break;
        case 4:
        {
            cursor = 0x65;
            RHElementActorPC *selected = static_cast<RHElementActorPC *>(m_49f8.m_head->m_next->m_data);
            RHSector *sector = static_cast<RHSector *>(selected->m_50->m_dc);
            if (!(sector->BaseFlag() & 0x2000) && AllowsRangedAction(sector) &&
                m_moveSector && !(m_moveSector->BaseFlag() & 0x1000) && AllowsRangedAction(m_moveSector))
            {
                RHUnk00613e90 destination;
                m_grid.Convert2DTo3D(destination, point, 4);
                if ((locked || selected->FUN_004a16c0(7, destination, 0)) &&
                    IsValidTrajectory(point, destination, 0))
                {
                    cursor = 0x64;
                    break;
                }
            }
            goto clearTrajectory;
        }
        case 5:
        {
            cursor = 0xb4;
            RHElementActorPC *selected = static_cast<RHElementActorPC *>(m_49f8.m_head->m_next->m_data);
            RHSector *sector = static_cast<RHSector *>(selected->m_50->m_dc);
            if (!(sector->BaseFlag() & 0x2000) && AllowsRangedAction(sector) &&
                FUN_004c7d80(point, 8, &target))
            {
                RHUnk00613e90 destination;
                if ((locked || selected->FUN_004a16c0(6, destination, target)) &&
                    IsValidTrajectory(point, destination, target))
                {
                    if (target->m_elementType == 4)
                    {
                        HighlightMouseTarget(target);
                        if (!locked)
                            static_cast<RHElementActorNPC *>(target)->m_6e5 = true;
                    }
                    cursor = 0xb3;
                    break;
                }
            }
            goto clearTrajectory;
        }
        case 6:
        case 7:
            if (!m_4d85)
                cursor = action == 6 ? 0xf7 : 0xf6;
            else if (FUN_004c7e10(point, 12, &pc))
            {
                HighlightMouseTarget(pc);
                cursor = action == 6 ? 0xf5 : 0x62;
            }
            else
                cursor = action == 6 ? 0x10d : 0x10c;
            break;
        case 8:
            cursor = 0xaa;
            if (FUN_004c7d80(point, 15, &target))
            {
                cursor = 0xa9;
                HighlightMouseTarget(target);
            }
            break;
        case 9:
            cursor = FUN_004c7d80(point, 9, &target) ? 0xb6 : 0xb7;
            break;
        case 10:
        {
            RHSprite *sprite = m_49f8.m_head->m_next->m_data->m_50;
            RHSector *sector = static_cast<RHSector *>(sprite->m_dc);
            if (!(sector->BaseFlag() & 0x2000) && AllowsRangedAction(sector) && sprite->m_88 == 0xf)
            {
                cursor = ChooseMousePointerForNoAction(immediate, point);
                break;
            }
            if (sprite->m_88 == 0xe)
                goto noAction;
            goto unavailable;
        }
        case 11:
        {
            cursor = 0xb2;
            RHElementActorPC *selected = static_cast<RHElementActorPC *>(m_49f8.m_head->m_next->m_data);
            RHSector *sector = static_cast<RHSector *>(selected->m_50->m_dc);
            if (!(sector->BaseFlag() & 0x2000) && AllowsRangedAction(sector) &&
                FUN_004c7d80(point, 7, &target))
            {
                RHUnk00613e90 destination;
                if ((locked || selected->FUN_004a16c0(4, destination, target)) &&
                    IsValidTrajectory(point, destination, target))
                {
                    if (target->m_elementType == 4)
                        HighlightMouseTarget(target);
                    cursor = 0xb1;
                    break;
                }
            }
            goto clearTrajectory;
        }
        case 12:
            cursor = m_moveSector && !(m_moveSector->BaseFlag() & 0x1000) &&
                AllowsRangedAction(m_moveSector) ? 0xab : 0xac;
            break;
        case 13:
        case 14:
        case 20:
        unavailable:
            cursor = 0x16;
            break;
        case 15:
            if (m_49f8.m_head->m_next->m_data->m_144 != 0x11)
                goto unavailable;
        noAction:
            cursor = ChooseMousePointerForNoAction(immediate, point);
            break;
        case 16:
            cursor = 0x6a;
            if (FUN_004c7d80(point, 10, &target))
            {
                cursor = 0x69;
                HighlightMouseTarget(target);
            }
            break;
        case 17:
        {
            cursor = 0xae;
            RHElementActorPC *selected = static_cast<RHElementActorPC *>(m_49f8.m_head->m_next->m_data);
            RHSector *sector = static_cast<RHSector *>(selected->m_50->m_dc);
            if (!(sector->BaseFlag() & 0x2000) && AllowsRangedAction(sector) &&
                m_moveSector && !(m_moveSector->BaseFlag() & 0x1000) && AllowsRangedAction(m_moveSector))
            {
                RHUnk00613e90 destination;
                m_grid.Convert2DTo3D(destination, point, 4);
                if ((locked || selected->FUN_004a16c0(9, destination, 0)) &&
                    IsValidTrajectory(point, destination, 0))
                {
                    cursor = 0xad;
                    break;
                }
            }
            goto clearTrajectory;
        }
        case 18:
            if (m_49f8.m_head->m_next->m_data->m_50->m_88 == 0x14)
                goto noAction;
            goto unavailable;
        case 19:
        {
            cursor = 0xb0;
            RHElementActorPC *selected = static_cast<RHElementActorPC *>(m_49f8.m_head->m_next->m_data);
            RHSector *sector = static_cast<RHSector *>(selected->m_50->m_dc);
            if (!(sector->BaseFlag() & 0x2000) && AllowsRangedAction(sector))
            {
                RHUnk00613e90 destination;
                m_grid.Convert2DTo3D(destination, point, 4);
                if ((locked || selected->FUN_004a16c0(11, destination, 0)) &&
                    IsValidTrajectory(point, destination, 0))
                {
                    cursor = 0xaf;
                    break;
                }
            }
        }
        clearTrajectory:
            m_trajectoryValid = false;
        }
    }
    SBThreadedInput::SetCursor(cursor, immediate);
    g_unk0x006c11e2 = level;
    g_unk0x006c11ec = color;
}

// FUNCTION: GAME 0x004ddfb0
void RHEngine::FUN_004ddfb0()
{
    if (!*(bool *)((char *)this + 0x88))
    {
        bool flag = *(bool *)((char *)RHUnk00546050() + 0x20);
        SBGeoPoint2D point;
        FUN_004dee70((float *)&point);
        char *messenger = *(char **)((char *)this + 0x68);
        switch (*(volatile unsigned short *)(messenger + 0xa2))
        {
        case 10:
        {
            RHScriptNode *head = *(RHScriptNode **)((char *)this + 0x49fc);
            const RHElement *actor = (const RHElement *)head->next->data;
            if (actor->m_50->m_88 != 0xe)
                break;
        }
        case 0:
            if (!messenger[0x15] && !messenger[0x19] && !messenger[0x1a])
            {
                if (!*(bool *)((char *)this + 0x72) && !FUN_004e1890())
                {
                    *(bool *)((char *)this + 0x72) = true;
                    *(SBGeoPoint2D *)((char *)this + 0x78) = point;
                }
                *(SBGeoPoint2D *)((char *)this + 0x80) = point;
            }
            break;
        case 11: FUN_004df7b0(point, flag); break;
        case 5: FUN_004dfb50(point, flag); break;
        case 2: case 3: FUN_004e0550(point, flag, false); break;
        case 16: FUN_004df550(point, flag, false, 0); break;
        case 9: FUN_004e0770(point, flag, false); break;
        case 8: FUN_004df330(point, flag, false); break;
        }
    }
}

// FUNCTION: GAME 0x004de170
void RHEngine::FUN_004de170(bool first, bool second, bool third)
{
    if (first)
    {
        *(bool *)((char *)this + 0x89) = true;
        *((bool *)*(void **)((char *)this + 0x68) + 0xaa) = true;
    }
    if (second)
        *(bool *)((char *)this + 0x88) = true;
    *(bool *)((char *)this + 0x8a) = third;
    if (first || third)
    {
        char *messenger = *(char **)((char *)this + 0x68);
        *(unsigned short *)(messenger + 0xa4) = *(unsigned short *)(messenger + 0xa2);
        messenger[0x21] = messenger[0x20];
        *(SBGeoPoint2D *)(messenger + 0x94) = *(SBGeoPoint2D *)(messenger + 0x84);
    }
}

// FUNCTION: GAME 0x004de1e0
void RHEngine::FUN_004de1e0()
{
    RHUnk00546050();
    SBGeoPoint2D point;
    FUN_004dee70((float *)&point);
    char *messenger = *(char **)((char *)this + 0x68);
    if (*(unsigned short *)(messenger + 0xa2) == 0 && !messenger[0x15]
        && !messenger[0x19] && !messenger[0x1a])
    {
        if (!*(bool *)((char *)this + 0x73))
        {
            *(bool *)((char *)this + 0x73) = true;
            *(SBGeoPoint2D *)((char *)this + 0x78) = point;
        }
        *(SBGeoPoint2D *)((char *)this + 0x80) = point;
    }
}

// FUNCTION: GAME 0x004de290
void RHEngine::FUN_004de290()
{
    SBGeoPoint2D point;
    FUN_004dee70((float *)&point);
    if (FUN_004e1a40(point, 1))
        return;

    bool ignored = m_0089;
    m_0088 = false;
    if (ignored)
    {
        bool saveAction = m_008a;
        m_0089 = false;
        if (saveAction)
        {
            RHMessenger *messenger = m_0068;
            messenger->m_savedAction = messenger->m_action;
            messenger->m_flag21 = messenger->m_flag20;
            messenger->m_savedPosition = messenger->m_position;
        }
        m_0068->m_flagAA = false;
        RHMessenger *messenger = m_0068;
        m_0072 = false;
        m_0073 = false;
        m_0074 = false;
        if (!messenger->m_flag16)
            return;
        m_0090 = 0;
    }

    m_008a = false;
    bool queued = RHUnk00546050()->m_flag20;
    switch ((const volatile unsigned short &)RHUnk00546050()->m_action)
    {
    case 0:
        if (m_0072 && m_0074)
            FUN_004cdcc0();
        else
            FUN_004ccad0(point, queued);
        break;
    case 11: FUN_004df7b0(point, queued); break;
    case 5: FUN_004dfb50(point, queued); break;
    case 1: FUN_004df070(&point, queued); break;
    case 2: case 3: FUN_004e0550(point, queued, false); break;
    case 16: FUN_004df550(point, queued, false, 0); break;
    case 10:
        if (m_0072 && m_0074)
            FUN_004cdcc0();
        else
            FUN_004e0d80(point, queued, false);
        break;
    case 18:
        if (m_0072 && m_0074)
            FUN_004cdcc0();
        else
            FUN_004e09d0(point, queued, false);
        break;
    case 15:
        if (m_0072 && m_0074)
            FUN_004cdcc0();
        else
            FUN_004e0bf0(point, queued, false);
        break;
    case 13: case 14: FUN_004e14a0(point, queued, false); break;
    case 6: case 7: FUN_004e0fb0(point, queued, false, 0); break;
    case 4: FUN_004df950(point, queued); break;
    case 19: FUN_004dfcf0(point, queued); break;
    case 17: FUN_004dfe70(point, queued); break;
    case 9: FUN_004e0770(point, queued, false); break;
    case 12: FUN_004e0030(point, queued, false); break;
    case 8: FUN_004df330(point, queued, false); break;
    case 20: FUN_004e1630(point, queued); break;
    }
    m_0090 = 0;
    m_0073 = false;
    m_0072 = false;
    m_0074 = false;
}

// FUNCTION: GAME 0x004de5e0
void RHEngine::FUN_004de5e0()
{
    if (m_008a)
    {
        m_008a = false;
        FUN_004de290();
        return;
    }

    SBGeoPoint2D point;
    bool queued = RHUnk00546050()->m_flag20;
    FUN_004dee70((float *)&point);
    switch ((const volatile unsigned short &)RHUnk00546050()->m_action)
    {
    case 0:
        if (m_0068->m_flag15 || m_0068->m_flag19 || m_0068->m_flag1a)
            return;
        FUN_004cd600(point, queued);
        break;
    case 2: case 3: FUN_004e0550(point, queued, true); break;
    case 16: FUN_004df550(point, queued, true, 0); break;
    case 10: FUN_004e0d80(point, queued, true); break;
    case 18: FUN_004e09d0(point, queued, true); break;
    case 13: case 14: case 15: case 20:
        m_0068->RHUnk005460c0(RHUnk00549250(0x16, 0, 0));
        break;
    case 6: case 7: FUN_004e0fb0(point, queued, true, 0); break;
    case 9: FUN_004e0770(point, queued, true); break;
    case 12: FUN_004e0030(point, queued, true); break;
    case 8: FUN_004df330(point, queued, true); break;
    default:
        if (queued && m_49f8.m_count)
            RHUnk00546050()->RHUnk005460c0(RHUnk00549250(6, *m_49f8.begin()));
        break;
    }
    m_0090 = 0;
    m_0073 = false;
    m_0072 = false;
    m_0074 = false;
}

// GLOBAL: GAME 0x006c0a82
unsigned char g_unk0x006c0a82 = 0;

// GLOBAL: GAME 0x006c0a8e
unsigned short g_unk0x006c0a8e = 0;

// GLOBAL: GAME 0x006c0a48
unsigned long g_unk0x006c0a48 = 0;

// GLOBAL: GAME 0x006c0a84
unsigned long g_unk0x006c0a84 = 0;

class RHUnk004b6a80Calls
{
public:
    char m_pad_000[0x100];
    RHUnk00613e90 m_position; // 0x100
    char m_pad_10c[0x2c];
    RHSectorActorList m_path; // 0x138
    void FUN_004b6a80(unsigned long surface, const SBGeoBoundingBox2D &bounds, float scale,
        unsigned long color, int mode);
};

static __forceinline void RHUnk004b6a80ScaleMinimum(SBGeoBoundingBox2D &box, const float &scale)
{
    SBGeoVector2D corner(box.m_p0);
    box.SetMin(scale * corner);
}

static __forceinline void RHUnk004b6a80ScaleMaximum(SBGeoBoundingBox2D &box, const float &scale)
{
    SBGeoVector2D corner(box.m_p1);
    box.SetMax(scale * corner);
}

// STUB: GAME 0x004b6a80
void RHUnk004b6a80Calls::FUN_004b6a80(unsigned long surface, const SBGeoBoundingBox2D &bounds,
    float scale, unsigned long color, int mode)
{
    SBDrawManager *draw = g_unk0x6c11d0;
    SBGeoVector2D offset(bounds.Min());
    SBGeoPoint2D point;
    RHUnk00613e90 position;
    RHUnk00613e90 direction;
    RHUnk00613e90 unused;
    RHUnk00613e90 delta;
    SBGeoBoundingBox2D box;
    unsigned long packed;
    if ((unsigned short)mode != 0)
    {
        int firstBand = (int)(unsigned short)mode * 0xe7 / 100;
        int secondBand = (int)(unsigned short)mode * 0xbf / 100;
        if (*(short *)((char *)draw + 0x10c) == 0xf)
            packed = (firstBand & 0xfff8) << 2 | secondBand >> 3;
        else
            packed = (firstBand & 0xfffc) << 3 | secondBand >> 3;
    }
    else
        packed = color;

    position = m_position;
    RHSectorActorList &items = m_path;
    if ((unsigned short)items.m_count > 0)
    {
        int index = 0;
        unsigned remaining = (unsigned short)items.m_count;
        float accumulated = 0.0f;
        do
        {
            items.Unk005c8e40(index);
            direction = *(RHUnk00613e90 *)items.m_cur.m_p->m_data;
            delta = direction.FUN_005df550(position);
            float length = delta.Norm();
            float ratio = accumulated / length;
            RHUnk00613e90 scaled;
            scaled.FUN_00467990(delta.m_0 * ratio, delta.m_4 * ratio, delta.m_8 * ratio);
            position.m_0 -= scaled.m_0;
            position.m_4 -= scaled.m_4;
            position.m_8 -= scaled.m_8;
            accumulated += length;
            float step = 7.0f / length;
            delta.m_0 *= step;
            delta.m_4 *= step;
            delta.m_8 *= step;
            while (accumulated >= 7.0f)
            {
                position.m_0 += delta.m_0;
                position.m_4 += delta.m_4;
                position.m_8 += delta.m_8;
                point.m_x = position.m_0;
                point.m_y = position.m_4 - position.m_8;
                box.FUN_00609050(point.FUN_005fc200(SBGeoVector2D(1.0f, 1.0f)),
                    point.Unk005fc190(SBGeoVector2D(1.0f, 1.0f)));
                accumulated -= 7.0f;
                box.FUN_00607da0(bounds.FUN_006092c0(box));
                if (box.Unk00608f30())
                {
                    box -= offset;
                    RHUnk004b6a80ScaleMinimum(box, scale);
                    RHUnk004b6a80ScaleMaximum(box, scale);
                    draw->FUN_005e61e0(surface, &box, packed, 0);
                }
            }
            position = direction;
            ++index;
        } while (--remaining != 0);
    }
}

// FUNCTION: GAME 0x004d7dd0
void RHEngine::FUN_004d7dd0(unsigned long first, const SBGeoBoundingBox2D &second, float third)
{
    if (g_unk0x006c0a8e == 0)
    {
        RHUnk00613e90 point;
        char *camera = *(char **)((char *)this + 0x4724);
        point = *(RHUnk00613e90 *)(camera + 0x10c);
        short color = *(short *)(*(int *)(camera + 0x50) + 0xde);
        if (color < 0)
            color = 0;
        if (*(int *)(camera + 0xb0) != 2)
            m_groundMark.AddGroundMark(
                SBGeoPoint2D(point.x, point.y - point.z), color);
    }
    ++g_unk0x006c0a8e;
    if (g_unk0x006c0a8e > 0xa)
        g_unk0x006c0a8e = 0;
    if (!(g_unk0x006c0a82 & 1))
    {
        g_unk0x006c0a82 |= 1;
        *(unsigned short *)&g_unk0x006c0a48 = g_unk0x6c11d0->Unk(0, 0xe7, 0xbf);
    }
    if (!(g_unk0x006c0a82 & 2))
    {
        g_unk0x006c0a82 |= 2;
        *(unsigned short *)&g_unk0x006c0a84 = g_unk0x6c11d0->Unk(0xff, 0x64, 0x96);
    }
    unsigned long color = m_trajectoryObstructed ? g_unk0x006c0a84 : g_unk0x006c0a48;
    ((RHUnk004b6a80Calls *)*(void **)((char *)this + 0x4724))->FUN_004b6a80(
        first, second, third, color, 0);
}

// STUB: GAME 0x004de840
void RHEngine::FUN_004de840()
{
    bool enabled = *(bool *)(*(int *)((char *)this + 0x68) + 0x20);
    if (enabled)
    {
        ((RHMessenger *)*(void **)((char *)this + 0x68))->RHUnk005460c0(
            RHUnk00549250(6, 0, 1));
    }
    else if (FUN_004e1890())
    {
        FUN_004e1fc0();
    }
    else
    {
        SBGeoPoint2D point;
        FUN_004dee70((float *)&point);
        switch (*(volatile unsigned short *)(*(int *)((char *)this + 0x68) + 0xa2))
        {
        case 0:
            if (*(char *)((char *)this + 0x73) != 0 && *(char *)((char *)this + 0x74) != 0)
                FUN_004cde00();
            else
                FUN_004cd400(&point, 0);
            break;
        case 2:
        case 3:
        case 8:
        case 10:
        case 0x10:
        case 0x12:
            FUN_004cd400(&point, 0);
            ((RHMessenger *)*(void **)((char *)this + 0x68))->RHUnk005460c0(
                RHUnk00549250(0x16, 0, 0));
            break;
        case 6:
        case 7:
        {
            RHEngineSeqList *actors = (RHEngineSeqList *)((char *)this + 0x49f8);
            actors->GoTo(0);
            RHElement *actor = (RHElement *)actors->cursor->data;
            int kind = *(int *)((char *)actor + 0x144);
            if (kind == 0xe)
                ((RHElementActor *)actor)->FUN_0046bcb0(8);
            else if (kind == 0xc || kind == 0xd || kind == 0xe)
            {
                RHUnk00584d60 *action = new RHUnk00584d60(1, 0x6b, actor);
                m_sequenceManager.Unk0058a940("", 0, action);
            }
            ((RHMessenger *)*(void **)((char *)this + 0x68))->RHUnk005460c0(
                RHUnk00549250(0x16, 0, 0));
            break;
        }
        case 1:
        {
            RHEngineSequenceList *sequences = (RHEngineSequenceList *)((char *)this + 0x49f8);
            int count = sequences->count;
            if (sequences->dirty)
            {
                if ((count + 1) / 2 >= 0)
                {
                    void *&cursor = *(void **)&sequences->cursor;
                    cursor = sequences->head->next;
                    std::bidirectional_iterator_tag category;
                    FUN_005c9010(*(RHUnk005c9010Iterator *)&cursor, 0, category);
                }
                else
                {
                    void *&cursor = *(void **)&sequences->cursor;
                    cursor = sequences->head;
                    std::bidirectional_iterator_tag category;
                    FUN_005c9010(*(RHUnk005c9010Iterator *)&cursor, -count, category);
                }
                sequences->dirty = false;
                sequences->index = 0;
            }
            else
            {
                int distance = sequences->index;
                if (distance != 0)
                {
                    if (distance > 0)
                    {
                        if ((distance + 1) / 2 > 0)
                        {
                            void *&cursor = *(void **)&sequences->cursor;
                            cursor = sequences->head->next;
                            distance = 0;
                            std::bidirectional_iterator_tag category;
                            FUN_005c9010(*(RHUnk005c9010Iterator *)&cursor, distance, category);
                        }
                        else
                        {
                            distance = -distance;
                            std::bidirectional_iterator_tag category;
                            FUN_005c9010(*(RHUnk005c9010Iterator *)&sequences->cursor, distance, category);
                        }
                    }
                    else
                    {
                        if ((distance + count) / 2 > 0)
                        {
                            distance = -distance;
                            std::bidirectional_iterator_tag category;
                            FUN_005c9010(*(RHUnk005c9010Iterator *)&sequences->cursor, distance, category);
                        }
                        else
                        {
                            void *&cursor = *(void **)&sequences->cursor;
                            cursor = sequences->head;
                            distance = -count;
                            std::bidirectional_iterator_tag category;
                            FUN_005c9010(*(RHUnk005c9010Iterator *)&cursor, distance, category);
                        }
                    }
                    sequences->index = 0;
                }
            }
            if (!(char)((RHElementActorHuman *)(*(RHScriptNode **)&sequences->cursor)->data)->FUN_00485e00())
            {
                ((RHMessenger *)*(void **)((char *)this + 0x68))->RHUnk005460c0(
                    RHUnk00549250(0x16, 0, 0));
            }
            break;
        }
        default:
            ((RHMessenger *)*(void **)((char *)this + 0x68))->RHUnk005460c0(
                RHUnk00549250(0x16, 0, 0));
            break;
        }
    }
    *(char *)((char *)this + 0x88) = 0;
    *(char *)((char *)this + 0x89) = 0;
    *(char *)((char *)this + 0x8a) = 0;
    *(char *)(*(int *)((char *)this + 0x68) + 0xaa) = 0;
    *(char *)((char *)this + 0x73) = 0;
    *(char *)((char *)this + 0x72) = 0;
    *(char *)((char *)this + 0x74) = 0;
}

// FUNCTION: GAME 0x004debe0
void RHEngine::FUN_004debe0()
{
    *(bool *)((char *)this + 0x6c) = true;
    ((RHTitbits *)((char *)this + 0x4668))->ResetBlinking();
}

static inline const unsigned short &RHEngineSelectedLayer(const RHEngine *engine)
{
    RHScriptNode *head = *(RHScriptNode **)((const char *)engine + 0x49fc);
    RHScriptNode *node = head->next;
    RHElement *actor = (RHElement *)node->data;
    RHSprite *sprite = actor->m_50;
    return *(const unsigned short *)((const char *)sprite + 0xde);
}

static inline const SBGeoPoint2D &RHEngineSelectedPosition(const RHEngine *engine)
{
    RHScriptNode *head = *(RHScriptNode **)((const char *)engine + 0x49fc);
    RHScriptNode *node = head->next;
    RHElement *actor = (RHElement *)node->data;
    return *(const SBGeoPoint2D *)((const char *)actor->m_50 + 0x24);
}

// STUB: GAME 0x004debf0
void RHEngine::FUN_004debf0(const SBGeoPoint2D &point)
{
    SBGeoPoint2D origin;
    void *&sector = *(void **)((char *)this + 0xc8);
    void *&building = *(void **)((char *)this + 0xcc);
    building = 0;
    *(unsigned short *)((char *)this + 0xc4) = 0;
    sector = 0;
    unsigned short layer;
    if (*(int *)((char *)this + 0x4a00))
    {
        layer = RHEngineSelectedLayer(this);
        const SBGeoPoint2D &selectedPosition = RHEngineSelectedPosition(this);
        origin = selectedPosition;
    }
    else
        layer = 0;
    if (*(float *)((char *)this + 0x4730) > point.m_x &&
        *(float *)((char *)this + 0x4734) > point.m_y)
    {
        RHEngineGridCalls *grid = (RHEngineGridCalls *)((char *)this + 0x11c);
        if (*((char *)*(void **)((char *)this + 0x68) + 0x14))
        {
            if (grid->FUN_004e9920(point, origin, sector, layer) < 0)
                sector = 0;
        }
        else if (grid->FUN_004e9760(point, origin, sector, layer) < 0)
            sector = 0;
    }
    else
        sector = 0;
    *(unsigned short *)((char *)this + 0xc4) = layer;
    if (sector && ((unsigned char)(*(unsigned *)((char *)sector + 0x30) >> 2) & 1))
    {
        void *resolvedBuilding = *(void **)((char *)sector + 0x58);
        building = resolvedBuilding;
        unsigned short index = *(unsigned short *)((char *)resolvedBuilding + 0x13e);
        sector = index == 0xffff ? *(void **)((char *)this + 0x42a0) :
            (*(void ***)((char *)this + 0x4180))[index];
        *(unsigned short *)((char *)this + 0xc4) = *(unsigned short *)((char *)resolvedBuilding + 0x13c);
    }
    int result;
    if (!building)
    {
        if (!sector ||
            !((*(volatile unsigned char *)((char *)sector + 0x30) & 1) &&
                ((unsigned char)(*(volatile unsigned *)((char *)sector + 0x30) >> 1) & 1)) &&
            !((unsigned char)(*(unsigned *)((char *)sector + 0x30) >> 12) & 1) &&
            (*(unsigned *)((char *)sector + 0x30) & 0x8000) != 0x8000)
            result = 0;
        else
            result = 1;
    }
    else
        result = 1;
    *((char *)this + 0x4a98) = result;
}


// FUNCTION: GAME 0x004ded90
unsigned char RHEngine::FUN_004ded90(void *actor)
{
    if (!actor)
    {
        unsigned char first = 0;
        unsigned char second = 0;
        unsigned count = *(unsigned *)((char *)this + 0x4a00);
        for (unsigned i = 0; i < count; ++i)
        {
            RHEngineSequenceList *actors = (RHEngineSequenceList *)((char *)this + 0x49f8);
            actor = actors->GetByCursor(i);
            if (!(unsigned char)FUN_004db7b0(actor))
            {
                switch (*(int *)((char *)*(void **)((char *)actor + 0x50) + 0x8c))
                {
                case 3:
                case 10:
                    second = true;
                    break;
                case 5:
                    break;
                default:
                    first = true;
                }
            }
        }
        if (first)
            return second ? (unsigned char)3 : (unsigned char)1;
        if (second)
            return 2;
        return 0;
    }
    if (!(unsigned char)FUN_004db7b0(actor))
        return 0;
    int type = *(int *)((char *)*(void **)((char *)actor + 0x50) + 0x8c);
    return type == 3 || type == 10 ? (unsigned char)2 : (unsigned char)1;
}

// FUNCTION: GAME 0x004dee70
void RHEngine::FUN_004dee70(float *point)
{
    float scale = 1.0f / *(float *)((char *)this + 0x475c);
    float *offset = (float *)((char *)*(void **)((char *)this + 0x68) + 0x84);
    float y = offset[1] * scale + *(float *)((char *)this + 0x473c);
    point[0] = offset[0] * scale + *(float *)((char *)this + 0x4738);
    point[1] = y;
}

// FUNCTION: GAME 0x004deeb0
int RHEngine::FUN_004deeb0(const SBGeoPoint2D &point, SBGeoPoint2D &result)
{
    result = point;
    {
        SBGeoVector2D origin(*(SBGeoVector2D *)((char *)this + 0x4738));
        result.FUN_005fc250(origin);
    }
    float y = result.m_y * *(float *)((char *)this + 0x475c);
    double x = result.m_x;
    result.m_x = x * *(float *)((char *)this + 0x475c);
    result.m_y = y;
    if (result.m_x >= 0.0f && result.m_x <= (double)*(float *)((char *)this + 0x4728) &&
        result.m_y >= 0.0f && result.m_y <= (double)*(float *)((char *)this + 0x472c))
        return 1;
    return 0;
}

// FUNCTION: GAME 0x004defa0
void RHEngine::FUN_004defa0(char flag)
{
    if (flag)
        return;
    RHEngineSeqList *sequences = (RHEngineSeqList *)((char *)this + 0x49f8);
    sequences->GoTo(0);
    void *sequence = sequences->cursor->data;
    unsigned type = *(unsigned *)((char *)sequence + 0x144);
    if (type == 4 || type == 5 || type == 6)
        return;
    static_cast<RHElementActor *>(sequence)->FUN_0046bcb0(7);
    RHUnk00584d60 *action = new RHUnk00584d60(1, 0x1d, sequence);
    m_sequenceManager.Unk0058a940(
        "", 0, action);
    ((RHEngineSequenceDispatchCalls *)sequence)->Dispatch(12, 0, 0xff);
}

static inline bool RHEngineActorInteractionBlocked(const RHElement *actor)
{
    RHSector *sector = *(RHSector **)((char *)actor->m_50 + 0xe0);
    unsigned flags = sector->m_30;
    return ((unsigned char)(flags >> 13) & 1) ||
        (((unsigned char)(flags >> 9) & 1) && *(int *)((char *)sector + 0xf0) != 1);
}

static inline unsigned RHEngineInteractionType(const RHElement *element, unsigned mask)
{
    return element->m_04 & mask;
}

// STUB: GAME 0x004df070
void RHEngine::FUN_004df070(void *value, char flag)
{
    int interaction;
    unsigned count = *(unsigned *)((char *)this + 0x4a00);
    if (!count)
        return;
    RHEngineSeqList *sequences = (RHEngineSeqList *)((char *)this + 0x49f8);
    sequences->GoTo(0);
    void *sequence = sequences->cursor->data;
    if (!flag && RHEngineActorInteractionBlocked((RHElement *)sequence))
        return;
    void **first = *(void ***)((char *)this + 0x48fc);
    void *selected = 0;
    short index = (short)(!first ? 0 : *(void ***)((char *)this + 0x4900) - first) - 1;
    for (; index != -1; --index)
    {
        void **entries = *(void ***)((char *)this + 0x48fc);
        void *argument = *(void *volatile *)&value;
        void *candidate = entries[index];
        if (((RHSequenceFilterCalls *)candidate)->Filter(argument, sequence, 4) == true)
        {
            *(void *volatile *)&selected = candidate;
            break;
        }
    }
    void *target = selected;
    if (!flag)
    {
        if (!target)
            return;
        if (RHEngineInteractionType((RHElement *)target, 0xf) == 4)
        {
            if (((RHEngineSequenceDispatchCalls *)target)->Test())
                return;
            if (RHEngineInteractionType((RHElement *)target, 0x1f) == 4)
                return;
            void *sprite = *(void **)((char *)sequence + 0x50);
            if (*(unsigned *)((char *)sprite + 0x8c) == 0x17)
            {
                ((RHEngineSequenceDispatchCalls *)sequence)->Dispatch(14, 0, 0xff);
                return;
            }
        }
        if (((RHElementActorHuman *)sequence)->FUN_0047b760(target, &interaction))
            return;
        RHUnk00585ea0 *action = new RHUnk00585ea0(1, 0x23, sequence, target);
        m_sequenceManager.Unk0058a940(
            "", 0, action);
        return;
    }
    if (!target)
        return;
    if (!*(char *)((char *)target + 8) &&
        RHEngineInteractionType((RHElement *)target, 0xf) == 4)
    {
        if (((RHEngineSequenceDispatchCalls *)target)->Test())
            return;
        if (RHEngineInteractionType((RHElement *)target, 0x1f) == 4)
            return;
    }
    RHSequence *node = new RHSequence;
    RHUnk00585ea0 *action = new RHUnk00585ea0(1, 0x23, sequence, target);
    action->AppendToSequence(node);
    RHUnk00613e90 position;
    int effect = ((RHTitbits *)((char *)this + 0x4668))->AddTitbit(
        position, 0, (RHtitbitKind)3, (RHElement *)target, 0xe,
        (RHElementActorPC *)sequence, false, -1);
    unsigned short layer = *(unsigned short *)((char *)*(void **)((char *)this + 0x68) + 0x26);
    ((RHEngineSequenceDispatchCalls *)sequence)->Apply(node, 0, layer, (void *)effect);
    RHUnk00546050()->RHUnk005460c0(RHUnk00549250(6, sequence));
}

// Residual: target's constructor/EH frame and direct 0x004a0020 callback are not reproduced.
// STUB: GAME 0x004df330
void RHEngine::FUN_004df330(const SBGeoPoint2D &point, bool first, bool second)
{
    void *target = FUN_004e04c0(0xf, point, second, first);
    if (!target)
        return;
    RHEngineSequenceList &sequences = *(RHEngineSequenceList *)((char *)this + 0x49f8);
    void *element = sequences.Get(0, false, true);
    void *sequenceActor = element;
    RHUnk00585ea0 *action = new RHUnk00585ea0(1, 0x73, sequenceActor, target);
    float distance;
    {
        char *sprite = *(char **)((char *)sequenceActor + 0x50);
        SBGeoVector2D vector(*(SBGeoVector2D *)(sprite + 0x1c));
        short frame = *(short *)(sprite + 0xd8);
        RHUnk005b5e00 *spriteCalls = (RHUnk005b5e00 *)sprite;
        void *holder = spriteCalls->Unk();
        short offset = *(short *)(*(char **)((char *)holder + 4) + 0x1e8);
        offset += frame;
        SBGeoPoint2D *framePoint = spriteCalls->Unk005bdd30(offset);
        distance = ((RHUnk005fc3b0 *)&framePoint->Unk005fc190(vector).Unk005fc110(
            *(SBGeoPoint2D *)(sprite + 0x24)))->Unk005fc6a0(1.0f);
    }
    ((RHElementActorPC *)element)->FUN_004a0020(action, second, (int)distance, 0x19, 0, 0, 0x40040);
}

// Parked: iterator temporaries and geometry lifetime slots differ.
// STUB: GAME 0x004df550
void RHEngine::FUN_004df550(const SBGeoPoint2D &point, bool queued, bool immediate, void *provided)
{
    void *target = provided;
    if (!target)
    {
        target = FUN_004e04c0(0xa, point, immediate, queued);
        if (!target)
            return;
    }
    RHEngineSequenceList &sequences = *(RHEngineSequenceList *)((char *)this + 0x49f8);
    void *element = sequences.Get(0, false, true);
    RHUnk00585ea0 *action = new RHUnk00585ea0(1, 0x57, element, target);
    float distance;
    {
        char *sprite = *(char **)((char *)element + 0x50);
        SBGeoVector2D vector(*(SBGeoVector2D *)(sprite + 0x1c));
        short frame = *(short *)(sprite + 0xd8);
        RHUnk005b5e00 *spriteCalls = (RHUnk005b5e00 *)sprite;
        void *holder = spriteCalls->Unk();
        short offset = *(short *)(*(char **)((char *)holder + 4) + 0x1b2);
        offset += frame;
        SBGeoPoint2D *framePoint = spriteCalls->Unk005bdd30(offset);
        distance = ((RHUnk005fc3b0 *)&framePoint->Unk005fc190(vector).Unk005fc110(
            *(SBGeoPoint2D *)(sprite + 0x24)))->Unk005fc6a0(1.0f);
    }
    ((RHElementActorPC *)element)->FUN_004a0020(action, queued, (int)distance, 0x2d, 0, 0, 0x80000);
    RHUnk00546050()->RHUnk005460c0(RHUnk00549250(0x16, 0, 0));
}

static inline void *RHEnginePositionAddress(const RHEngineSpritePoint &position);

// FUNCTION: GAME 0x004df7b0
void RHEngine::FUN_004df7b0(const SBGeoPoint2D &point, bool flag)
{
    if (!*(char *)((char *)this + 0x471a) && !flag)
        return;
    void *target = FUN_004e04c0(7, point, false, flag);
    if (!target)
        return;
    RHEngineSeqList *sequences = (RHEngineSeqList *)((char *)this + 0x49f8);
    sequences->GoTo(0);
    void *element = sequences->cursor->data;
    if (!flag)
    {
        RHUnk00585ea0 *action = new RHUnk00585ea0(1, 0x58, element, target);
        m_sequenceManager.Unk0058a940(
            "", 0, action);
        return;
    }
    RHSequence *node = new RHSequence;
    RHUnk00585ea0 *action = new RHUnk00585ea0(1, 0x58, element, target);
    action->AppendToSequence(node);
    const RHEngineSpritePoint &position = RHEngineSpritePoint();
    int effect = ((RHTitbits *)((char *)this + 0x4668))->AddTitbit(
        *(const RHUnk00613e90 *)RHEnginePositionAddress(position), 0, (RHtitbitKind)3, (RHElement *)target, 0x25,
        (RHElementActorPC *)element, false, -1);
    unsigned short layer = *(unsigned short *)((char *)*(void **)((char *)this + 0x68) + 0x26);
    ((RHEngineSequenceDispatchCalls *)element)->Apply(node, 0, layer, (void *)effect);
    RHUnk00546050()->RHUnk005460c0(RHUnk00549250(6, element));
}

// FUNCTION: GAME 0x004dfb50
void RHEngine::FUN_004dfb50(const SBGeoPoint2D &point, bool flag)
{
    if (!*(char *)((char *)this + 0x471a) && !flag)
        return;
    void *target = FUN_004e04c0(8, point, false, flag);
    if (!target)
        return;
    RHEngineSeqList *sequences = (RHEngineSeqList *)((char *)this + 0x49f8);
    sequences->GoTo(0);
    void *element = sequences->cursor->data;
    if (!flag)
    {
        RHUnk00585ea0 *action = new RHUnk00585ea0(1, 0x59, element, target);
        m_sequenceManager.Unk0058a940(
            "", 0, action);
        return;
    }
    RHSequence *node = new RHSequence;
    RHUnk00585ea0 *action = new RHUnk00585ea0(1, 0x59, element, target);
    action->AppendToSequence(node);
    const RHEngineSpritePoint &position = RHEngineSpritePoint();
    int effect = ((RHTitbits *)((char *)this + 0x4668))->AddTitbit(
        *(const RHUnk00613e90 *)RHEnginePositionAddress(position), 0, (RHtitbitKind)3, (RHElement *)target, 0xa,
        (RHElementActorPC *)element, false, -1);
    unsigned short layer = *(unsigned short *)((char *)*(void **)((char *)this + 0x68) + 0x26);
    ((RHEngineSequenceDispatchCalls *)element)->Apply(node, 0, layer, (void *)effect);
    RHUnk00546050()->RHUnk005460c0(RHUnk00549250(6, element));
}

static inline void *RHEngineFirstSelected(const RHEngine *engine)
{
    RHScriptNode *head = *(RHScriptNode **)((char *)engine + 0x49fc);
    RHScriptNode *node = head->next;
    return node->data;
}

// FUNCTION: GAME 0x004dfcf0
void RHEngine::FUN_004dfcf0(const SBGeoPoint2D &point, volatile bool queued)
{
    if (!*(bool *)((char *)this + 0x471a) && !queued)
        return;
    RHUnk00613e90 first;
    RHUnk00613e90 second;
    void *element = RHEngineFirstSelected(this);
    ((RHFastFindGrid *)((char *)this + 0x11c))->Convert2DTo3D(first, point, 4);
    RHUnk005866a0 *action = new RHUnk005866a0(1, 0x5b, element);
    ((RHSequenceElementGeneric *)action)->FUN_00587060(0x20, first);
    if (!queued)
    {
        m_sequenceManager.Unk0058a940(
            "", 0, action);
        return;
    }
    RHSequence *node = new RHSequence;
    action->AppendToSequence(node);
    int effect = ((RHTitbits *)((char *)this + 0x4668))->AddTitbit(
        first, *(unsigned short *)((char *)this + 0xc4), (RHtitbitKind)3,
        0, 0x1d, (RHElementActorPC *)element, false, -1);
    unsigned short layer = *(unsigned short *)((char *)*(void **)((char *)this + 0x68) + 0x26);
    ((RHEngineSequenceDispatchCalls *)element)->Apply(node, 0, layer, (void *)effect);
    RHUnk00546050()->RHUnk005460c0(RHUnk00549250(6, element));
}

// FUNCTION: GAME 0x004df950
void RHEngine::FUN_004df950(const SBGeoPoint2D &point, char flag)
{
    if (!*(char *)((char *)this + 0x471a))
        return;
    RHEngineSeqList *sequences = (RHEngineSeqList *)((char *)this + 0x49f8);
    sequences->GoTo(0);
    void *element = sequences->cursor->data;
    RHUnk00613e90 first;
    RHUnk00613e90 second;
    ((RHFastFindGrid *)((char *)this + 0x11c))->Convert2DTo3D(first, point, 4);
    if (!flag)
    {
        RHUnk005866a0 *action = new RHUnk005866a0(1, 0x5a, element);
        ((RHSequenceElementGeneric *)action)->FUN_00587060(0x1e, first);
        m_sequenceManager.Unk0058a940(
            "", 0, action);
        (*(RHMessenger **)((char *)this + 0x68))->RHUnk005460c0(RHUnk00549250(0x16, 0, 0));
        return;
    }
    RHSequence *node = new RHSequence;
    RHUnk005866a0 *action = new RHUnk005866a0(1, 0x5a, element);
    ((RHSequenceElementGeneric *)action)->FUN_00587060(0x1e, first);
    action->AppendToSequence(node);
    int effect = ((RHTitbits *)((char *)this + 0x4668))->AddTitbit(
        first, 0, (RHtitbitKind)3, 0, 0x1e, (RHElementActorPC *)element, false, -1);
    unsigned short layer = *(unsigned short *)((char *)*(void **)((char *)this + 0x68) + 0x26);
    ((RHEngineSequenceDispatchCalls *)element)->Apply(node, 0, layer, (void *)effect);
    RHUnk00546050()->RHUnk005460c0(RHUnk00549250(6, element));
}

// FUNCTION: GAME 0x004dfe70
void RHEngine::FUN_004dfe70(const SBGeoPoint2D &point, bool queued)
{
    if (!*(bool *)((char *)this + 0x471a) && !queued)
        return;
    RHEngineSeqList *sequences = (RHEngineSeqList *)((char *)this + 0x49f8);
    sequences->GoTo(0);
    void *element = sequences->cursor->data;
    RHUnk00613e90 first;
    ((RHFastFindGrid *)((char *)this + 0x11c))->Convert2DTo3D(first, point, 4);
    if (!queued)
    {
        RHUnk005866a0 *action = new RHUnk005866a0(1, 0x5c, element);
        ((RHSequenceElementGeneric *)action)->FUN_00587060(0x1f, first);
        m_sequenceManager.Unk0058a940(
            "", 0, action);
        return;
    }
    RHSequence *node = new RHSequence;
    RHUnk005866a0 *action = new RHUnk005866a0(1, 0x5c, element);
    ((RHSequenceElementGeneric *)action)->FUN_00587060(0x1f, first);
    action->AppendToSequence(node);
    int effect = ((RHTitbits *)((char *)this + 0x4668))->AddTitbit(
        first, 0, (RHtitbitKind)3, 0, 0x1a, (RHElementActorPC *)element, false, -1);
    unsigned short layer = *(unsigned short *)((char *)*(void **)((char *)this + 0x68) + 0x26);
    ((RHEngineSequenceDispatchCalls *)element)->Apply(node, 0, layer, (void *)effect);
    RHUnk00546050()->RHUnk005460c0(RHUnk00549250(6, element));
}

// STUB: GAME 0x004e0030
void RHEngine::FUN_004e0030(const SBGeoPoint2D &point, bool, char flag)
{
    void *current = *(void **)((char *)this + 0xc8);
    if (!current)
        return;
    unsigned state = *(unsigned *)((char *)current + 0x30);
    if ((state & 3) != 3)
    {
        if (!(state & 0x8000))
            return;
        current = *(void **)((char *)current + 0x98);
        state = *(unsigned *)((char *)current + 0x30);
    }
    if ((state & 0x1000) || ((state & 0x200) &&
        (*(int *)((char *)current + 0xf0) == 2 || *(int *)((char *)current + 0xf0) == 3)))
        return;
    RHElementActor *element = *m_49f8.begin();
    int style;
    if (flag)
    {
        if (!RHUnk00546050()->m_flag20)
            element->FUN_0046bb80();
        style = 10;
    }
    else
    {
        RHSprite *sprite = *(RHSprite **)((char *)element + 0x50);
        style = *(unsigned *)((char *)sprite + 0x8c) == 10 ? 0x10 : 6;
    }
    RHUnk00588530 *action = new RHUnk00588530(1, 0x15, element, style,
        point, current, *(unsigned short *)((char *)this + 0xc4), 0.0f, 0);
    m_sequenceManager.Unk0058a940(
        "", 0, action);
}

// FUNCTION: GAME 0x004e0490
SBGeoPoint2D *RHUnk005b5e00::FUN_004e0490(int index, short base)
{
    char *resource = (char *)Unk();
    return Unk005bdd30((short)(*(short *)(*(char **)(resource + 4) + index * 2) + base));
}

// FUNCTION: GAME 0x004e04c0
void *RHEngine::FUN_004e04c0(int type, const SBGeoPoint2D &point, bool useCache, bool notify)
{
    RHElement **result;
    if (useCache)
    {
        result = &m_008c;
        if (*result)
            goto complete;
    }
    result = &m_008c;
    FUN_004c7d80(point, type, result);
    if (*result)
    {
        if (*(bool *)((char *)*(void **)((char *)this + 0x68) + 0x1f))
        {
            void *&previous = *(void **)((char *)this + 0x90);
            if (previous == *result)
                return 0;
            previous = *result;
            FUN_004de170(true, notify, false);
        }
    }
    else
        *(void **)((char *)this + 0x90) = 0;
complete:
    return *result;
}

// STUB: GAME 0x004e0550
void RHEngine::FUN_004e0550(const SBGeoPoint2D &point, bool first, bool second)
{
    void *target = FUN_004e04c0(6, point, second, first);
    if (!target)
        return;
    RHEngineSequenceList &sequences = *(RHEngineSequenceList *)((char *)this + 0x49f8);
    void *element = sequences.Get(0, false, true);
    RHUnk00585ea0 *action = new RHUnk00585ea0(1, 0x56, element, target);
    float distance;
    {
        char *sprite = *(char **)((char *)element + 0x50);
        SBGeoVector2D vector(*(SBGeoPoint2D *)(sprite + 0x1c));
        short frame = *(short *)(sprite + 0xd8);
        RHUnk005b5e00 *spriteCalls = (RHUnk005b5e00 *)sprite;
        void *holder = spriteCalls->Unk();
        short offset = *(short *)(*(char **)((char *)holder + 4) + 0xf6);
        offset += frame;
        SBGeoPoint2D *framePoint = spriteCalls->Unk005bdd30(offset);
        distance = ((RHUnk005fc3b0 *)&framePoint->Unk005fc190(vector).Unk005fc110(
            *(SBGeoPoint2D *)(sprite + 0x24)))->Unk005fc6a0(1.0f);
    }
    ((RHElementActorPC *)element)->FUN_004a0020(action, second, (int)distance, 0xc, 0, 0, 0x40040);
}

// STUB: GAME 0x004e0770
void RHEngine::FUN_004e0770(const SBGeoPoint2D &point, bool first, bool second)
{
    void *target = FUN_004e04c0(9, point, second, first);
    if (!target)
        return;
    RHEngineSequenceList &sequences = *(RHEngineSequenceList *)((char *)this + 0x49f8);
    void *element = sequences.Get(0, false, true);
    RHUnk00585ea0 *action = new RHUnk00585ea0(1, 0x6e, element, target);
    float distance;
    {
        char *sprite = *(char **)((char *)element + 0x50);
        SBGeoVector2D vector(*(SBGeoPoint2D *)(sprite + 0x1c));
        short frame = *(short *)(sprite + 0xd8);
        RHUnk005b5e00 *spriteCalls = (RHUnk005b5e00 *)sprite;
        void *holder = spriteCalls->Unk();
        short offset = *(short *)(*(char **)((char *)holder + 4) + 0x170);
        offset += frame;
        SBGeoPoint2D *framePoint = spriteCalls->Unk005bdd30(offset);
        distance = ((RHUnk005fc3b0 *)&framePoint->Unk005fc190(vector).Unk005fc110(
            *(SBGeoPoint2D *)(sprite + 0x24)))->Unk005fc6a0(1.0f);
    }
    ((RHElementActorPC *)element)->FUN_004a0020(action, second, (int)distance, 0x1f, 0, 0, 0);
    (*(RHMessenger **)((char *)this + 0x68))->RHUnk005460c0(RHUnk00549250(0x16, 0, 0));
}

// FUNCTION: GAME 0x004e0bf0
void RHEngine::FUN_004e0bf0(const SBGeoPoint2D &, bool flag, bool)
{
    RHEngineSeqList *sequences = (RHEngineSeqList *)((char *)this + 0x49f8);
    sequences->GoTo(0);
    void *element = sequences->cursor->data;
    if (flag)
    {
        RHUnk00584d60 *action = new RHUnk00584d60(1, 0x63, element);
        RHSequence *node = new RHSequence;
        action->AppendToSequence(node);
        const RHEngineSpritePoint &position = RHEngineSpritePoint();
        int effect = ((RHTitbits *)((char *)this + 0x4668))->AddTitbit(
            *(const RHUnk00613e90 *)RHEnginePositionAddress(position), 0, (RHtitbitKind)3, (RHElement *)element, 0x18,
            (RHElementActorPC *)element, false, -1);
        unsigned short actionIndex = *(unsigned short *)((char *)*(void **)((char *)this + 0x68) + 0x26);
        ((RHEngineSequenceDispatchCalls *)element)->Apply(node, 0, actionIndex, (void *)effect);
    }
    else
    {
        RHUnk00584d60 *action = new RHUnk00584d60(1, 0x63, element);
        m_sequenceManager.Unk0058a940(
            "", 0, action);
        ((RHMessenger *)*(void **)((char *)this + 0x68))->RHUnk005460c0(
            RHUnk00549250(0x16, 0, 0));
    }
    if (flag)
    {
        ((RHMessenger *)*(void **)((char *)this + 0x68))->RHUnk005460c0(
            RHUnk00549250(6, 0));
    }
}

// FUNCTION: GAME 0x004e14a0
void RHEngine::FUN_004e14a0(const SBGeoPoint2D &, bool flag, bool)
{
    RHEngineSeqList *sequences = (RHEngineSeqList *)((char *)this + 0x49f8);
    sequences->GoTo(0);
    void *element = sequences->cursor->data;
    if (flag)
    {
        RHUnk00584d60 *action = new RHUnk00584d60(1, 0x69, element);
        RHSequence *node = new RHSequence;
        action->AppendToSequence(node);
        const RHEngineSpritePoint &position = RHEngineSpritePoint();
        int effect = ((RHTitbits *)((char *)this + 0x4668))->AddTitbit(
            *(const RHUnk00613e90 *)RHEnginePositionAddress(position), 0, (RHtitbitKind)3, (RHElement *)element, 0x21,
            (RHElementActorPC *)element, false, -1);
        unsigned short actionIndex = *(unsigned short *)((char *)*(void **)((char *)this + 0x68) + 0x26);
        ((RHEngineSequenceDispatchCalls *)element)->Apply(node, 0, actionIndex, (void *)effect);
    }
    else
    {
        RHUnk00584d60 *action = new RHUnk00584d60(1, 0x69, element);
        m_sequenceManager.Unk0058a940(
            "", 0, action);
        ((RHMessenger *)*(void **)((char *)this + 0x68))->RHUnk005460c0(
            RHUnk00549250(0x16, 0, 0));
    }
    if (flag)
    {
        ((RHMessenger *)*(void **)((char *)this + 0x68))->RHUnk005460c0(
            RHUnk00549250(6, 0));
    }
}

// FUNCTION: GAME 0x004e1630
void RHEngine::FUN_004e1630(const SBGeoPoint2D &, bool flag)
{
    RHEngineSeqList *sequences = (RHEngineSeqList *)((char *)this + 0x49f8);
    sequences->GoTo(0);
    void *element = sequences->cursor->data;
    if (flag)
    {
        RHUnk00584d60 *action = new RHUnk00584d60(1, 0x75, element);
        RHSequence *node = new RHSequence;
        action->AppendToSequence(node);
        const RHEngineSpritePoint &position = RHEngineSpritePoint();
        int effect = ((RHTitbits *)((char *)this + 0x4668))->AddTitbit(
            *(const RHUnk00613e90 *)RHEnginePositionAddress(position), 0, (RHtitbitKind)3, (RHElement *)element, 0x2c,
            (RHElementActorPC *)element, false, -1);
        unsigned short actionIndex = *(unsigned short *)((char *)*(void **)((char *)this + 0x68) + 0x26);
        ((RHEngineSequenceDispatchCalls *)element)->Apply(node, 0, actionIndex, (void *)effect);
    }
    else
    {
        RHUnk00584d60 *action = new RHUnk00584d60(1, 0x75, element);
        m_sequenceManager.Unk0058a940(
            "", 0, action);
        ((RHMessenger *)*(void **)((char *)this + 0x68))->RHUnk005460c0(
            RHUnk00549250(0x16, 0, 0));
    }
    if (flag)
    {
        ((RHMessenger *)*(void **)((char *)this + 0x68))->RHUnk005460c0(
            RHUnk00549250(6, 0));
    }
}

static inline void *RHEnginePositionAddress(const RHEngineSpritePoint &position)
{
    return (void *)&position;
}

// FUNCTION: GAME 0x004e09d0
void RHEngine::FUN_004e09d0(const SBGeoPoint2D &point, bool queued, bool immediate)
{
    RHEngineSeqList *sequences = (RHEngineSeqList *)((char *)this + 0x49f8);
    sequences->GoTo(0);
    void *element = sequences->cursor->data;
    unsigned animation = *(volatile unsigned *)((char *)*(void **)((char *)element + 0x50) + 0x8c);
    switch (animation)
    {
    default:
        if (queued)
        {
            RHUnk00584d60 *action = new RHUnk00584d60(1, 0x61, element);
            RHSequence *node = new RHSequence;
            action->AppendToSequence(node);
            const RHEngineSpritePoint &position = RHEngineSpritePoint();
            int effect = ((RHTitbits *)((char *)this + 0x4668))->AddTitbit(
                *(const RHUnk00613e90 *)RHEnginePositionAddress(position), 0, (RHtitbitKind)3, (RHElement *)element,
                0x22, (RHElementActorPC *)element, false, -1);
            unsigned short actionIndex = *(unsigned short *)((char *)*(void **)((char *)this + 0x68) + 0x26);
            ((RHEngineSequenceDispatchCalls *)element)->Apply(node, 0, actionIndex, (void *)effect);
        }
        else if (immediate)
        {
            ((RHMessenger *)*(void **)((char *)this + 0x68))->RHUnk005460c0(
                RHUnk00549250(0x16, 0, 0));
            return;
        }
        else
        {
            RHUnk00584d60 *action = new RHUnk00584d60(1, 0x61, element);
            m_sequenceManager.Unk0058a940("", 0, action);
            return;
        }
        break;
    case 0x14:
        if (immediate)
        {
            if (queued)
                FUN_004cd600(point, queued);
            else
            {
                ((RHElementActor *)element)->FUN_0046bb80();
                return;
            }
        }
        else
            FUN_004ccad0(point, queued);
        break;
    }
    if (queued)
    {
        ((RHMessenger *)*(void **)((char *)this + 0x68))->RHUnk005460c0(
            RHUnk00549250(6, 0));
    }
}

// FUNCTION: GAME 0x004e0d80
void RHEngine::FUN_004e0d80(const SBGeoPoint2D &point, bool queued, bool immediate)
{
    RHEngineSeqList *sequences = (RHEngineSeqList *)((char *)this + 0x49f8);
    sequences->GoTo(0);
    void *element = sequences->cursor->data;
    switch (*(unsigned *)((char *)*(void **)((char *)element + 0x50) + 0x8c))
    {
    default:
        if (queued)
        {
            RHUnk00584d60 *action = new RHUnk00584d60(1, 0x5d, element);
            RHSequence *node = new RHSequence;
            action->AppendToSequence(node);
            const RHEngineSpritePoint &position = RHEngineSpritePoint();
            int effect = ((RHTitbits *)((char *)this + 0x4668))->AddTitbit(
                *(const RHUnk00613e90 *)RHEnginePositionAddress(position), 0, (RHtitbitKind)3, (RHElement *)element,
                0x34, (RHElementActorPC *)element, false, -1);
            unsigned short actionIndex = *(unsigned short *)((char *)*(void **)((char *)this + 0x68) + 0x26);
            ((RHEngineSequenceDispatchCalls *)element)->Apply(node, 0, actionIndex, (void *)effect);
            break;
        }
        if (immediate)
        {
            ((RHMessenger *)*(void **)((char *)this + 0x68))->RHUnk005460c0(
                RHUnk00549250(0x16, 0, 0));
            return;
        }
        else
        {
            RHUnk00584d60 *action = new RHUnk00584d60(1, 0x5d, element);
            m_sequenceManager.Unk0058a940("", 0, action);
            return;
        }
    case 14:
        goto active;
    case 15:
active:
        if (immediate)
        {
            if (queued)
                FUN_004cd600(point, queued);
            else
            {
                ((RHElementActor *)element)->FUN_0046bb80();
                return;
            }
        }
        else
            FUN_004ccad0(point, queued);
        break;
    }
    if (queued)
    {
        ((RHMessenger *)*(void **)((char *)this + 0x68))->RHUnk005460c0(
            RHUnk00549250(6, 0));
    }
}

// FUNCTION: GAME 0x004e17c0
void RHEngine::FUN_004e17c0(void *actor, int value)
{
    switch (value)
    {
    case 6:
    case 7:
    {
        bool queued = *(bool *)((char *)RHUnk00546050() + 0x20);
        FUN_004e0fb0(SBGeoPoint2D(), queued, false, actor);
        break;
    }
    case 16:
    {
        bool queued = *(bool *)((char *)RHUnk00546050() + 0x20);
        FUN_004df550(SBGeoPoint2D(), queued, false, actor);
        break;
    }
    }
}

// STUB: GAME 0x004e0fb0
void RHEngine::FUN_004e0fb0(const SBGeoPoint2D &point, bool queued, bool immediate, void *provided)
{
    RHEngineSeqList *sequences = (RHEngineSeqList *)((char *)this + 0x49f8);
    sequences->GoTo(0);
    void *element = sequences->cursor->data;

    if (m_4d85)
    {
        if (!provided &&
            !FUN_004c7e10(point, 0xc, (RHElementActorPC **)&provided))
            return;
        m_4d85 = false;
        m_4d94 = (RHElement *)provided;
        return;
    }

    g_unk0x6c0a9c->Convert2DTo3D(m_4d88, point, 4);
    m_4d85 = true;

    if (queued)
    {
        if (!m_4d94)
        {
            RHUnk005866a0 *action = new RHUnk005866a0(1, 0x6a, element);
            action->FUN_00587060(0x1a, m_4d88);
            action->Unk00586e90(0x1b, *(unsigned short *)((char *)this + 0xc4));
            action->Unk00586ed0(0x1c, (int)m_4d94);
            RHSequence *node = new RHSequence;
            action->AppendToSequence(node);
            int effect = ((RHTitbits *)((char *)this + 0x4668))->AddTitbit(
                m_4d88, *(unsigned short *)((char *)this + 0xc4), (RHtitbitKind)3,
                (RHElement *)element, 0x15, (RHElementActorPC *)m_4d94, false, -1);
            unsigned short layer = *(unsigned short *)((char *)*(void **)((char *)this + 0x68) + 0x26);
            ((RHEngineSequenceDispatchCalls *)element)->Apply(node, 0, layer, (void *)effect);
        }
        else
        {
            RHUnk00588530 *action =
                new RHUnk00588530(1, 0x15, element, 0xa, m_4d94, 50.0f, 0);
            action->m_68 = new RHSequence;
            RHUnk005866a0 *target = new RHUnk005866a0(1, 0x6a, element);
            target->FUN_00587060(0x1a, m_4d88);
            target->Unk00586e90(0x1b, *(unsigned short *)((char *)this + 0xc4));
            target->Unk00586ed0(0x1c, (int)m_4d94);
            RHSequence *node = new RHSequence;
            target->AppendToSequence(node);
            int effect = ((RHTitbits *)((char *)this + 0x4668))->AddTitbit(
                m_4d88, *(unsigned short *)((char *)this + 0xc4), (RHtitbitKind)3,
                (RHElement *)element, 0x15, (RHElementActorPC *)m_4d94, false, -1);
            unsigned short layer = *(unsigned short *)((char *)*(void **)((char *)this + 0x68) + 0x26);
            ((RHEngineSequenceDispatchCalls *)element)->Apply(node, 0, layer, (void *)effect);
        }
        if (m_4d94 && m_4d85)
            RHUnk00546050()->RHUnk005460c0(RHUnk00549250(6, 0));
        return;
    }

    if (!m_4d94)
    {
        RHUnk005866a0 *action = new RHUnk005866a0(1, 0x6a, element);
        action->FUN_00587060(0x1a, m_4d88);
        action->Unk00586e90(0x1b, *(unsigned short *)((char *)this + 0xc4));
        action->Unk00586ed0(0x1c, (int)m_4d94);
        m_sequenceManager.Unk0058a940("", 0, action);
    }
    else
    {
        RHUnk00588530 *action =
            new RHUnk00588530(1, 0x15, element, 0xa, m_4d94, 50.0f, 0);
        action->m_68 = new RHSequence;
        RHUnk005866a0 *target = new RHUnk005866a0(1, 0x6a, element);
        target->FUN_00587060(0x1a, m_4d88);
        target->Unk00586e90(0x1b, *(unsigned short *)((char *)this + 0xc4));
        target->Unk00586ed0(0x1c, (int)m_4d94);
        target->AppendToSequence(new RHSequence);
        m_sequenceManager.Unk0058a940("", 0, action);
    }
    g_unk0x6c10e8->FUN_005c8120(0xa, (RHElement *)element);
    ((RHTitbits *)((char *)this + 0x4668))->AddTitbit(
        m_4d88, *(unsigned short *)((char *)this + 0xc4), (RHtitbitKind)0xa,
        (RHElement *)element, 0, (RHElementActorPC *)element, false, -1);
    if (m_4d94 && m_4d85)
        RHUnk00546050()->RHUnk005460c0(RHUnk00549250(0x16, element, 0));
}

// FUNCTION: GAME 0x004e1890
bool RHEngine::FUN_004e1890()
{
    unsigned count = *(unsigned *)((char *)this + 0x4a00);
    for (unsigned i = 0; i < count; ++i)
    {
        RHEngineSequenceList &actors = *(RHEngineSequenceList *)((char *)this + 0x49f8);
        actors.GoToUnk004e1fc0(i);
        if (*(void **)((char *)actors.cursor->data + 0x268))
            return true;
    }
    return false;
}

// FUNCTION: GAME 0x004e19c0
unsigned RHEngine::FUN_004e19c0(unsigned value)
{
    switch (value)
    {
    case 2: return 0x3b;
    case 3: return 0x3c;
    case 4: return 0x3d;
    case 5: return 0x3e;
    case 6: return 0x3f;
    case 7: return 0x40;
    case 8: return 0x41;
    case 9: return 0x42;
    case 10: return 0x43;
    default: return 0x3b;
    }
}

class RHSword
{
public:
    unsigned short GetStrikeMaximalDistance(int index) const;
};

// STUB: GAME 0x004e1a40
bool RHEngine::FUN_004e1a40(const SBGeoPoint2D &point, int mode)
{
    bool handled = false;
    RHElement *target = 0;
    if (FUN_004e1890())
    {
        unsigned count = m_49f8.m_count;
        for (unsigned index = 0; index < count; ++index)
        {
            m_49f8.Unk005c8e40(index);
            RHElementActor *actor = m_49f8.CurrentValue();
            if (*(unsigned *)((char *)actor + 0x268))
            {
                SBGeoPoint2D mouseWayPoint;
                FUN_004deeb0(*(const SBGeoPoint2D *)(*(char **)((char *)actor + 0x50) + 0x24),
                    mouseWayPoint);
                int way = (*(RHMessenger **)((char *)this + 0x68))->EvaluateMouseWay(
                    mouseWayPoint, ((RHElement *)actor)->FUN_004135b0());
                void *other = 0;
                if (*(void **)((char *)actor + 0x264))
                    other = *(void **)(*(char **)(*(void **)((char *)actor + 0x264)) + 8);
                int actorLayer = *(int *)(*(char **)((char *)actor + 0x50) + 0xe0);
                int otherLayer = other
                    ? *(int *)(*(char **)((char *)other + 0x50) + 0xe0) : actorLayer;
                switch (way)
                {
                case 0:
                    if (mode == 1 && FUN_004c7d80(point, 5, &target))
                    {
                        RHElement *element = (RHElement *)target;
                        if (((RHElementActorHuman *)actor)->FUN_0047d320(
                                (RHElementActorHuman *)element))
                        {
                            int targetLayer = *(int *)(*(char **)((char *)element + 0x50) + 0xe0);
                            if (targetLayer != actorLayer)
                            {
                                RHUnk00585ea0 *action =
                                    new RHUnk00585ea0(1, 0x3b, actor, element);
                                m_sequenceManager.Unk0058a940("", 0, action);
                            }
                            else
                            {
                                float distance =
                                    (float)((RHSword *)*(void **)((char *)actor + 0x25c))
                                        ->GetStrikeMaximalDistance(FUN_004e1f30(way)) * 0.9f;
                                RHUnk00585ea0 *attack = new RHUnk00585ea0(1, 0x3b, actor, element);
                                RHSequence *sequence = new RHSequence;
                                attack->AppendToSequence(sequence);
                                RHSequenceElementMovement *move =
                                    new RHSequenceElementMovement(1, 0x15, actor, 0x130,
                                        element, distance, 0);
                                *(RHSequence **)((char *)move + 0x68) = sequence;
                                m_sequenceManager.Unk0058a940("", 0, move);
                            }
                        }
                        else
                        {
                            element->FUN_004b26a0(&point, 1,
                                static_cast<RHElementActorPC *>(actor));
                            handled = true;
                            m_008c = element;
                        }
                    }
                    break;
                case 1:
                    handled = true;
                    break;
                case 2: case 3: case 4: case 5:
                    if (other)
                    {
                        if (otherLayer != actorLayer)
                        {
                            RHUnk00585ea0 *action = new RHUnk00585ea0(1, 0x3b, actor, other);
                            m_sequenceManager.Unk0058a940("", 0, action);
                        }
                        else
                        {
                            float distance =
                                (float)((RHSword *)*(void **)((char *)actor + 0x25c))
                                    ->GetStrikeMaximalDistance(FUN_004e1f30(way)) * 0.9f;
                            RHUnk00585ea0 *attack =
                                new RHUnk00585ea0(1, FUN_004e19c0(way), actor, other);
                            RHSequence *sequence = new RHSequence;
                            attack->AppendToSequence(sequence);
                            RHSequenceElementMovement *move =
                                new RHSequenceElementMovement(1, 0x15, actor, 0x130,
                                    other, distance, 0);
                            *(RHSequence **)((char *)move + 0x68) = sequence;
                            m_sequenceManager.Unk0058a940("", 0, move);
                        }
                    }
                    break;
                case 6: case 7: case 8: case 9: case 10:
                    if (other)
                    {
                        RHUnk00585ea0 *action =
                            new RHUnk00585ea0(1, FUN_004e19c0(way), actor, other);
                        m_sequenceManager.Unk0058a940("", 0, action);
                    }
                    break;
                }
            }
            else if (mode == 1 && FUN_004c7d80(point, 5, &target))
            {
                RHElement *element = (RHElement *)target;
                element->FUN_004b26a0(&point, 1, static_cast<RHElementActorPC *>(actor));
                handled = true;
                m_008c = element;
            }
        }
    }
    return handled;
}

// FUNCTION: GAME 0x004e1f30
unsigned RHEngine::FUN_004e1f30(unsigned value)
{
    switch (value)
    {
    case 2: return 0;
    case 3: return 1;
    case 4: return 2;
    case 5: return 3;
    case 6: return 4;
    case 7: return 5;
    case 8: return 6;
    case 9: return 7;
    case 10: return 8;
    default: return 10;
    }
}



// Parked at 0.8621: iterator-call argument scheduling differs.
// STUB: GAME 0x004e1fc0
void RHEngine::FUN_004e1fc0()
{
    unsigned count = *(unsigned *)((char *)this + 0x4a00);
    for (unsigned index = 0; index < count; ++index)
    {
        RHEngineSequenceList &actors = *(RHEngineSequenceList *)((char *)this + 0x49f8);
        actors.GoToUnk004e1fc0(index);
        void *actor = actors.cursor->data;
        if (*(unsigned *)((char *)actor + 0x268))
        {
            RHUnk00584d60 *action = new RHUnk00584d60(1, 0x34, actor);
            m_sequenceManager.Unk0058a940("", 0, action);
        }
    }
}

void EmitRHEngine004e1fc0(RHEngine *engine)
{
    engine->FUN_004e1fc0();
}

#include "RHJumpSector.h"
#include "RHSectorDoorCore.h"

// STUB: GAME 0x004d7880
unsigned char RHEngine::PerformMove(RHElementActor *actor, int animation, const SBGeoPoint2D &start,
    RHSector *startSector, unsigned short startLayer, const SBGeoPoint2D &destination,
    RHSector *endSector, unsigned short endLayer, bool queued)
{
    unsigned short action = RHUnk00546050()->Value26();
    RHElementActorPC *pc = static_cast<RHElementActorPC *>(actor);
    union {
        unsigned char routeBuilt;
        RHSequence *firstSequence;
    } outcome;
    SBGeoPoint2D point;
    RHUnk0051e1e0 *line;
    if (!queued)
    {
        if ((m_moveSector->m_30 & 0x8000) == 0x8000)
        {
            if (pc->HasContextualAction(0x16))
                line = static_cast<RHUnk0051e5e0 *>(m_moveSector)->FUN_0051e790(actor, pc->m_50->m_20, destination, true);
            else
                line = 0;
            if (line)
            {
                point = line->First();
                endSector = line->Owner();
            }
            else
            {
                point = destination;
                endSector = static_cast<RHUnk0051e5e0 *>(m_moveSector)->m_98;
            }
        }
        else
        {
            line = 0;
            point = destination;
        }
    }
    else if ((m_moveSector->m_30 & 0x8000) == 0x8000)
    {
        endSector = static_cast<RHUnk0051e5e0 *>(m_moveSector)->m_98;
        point = destination;
    }
    else
        point = destination;
    if (!queued)
    {
        unsigned short level = 1;
        RHSequence *sequence = new RHSequence;
        if (line)
        {
            outcome.routeBuilt = sequence->FUN_00583630(level, pc->m_50->m_88 == 0x10 ? pc->m_254 : actor,
                animation, start, startSector, startLayer, endSector, endLayer, 0, line, 0.0f, 0);
            if (outcome.routeBuilt)
            {
                RHUnk005866a0 *jump = new RHUnk005866a0(level++, 0x53, actor);
                jump->Unk00586ed0(0x17, reinterpret_cast<int>(line));
                line = line->m_other;
                jump->Unk00586ed0(0x18, reinterpret_cast<int>(line));
                jump->AppendToSequence(sequence);
                RHUnk00588530 *move = new RHUnk00588530(level, 0x14, actor, animation,
                    destination, 0, 0.0f, 0UL);
                move->m_98 = 1.0f;
                move->AppendToSequence(sequence);
                pc->FUN_004909a0(sequence);
                m_sequenceManager.Launch("", 0, sequence);
                pc->HeroSpeaking(0xc, 0, 0xff);
            }
            else if (sequence)
                delete sequence;
        }
        else
        {
            outcome.routeBuilt = sequence->FUN_00582640(level, actor, animation, start, startSector, startLayer,
                point, endSector, endLayer, 0, 0.0f, 0, 1.0f);
            if (outcome.routeBuilt)
            {
                (new RHUnk00584d60(level, 0x51, actor))->AppendToSequence(sequence);
                pc->FUN_004909a0(sequence);
                m_sequenceManager.Launch("", 0, sequence);
                pc->HeroSpeaking(0xc, 0, 0xff);
            }
            else if (sequence)
                delete sequence;
        }
    }
    else
    {
        outcome.firstSequence = new RHSequence;
        RHSequence *second = new RHSequence;
        (new RHUnk00588530(1, 0x15, actor, animation, point, endSector, endLayer, 0.0f, 0))
            ->AppendToSequence(outcome.firstSequence);
        (new RHUnk00584d60(1, 0x51, actor))->AppendToSequence(second);
        RHUnk00613e90 position;
        unsigned long id;
        if ((endSector->m_30 >> 12) & 1)
        {
            SBGeoPoint2D doorPoint;
            doorPoint = static_cast<RHSectorDoor *>(endSector)->m_gate->m_94;
            m_grid.Convert2DTo3D(position, doorPoint, 8);
            id = m_titbits.AddTitbit(position, endLayer, (RHtitbitKind)3, 0, animation == 10,
                pc, animation == 10, -1);
        }
        else if ((endSector->m_30 & 0x8000) != 0x8000)
        {
            m_grid.Convert2DTo3D(position, destination, 4);
            if (animation == 10)
                id = m_titbits.AddTitbit(position, endLayer, (RHtitbitKind)3, 0, 1, pc, false, -1);
            else
                id = m_titbits.AddTitbit(position, endLayer, (RHtitbitKind)3, 0, 0, pc, false, -1);
        }
        else
            id = reinterpret_cast<unsigned long>(outcome.firstSequence);
        pc->SetQuickActionSequence(outcome.firstSequence, second, action, id);
    }
    unsigned char result;
    memcpy(&result, &outcome, sizeof(result));
    return result;
}

// FUNCTION: GAME 0x004e2150
RHUnk0051e1e0 *RHEngine::FUN_004e2150(RHUnk0051e5e0 *target, const SBGeoPoint2D &point)
{
    unsigned count = ((RHSectorActorList *)((char *)this + 0x49f8))->m_count;
    for (unsigned index = 0; index < count; ++index)
    {
        RHSectorActorList &selection = *(RHSectorActorList *)((char *)this + 0x49f8);
        selection.Unk005c8e40(index);
        RHElementActorPC *pc = (RHElementActorPC *)selection.CurrentValue();
        if (pc->HasContextualAction(0x16))
        {
            if (*(void **)((char *)pc + 0x268))
            {
                if (pc->FUN_0049d520() < 100.0f)
                    pc->FUN_0049d520();
            }
            else
                pc->FUN_0049d520();
            return target->FUN_0051e790((RHElementActor *)pc,
                *(SBGeoPoint2D *)((char *)*(void **)((char *)pc + 0x50) + 0x24), point, false);
        }
    }
    return 0;
}

#include "RHProjectileVector.h"
#include "RHPlayerProfile.h"
#include "RHElementArrow.h"
#include "RHElementNet.h"

static inline short TrajectoryHeading(const RHElementActorPC &actor, const RHUnk00613e90 &destination)
{
    const SBGeoPoint2D start = actor.FUN_004237d0();
    RHUnk005fc3b0 direction(destination.x - start.m_x, destination.y - start.m_y);
    return direction.FUN_005fcc50(0.57357645f);
}

// STUB: GAME 0x004d9700
bool RHEngine::IsValidTrajectory(const SBGeoPoint2D &point, const RHUnk00613e90 &destination, RHElement *target)
{
    if (RHUnk00546050()->Flag20())
    {
        m_trajectoryValid = true;
        return true;
    }

    RHUnk00613e90 origin;
    RHUnk00613e90 endpoint;
    RHProjectileVector startJump;
    RHProjectileVector endJump;
    if (m_0068->m_stationaryCount < 2)
    {
        m_trajectoryValid = false;
        return false;
    }
    if (m_trajectoryValid)
        return m_trajectoryValid;

    m_projectilePreview->m_138.DeleteSteps();
    m_trajectoryObstructed = false;
    RHElementActorPC *actor = static_cast<RHElementActorPC *>(m_49f8.m_head->m_next->m_data);
    switch (m_projectilePreview->m_b0)
    {
    case 0:
        m_trajectoryValid = false;
        break;
    case 1:
    {
        RHUnk0051e1e0 *line = FUN_004e2150(static_cast<RHUnk0051e5e0 *>(m_moveSector), point);
        startJump.x = (line->First().m_x + line->Second().m_x) * 0.5f;
        startJump.z = (line->m_30 + line->m_34) * 0.5f;
        startJump.y = (line->First().m_y + line->Second().m_y) * 0.5f + startJump.z;
        line = line->m_other;
        endJump.x = (line->First().m_x + line->Second().m_x) * 0.5f;
        endJump.z = (line->m_30 + line->m_34) * 0.5f;
        endJump.y = (line->First().m_y + line->Second().m_y) * 0.5f + endJump.z;
        m_projectilePreview->ComputeTrajectoryJump(startJump, endJump);
        m_projectilePreview->m_50->SetLayer(m_moveLayer);
        m_trajectoryValid = true;
        break;
    }
    case 4:
        actor->FUN_00479770(origin, TrajectoryHeading(*actor, destination), 0xda, 1);
        m_projectilePreview->ComputeTrajectory(origin, m_projectilePreview->ComputeInitialThrowVelocity(
            RHProjectileVector(origin, destination), 15.0f, 0.8f, 0, 0));
        m_trajectoryValid = true;
        break;
    case 5:
    {
        RHElementArrow arrow;
        arrow.SetPreviewTrajectory(false);
        if ((target->m_04 & 7) == 4)
            static_cast<RHElementActorHuman *>(target)->FUN_00479320(endpoint);
        else
        {
            if (m_4aa8)
                arrow.m_135 = true;
            endpoint = static_cast<RHElementTarget *>(target)->GetCenter();
        }
        actor->ComputeBowPoint(origin, 1, TrajectoryHeading(*actor, endpoint));
        RHProjectileVector direction(origin, endpoint);
        float distance = direction.Norm() * 0.1f;
        if (distance < 1.0f)
            distance = 1.0f;
        arrow.RHElementProjectile::ComputeTrajectory(origin, arrow.ComputeInitialThrowVelocity(
            direction, distance, 0.9f, 0, (target->m_04 & 3) ? 0 : target));
        m_trajectoryObstructed = !arrow.WillHit(target);
        if (m_trajectoryObstructed)
        {
            m_projectilePreview->CopyTrajectory(&arrow);
            m_projectilePreview->m_50->SetLayer(arrow.m_50->Layer());
        }
        m_trajectoryValid = true;
        break;
    }
    case 6:
    {
        const short heading = TrajectoryHeading(*actor, destination);
        if (target->m_elementType == 4)
            static_cast<RHElementActorHuman *>(target)->FUN_00478c20(endpoint, 0);
        else
            endpoint = static_cast<RHElementTarget *>(target)->GetCenter();
        actor->FUN_00479770(origin, heading, 0xdc, 1);
        m_projectilePreview->ComputeTrajectory(origin, m_projectilePreview->ComputeInitialThrowVelocity(
            RHProjectileVector(origin, endpoint), 0.001f, 0.1f, 1, target->m_elementType == 4 ? target : 0));
        m_trajectoryValid = true;
        break;
    }
    case 7:
        actor->FUN_00479770(origin, TrajectoryHeading(*actor, destination), 0x7c, 1);
        m_projectilePreview->ComputeTrajectory(origin, m_projectilePreview->ComputeInitialThrowVelocity(
            RHProjectileVector(origin, destination), 15.0f, 0.2f, 0, 0));
        m_trajectoryValid = m_projectilePreview->m_50->Layer() != 0xffff;
        break;
    case 9:
        actor->FUN_00479770(origin, TrajectoryHeading(*actor, destination), 0xa8, 1);
        if (!reinterpret_cast<const RHPlayerProfile *>(RHPlayerProfileManagerStorage::mInstance.FUN_0055dbb0())->GetM1c())
        {
            RHElementNet net(0);
            net.RHElementProjectile::ComputeTrajectory(origin, net.ComputeInitialThrowVelocity(
                RHProjectileVector(origin, destination), 30.0f, 0.6f, 0, 0));
            net.FUN_004b1730();
            m_trajectoryObstructed = net.IsObstructed();
            m_projectilePreview->CopyTrajectory(&net);
            m_projectilePreview->m_50->SetLayer(net.m_50->Layer());
        }
        else
        {
            m_projectilePreview->ComputeTrajectory(origin, m_projectilePreview->ComputeInitialThrowVelocity(
                RHProjectileVector(origin, destination), 30.0f, 0.6f, 0, 0));
            m_trajectoryObstructed = false;
        }
        m_trajectoryValid = true;
        break;
    case 11:
        actor->FUN_00479770(origin, TrajectoryHeading(*actor, destination), 0xf3, 1);
        m_projectilePreview->ComputeTrajectory(origin, m_projectilePreview->ComputeInitialThrowVelocity(
            RHProjectileVector(origin, destination), 50.0f, 0.5f, 0, 0));
        m_trajectoryValid = true;
        break;
    }
    return m_trajectoryValid;
}

// FUNCTION: GAME 0x004e21e0
bool RHEngine::FUN_004e21e0(void *actor)
{
    if (!actor)
    {
        unsigned count = *(unsigned *)((char *)this + 0x4a00);
        for (unsigned index = 0; index < count; ++index)
        {
            RHEngineSequenceList &actors = *(RHEngineSequenceList *)((char *)this + 0x49f8);
            actors.GoToUnk004e1fc0(index, true);
            if (!((RHElementActorPC *)actors.cursor->data)->HasContextualAction(0x15))
                return false;
        }
        return true;
    }
    return ((RHElementActorPC *)actor)->HasContextualAction(0x15);
}

bool EmitRHEngine004e21e0(RHEngine *engine, void *actor)
{
    return engine->FUN_004e21e0(actor);
}

// Parked: 53.01%.
// STUB: GAME 0x004e2390
void RHEngine::FUN_004e2390(void *actor)
{
    RHbeamMe beamMe;
    void **first = *(void ***)((char *)this + 0x4220);
    unsigned count = first ? *(void ***)((char *)this + 0x4224) - first : 0;
    if (!count)
    {
        SBAssert(0,
            // STRING: GAME 0x006af60c
            "P:\\Robin Hood\\RHengine.cpp", 0x3e44,
            // STRING: GAME 0x006af628
            "ACH DU DICKES SCHWEIN : Reinforcement cannot arrive because there is no reinforcement door !");
        return;
    }
    void *door = first[(unsigned)rand() % count];
    SBGeoPoint2D &origin = *(SBGeoPoint2D *)((char *)door + 0x18);
    beamMe.m_point = origin;
    beamMe.m_8 = *(unsigned short *)((char *)door + 0x14);
    void *doorSector = *(void **)((char *)door + 0xc);
    beamMe.m_a = doorSector ? *(unsigned short *)((char *)doorSector + 0x38) : 0xffff;
    void *sector = beamMe.m_a == 0xffff
        ? *(void **)((char *)this + 0x42a0)
        : (*(void ***)((char *)this + 0x4180))[beamMe.m_a];
    RHBonusProjection *projection = ((RHUnk0057d490 *)sector)->FUN_0057d800(origin);
    if (!projection)
        beamMe.m_c = 0xffff;
    else
        beamMe.m_c = (unsigned short)((RHEngineReinforcementCalls *)((char *)this + 0x425c))->FUN_004e4460(projection, 1);
    beamMe.m_e = (char)*(unsigned *)((char *)this + 0x42a4);
    beamMe.m_10 = 0;
    void *description = ((RHEngineReinforcementCalls *)g_unk0x6c07fc)->FUN_00452130(*(void **)((char *)actor + 0x5fc));
    if (description)
    {
        ((RHEngineReinforcementCalls *)actor)->FUN_004936a0(0);
        RHElementActorPC *reinforcement = new RHElementActorPC((RHPCDescription *)description);
        *((char *)description + 0x44) = 1;
        *(unsigned short *)((char *)description + 0x3c) = 0xffff;
        ((RHEngineReinforcementCalls *)reinforcement)->FUN_00491fd0(beamMe);
        *(unsigned short *)((char *)reinforcement + 0x10) = 1;
        AddElement((RHElement *)reinforcement, true, true);
        FUN_0048c5b0(reinforcement, 0);
        RHSequence *sequence = new RHSequence;
        RHUnk00588530 *arrival = new RHUnk00588530(1, 0x13, reinforcement, 6, 0);
        *(void **)((char *)arrival + 0x7c) = door;
        *(int *)((char *)arrival + 0x88) = 2;
        arrival->AppendToSequence(sequence);
        SBGeoPoint2D destination;
        unsigned attempt;
        SBGeoPoint2D &exit = *(SBGeoPoint2D *)((char *)door + 0x20);
        for (attempt = 0; attempt < 10; ++attempt)
        {
            destination = exit.Unk005fc190(SBGeoVector2D(
                (float)(rand() * 100) * 0.00003051850944757461548f - 50.0f,
                (float)(rand() * 100) * 0.00003051850944757461548f - 50.0f));
            if (m_grid.IsReachableThick(
                exit, destination, *(unsigned short *)((char *)door + 0x16),
                ((RHEngineReinforcementCalls *)reinforcement)->FUN_004a49e0()))
                break;
        }
        if (attempt < 10)
        {
            RHUnk00588530 *movement = new RHUnk00588530(2, 0x14, reinforcement, 6, destination, 0, 0.0f, 1);
            movement->AppendToSequence(sequence);
        }
        ((RHSequenceManager *)((char *)this + 0x43f8))->Launch("", 0, sequence);
    }
}

// FUNCTION: GAME 0x004e27a0
void RHEngine::CreateMasters()
{
    RHElementObjectMaster::AddMasterObject(5, new RHElementObjectMaster(
        // STRING: GAME 0x006afa30
        "ACCESSORIES_Arrow",
        // STRING: GAME 0x006afa44
        "ACCESSOIRES Fleche", 0x3001, 5, true));
    RHElementObjectMaster::AddMasterObject(6, new RHElementObjectMaster(
        // STRING: GAME 0x006afa04
        "ACCESSORIES_Stone",
        // STRING: GAME 0x006afa18
        "ACCESSOIRES Cailloux", 0x3004, 6, true));
    RHElementObjectMaster::AddMasterObject(3, new RHElementObjectMaster(
        // STRING: GAME 0x006af9e4
        "ACCESSORIES_Ale",
        // STRING: GAME 0x006af9f4
        "ACCESSOIRES Ale", 0x3009, 3, true));
    RHElementObjectMaster::AddMasterObject(4, new RHElementObjectMaster(
        // STRING: GAME 0x006af9bc
        "ACCESSORIES_Apple",
        // STRING: GAME 0x006af9d0
        "ACCESSOIRES Pomme", 0x3002, 4, true));
    RHElementObjectMaster::AddMasterObject(7, new RHElementObjectMaster(
        // STRING: GAME 0x006af988
        "ACCESSORIES_MoneyBag",
        // STRING: GAME 0x006af9a0
        "ACCESSOIRES Bourse d'argent", 0x3003, 7, true));
    RHElementObjectMaster::AddMasterObject(11, new RHElementObjectMaster(
        // STRING: GAME 0x006af960
        "ACCESSORIES_Wasp",
        // STRING: GAME 0x006af974
        "ACCESSOIRES Guepes", 0x3005, 11, true));
    RHElementObjectMaster::AddMasterObject(13, new RHElementObjectMaster(
        // STRING: GAME 0x006af944
        "ACCESSORIES_Coat",
        // STRING: GAME 0x006af958
        "Manteau", 0x300a, 13, true));
    RHElementObjectMaster::AddMasterObject(9, new RHElementObjectMaster(
        // STRING: GAME 0x006af920
        "ACCESSORIES_Net",
        // STRING: GAME 0x006af930
        "ACCESSOIRES Filet", 0x3007, 9, true));
    RHElementObjectMaster::AddMasterObject(8, new RHElementObjectMaster(
        // STRING: GAME 0x006af8f4
        "ACCESSORIES_Coin",
        // STRING: GAME 0x006af908
        "ACCESSOIRES Piece d'or", 0x3008, 8, true));
    RHElementObjectMaster::AddMasterObject(10, new RHElementObjectMaster(
        // STRING: GAME 0x006af8d4
        "ACCESSORIES_WaspSting",
        // STRING: GAME 0x006af8ec
        "Guepe", 0x3006, 10, true));
    RHElementObjectMaster::AddMasterObject(15, new RHElementObjectMaster(
        // STRING: GAME 0x006af8bc
        "BONUS_Ale",
        // STRING: GAME 0x006af8c8
        "BONUS Ale", 0x4001, 15, false));
    RHElementObjectMaster::AddMasterObject(14, new RHElementObjectMaster(
        // STRING: GAME 0x006af894
        "BONUS_FourLeavedClover",
        // STRING: GAME 0x006af8ac
        "BONUS Trefle", 0x4002, 14, false));
    RHElementObjectMaster::AddMasterObject(16, new RHElementObjectMaster(
        // STRING: GAME 0x006af874
        "BONUS_Apples",
        // STRING: GAME 0x006af884
        "BONUS Pommes", 0x4004, 16, false));
    RHElementObjectMaster::AddMasterObject(17, new RHElementObjectMaster(
        // STRING: GAME 0x006af854
        "BONUS_Arrows",
        // STRING: GAME 0x006af864
        "BONUS Fleches", 0x4003, 17, false));
    RHElementObjectMaster::AddMasterObject(18, new RHElementObjectMaster(
        // STRING: GAME 0x006af83c
        "BONUS_Shield",
        // STRING: GAME 0x006af84c
        "Shield", 0x4005, 18, false));
    RHElementObjectMaster::AddMasterObject(19, new RHElementObjectMaster(
        // STRING: GAME 0x006af81c
        "BONUS_LegOfLamb",
        // STRING: GAME 0x006af82c
        "BONUS Gigots", 0x4006, 19, false));
    RHElementObjectMaster::AddMasterObject(20, new RHElementObjectMaster(
        // STRING: GAME 0x006af800
        "BONUS_Nets",
        // STRING: GAME 0x006af80c
        "BONUS Filets", 0x4007, 20, false));
    RHElementObjectMaster::AddMasterObject(21, new RHElementObjectMaster(
        // STRING: GAME 0x006af7e0
        "BONUS_Plants",
        // STRING: GAME 0x006af7f0
        "BONUS Plantes", 0x4008, 21, false));
    RHElementObjectMaster::AddMasterObject(22, new RHElementObjectMaster(
        // STRING: GAME 0x006af7b8
        "BONUS_MoneyBag",
        // STRING: GAME 0x006af7c8
        "BONUS Bourses d'argent", 0x4009, 22, false));
    RHElementObjectMaster::AddMasterObject(24, new RHElementObjectMaster(
        // STRING: GAME 0x006af798
        "BONUS_Stones",
        // STRING: GAME 0x006af7a8
        "BONUS Cailloux", 0x400a, 24, false));
    RHElementObjectMaster::AddMasterObject(25, new RHElementObjectMaster(
        // STRING: GAME 0x006af778
        "BONUS_WaspsNest",
        // STRING: GAME 0x006af788
        "BONUS Guepes", 0x400b, 25, false));
    RHElementObjectMaster::AddMasterObject(12, new RHElementObjectMaster(
        // STRING: GAME 0x006af758
        "BONUS_Parchment",
        // STRING: GAME 0x006af768
        "BONUS Parchemin", 0x400c, 12, false));
    RHElementObjectMaster::AddMasterObject(23, new RHElementObjectMaster(
        // STRING: GAME 0x006af728
        "BONUS_GoldBagsRansom",
        // STRING: GAME 0x006af740
        "BONUS Sac d'or rancon", 0x400d, 23, false));
    RHElementObjectMaster::AddMasterObject(26, new RHElementObjectMaster(
        // STRING: GAME 0x006af710
        "Relic_Ampulla",
        // STRING: GAME 0x006af720
        "Huile", 0x400e, 26, false));
    RHElementObjectMaster::AddMasterObject(27, new RHElementObjectMaster(
        // STRING: GAME 0x006af6f8
        "Relic_Spoon",
        // STRING: GAME 0x006af704
        "Cuillere", 0x400f, 27, false));
    RHElementObjectMaster::AddMasterObject(28, new RHElementObjectMaster(
        // STRING: GAME 0x006af6e0
        "Relic_Crown",
        // STRING: GAME 0x006af6ec
        "Couronne", 0x4010, 28, false));
    RHElementObjectMaster::AddMasterObject(29, new RHElementObjectMaster(
        // STRING: GAME 0x006af6cc
        "Relic_Stamp",
        // STRING: GAME 0x006af6d8
        "Sceau", 0x4011, 29, false));
    RHElementObjectMaster::AddMasterObject(30, new RHElementObjectMaster(
        // STRING: GAME 0x006af6b4
        "Relic_Sceptre",
        // STRING: GAME 0x006af6c4
        "Sceptre", 0x4012, 30, false));
    RHElementObjectMaster::AddMasterObject(31, new RHElementObjectMaster(
        // STRING: GAME 0x006af69c
        "Relic_Book",
        // STRING: GAME 0x006af6a8
        "Registre", 0x4013, 31, false));
    RHElementObjectMaster::AddMasterObject(32, new RHElementObjectMaster(
        // STRING: GAME 0x006af688
        "Relic_Sword",
        // STRING: GAME 0x006af694
        "Epee", 0x4014, 32, false));
}

// FUNCTION: GAME 0x004e3020
RHElementActorPC *RHEngine::GetPC(RHPCDescription *description) const
{
    unsigned count = PCCount();
    for (unsigned i = 0; i < count; ++i)
    {
        void *actor = m_pcs[i];
        if (*(RHPCDescription **)((char *)actor + 0x5f8) == description)
            return (RHElementActorPC *)actor;
    }
    void *profile = *(void **)((char *)description + 0x40);
    SBString *name = (SBString *)((char *)profile + 0x14);
    SBAssert(0, "P:\\Robin Hood\\RHengine.cpp", 0x3edf,
        // STRING: GAME 0x006afa58
        "ACHTUNG : PC for profile \"%s\" was not found !", name->m_chars ? name->m_chars : "");
    return 0;
}

// FUNCTION: GAME 0x004e3090
RHElementActorPC *RHEngine::GetPC(const RHCharacterProfile *profile) const
{
    unsigned count = PCCount();
    for (unsigned i = 0; i < count; ++i)
    {
        void *actor = m_pcs[i];
        if (*(const RHCharacterProfile **)((char *)actor + 0x5fc) == profile)
            return (RHElementActorPC *)actor;
    }
    const char *name = *(const char **)((const char *)profile + 0x18);
    SBAssert(0, "P:\\Robin Hood\\RHengine.cpp", 0x3efc,
        "ACHTUNG : PC for profile \"%s\" was not found !", name ? name : "");
    return 0;
}

// FUNCTION: GAME 0x004e3100
void RHEngine::FUN_004e3100(int action)
{
    if (*(int *)((char *)**(void ***)((char *)g_unk0x6c07fc + 0x178) + 0x3c) != 8)
        return;
    unsigned count = PCCount();
    if (action == 25)
    {
        for (unsigned i = 0; i < count; ++i)
        {
            void *actor = m_pcs[i];
            if (*(char *)((char *)actor + 0x12) &&
                (((RHElementActorPC *)actor)->FUN_0049d4f0(25) || ((RHElementActorPC *)actor)->FUN_0049d4f0(26) ||
                 ((RHElementActorPC *)actor)->HasContextualAction(25) || ((RHElementActorPC *)actor)->HasContextualAction(26)))
            {
                *(char *)((char *)actor + 0x92) = 1;
                *(int *)((char *)actor + 0xa0) = 0;
                *(unsigned short *)((char *)actor + 0xa4) = 2;
            }
        }
    }
    else
    {
        for (unsigned i = 0; i < count; ++i)
        {
            void *actor = m_pcs[i];
            if (*(char *)((char *)actor + 0x12) &&
                (((RHElementActorPC *)actor)->FUN_0049d4f0(action) || ((RHElementActorPC *)actor)->HasContextualAction(action)))
            {
                *(char *)((char *)actor + 0x92) = 1;
                *(int *)((char *)actor + 0xa0) = 0;
                *(unsigned short *)((char *)actor + 0xa4) = 2;
            }
        }
    }
}

#include "RHGameCampaignView.h"
#include "RHCampaignPropertyCalls.h"
#include "RHPortraitActorCalls.h"
// FUNCTION: GAME 0x004e3260
void RHEngine::FUN_004e3260()
{
    RHGameCampaignView *campaign = (RHGameCampaignView *)g_unk0x6c07fc;
    RHGameMission *mission = campaign->m_178;
    ((RHGameCampaignView *)g_unk0x6c07fc)->FUN_00456540(*(bool *)((char *)this + 0x4a50), 0);
    unsigned survivors = 0;
    unsigned casualties = 0;
    unsigned bonus = 0;
    unsigned count = m_npcs.size();
    for (unsigned i = 0; i < count; ++i)
    {
        RHElementActorNPC *npc = m_npcs[i];
        if ((*(unsigned *)((char *)npc + 4) & 0x1f) == 0x14 &&
            ((RHEngineExtendedMissionElementCalls *)npc)->Unk130() == 1)
        {
            if ((short)((RHEngineExtendedMissionElementCalls *)npc)->Unkcc() > 0)
            {
                ++survivors;
                ++*(unsigned *)((char *)this + 0x4a6c);
                if (*(int *)((char *)*(void **)((char *)npc + 0x50) + 0x8c) == 0x12 || *((char *)npc + 0x1ce))
                    bonus += 70;
            }
            else
                ++casualties;
        }
    }
    unsigned pcs = m_pcs.size();
    for (unsigned j = 0; j < pcs; ++j)
        if (((RHUnk005d73d0Actor *)m_pcs[j])->FUN_0049f510())
            m_pcs[j]->FUN_004a05a0();
    if (*(bool *)((char *)this + 0x4a50))
    {
        ((RHUnk00450b60 *)campaign)->Unk(4, survivors);
        ((RHUnk00450b60 *)campaign)->Unk(5, casualties);
        ((RHUnk00450b60 *)campaign)->Unk(2, bonus);
        if (*(int *)((char *)*(void **)mission + 0x34) != 3)
            ((RHUnk00450b60 *)campaign)->Unk(2, 1000);
        unsigned total = survivors + casualties;
        float ratio;
        if (total != 0)
            ratio = (float)survivors / total;
        else
            ratio = 0.0f;
        switch (*(int *)(((RHUnk0055dbb0 *)g_unk0x006c0e48)->FUN_0055dbb0() + 0x1c))
        {
        case 0:
            ratio = 1.0f - (1.0f - ratio) * 0.5f;
            break;
        case 2:
            ratio = 1.0f - (1.0f - ratio) * 2.0f;
            if (ratio < 0.0f)
                ratio = 0.0f;
            break;
        }
        void *profile = *(void **)mission;
        unsigned short low = *(unsigned short *)((char *)profile + 0x64);
        unsigned recruits = (unsigned)((*(unsigned short *)((char *)profile + 0x66) - low) * ratio + low);
        *((char *)campaign + 0x1c0) = 0;
        for (unsigned k = 0; k < recruits; ++k)
            ((RHCampaign *)campaign)->FUN_004524b0(0xffff);
        *(unsigned *)((char *)this + 0x4a74) = recruits;
        if (campaign->m_180)
            ((RHGame *)g_unk0x6c0b3c)->UpdateBlazons(0, 0, 0, true);
        *(bool *)((char *)this + 0x4a52) = true;
    }
    else
    {
        *(unsigned *)((char *)this + 0x4a74) = 0;
        *(bool *)((char *)this + 0x4a54) = true;
    }
}

// FUNCTION: GAME 0x004e34f0
int RHEngine::FUN_004e34f0()
{
    if (*(unsigned int *)((char *)this + 0x4a00) == 1)
    {
        void **node = **(void ****)((char *)this + 0x49fc);
        if (((RHElementActorPC *)node[2])->HasContextualAction(28))
            return 1;
    }
    return 0;
}

// FUNCTION: GAME 0x004e3520
void RHEngine::LoadDynRes(unsigned mission)
{
    char directory[0x104];
    GetCurrentDirectoryA(0x104, directory);
    SetCurrentDirectoryA(g_unk0x006c0580.m_e0.c_str());
    if (!((RHMapDescription *)((char *)this + 0x4d68))->FUN_0063cda0(mission))
    {
        SBAssert(0, "P:\\Robin Hood\\RHengine.cpp", 0x4055,
            "Warning: unable to load the resource description for the mission '%s'\n", &mission);
    }
    SetCurrentDirectoryA(directory);
}

// FUNCTION: GAME 0x004e35a0
RHDialogueSet *RHEngine::GetDynResources(unsigned long mission)
{
    if (!mission)
        mission = ***((unsigned ***)((char *)g_unk0x6c07fc + 0x178));
    RHMapDescription &description = *(RHMapDescription *)((char *)this + 0x4d68);
    if (!description.FUN_0063c9e0(mission))
        LoadDynRes(mission);
    return (RHDialogueSet *)description.FUN_0063c9e0(mission);
}

// FUNCTION: GAME 0x004e35f0
void RHEngine::FUN_004e35f0(SBFile &file)
{
    FUN_005e1d50(file, 0x544f544f, 2);
    unsigned short count;
    file.Access(&count, 2);
    while (count)
    {
        RHElementActorPC *actor = RHElementActorPC::CreatePCFromMissionStream(file);
        AddElement((RHElement *)actor, true, true);
        ((RHEngineWidenedCalls *)actor)->FUN_004e3660(0);
        --count;
    }
    FUN_005e20c0(file);
}

// FUNCTION: GAME 0x004e3660
void RHEngineWidenedCalls::FUN_004e3660(char flag)
{
    *(char *)((char *)this + 0x4e8) = flag;
    RHUnk00546050()->RHUnk005460c0(RHUnk00549250(flag ? 11 : 12, this));
}

#include "RHEngineSpriteCalls.h"

// FUNCTION: GAME 0x004e36d0
void RHEngine::FUN_004e36d0()
{
    void **first = *(void ***)((char *)this + 0x48dc);
    unsigned count = first == 0 ? 0 : *(void ***)((char *)this + 0x48e0) - first;
    for (unsigned i = 0; i < count; ++i) {
        void *element = (*(void ***)((char *)this + 0x48dc))[i];
        if ((*(unsigned *)((char *)element + 4) & 3) == 1)
            (*(RHEngineSpriteCalls **)((char *)element + 0x50))->FUN_005bd4e0();
    }
}

// FUNCTION: GAME 0x004e3720
int RHEngine::FUN_004e3720(void *first, int second, unsigned short type, void *fourth, void *fifth)
{
    *(unsigned short *)((char *)this + 0xc4) = type;
    *(void **)((char *)this + 0xcc) = fifth;
    *(void **)((char *)this + 0xc8) = fourth;
    return PerformGroupMove(*static_cast<const SBGeoPoint2D *>(first), false, second, false);
}

#include "RHEngineAccessors.h"

// FUNCTION: GAME 0x004e3760
void *RHUnk004e3760::Get()
{
    return (char *)this + 0x42f4;
}

// GLOBAL: GAME 0x00677de4
float g_unk0x00677de4 = 2500.0f;

#include "RHPositionInterfaceCore.h"

// STUB: GAME 0x004e39b0
void RHEngine::FUN_004e39b0(RHElementActorHuman *actor, bool value)
{
    RHElementActorHuman *source = actor;
    char *sourceSprite = *(char **)((char *)actor + 0x50);
    if ((unsigned char)(*(unsigned *)(*(char **)(sourceSprite + 0xe0) + 0x30) >> 13) & 1)
        return;
    typedef std::vector<unsigned long> Storage;
    unsigned (Storage::*size)() const = &Storage::size;
    unsigned count = (((const Storage *)&m_actors)->*size)();
    if (value)
    {
        source->FUN_0047aba0();
        source->m_47c = 0;
        for (unsigned index = 0; index < count; ++index)
        {
            RHElementActorHuman *current = (RHElementActorHuman *)m_actors[index];
            if (current == source || current->ElementTypeBits() != 4 || current->m_47c)
                continue;
            char *sprite = *(char **)((char *)current + 0x50);
            const RHPositionInterface &position = *(const RHPositionInterface *)(sprite + 4);
            unsigned type = position.m_88;
            if (type != 3 && type != 0xd && type != 0xc && type != 0x12 && type != 0x11)
                continue;
            char *otherSprite = *(char **)((char *)source + 0x50);
            const RHPositionInterface &otherPosition = *(const RHPositionInterface *)(otherSprite + 4);
            if (position.m_da != otherPosition.m_da || position.m_dc != otherPosition.m_dc)
                continue;
            if (position.m_20.Unk005fc110(otherPosition.m_20).Unk005fc6d0(1.0f) < g_unk0x00677de4)
            {
                current->m_47c = 1;
                source->m_47c = 1;
            }
        }
    }
    else
    {
        for (unsigned index = 0; index < count; ++index)
        {
            RHElementActorHuman *current = (RHElementActorHuman *)m_actors[index];
            if (current == source || current->ElementTypeBits() != 4 || current->m_47c != 1)
                continue;
            char *sprite = *(char **)((char *)current + 0x50);
            const RHPositionInterface &position = *(const RHPositionInterface *)(sprite + 4);
            unsigned type = position.m_88;
            if (type != 3 && type != 0xd && type != 0xc && type != 0x12 && type != 0x11)
                continue;
            char *otherSprite = *(char **)((char *)source + 0x50);
            const RHPositionInterface &otherPosition = *(const RHPositionInterface *)(otherSprite + 4);
            if (position.m_da != otherPosition.m_da || position.m_dc != otherPosition.m_dc)
                continue;
            if (position.m_20.Unk005fc110(otherPosition.m_20).Unk005fc6d0(1.0f) < g_unk0x00677de4)
                FUN_004e39b0(current, true);
        }
        source->m_47c = 0;
        *(unsigned char *)((char *)source + 0x110) = 0;
    }
}

// FUNCTION: GAME 0x004e3c20
void RHEngine::FUN_004e3c20(const SBGeoPoint2D &point)
{
    RHElementActorPC *actor = 0;
    int command;
    if (!*(char *)((char *)this + 0x72) && !*(char *)((char *)this + 0x73) &&
        FUN_004c7e10(point, 1, &actor))
        command = 41;
    else
        command = 42;
    (*(RHMessenger **)((char *)this + 0x68))->RHUnk005460c0(RHUnk00549250(command, actor));
}

// FUNCTION: GAME 0x004e3cd0
bool RHEngine::FUN_004e3cd0()
{
    void **first = *(void **volatile *)((char *)this + 0x493c);
    unsigned count;
    if (first == 0)
        count = 0;
    else
        count = *(void ***)((char *)this + 0x4940) - first;
    for (unsigned index = 0; index < count; ++index)
    {
        void *value = (*(void ***)((char *)this + 0x493c))[index];
        if (*(int *)((char *)value + 0x5e8))
            return true;
    }
    return false;
}

// TEMPLATE: GAME 0x004582d0 FOLDED
// ?insert@?$vector@HV?$allocator@H@std@@@std@@QAEXPAHIABH@Z

static inline void ResizeScriptGlobals(SBArray<int> &values, unsigned count)
{
    int value = 0;
    if (values.size() < count)
        SBVectorInsert<int>(values, values.end(), count - values.size(), value);
    else if (count < values.size())
        values.erase(values.begin() + count, values.end());
    values.m_changed = true;
}

// FUNCTION: GAME 0x004e3d20
void RHEngine::FUN_004e3d20(int index, int value)
{
    if (index >= static_cast<int>(m_4c58.size()))
        ResizeScriptGlobals(m_4c58, index + 16);
    m_4c58[index] = value;
}

#include <list>

// STUB: GAME 0x004e3e70
void RHEngine::FUN_004e3e70()
{
    unsigned char flags = *(unsigned char *)((char *)this + 0x4d98);
    if ((unsigned)(flags & 1) > 0)
    {
        // STRING: GAME 0x006afad0
        std::wstring warning = L"Warning: The teleport cheat may mess up scripts!";
        g_unk0x6c10e8->RenderText(warning, SBGeoBoundingBox2D(SBGeoPoint2D(0.0f, 0.0f),
            SBGeoPoint2D(*(float *)(((RHUnk0055dbb0 *)g_unk0x006c0e48)->FUN_0055dbb0() + 0x54), 30.0f)), 2);
    }
}

void EmitRHEngineCheatWarnings(RHEngine *engine)
{
    engine->FUN_004e3e70();
}

class RHEnginePairList
{
public:
    RHEnginePairList &FUN_004e4000(const RHEnginePairList &other);
    char m_allocator[4];
    RHUnk004cc030Node *m_head;
    unsigned m_count;
};

// FUNCTION: GAME 0x004e4000
RHEnginePairList &RHEnginePairList::FUN_004e4000(const RHEnginePairList &other)
{
    typedef std::list<std::pair<unsigned, unsigned> > List;
    return (RHEnginePairList &)((*(List *)this) = *(const List *)&other);
}

void EmitRHEnginePairList(RHEnginePairList *list, const RHEnginePairList &other)
{
    list->FUN_004e4000(other);
}

// TEMPLATE: GAME 0x004e40d0
// ??1?$vector@URHbeamMe@@V?$allocator@URHbeamMe@@@std@@@std@@QAE@XZ

// TEMPLATE: GAME 0x004e4110
// ?_Refcnt@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@AAEAAEPBD@Z

// SIZE 0x20
struct RHEnginePointerSearchLayout
{
    undefined4 m_00; // 0x00
    RHBonusProjection **m_first; // 0x04
    RHBonusProjection **m_last; // 0x08
    undefined4 m_0c; // 0x0c
    RHBonusProjection **m_cursor; // 0x10
    bool m_dirty; // 0x14
    bool m_forward; // 0x15
    undefined m_16[2]; // 0x16
    int m_index; // 0x18
    RHBonusProjection *m_key; // 0x1c
};

DECOMP_SIZE_ASSERT(RHEnginePointerSearchLayout, 0x20)
DECOMP_STATIC_ASSERT(offsetof(RHEnginePointerSearchLayout, m_first) == 4)
DECOMP_STATIC_ASSERT(offsetof(RHEnginePointerSearchLayout, m_last) == 8)
DECOMP_STATIC_ASSERT(offsetof(RHEnginePointerSearchLayout, m_cursor) == 0x10)
DECOMP_STATIC_ASSERT(offsetof(RHEnginePointerSearchLayout, m_dirty) == 0x14)
DECOMP_STATIC_ASSERT(offsetof(RHEnginePointerSearchLayout, m_forward) == 0x15)
DECOMP_STATIC_ASSERT(offsetof(RHEnginePointerSearchLayout, m_index) == 0x18)
DECOMP_STATIC_ASSERT(offsetof(RHEnginePointerSearchLayout, m_key) == 0x1c)

// TEMPLATE: GAME 0x004e4120
// ?insert@?$vector@URHbeamMe@@V?$allocator@URHbeamMe@@@std@@@std@@QAEXPAURHbeamMe@@IABU3@@Z

// FUNCTION: GAME 0x004e4460
unsigned RHEngineReinforcementCalls::FUN_004e4460(RHBonusProjection *const &value, bool insert)
{
    RHEnginePointerSearchLayout &data = *(RHEnginePointerSearchLayout *)this;
    RHBonusProjection **first = data.m_first;
    data.m_dirty = false;
    data.m_key = value;
    int count = !first ? 0 : data.m_last - first;
    if (insert == true)
    {
        data.m_forward = true;
        data.m_cursor = first;
        int i = 0;
        for (; i < count; ++i, ++data.m_cursor)
        {
            if (*data.m_cursor == data.m_key)
                break;
        }
        return data.m_index = i < count ? i : -1;
    }
    else
    {
        data.m_forward = false;
        data.m_cursor = data.m_last - 1;
        for (; count > 0; --count, --data.m_cursor)
        {
            if (*data.m_cursor == data.m_key)
                break;
        }
        return data.m_index = count > 0 ? count - 1 : -1;
    }
}

#include "SBGeoSegment2D.h"
#include "RHGameInputTranslator.h"

#include "SBUIInputFieldBoxCalls.h"

// SIZE 0x10
struct RHUnk004e4500Segments
{
    std::allocator<SBGeoSegment2D> m_allocator; // 0x00
    RHGameInputSegment *m_first; // 0x04
    RHGameInputSegment *m_last; // 0x08
    RHGameInputSegment *m_end; // 0x0c
    static RHGameInputSegment *Copy(RHGameInputSegment *first, RHGameInputSegment *last, RHGameInputSegment *destination)
    {
        for (; first != last; ++first, ++destination)
            ((SBUIInputFieldBoxCalls *)destination)->FUN_0060a860((const RHMobileUnk006100e0 &)*first);
        return destination;
    }
    static void Destroy(RHGameInputSegment *first, RHGameInputSegment *last)
    {
        for (; first != last; ++first)
            first->FUN_004611c0();
    }
    RHGameInputSegment *Erase(RHGameInputSegment *first, RHGameInputSegment *last)
    {
        RHGameInputSegment *end = m_last;
        RHGameInputSegment *kept = Copy(last, end, first);
        Destroy(kept, m_last);
        m_last = kept;
        return first;
    }
};

#include "RHUnk004e4500.h"

// FUNCTION: GAME 0x004e45a0
RHUnk004e4500::~RHUnk004e4500()
{
    RHUnk004e4500Segments &segments = *(RHUnk004e4500Segments *)&m_segments;
    segments.Erase(segments.m_first, segments.m_last);
}

#pragma inline_depth(0)
void EmitRHUnk004e4500()
{
    RHUnk004e4500 value;
}
#pragma inline_depth()

struct RHUnk004e48b0Entry
{
};

#include "RHUnk004e49f0Entry.h"

DECOMP_SIZE_ASSERT(RHEngineDrawEntry, 0x1c)
DECOMP_SIZE_ASSERT(RHUnk004e49f0Indices, 0x20)
DECOMP_STATIC_ASSERT(offsetof(RHUnk004e49f0Indices, m_dirty) == 0x14)
DECOMP_SIZE_ASSERT(RHUnk004e49f0Entry, 0x50)
DECOMP_STATIC_ASSERT(offsetof(RHUnk004e49f0Entry, m_2c) == 0x2c)
DECOMP_STATIC_ASSERT(offsetof(RHUnk004e49f0Entry, m_4c) == 0x4c)
DECOMP_STATIC_ASSERT(offsetof(RHEngine, m_4aac) == 0x4aac)
DECOMP_STATIC_ASSERT(offsetof(RHEngine, m_4bec) == 0x4bec)
DECOMP_STATIC_ASSERT(offsetof(RHEngine, m_4c9c) == 0x4c9c)

template class SBListAutoDelete<RHUnk004e4660Entry *>;
template class SBListAutoDelete<RHEngineDrawEntry *>;
template class SBListAutoDelete<RHUnk004e48b0Entry *>;
template class SBListAutoDelete<RHUnk004e49f0Entry *>;

#include "RHFastFindRangeArray.h"
#include "SBFile.h"

extern unsigned short g_unk0x006c1016;
extern unsigned long g_unk0x006c1064;
extern char *g_unk0x6c0fa8;
extern RHFrameHolder *g_unk0x006c0b1c;
extern RHMapResources *g_unk0x006c1840;
extern unsigned short g_unk0x006c07e2;
extern unsigned short g_unk0x006c07e4;
extern unsigned short g_unk0x006c07e6;

// GLOBAL: GAME 0x006c068f
char g_unk0x006c068f;
// GLOBAL: GAME 0x006c0694
unsigned char g_cacheLogging;
// GLOBAL: GAME 0x006c0824
unsigned long *g_unk0x006c0824;

DECOMP_SIZE_ASSERT(RHUnk004bf6d0, 0x140)
DECOMP_STATIC_ASSERT(offsetof(RHEngine, m_background) == 0xe4)
DECOMP_STATIC_ASSERT(offsetof(RHEngine, m_shortBriefings) == 0x42f4)
DECOMP_STATIC_ASSERT(offsetof(RHEngine, m_shadow) == 0x43f4)
DECOMP_STATIC_ASSERT(offsetof(RHEngine, m_hikingGuide) == 0x45e4)
DECOMP_STATIC_ASSERT(offsetof(RHEngine, m_selectionMark) == 0x4608)
DECOMP_STATIC_ASSERT(offsetof(RHEngine, m_scroll) == 0x4780)
DECOMP_STATIC_ASSERT(offsetof(RHEngine, m_missionStat) == 0x4a5c)
DECOMP_STATIC_ASSERT(offsetof(RHEngine, m_cacheLog) == 0x4ad4)
DECOMP_STATIC_ASSERT(offsetof(RHEngine, m_viewParameters) == 0x4b40)
DECOMP_STATIC_ASSERT(offsetof(RHEngine, m_mapDescription) == 0x4d68)
DECOMP_STATIC_ASSERT(offsetof(RHEngine, m_4d88) == 0x4d88)
DECOMP_SIZE_ASSERT(RHPathFinder, 0x34)
DECOMP_SIZE_ASSERT(RHElementProjectile, 0x15c)
DECOMP_SIZE_ASSERT(RHShadowPolygon, 0x21c)

// STUB: GAME 0x004be6d0
RHEngine::RHEngine(SBDrawManager *draw, RHSound *sound) : m_shortBriefings(false)
{
    RHUnk005f4fc0 file;
    m_45e0 = sound;
    m_frameHolder = g_unk0x006c0b1c;
    g_unk0x006c1016 = 0;
    g_unk0x006c1064 = 0;
    g_unk0x006c081c = 0;
    g_unk0x6c0fa8 = reinterpret_cast<char *>(this);
    m_debriefing = 0;
    m_00d2[0] = 0;
    m_4a55 = 0;
    m_006d[0] = 0;
    m_006d[1] = m_006d[2] = m_006d[3] = 0;
    m_draw = draw;
    m_viewOrigin.Set(0.0f, 0.0f);
    m_4a9c.Set(-2.0f, 1.0f);
    m_4748.Set(-1.0f, -1.0f);
    m_00d0 = 0;
    m_4758 = 0;
    m_4a50 = false;
    m_4a51 = false;
    m_4a52 = 0;
    m_4a53 = 0;
    m_4a54 = 0;
    m_475c = 1.0f;
    m_4764 = 1.0f;
    float height = reinterpret_cast<RHPlayerProfile *>(RHPlayerProfileManagerStorage::mInstance.FUN_0055dbb0())->m_graphics.m_point.GetY();
    float width = reinterpret_cast<RHPlayerProfile *>(RHPlayerProfileManagerStorage::mInstance.FUN_0055dbb0())->m_graphics.m_point.GetX();
    m_viewSize.Set(width, height);
    m_viewSurface = m_draw->Unk005e4ed0(static_cast<unsigned short>(m_viewSize.GetX()),
        static_cast<unsigned short>(m_viewSize.GetY()), 2, false);
    m_45e0->FUN_005a8650(m_viewOrigin.Unk005fc190(FUN_005fc580(
        m_viewSize.Unk005fc190(SBGeoVector2D(0.0f, -80.0f)), 0.5f).FUN_005fc5d0(m_475c)), m_475c);

    m_scroll.m_stepX = 0;
    m_scroll.m_stepY = 0;
    m_scroll.m_10 = m_scroll.m_11 = false;
    m_scroll.m_12 = m_scroll.m_13 = false;
    m_scroll.m_reverseX = m_scroll.m_reverseY = false;
    m_scroll.m_zoomLevels[0] = 0.5f;
    m_scroll.m_zoomLevels[1] = 1.0f;
    m_scroll.m_zoomLevels[2] = 2.0f;
    m_scroll.m_zoomIndex = 1;
    m_scroll.m_zoomSurfaces[0] = m_scroll.m_zoomSurfaces[1] = 0;
    m_scroll.m_offsetsX[0] = 0.0f;
    float step = 6.0f;
    m_scroll.m_offsetsY[0] = 0.0f;
    for (int i = 1; i < 32; ++i)
    {
        if (static_cast<unsigned short>(step) % 2)
            step += 1.0f;
        m_scroll.m_offsetsX[i] = static_cast<float>(floor(step));
        m_scroll.m_offsetsY[i] = static_cast<float>(floor(step));
        if (step < 31.0f)
            step *= 1.05f;
    }
    m_49f8.Clear();
    m_4719 = false;
    m_00d1 = false;
    m_frameCount = 0;
    m_4d84 = false;
    m_followedActor = 0;
    m_focusElement = 0;
    m_48d0 = false;
    m_48d1 = true;
    m_4768 = false;
    m_48c0 = 5;
    m_45b4 = 0;
    SBDrawManager *drawManager = m_draw;
    m_frameHolder->Draw() = drawManager;
    g_pEngine = this;
    RHElementActorNPC::SetUniversalFrameCounter(m_frameCount);
    g_unk0x006c0824 = &m_frameCount;
    m_0 = this;
    m_moveLayer = 0;
    m_moveSector = 0;
    m_movePatch = 0;
    m_4b32 = 0;
    m_4b33 = 0;
    m_4b34 = g_unk0x006c068f;
    m_4b35 = 0;
    m_4be4 = 0;
    m_45b0 = 1.0f;
    m_4b36 = 0;
    m_4b37 = 0;
    m_4b38 = 0;
    m_4b3e = 0;
    m_4b2c = 0;
    m_4b2d = 0;
    m_4b2e = 0;
    m_4b30 = 0;
    m_4be0 = 0;
    m_4bdc = 0;
    m_pathFinder = new RHPathFinder;
    m_45ac = 0;
    m_trajectoryValid = false;
    m_projectilePreview = new RHElementProjectile(0, 0);
    m_471c = 0;
    m_4720 = 0;
    m_0090 = 0;
    if (g_cacheLogging == 1)
    {
        FUN_005f5d00("cache.csv");
        m_cacheLog.FUN_005f5090("cache.csv", 2);
        const char *header = "# Paged frames;Paged Memory;# Non Paged frames;Non Paged Memory\n";
        m_cacheLog.Access(const_cast<char *>(header), strlen(header));
    }
    m_4b39 = 0;
    m_4b3a = 0;
    m_4be5[0] = 0;
    m_4be5[1] = 0;
    m_4be5[2] = 0;
    m_4be5[3] = 0;
    m_4a56[0] = 0;
    m_0068 = RHUnk00546050();
    m_0068->Subscribe(this);
    m_mouseMessagesEnabled = true;
    m_0072 = false;
    m_0073 = false;
    m_0074 = false;
    m_0088 = false;
    m_0089 = false;
    m_008a = false;
    m_4a99 = false;
    m_4a40 = 0;
    m_resources = g_unk0x006c1840;
    m_4aa4 = 50;
    m_shadow = new RHShadowPolygon;
    m_4b3b = 0;
    m_4bd0.Set(500.0f, 500.0f, 100.0f);
    m_showSightRadius = false;
    m_4b3f = false;
    memcpy(&m_viewParameters.m_78, &m_discoveryRange, sizeof(m_discoveryRange));
    m_viewParameters.m_0a = 0xc0;
    m_viewParameters.m_48.m_x = -1.0f;
    m_viewParameters.m_48.m_y = 0.0f;
    m_viewParameters.m_24 = m_viewParameters.m_20 = 0.5f;
    m_viewParameters.m_00 = 0;
    m_4b3d = 0;
    RegisterSerializerForType("Actor", FUN_004be5c0);
    RegisterSerializerForType("Location", SerializeLocation);
    RegisterSerializerForType("Scroll", FUN_004be5c0);
    m_4d94 = 0;
    m_4d88.Set(0.0f, 0.0f, 0.0f);
    m_008c = 0;
    m_4d98 = 0;
    m_4718 = false;
    g_unk0x006c07e6 = 0;
    g_unk0x006c07e4 = 0;
    g_unk0x006c07e2 = 0;
}

// TEMPLATE: GAME 0x0059f720 FOLDED
// ?_Buynode@?$list@PAURHpathRequest@@V?$allocator@PAURHpathRequest@@@std@@@std@@IAEPAU_Node@12@PAU312@0@Z

// TEMPLATE: GAME 0x0059f720 FOLDED
// ?_Buynode@?$list@GV?$allocator@G@std@@@std@@IAEPAU_Node@12@PAU312@0@Z

// TEMPLATE: GAME 0x0059f720 FOLDED
// ?_Buynode@?$list@PAVRHSequenceElementCalls@@V?$allocator@PAVRHSequenceElementCalls@@@std@@@std@@IAEPAU_Node@12@PAU312@0@Z

// TEMPLATE: GAME 0x0051d120 FOLDED
// ??1?$RHEngineElementArray@VRHElementActorHuman@@@@QAE@XZ

// TEMPLATE: GAME 0x0051d120 FOLDED
// ??1?$RHEngineElementArray@VRHElementActorSoldier@@@@QAE@XZ

// TEMPLATE: GAME 0x0051d120 FOLDED
// ??1?$RHEngineElementArray@VRHElement@@@@QAE@XZ

// TEMPLATE: GAME 0x0051d120 FOLDED
// ??1?$RHEngineElementArray@VRHElementActor@@@@QAE@XZ

// TEMPLATE: GAME 0x0051d120 FOLDED
// ??1?$RHEngineElementArray@VRHElementActorPC@@@@QAE@XZ

// TEMPLATE: GAME 0x0051d120 FOLDED
// ??1?$RHEngineElementArray@VRHElementActorNPC@@@@QAE@XZ

// TEMPLATE: GAME 0x0051d120 FOLDED
// ??1?$RHEngineElementArray@VRHElementMobile@@@@QAE@XZ

// TEMPLATE: GAME 0x0051d120 FOLDED
// ??1?$RHEngineElementArray@VRHElementFX@@@@QAE@XZ

// TEMPLATE: GAME 0x0051d120 FOLDED
// ??1?$SBArray@H@@QAE@XZ

// SYNTHETIC: GAME 0x004bf6a0
// RHEngine::`scalar deleting destructor'

// STUB: GAME 0x004bf7b0
RHEngine::~RHEngine()
{
    m_0068->Unsubscribe(this);
    if (g_cacheLogging == 1)
        m_cacheLog.FUN_005f5290();
    unsigned count = m_elements.size();
    for (unsigned i = 0; i < count; ++i)
        delete m_elements[i];
    m_elements.EraseAll();
    m_elements.m_changed = true;
    delete m_projectilePreview;
    RHElementObjectMaster::DeleteMasters();
    if (m_scroll.m_zoomSurfaces[0] && m_scroll.m_zoomSurfaces[0] != m_viewSurface)
        m_draw->FUN_005e5160(m_scroll.m_zoomSurfaces[0]);
    if (m_scroll.m_zoomSurfaces[1] && m_scroll.m_zoomSurfaces[1] != m_viewSurface)
        m_draw->FUN_005e5160(m_scroll.m_zoomSurfaces[1]);
    m_draw->FUN_005e5160(reinterpret_cast<unsigned long>(m_48c4));
    m_draw->FUN_005e5160(m_48c8);
    m_draw->FUN_005e5160(m_viewSurface);
    g_pEngine = 0;
    delete m_pathFinder;
    delete m_shadow;
    RHFastFindRangeArray &scriptElements = RHScriptStaticStorage::marrayElementsScript;
    typedef std::vector<unsigned long> ScriptElements;
    ScriptElements::iterator (ScriptElements::*eraseElements)(ScriptElements::iterator, ScriptElements::iterator) = &ScriptElements::erase;
    (scriptElements.*eraseElements)(scriptElements.begin(), scriptElements.end());
    scriptElements.m_changed = true;
    RHScriptStaticStorage::marrayString.Clear();
    RHScriptStaticStorage::marrayString.m_changed = true;
    RHScriptStaticStorage::mlistUnk6c0fe8.RemoveAll();
    RHScriptStaticStorage::mlistLocationStorage.RemoveAll();
    RHScriptStaticStorage::mlistUnk6c0f50.RemoveAll();
    RHScriptStaticStorage::mlistUnk6c0f80.RemoveAll();
}

// TEMPLATE: GAME 0x004e4660
// ??1?$SBListAutoDelete@PAURHUnk004e4660Entry@@@@QAE@XZ

// TEMPLATE: GAME 0x004e4770
// ??1?$SBListAutoDelete@PAURHEngineDrawEntry@@@@QAE@XZ

// TEMPLATE: GAME 0x004e48b0
// ??1?$SBListAutoDelete@PAURHUnk004e48b0Entry@@@@QAE@XZ

// TEMPLATE: GAME 0x004e49f0
// ??1?$SBListAutoDelete@PAVRHUnk004e49f0Entry@@@@QAE@XZ

// TEMPLATE: GAME 0x0046eb30 FOLDED
// ?erase@?$list@PAURHUnk004e4660Entry@@V?$allocator@PAURHUnk004e4660Entry@@@std@@@std@@QAE?AViterator@12@V312@@Z

// TEMPLATE: GAME 0x0046eb30 FOLDED
// ?erase@?$list@PAURHEngineDrawEntry@@V?$allocator@PAURHEngineDrawEntry@@@std@@@std@@QAE?AViterator@12@V312@@Z

// TEMPLATE: GAME 0x0046eb30 FOLDED
// ?erase@?$list@PAVRHUnk004e49f0Entry@@V?$allocator@PAVRHUnk004e49f0Entry@@@std@@@std@@QAE?AViterator@12@V312@@Z

// TEMPLATE: GAME 0x0046eb30 FOLDED
// ?erase@?$list@PAURHUnk004e48b0Entry@@V?$allocator@PAURHUnk004e48b0Entry@@@std@@@std@@QAE?AViterator@12@V312@@Z

// TEMPLATE: GAME 0x0057c9c0 FOLDED
// ??Eiterator@?$list@PAURHUnk004e4660Entry@@V?$allocator@PAURHUnk004e4660Entry@@@std@@@std@@QAE?AV012@H@Z

// TEMPLATE: GAME 0x0057c9c0 FOLDED
// ??Eiterator@?$list@PAURHEngineDrawEntry@@V?$allocator@PAURHEngineDrawEntry@@@std@@@std@@QAE?AV012@H@Z

// TEMPLATE: GAME 0x0057c9c0 FOLDED
// ??Eiterator@?$list@PAVRHUnk004e49f0Entry@@V?$allocator@PAVRHUnk004e49f0Entry@@@std@@@std@@QAE?AV012@H@Z

// TEMPLATE: GAME 0x0057c9c0 FOLDED
// ??Eiterator@?$list@PAURHUnk004e48b0Entry@@V?$allocator@PAURHUnk004e48b0Entry@@@std@@@std@@QAE?AV012@H@Z

// TEMPLATE: GAME 0x004e52a0 FOLDED
// ??1?$list@PAURHUnk004e4660Entry@@V?$allocator@PAURHUnk004e4660Entry@@@std@@@std@@QAE@XZ

// TEMPLATE: GAME 0x004e52a0 FOLDED
// ??1?$list@PAURHEngineDrawEntry@@V?$allocator@PAURHEngineDrawEntry@@@std@@@std@@QAE@XZ

// TEMPLATE: GAME 0x004e52a0 FOLDED
// ??1?$list@PAVRHUnk004e49f0Entry@@V?$allocator@PAVRHUnk004e49f0Entry@@@std@@@std@@QAE@XZ

// TEMPLATE: GAME 0x004e4e80
// ?_Construct@std@@YAXPAURHbeamMe@@ABU2@@Z

// FUNCTION: GAME 0x004e5040
inline RHbeamMe &RHbeamMe::operator=(const RHbeamMe &value)
{
    m_point = value.m_point;
    m_8 = value.m_8;
    m_a = value.m_a;
    m_c = value.m_c;
    m_e = value.m_e;
    m_10 = value.m_10;
    m_12 = value.m_12;
    m_14 = value.m_14;
    m_required = value.m_required;
    m_1c = value.m_1c;
    m_text = value.m_text;
    return *this;
}

// SYNTHETIC: GAME 0x004e51e0
// RHbeamMe::`scalar deleting destructor'

class RHUnk004e5230
{
public:
    void FUN_004e5230();
    char m_0[4];
    char *m_4;
    char *m_8;
    char *m_c;
};

// FUNCTION: GAME 0x004e5230
void RHUnk004e5230::FUN_004e5230()
{
    char *last = m_8;
    char *first = m_4;
    while (first != last)
    {
        ((RHGameInputSegment *)first)->FUN_004611c0();
        first += 0x10;
    }
    operator delete(m_4);
    m_4 = 0;
    m_8 = 0;
    m_c = 0;
}

class RHUnk004e52f0
{
public:
    struct Node
    {
        Node *next;
        Node *previous;
        RHUnk004cc030 value;
    };
    struct Iterator
    {
        Node *node;
        Iterator(Node *value) : node(value) {}
        Iterator operator++(int)
        {
            Iterator previous = *this;
            node = node->next;
            return previous;
        }
    };
    RHUnk004e52f0(const char &allocator);
    ~RHUnk004e52f0();
    Iterator Erase(Iterator position);
    Iterator FUN_004e5fe0(Iterator position, const RHUnk004cc030 &value);
    Iterator FUN_004e6040(Iterator first, Iterator last);
    char m_allocator[4];
    Node *m_head;
    unsigned m_count;
};

DECOMP_SIZE_ASSERT(RHUnk004cc030, 0x18)
DECOMP_SIZE_ASSERT(RHUnk004e52f0::Node, 0x20)
DECOMP_SIZE_ASSERT(RHUnk004e52f0, 0x0c)

struct RHEnginePayloadEntries
{
    char m_allocator[4];
    RHUnk004e52f0::Node *m_head;
    unsigned m_count;
    ~RHEnginePayloadEntries()
    {
        RHUnk004e52f0 *entries = (RHUnk004e52f0 *)this;
        RHUnk004e52f0::Iterator last(m_head);
        RHUnk004e52f0::Iterator current(m_head->next);
        while (current.node != last.node)
        {
            RHUnk004e52f0::Iterator removed = current;
            current.node = current.node->next;
            entries->Erase(removed);
        }
        operator delete(m_head);
        m_head = 0;
        m_count = 0;
    }
};

struct RHEnginePayloadPoint
{
    float m_x;
    float m_y;
    ~RHEnginePayloadPoint() throw()
    {
        ((SBGeoPoint2D *)this)->Destroy();
    }
};

class RHEnginePayloadCache
{
public:
    ~RHEnginePayloadCache();

    RHEnginePayloadEntries m_entries;
    char m_0c[0x18];
    RHEnginePayloadPoint m_point;
    std::list<unsigned long> m_second;
};

DECOMP_SIZE_ASSERT(RHEnginePayloadCache, 0x38)
DECOMP_STATIC_ASSERT(offsetof(RHEnginePayloadCache, m_point) == 0x24)
DECOMP_STATIC_ASSERT(offsetof(RHEnginePayloadCache, m_second) == 0x2c)

// STUB: GAME 0x004cac00
int RHEngine::PerformGroupMove(const SBGeoPoint2D &destination, bool queued, int animation, bool showMark)
{
    const unsigned short count = static_cast<unsigned short>(m_49f8.m_count);
    RHSector *endSector = m_moveSector;
    if (m_movePatch)
        endSector = static_cast<RHSector *>(m_movePatch->m_13e == 0xffff ? m_grid.m_4184 :
            m_grid.m_sectors.First()[m_movePatch->m_13e]);
    const bool lift = (m_moveSector->m_30 & 0x200) == 0x200;
    const bool door = (m_moveSector->m_30 & 0x1000) == 0x1000;
    std::vector<unsigned char> assigned(count, 0);
    std::list<unsigned> pairs;
    bool circle = false;
    unsigned short i;
    for (i = 0; count > 1 && i < count; ++i)
    {
        m_49f8.Unk005c8e40(i);
        const SBGeoPoint2D &start = m_49f8.CurrentValue()->m_50->m_20;
        float distance = 70.0f;
        for (unsigned short j = 0; j < count; ++j)
        {
            if (j == i || (j != count - 1 && !FUN_004cab20(j, i, pairs)))
                continue;
            m_49f8.Unk005c8e40(j);
            const float separation = start.Unk005fc110(m_49f8.CurrentValue()->m_50->m_20).Unk005fc6a0(1.0f);
            if (separation < 70.0f)
            {
                FUN_004cab80(j, i, pairs);
                distance = separation;
                break;
            }
        }
        if (!(distance > 10.0f && distance < 70.0f))
        {
            circle = true;
            break;
        }
    }
    const char allocator = 0;
    RHUnk004e52f0 positions(allocator);
    RHUnk005fc3b0 offset;
    if (circle)
        offset.Set(0.0f, -23.0f);
    else
    {
        offset.Set(0.0f, 0.0f);
        for (unsigned short i = 0; i < count; ++i)
        {
            m_49f8.Unk005c8e40(i);
            offset.FUN_005fc1e0(SBGeoVector2D(m_49f8.CurrentValue()->m_50->m_20));
        }
        offset.FUN_005fc4d0(1.0f / static_cast<float>(count));
    }
    for (i = 0; i < count; ++i)
    {
        m_49f8.Unk005c8e40(i);
        RHElementActorPC *pc = static_cast<RHElementActorPC *>(m_49f8.CurrentValue());
        RHSprite *sprite = pc->m_50;
        SBGeoBoundingBox2D bounds;
        if (circle)
        {
            const SBGeoVector2D rotated = offset.FUN_005fc9e0((6.2831855f / count) * i, 1.0f);
            if (lift)
                bounds = sprite->Unk0055fa10(1)->FUN_006090d0(
                    SBGeoVector2D(sprite->m_20)).FUN_006090d0(SBGeoVector2D(destination)).FUN_006090d0(rotated)
                    - SBGeoVector2D(sprite->m_20);
            else
                bounds = sprite->GetMoveBoxMap().FUN_006090d0(SBGeoVector2D(destination)).FUN_006090d0(rotated)
                    - SBGeoVector2D(sprite->m_20);
        }
        else if (lift)
            bounds = (sprite->Unk0055fa10(1)->FUN_006090d0(
                SBGeoVector2D(sprite->m_20)) - offset).FUN_006090d0(SBGeoVector2D(destination));
        else
            bounds = (sprite->GetMoveBoxMap() - offset).FUN_006090d0(SBGeoVector2D(destination));
        if (!door && !m_grid.FUN_004f5e50(bounds, destination, m_moveLayer))
        {
            assigned[i] = 1;
            pc->HeroSpeaking(0xe, 0, 0xff);
        }
        else if (circle)
        {
            RHUnk004cc030 slot;
            slot.point = bounds.FUN_00608f40();
            positions.FUN_004e5fe0(positions.m_head->next, slot);
        }
        else
        {
            SBGeoPoint2D target = bounds.FUN_00608f40();
            if (PerformMove(pc, animation, sprite->m_20, static_cast<RHSector *>(sprite->m_dc), sprite->m_da,
                    target, endSector, m_moveLayer, queued) && showMark && !(endSector->m_30 & 0x1000) && !m_movePatch)
                m_groundMark.AddGroundMark(target, m_moveLayer);
        }
    }
    while (positions.m_count)
    {
        for (unsigned short i = 0; i < count; ++i)
        {
            if (assigned[i])
                continue;
            m_49f8.Unk005c8e40(i);
            const SBGeoPoint2D &start = m_49f8.CurrentValue()->m_50->m_20;
            RHUnk004e52f0::Node *nearest = positions.m_head->next;
            float best = nearest->value.point.Unk005fc110(start).Unk005fc6a0(1.0f);
            for (RHUnk004e52f0::Node *slot = nearest->next; slot != positions.m_head; slot = slot->next)
            {
                float distance = slot->value.point.Unk005fc110(start).Unk005fc6a0(1.0f);
                if (distance < best)
                {
                    best = distance;
                    nearest = slot;
                }
            }
            nearest->value.AddCandidate(i, best);
        }
        RHUnk004e52f0::Node *slot = positions.m_head->next;
        while (slot != positions.m_head)
        {
            RHUnk004cc030 &position = slot->value;
            if (position.count == 1)
            {
                unsigned i = position.head->next->value.actorIndex;
                assigned[i] = 1;
                m_49f8.Unk005c8e40(i);
                RHElementActor *actor = m_49f8.CurrentValue();
                RHSprite *sprite = actor->m_50;
                if (PerformMove(actor, animation, sprite->m_20, static_cast<RHSector *>(sprite->m_dc),
                        sprite->m_da, position.point, endSector, m_moveLayer, queued) &&
                    showMark && !(m_moveSector->m_30 & 0x1000) && !m_movePatch)
                    m_groundMark.AddGroundMark(position.point, m_moveLayer);
                slot = positions.Erase(slot).node;
            }
            else
            {
                float longest = 0.0f;
                unsigned selected = 0;
                for (RHUnk004cc030Node *n = position.head->next; n != position.head; n = n->next)
                {
                    if (!assigned[n->value.actorIndex] && longest < n->value.distance)
                    {
                        longest = n->value.distance;
                        selected = n->value.actorIndex;
                    }
                }
                if (longest != 0.0f)
                {
                    assigned[selected] = 1;
                    m_49f8.Unk005c8e40(selected);
                    RHElementActor *actor = m_49f8.CurrentValue();
                    RHSprite *sprite = actor->m_50;
                    RHSector *sector = m_moveSector;
                    if (PerformMove(actor, animation, sprite->m_20, static_cast<RHSector *>(sprite->m_dc),
                            sprite->m_da, position.point, sector, m_moveLayer, queued) &&
                        showMark && !(sector->m_30 & 0x1000) && !m_movePatch)
                        m_groundMark.AddGroundMark(position.point, m_moveLayer);
                    positions.Erase(slot);
                    slot = positions.m_head->next;
                    if (slot != positions.m_head)
                        slot = slot->next;
                }
                else
                    slot = slot->next;
            }
        }
    }
    if (queued)
        m_0068->RHUnk005460c0(RHUnk00549250(6, 0));
    return 1;
}

// STUB: GAME 0x004e4da0
RHEnginePayloadCache::~RHEnginePayloadCache()
{
    RHUnk004e52f0 &entries = *(RHUnk004e52f0 *)(void *)&m_entries;
    RHUnk004e52f0::Iterator last(entries.m_head);
    RHUnk004e52f0::Iterator current(entries.m_head->next);
    while (current.node != last.node)
    {
        RHUnk004e52f0::Iterator removed = current;
        current.node = current.node->next;
        entries.Erase(removed);
    }
}

// FUNCTION: GAME 0x004e52f0
RHUnk004e52f0::RHUnk004e52f0(const char &allocator)
{
    m_allocator[0] = allocator;
    Node *node = (Node *)operator new(sizeof(Node));
    node->next = node;
    node->previous = node;
    m_head = node;
    m_count = 0;
}

// FUNCTION: GAME 0x004e5320
RHUnk004e52f0::~RHUnk004e52f0()
{
    Node *last = m_head;
    Node *current = last->next;
    while (current != last)
    {
        Node *node = current;
        current = current->next;
        node->previous->next = node->next;
        node->next->previous = node->previous;
        node->value.~RHUnk004cc030();
        operator delete(node);
        --m_count;
    }
    operator delete(m_head);
    m_head = 0;
    m_count = 0;
}

// FUNCTION: GAME 0x004e5380
RHUnk004e52f0::Iterator RHUnk004e52f0::Erase(Iterator position)
{
    Node *node = (position++).node;
    node->previous->next = node->next;
    node->next->previous = node->previous;
    node->value.~RHUnk004cc030();
    operator delete(node);
    --m_count;
    return position;
}

void EmitRHEnginePayloadList(RHUnk004e52f0 &list, RHUnk004e52f0::Iterator position)
{
    list.Erase(position);
    char allocator = 0;
    RHUnk004e52f0 temporary(allocator);
}

RHElementActorPC *&EmitRHEnginePCArrayAccess(std::vector<RHElementActorPC *> &actors, unsigned index)
{
    return actors.at(index);
}

// TEMPLATE: GAME 0x004e5aa0
// ?_Xran@?$vector@PAVRHElementActorPC@@V?$allocator@PAVRHElementActorPC@@@std@@@std@@IBEXXZ

class RHElementActorNPC;
class RHElementMobile;
class RHElementFX;
class RHElementActorSoldier;

RHElement *&EmitRHEngineElementArrayAccess(std::vector<RHElement *> &elements, unsigned index)
{
    RHElement *&(std::vector<RHElement *>::*at)(unsigned) = &std::vector<RHElement *>::at;
    return (elements.*at)(index);
}

RHElementActor *&EmitRHEngineActorArrayAccess(std::vector<RHElementActor *> &actors, unsigned index)
{
    return actors.at(index);
}

RHElementActorNPC *&EmitRHEngineNPCArrayAccess(std::vector<RHElementActorNPC *> &actors, unsigned index)
{
    return actors.at(index);
}

RHElementMobile *&EmitRHEngineMobileArrayAccess(std::vector<RHElementMobile *> &elements, unsigned index)
{
    return elements.at(index);
}

RHElementFX *&EmitRHEngineFXArrayAccess(std::vector<RHElementFX *> &elements, unsigned index)
{
    return elements.at(index);
}

RHElementActorHuman *&EmitRHEngineHumanArrayAccess(std::vector<RHElementActorHuman *> &actors, unsigned index)
{
    return actors.at(index);
}

RHElementActorSoldier *&EmitRHEngineSoldierArrayAccess(std::vector<RHElementActorSoldier *> &actors, unsigned index)
{
    return actors.at(index);
}

// TEMPLATE: GAME 0x004e5200
// ?at@?$vector@PAVRHElement@@V?$allocator@PAVRHElement@@@std@@@std@@QAEAAPAVRHElement@@I@Z

// TEMPLATE: GAME 0x004e53c0
// ?_Xran@?$vector@PAVRHElement@@V?$allocator@PAVRHElement@@@std@@@std@@IBEXXZ

// TEMPLATE: GAME 0x004e54a0
// ?what@logic_error@std@@UBEPBDXZ

// TEMPLATE: GAME 0x004e54b0
// ??0logic_error@std@@QAE@ABV01@@Z

// TEMPLATE: GAME 0x004e5610
// ?_Doraise@logic_error@std@@MBEXXZ

// TEMPLATE: GAME 0x004e5630
// ??1out_of_range@std@@UAE@XZ

// TEMPLATE: GAME 0x004e5680
// ?_Doraise@out_of_range@std@@MBEXXZ

// TEMPLATE: GAME 0x004e56a0
// ??_Eout_of_range@std@@UAEPAXI@Z

// TEMPLATE: GAME 0x004e56c0
// ??0out_of_range@std@@QAE@ABV01@@Z

// TEMPLATE: GAME 0x004e59c0
// ?_Xran@?$vector@PAVRHElementActor@@V?$allocator@PAVRHElementActor@@@std@@@std@@IBEXXZ

// TEMPLATE: GAME 0x004e5b80
// ?_Xran@?$vector@PAVRHElementActorNPC@@V?$allocator@PAVRHElementActorNPC@@@std@@@std@@IBEXXZ

// TEMPLATE: GAME 0x004e5c60
// ?_Xran@?$vector@PAVRHElementMobile@@V?$allocator@PAVRHElementMobile@@@std@@@std@@IBEXXZ

// TEMPLATE: GAME 0x004e5d40
// ?_Xran@?$vector@PAVRHElementFX@@V?$allocator@PAVRHElementFX@@@std@@@std@@IBEXXZ

// TEMPLATE: GAME 0x004e5e20
// ?_Xran@?$vector@PAVRHElementActorHuman@@V?$allocator@PAVRHElementActorHuman@@@std@@@std@@IBEXXZ

// TEMPLATE: GAME 0x004e5f00
// ?_Xran@?$vector@PAVRHElementActorSoldier@@V?$allocator@PAVRHElementActorSoldier@@@std@@@std@@IBEXXZ

// FUNCTION: GAME 0x004e5fe0
RHUnk004e52f0::Iterator RHUnk004e52f0::FUN_004e5fe0(Iterator position, const RHUnk004cc030 &value)
{
    Node *next = position.node;
    Node *previous = next->previous;
    Node *node = (Node *)operator new(sizeof(Node));
    node->next = next != 0 ? next : node;
    node->previous = previous != 0 ? previous : node;
    next->previous = node;
    node->previous->next = node;
    std::_Construct(&node->value, value);
    ++m_count;
    return Iterator(node);
}

// FUNCTION: GAME 0x004e6040
RHUnk004e52f0::Iterator RHUnk004e52f0::FUN_004e6040(Iterator first, Iterator last)
{
    Node *current = first.node;
    Node *end = last.node;
    while (current != end)
    {
        Node *node = current;
        current = current->next;
        node->previous->next = node->next;
        node->next->previous = node->previous;
        node->value.~RHUnk004cc030();
        operator delete(node);
        --m_count;
    }
    return Iterator(current);
}

// FUNCTION: GAME 0x004e6690
void FUN_004e6690(void **first, void **last,
                  bool (*compare)(void *, void *), int)
{
    void (*sort)(void **, void **, bool (*)(void *, void *), void **) = &std::_Sort;
    if (last - first <= std::_SORT_MAX)
        std::_Insertion_sort(first, last, compare);
    else
    {
        void **rangeLast = last;
        void **rangeFirst = first;
        while (std::_SORT_MAX < rangeLast - rangeFirst)
        {
            void **middle = std::_Unguarded_partition(rangeFirst, rangeLast,
                std::_Median(*rangeFirst, *(rangeFirst + (rangeLast - rangeFirst) / 2), *(rangeLast - 1), compare), compare);
            if (rangeLast - middle <= middle - rangeFirst)
            {
                sort(middle, rangeLast, compare, (void **)0);
                rangeLast = middle;
            }
            else
            {
                sort(rangeFirst, middle, compare, (void **)0);
                rangeFirst = middle;
            }
        }
        std::_Insertion_sort(first, first + std::_SORT_MAX, compare);
        for (first += std::_SORT_MAX; first != last; ++first)
            std::_Unguarded_insert(first, (void *)*first, compare);
    }
}

// Parked: inlined inner-list copy keeps p in EDI; target holds p in ESI and reuses the source register.
// STUB: GAME 0x004e6930
// ?_Construct@std@@YAXPAVRHUnk004cc030@@ABV2@@Z

// TEMPLATE: GAME 0x004e6f70
// ?_Sort@std@@YAXPAPAX0P6A_NPAX1@Z0@Z
void FUN_004e6f70(void **first, void **last, bool (*compare)(void *, void *), void **value)
{
    while (16 < last - first)
    {
        void **middle = std::_Unguarded_partition(first, last,
            std::_Median(*first, *(first + (last - first) / 2), *(last - 1), compare), compare);
        if (last - middle <= middle - first)
        {
            FUN_004e6f70(middle, last, compare, (void **)0);
            last = middle;
        }
        else
        {
            FUN_004e6f70(first, middle, compare, (void **)0);
            first = middle;
        }
    }
}

void EmitRHEngineConstSort(void **first, void **last, bool (*compare)(const void *, const void *))
{
    std::_Sort(first, last, compare, (void **)0);
}

// FUNCTION: GAME 0x004e6dc0
void RHUnk0046eb30::Unk004e6dc0(RHUnk0046eb30 &source, int wanted)
{
    int size = count;
    if (wanted == size)
    {
        int sourceSize = source.count;
        for (int position = 0; position < sourceSize; ++position)
        {
            ((RHSectorActorList *)&source)->Unk005c8e40(position);
            ((RHUnk004b1520List *)this)->FUN_00424410(RHScriptIter(head), source.cursor->data);
        }
    }
    else
    {
        if (valid)
        {
            if (wanted <= (size + 1) / 2)
            {
                SetCurrent(InlineBegin());
                std::bidirectional_iterator_tag category;
                RHAdvanceProfileCursor((RHProfilePointerList::iterator &)cursor, wanted, category);
            }
            else
            {
                SetCurrent(InlineEnd());
                std::bidirectional_iterator_tag category;
                RHAdvanceProfileCursor((RHProfilePointerList::iterator &)cursor, wanted - size, category);
            }
            valid = false;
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
                        SetCurrent(InlineBegin());
                        std::bidirectional_iterator_tag category;
                        RHAdvanceProfileCursor((RHProfilePointerList::iterator &)cursor, wanted, category);
                    }
                    else
                    {
                        std::bidirectional_iterator_tag category;
                        RHAdvanceProfileCursor((RHProfilePointerList::iterator &)cursor, wanted - previous, category);
                    }
                }
                else if (wanted < (previous + size) / 2)
                {
                    std::bidirectional_iterator_tag category;
                    RHAdvanceProfileCursor((RHProfilePointerList::iterator &)cursor, wanted - previous, category);
                }
                else
                {
                    SetCurrent(InlineEnd());
                    std::bidirectional_iterator_tag category;
                    RHAdvanceProfileCursor((RHProfilePointerList::iterator &)cursor, wanted - size, category);
                }
                index = wanted;
            }
        }
        int sourceSize = source.count;
        for (int position = 0; position < sourceSize; ++position)
        {
            ((RHSectorActorList *)&source)->Unk005c8e40(position);
            ((std::list<void *> *)this)->insert((std::list<void *>::iterator &)cursor, source.cursor->data);
        }
    }
    valid = true;
}

void EmitRHEngineListInsert(RHUnk0046eb30 &destination, RHUnk0046eb30 &source, int wanted)
{
    destination.Unk004e6dc0(source, wanted);
}

// TEMPLATE: GAME 0x004e70e0
// ?_Sort@std@@YAXPAPAX0P6A_NPBX1@Z0@Z

// FUNCTION: GAME 0x004e70a0
void FUN_004e70a0(void **position, void *value, bool (*compare)(void *, void *))
{
    void **previous = position - 1;
    while (compare(value, *previous))
    {
        *position = *previous;
        position = previous;
        --previous;
    }
    *position = value;
}

// FUNCTION: GAME 0x004e7fa0
bool RHEngineBackgroundCalls::FUN_004e7fa0(unsigned short width, unsigned short height)
{
    *(unsigned short *)((char *)this + 0x3e98) = width;
    *(unsigned short *)((char *)this + 0x3e9a) = height + 4;
    ((SBGeoBoundingBox2D *)((char *)this + 0x3e84))->FUN_00609050(
        SBGeoPoint2D(0.0f, 0.0f),
        SBGeoPoint2D((float)((width << 6) - 1), (float)((height << 6) - 1)));
    return true;
}

#include "RHSectorMaterial.h"

inline void RHFastFindPointerArray::AppendMaterial(void *const &value)
{
    typedef void *T;
    typedef std::vector<T> Vector;
    T *(Vector::*copy)(const T *, const T *, T *) = &RHFastFindPointerArray::_Ucopy;
    void (Vector::*fill)(T *, unsigned, const T &) = &RHFastFindPointerArray::_Ufill;
    void (Vector::*destroy)(T *, T *) = &RHFastFindPointerArray::_Destroy;
    void (*construct)(T *, const T &) = &std::_Construct;
    T *position = _Last;
    if ((unsigned)(_End - _Last) < 1) {
        unsigned grow = (unsigned)size() > 1 ? size() : 1;
        int capacity = size() + grow;
        T *storage = std::_Allocate(capacity, (T *)0);
        T *destination = storage;
        for (T *source = _First; source != position; ++source, ++destination)
            construct(destination, *source);
        (this->*fill)(destination, 1, value);
        (this->*copy)(position, _Last, destination + 1);
        (this->*destroy)(_First, _Last);
        allocator.deallocate(_First, _End - _First);
        _End = storage + capacity;
        _Last = storage + size() + 1;
        _First = storage;
    } else if ((unsigned)(_Last - position) < 1) {
        (this->*copy)(position, _Last, position + 1);
        (this->*fill)(_Last, 1 - (_Last - position), value);
        std::fill(position, _Last, value);
        ++_Last;
    } else {
        (this->*copy)(_Last - 1, _Last, _Last);
        std::copy_backward(position, _Last - 1, _Last);
        std::fill(position, position + 1, value);
        ++_Last;
    }
    m_changed = true;
}

// FUNCTION: GAME 0x004eb830
void RHFastFindGrid::FUN_004eb830(SBFile &file)
{
    FUN_005e1d50(file, 0x54455854, 2);
    unsigned short count;
    file.Access(&count, 2);
    for (unsigned short i = 0; i < count; ++i)
    {
        unsigned char type;
        file.Access(&type, 1);
        void *entry = new RHUnk0057ee40;
        if (type >= 9)
            static_cast<RHUnk0057ee40 *>(entry)->m_material = m_defaultMaterial;
        else
            static_cast<RHUnk0057ee40 *>(entry)->m_material = type;
        static_cast<RHUnk0057ee40 *>(entry)->Unk0057cd60(file, false);
        m_materials.AppendMaterial(entry);
    }
    FUN_005e20c0(file);
}

// FUNCTION: GAME 0x004ebab0
void RHEngineGridCalls::FUN_004ebab0(SBFile &file)
{
    FUN_005e1d50(file, 0x4441524b, 2);
    unsigned short count;
    file.Access(&count, 2);
    for (unsigned short i = 0; i < count; ++i)
    {
        RHUnk0057ee90 *sector = new RHUnk0057ee90;
        *(unsigned *)((char *)sector + 0x30) = 0x4000;
        unsigned short layer;
        file.Access(&layer, 2);
        *(unsigned short *)((char *)sector + 0x36) = layer;
        ((RHEngineContinuationSectorCalls *)sector)->Serialize(file, false);
        unsigned flags;
        file.Access(&flags, 4);
        if (*(unsigned *)((char *)g_pEngine + 0x4ad0) & flags)
            ((RHFastFindGrid *)this)->FUN_004e8bd0(sector, layer, true);
        else
            delete (RHEngineContinuationSectorCalls *)sector;
    }
    FUN_005e20c0(file);
}

// FUNCTION: GAME 0x005052c0
void RHUnk005055b0::FUN_005052c0()
{
    for (RHUnk005069a0 *entry = (RHUnk005069a0 *)m_1c;
        entry != (RHUnk005069a0 *)m_20; ++entry)
    {
        RHUnk005069a0 value(*entry, 2);
        std::vector<RHUnk005069a0> &values = *(std::vector<RHUnk005069a0> *)((char *)this + 0x38);
        values.insert(values.end(), value);
    }
}

// FUNCTION: GAME 0x00505520
void RHUnk005055b0::FUN_00505520(int value)
{
    switch (value)
    {
    case 1:
    {
        std::vector<RHUnk005069a0> &items = *(std::vector<RHUnk005069a0> *)((char *)this + 0x28);
        items.erase(items.begin(), items.end());
        break;
    }
    case 2:
    {
        std::vector<RHUnk005069a0> &items = *(std::vector<RHUnk005069a0> *)((char *)this + 0x38);
        items.erase(items.begin(), items.end());
        break;
    }
    }
}

// FUNCTION: GAME 0x005055b0
void RHUnk005055b0::FUN_005055b0()
{
    for (char *it = m_1c; it != m_20; it += 0x14)
        ((RHUnk005069a0 *)it)->FUN_00504b80(
            g_pEngine->FUN_004d2340(15));
    for (it = m_3c; it != m_40; it += 0x14)
        ((RHUnk005069a0 *)it)->FUN_00504b80(
            g_pEngine->FUN_004d2340(15));
    for (it = m_2c; it != m_30; it += 0x14)
        ((RHUnk005069a0 *)it)->FUN_00504b80(
            g_pEngine->FUN_004d2340(15));
}

// FUNCTION: GAME 0x00505640
void RHUnk005055b0::FUN_00505640()
{
    for (RHUnk005069a0 *entry = (RHUnk005069a0 *)m_1c;
        entry != (RHUnk005069a0 *)m_20; ++entry)
    {
        RHUnk005069a0 value(*entry, 1);
        std::vector<RHUnk005069a0> &values = *(std::vector<RHUnk005069a0> *)((char *)this + 0x28);
        values.insert(values.end(), value);
    }
}

// FUNCTION: GAME 0x0050f000
void RHEngineSerializationCalls::FUN_0050f000()
{
    (*(RHPortraitBar **)((char *)this + 0x196c))->FUN_0055ebf0();
}

// TEMPLATE: GAME 0x004582d0 FOLDED
// ?insert@?$vector@PAVRHWaypoint@@V?$allocator@PAVRHWaypoint@@@std@@@std@@QAEXPAPAVRHWaypoint@@IABQAV3@@Z

// LIBRARY: GAME 0x0059fbc0 FOLDED
// ?size@?$vector@PAVRHUnk0051d2c0@@V?$allocator@PAVRHUnk0051d2c0@@@std@@@std@@QBEIXZ

// TEMPLATE: GAME 0x004fe420 FOLDED
// ?_Ucopy@?$vector@PAVRHUnk0051d2c0@@V?$allocator@PAVRHUnk0051d2c0@@@std@@@std@@IAEPAPAVRHUnk0051d2c0@@PBQAV3@0PAPAV3@@Z

// TEMPLATE: GAME 0x004fe450 FOLDED
// ?_Ufill@?$vector@PAVRHUnk0051d2c0@@V?$allocator@PAVRHUnk0051d2c0@@@std@@@std@@IAEXPAPAVRHUnk0051d2c0@@IABQAV3@@Z

// TEMPLATE: GAME 0x005008e0 FOLDED
// ?_Destroy@?$vector@PAVRHUnk0051d2c0@@V?$allocator@PAVRHUnk0051d2c0@@@std@@@std@@IAEXPAPAVRHUnk0051d2c0@@0@Z

// FUNCTION: GAME 0x0051cac0
int RHHikingGuide::LoadNewPathFromFile(SBFile &file)
{
    RHUnk0051d2c0 *group = new RHUnk0051d2c0;
    unsigned short count;
    file.Access(&count, 2);
    int bytes = 2;
    for (unsigned short index = 0; index < count; ++index)
    {
        RHWaypoint *waypoint = new RHWaypoint;
        bytes += waypoint->LoadDataFromFile(file);
        RHUnk0051d2c0 &path = *group;
        SBVectorAppend<RHWaypoint *>(path, waypoint);
        path.m_dirty = true;
    }
    RHHikingGroupArray &paths = m_04;
    paths.InsertCount(paths.end(), 1, group);
    paths.m_changed = true;
    return bytes;
}

// FUNCTION: GAME 0x0051cd10
void RHHikingGuide::FUN_0051cd10(SBFile &file)
{
    FUN_005e1d50(file, 0x5241494c, 3);
    int count = m_04.size();
    for (int i = 0; i < count; ++i)
        delete m_04[i];
    m_04.erase(m_04.begin(), m_04.end());
    m_04.m_changed = true;
    unsigned short loaded;
    file.Access(&loaded, 2);
    for (unsigned short index = 0; index < loaded; ++index)
        LoadNewPathFromFile(file);
    FUN_005e20c0(file);
}

// FUNCTION: GAME 0x0051d020
bool RHHikingGuide::FUN_0051d020(SBFile &file)
{
    // STRING: GAME 0x006b0668
    RHSerializeName(file, "RHHikingGuide");
    bool result = true;
    unsigned short count = m_04.size();
    for (unsigned short i = 0; i < count; ++i)
    {
        RHUnk0051d2c0 *group = m_04[i];
        unsigned short entries = group->size();
        for (unsigned short j = 0; j < entries; ++j)
        {
            RHWaypoint *entry = (*group)[j];
            result |= entry->FUN_00551da0(file);
        }
    }
    return result;
}

#include "SBDrawManagerCore.h"

// FUNCTION: GAME 0x00523620
bool RHUnk00523620::FUN_00523620()
{
    char *storage = (char *)this;
    (*(SBDrawManager **)(storage + 0x18))->FUN_005e5160(*(unsigned *)(storage + 0x24));
    (*(SBDrawManager **)(storage + 0x18))->FUN_005e5160(*(unsigned *)(storage + 0x28));
    operator delete(g_unk0x006c0bd4);
    g_unk0x006c0bd4 = 0;
    (*(RHUnk00523620Object **)(storage + 0xc))->Unk18();
    (*(RHUnk00523620Object **)(storage + 0x10))->Unk18();
    if (*(RHUnk00523620Object **)(storage + 0xc))
        (*(RHUnk00523620Object **)(storage + 0xc))->Unk08(1);
    if (*(RHUnk00523620Object **)(storage + 0x10))
        (*(RHUnk00523620Object **)(storage + 0x10))->Unk08(1);
    if (*(RHUnk00523620Owned **)(storage + 0x14))
        (*(RHUnk00523620Owned **)(storage + 0x14))->Unk00(1);
    return true;
}

// FUNCTION: GAME 0x00556470
void RHUnk00556470::FUN_00556470()
{
    ((RHPathFinder *)this)->InitializeAllStates(0x55555555);
    ((RHPathFinder *)this)->FUN_00556260();
}

// FUNCTION: GAME 0x0055dbb0
char *RHPlayerProfileManager::FUN_0055dbb0()
{
    return reinterpret_cast<char *>(m_active);
}

// FUNCTION: GAME 0x005709a0
void FUN_005709a0(void *value, unsigned index)
{
    g_unk0x6c0f30.First()[index] = value;
    if (value)
        *(unsigned short *)((char *)value + 0x8a) = (unsigned short)index;
}

// FUNCTION: GAME 0x0057e680
void RHEngineBuildingCalls::FUN_0057e680(void *actor)
{
    RHUnk004b1520List &occupants = *(RHUnk004b1520List *)((char *)this + 0xf4);
    occupants.FUN_00424410(occupants.end(), actor);
    occupants.m_10 = true;
    static_cast<RHElementActor *>(actor)->ChangeLayerAndSector(
        *(unsigned short *)((char *)g_unk0x6c0a9c + 0x3e9c) - 1, reinterpret_cast<RHSector *>(this));
    ((RHEngineSeqList *)((char *)this + 0x80))->GoTo(0);
    RHEngineSeqList *locations = (RHEngineSeqList *)((char *)this + 0x5c);
    locations->GoTo(0);
    ((RHActorPositionCalls *)(*(char **)((char *)actor + 0x50) + 4))->FUN_00464530(
        *(SBGeoPoint2D *)((char *)locations->cursor->data + 0x20));
    *(char *)((char *)actor + 0x12) = 0;
}

// FUNCTION: GAME 0x0058a430
void RHEngineSerializationCalls::FUN_0058a430()
{
    unsigned count = *(unsigned *)((char *)this + 0xc);
    for (unsigned index = 0; (unsigned short)index < (unsigned short)count; ++index)
    {
        RHEngineSequenceList &list = *(RHEngineSequenceList *)((char *)this + 4);
        if (((RHEngineSequenceStateCalls *)list.Get((unsigned short)index, false, true))->FUN_005823f0())
        {
            RHEngineSequenceList &removed = *(RHEngineSequenceList *)((char *)this + 4);
            RHEngineSerializedElement *sequence = (RHEngineSerializedElement *)removed.Get((unsigned short)index, false, false);
            if (sequence)
                delete sequence;
            ((RHUnk0046eb30 *)&removed)->erase(*(RHScriptIter *)&removed.cursor);
            removed.dirty = true;
            index += 0xffff;
            count += 0xffff;
        }
    }
}

// FUNCTION: GAME 0x0058a670
bool RHEngineSequenceStateCalls::FUN_0058a670(void *sequence)
{
    unsigned count = *(unsigned *)((char *)this + 0xc);
    for (unsigned short i = 0; i < (unsigned short)count; ++i)
        if ((*(RHScriptIndexedList *)((char *)this + 4))[i] == sequence)
            return true;
    return false;
}

// FUNCTION: GAME 0x0058a7d0
bool RHEngineSequenceStateCalls::FUN_0058a7d0(void *element)
{
    void *sequence = *(void **)((char *)element + 0x54);
    if (FUN_0058a670(sequence))
    {
        unsigned count = *(unsigned *)((char *)sequence + 0x10);
        for (unsigned short i = 0; i < (unsigned short)count; ++i)
            if (((RHEngineSequenceList *)((char *)sequence + 8))->Get(i, true, true) == element)
                return true;
    }
    return false;
}

// FUNCTION: GAME 0x005a5c50
void RHUnk005a3450::FUN_005a5c50()
{
    m_viewObserver = 0;
    m_viewFrame = 0;
}

// FUNCTION: GAME 0x005a5c60
float RHUnk005a3450::FUN_005a5c60(RHElementActorNPC *observer)
{
    if (observer == m_viewObserver && m_viewFrame == g_pEngine->m_frameCount)
        return m_viewRadius;
    return 0.0f;
}

// FUNCTION: GAME 0x005a5ca0
void RHUnk005a3450::FUN_005a5ca0(RHElementActorNPC *observer, float radius)
{
    m_viewObserver = observer;
    m_viewRadius = radius;
    m_viewFrame = g_pEngine->m_frameCount;
}

// FUNCTION: GAME 0x005a5cd0
void FUN_005a5cd0()
{
    g_unk0x006c1058 = 0;
    g_unk0x006c1060 = 0;
}

// FUNCTION: GAME 0x005a5ce0
float FUN_005a5ce0(RHElementActorNPC *observer)
{
    if (observer == g_unk0x006c1058 && g_unk0x006c1060 == g_pEngine->m_frameCount)
        return g_unk0x006c105c;
    return 0.0f;
}

// FUNCTION: GAME 0x005a5d10
void FUN_005a5d10(RHElementActorNPC *observer, float radius)
{
    g_unk0x006c1058 = observer;
    g_unk0x006c105c = radius;
    g_unk0x006c1060 = g_pEngine->m_frameCount;
}

// FUNCTION: GAME 0x005e1d00
unsigned long FUN_005e1d00(SBFile &file)
{
    unsigned long value;
    file.Access(&value, 4);
    ((RHProfileFile *)&file)->FUN_005f5370(-4, 1);
    return ((value & 0xff00 | value << 16) << 8) |
        ((value & 0xff0000 | value >> 16) >> 8);
}

// FUNCTION: GAME 0x005e2300
void FUN_005e2300(SBFile &file)
{
    unsigned long tag;
    int size;
    file.Access(&tag, 4);
    file.Access(&size, 4);
    ((RHProfileFile *)&file)->FUN_005f5370(size, 1);
}

// FUNCTION: GAME 0x005fc5d0
SBGeoVector2D SBGeoVector2D::FUN_005fc5d0(float value)
{
    RHUnk005fc3b0 result;
    result.m_x = m_x / value;
    result.m_y = m_y / value;
    return SBGeoVector2D(result);
}

// FUNCTION: GAME 0x00611660
bool SBPictureSixteen::LoadFromFile(const std::string &path)
{
    RHUnk005f4fc0 file;
    if (file.FUN_005f5090(path, 1) != 0)
        return false;
    bool result = LoadFromStream(file);
    file.FUN_005f5290();
    return result;
}

void RHEngine::Emit(SBFile &file, void *&value)
{
    FUN_004d0400();
    FUN_004cf610();
    FUN_004cfce0();
    FUN_004cede0();
    FUN_004cdab0(*(SBGeoPoint2D *)value);
    FUN_004da2f0();
    FUN_004da7a0(0, *(SBGeoBoundingBox2D *)value, 1.0f);
    FUN_004dae10(0, *(SBGeoBoundingBox2D *)value, 1.0f);
    FUN_004c8140();
    FUN_004d9420();
    FUN_004e3c20(*static_cast<SBGeoPoint2D *>(value));
    FUN_004d8fd0(0);
    FUN_004e3d20(0, 0);
    ((RHpathRequest *)value)->~RHpathRequest();
    ((RHUnk004d96a0 *)value)->FUN_004d96a0();
    ((RHUnk004d96d0 *)value)->FUN_004d96d0();
    TurnPathFinderOn();
    TurnPathFinderOff();
    FUN_004e34f0();
    FUN_004e1f30(0);
    FUN_004e3cd0();
    FUN_004e3720(0, 0, 0, 0, 0);
    FUN_004be5c0(file, value);
    FUN_004c0340(*(SBGeoPoint2D *)value);
    bool (RHEngine::*isSelected)(void *) = &RHEngine::FUN_0049b590;
    (this->*isSelected)(value);
    FUN_004db7b0(value);
    FUN_004db880();
    FUN_004db8c0(0);
    FUN_004db8e0(0);
    FUN_004db920(value);
    FUN_004dba50(value);
    FUN_004dbb70(value);
    FUN_004dbc90(value);
    FUN_004dbdb0(value);
    FUN_004dbe40(value);
    FUN_004dbed0(value);
    FUN_004dc190(value);
    FUN_004dc260(value);
    FUN_004de170(false, false, false);
    FUN_004de1e0();
    m_grid.FUN_004eb830(file);
    ((RHEngineGridCalls *)this)->FUN_004ebab0(file);
    FUN_004debf0(*(SBGeoPoint2D *)&value);
    std::vector<RHbeamMe> beamMes;
    FUN_004c2720(beamMes);
    FUN_004e6f70((void **)0, (void **)0, (bool (*)(void *, void *))0, (void **)0);
    ((RHUnk005055b0 *)this)->FUN_005052c0();
    ((RHUnk005055b0 *)this)->FUN_00505640();
    ((RHHikingGuide *)value)->FUN_0051cd10(file);
    ((RHHikingGuide *)value)->FUN_0051d020(file);
    ((RHUnk00462a90 *)value)->FUN_00462a90((const char *)value);
    ((RHUnk00486170 *)value)->FUN_00486170(value, 0);
    ((RHElementArrow *)value)->Create(false);
    ((RHElementAle *)value)->Create();
    ((RHElementAle *)value)->RHElementAle::FUN_004b9f40();
    ((RHUnk004a6310 *)value)->FUN_004a6310(0);
    ((RHUnk004a7d70 *)value)->FUN_004a7d70(0);
    ((RHElementCoin *)value)->Create(false);
    ((RHUnk004b0980 *)value)->FUN_004b0980(0);
    ((RHUnk004b91a0 *)value)->FUN_004b91a0(0);
    ((RHUnk004be080 *)value)->FUN_004be080(0);
    ((RHElementStone *)value)->FUN_004ba900(0);
    FUN_004c8120(value);
    FUN_004c38d0(file, (unsigned *)value);
    FUN_004dee70((float *)value);
    ((RHUnk00556470 *)value)->FUN_00556470();
    ((RHUnk005055b0 *)value)->FUN_005055b0();
    ((RHUnk005055b0 *)value)->FUN_00505520(1);
    ((RHUnk00523620 *)value)->FUN_00523620();
    value = ((RHUnk0055dbb0 *)value)->FUN_0055dbb0();
    InitializeActorsFromMissionStream(file, *(std::vector<RHbeamMe> *)value);
    InitializeCiviliansFromMissionStream(file);
    FUN_004c2150(file);
    InitializeBuildingTenantsFromMissionStream(file);
    FUN_004c3af0(file, value);
    FUN_004c3bd0(file, value);
    FUN_004c3d90(file, value);
    FUN_004c3f50(file, value);
    FUN_004c4030(file, value);
    FUN_004c41f0(file, value);
    FUN_004c42d0(file, value);
    FUN_004c43b0(file, value);
    FUN_004c4490(file, value);
    GetPC((RHPCDescription *)value);
    GetPC((const RHCharacterProfile *)value);
    LoadDynRes(0);
    ((SBGeoVector2D *)value)->FUN_005fc5d0(1.0f);
}

void EmitRHEngineVariants(void *storage)
{
    ((RHUnk0057ee40 *)storage)->RHUnk0057ee40::~RHUnk0057ee40();
}

void EmitRHEngineWordArrayClear(std::vector<unsigned short> &values)
{
    values.clear();
}

// TEMPLATE: GAME 0x004e6bd0
// ?clear@?$vector@GV?$allocator@G@std@@@std@@QAEXXZ
