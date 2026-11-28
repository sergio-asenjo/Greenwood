#include "SBNullstr.h"
#include "RHEngine.h"
#include "RHScript.h"
#include "RHEngineSpriteCalls.h"
#include "RHPatchClass.h"
#include "RHSpriteListStorage.h"
#include "SBFilePosition.h"
#include "RHFastFindGridCore.h"
#include "RHFastFindSightStorage.h"
#include "RHUnkMaskObstacleTable.h"
#include "RHSpriteCore.h"
#include "RHSpriteLastFrameCalls.h"
#include "RHElementFX.h"
#include "RHElementFXCore.h"
#include "RHElementGrid.h"
#include "RHUnk004b1520List.h"
#include <stddef.h>
#include "SBDrawManagerCore.h"
#include "RHMessenger.h"
#include "RHMouseMessage.h"
#include "RHSoundCore.h"
#include "RHviewParameters.h"

SBGeoVector2D FUN_005fc580(const SBGeoVector2D &point, float factor);

// STUB: GAME 0x004c8380
bool RHEngine::FUN_004c8380()
{
    char *engine = (char *)this;
    PerformDirectorWork();
    if (*(char *)(engine + 0xd1) == 1 && (*(unsigned char *)(engine + 0x4a94) & 0x1f) != 0)
        return true;
    if (*(char *)(engine + 0x48d0) == 0 && *(char *)(engine + 0x48c0) != 4 &&
        *(char *)(engine + 0x48c0) != 3)
        *(char *)(engine + 0x48c0) = 5;
    if (*(char *)(engine + 0x48d1) == 0)
    {
        if (FUN_004c7cc0() != 0)
        {
            unsigned first = FUN_004c7cd0();
            unsigned second = FUN_004c7cf0();
            unsigned value = ((first & 0xff) << 16) | (second & 0xff);
            if (*(char *)(engine + 0x4790) == 1)
                RHUnk00546050()->RHUnk005460c0(RHUnk5490f0(9, value));
            if (*(char *)(engine + 0x4791) == 1)
                RHUnk00546050()->RHUnk005460c0(RHUnk5490f0(9, value));
            *(char *)(engine + 0x4790) = 0;
            *(char *)(engine + 0x4791) = 0;
            *(char *)(engine + 0x4793) = 0;
            *(char *)(engine + 0x4792) = 0;
            *(char *)(engine + 0x4768) = 0;
        }
        *(char *)(engine + 0x48d0) = 0;
        *(char *)(engine + 0x48d1) = 1;
        *(char *)(engine + 0x48c0) = 5;
    }
    if (*(char *)(engine + 0x48c0) == 1 || *(char *)(engine + 0x48c0) == 2)
    {
        if (*(char *)(engine + 0x6e) == 0 && *(char *)(engine + 0x6f) == 0 &&
            *(unsigned short *)(engine + 0x4782) != 0)
        {
            unsigned short index = *(unsigned short *)(engine + 0x4782) - 1;
            *(unsigned short *)(engine + 0x4782) = index;
            *(char *)(engine + 0x48c0) = 2;
            float offset = *(float *)(engine + 0x4798 + index * 4) / *(float *)(engine + 0x475c);
            *(float *)(engine + 0x48b8) = *(char *)(engine + 0x4780) == 0 ? offset : -offset;
        }
        if (*(char *)(engine + 0x6d) == 0 && *(char *)(engine + 0x70) == 0 &&
            *(unsigned short *)(engine + 0x4784) != 0)
        {
            unsigned short index = *(unsigned short *)(engine + 0x4784) - 1;
            *(unsigned short *)(engine + 0x4784) = index;
            *(char *)(engine + 0x48c0) = 2;
            float offset = *(float *)(engine + 0x4818 + index * 4) / *(float *)(engine + 0x475c);
            *(float *)(engine + 0x48bc) = *(char *)(engine + 0x4781) == 0 ? offset : -offset;
        }
    }
    switch (*(unsigned char *)(engine + 0x48c0))
    {
    case 1:
        (*(SBDrawManager **)(engine + 0xdc))->FUN_005e6440(
            *(unsigned long *)(engine + 0x48cc), 0, 0, 0, 0);
        *(char *)(engine + 0x48d0) = 1;
        *(SBGeoPoint2D *)(engine + 0x4740) = m_viewOrigin;
        *(float *)(engine + 0x4760) = *(float *)(engine + 0x475c);
        PerformRefreshAllElements(0);
        break;
    case 2:
        FUN_004cec60();
        *(char *)(engine + 0x471a) = 0;
        {
            SBGeoPoint2D position = ((SBGeoPoint2D *)(engine + 0x4738))->Unk005fc190(
                *(SBGeoPoint2D *)(engine + 0x48b8));
            FUN_004db7f0(position);
        }
        FUN_004cede0();
        *(char *)(engine + 0x48d0) = 1;
        *(SBGeoPoint2D *)(engine + 0x4740) = m_viewOrigin;
        *(float *)(engine + 0x4760) = *(float *)(engine + 0x475c);
        if (*(char *)(engine + 0x6c) != 0)
        {
            SBGeoPoint2D position;
            FUN_004dee70((float *)&position);
            FUN_004debf0(position);
        }
        PerformRefreshAllElements(0);
        break;
    case 3:
        *(unsigned short *)(engine + 0x4794) = 0;
        *(unsigned short *)(engine + 0x4796) = 8;
        *(char *)(engine + 0x4768) = 1;
    case 4:
        if (*(char *)(engine + 0x4791) == 1 ? FUN_004cf610() : FUN_004cfce0())
        {
            FUN_004db8c0(4);
            break;
        }
        {
            unsigned first = FUN_004c7cd0();
            unsigned second = FUN_004c7cf0();
            unsigned value = ((first & 0xff) << 16) | (second & 0xff);
            *(char *)(engine + 0x48c0) = 1;
            *(char *)(engine + 0x4768) = 0;
            if (*(char *)(engine + 0x4790) == 1)
            {
                RHUnk00546050()->RHUnk005460c0(RHUnk5490f0(9, value));
                (*(SBDrawManager **)(engine + 0xdc))->FUN_005e6440(
                    *(unsigned long *)(engine + 0x478c), 0, 0, 0, 0);
                (*(SBDrawManager **)(engine + 0xdc))->FUN_005e5160(
                    *(unsigned long *)(engine + 0x4788));
                *(char *)(engine + 0x4790) = 0;
                *(unsigned long *)(engine + 0x4788) = 0;
                *(char *)(engine + 0x48d0) = 1;
            }
            else
            {
                RHUnk00546050()->RHUnk005460c0(RHUnk5490f0(10, value));
                (*(SBDrawManager **)(engine + 0xdc))->FUN_005e6440(
                    *(unsigned long *)(engine + 0x478c), 0, 0, 0, 0);
                (*(SBDrawManager **)(engine + 0xdc))->FUN_005e5160(
                    *(unsigned long *)(engine + 0x478c));
                *(unsigned long *)(engine + 0x478c) = 0;
                *(char *)(engine + 0x4791) = 0;
                *(char *)(engine + 0x48d0) = 0;
            }
            PerformRefreshAllElements(0);
            *(SBGeoPoint2D *)(engine + 0x4740) = m_viewOrigin;
            *(float *)(engine + 0x4760) = *(float *)(engine + 0x475c);
        }
        break;
    case 5:
        FUN_004c9b30(*(unsigned long *)(engine + 0x48cc));
        *(char *)(engine + 0x48d0) =
            (*(SBDrawManager **)(engine + 0xdc))->FUN_005e6440(
                *(unsigned long *)(engine + 0x48cc), 0, 0, 0, 0)
             ? 1 : 0;
        *(SBGeoPoint2D *)(engine + 0x4740) = m_viewOrigin;
        *(float *)(engine + 0x4760) = *(float *)(engine + 0x475c);
        PerformRefreshAllElements(0);
        break;
    default:
        *(char *)(engine + 0x48d0) = 0;
        break;
    }
    ((RHSound *)*(void **)(engine + 0x45e0))->FUN_005a8650(
        ((SBGeoPoint2D *)(engine + 0x4738))->Unk005fc190(
            FUN_005fc580(
                ((SBGeoPoint2D *)(engine + 0x4728))->Unk005fc190(SBGeoVector2D(0.0f, -80.0f)),
                0.5f).FUN_005fc5d0(*(float *)(engine + 0x475c))),
        *(float *)(engine + 0x475c));
    if (*(char *)(engine + 0x72) != 0 || *(char *)(engine + 0x73) != 0)
        FUN_004d0400();
    FUN_004c94c0();
    *(char *)(engine + 0x6d) = 0;
    *(char *)(engine + 0x70) = 0;
    *(char *)(engine + 0x6e) = 0;
    *(char *)(engine + 0x6f) = 0;
    if (*(char *)(engine + 0x48c0) != 4)
        *(char *)(engine + 0x48c0) = 1;
    return false;
}

#include "RHPathGraph.h"
#include "SBListTraversal.h"

template<> void SBListAutoDeleteStorage<RHUnk004e4660Entry *>::GoTo(int wanted)
{
    Seek(wanted);
}

template<class T> void SBList<T>::GoTo(int wanted)
{
    int count = size();
    if (m_dirty) {
        if (wanted <= (count + 1) / 2) {
            m_current = begin();
            std::advance(m_current, wanted);
        } else {
            m_current = end();
            std::advance(m_current, wanted - count);
        }
        m_dirty = false;
        m_index = wanted;
    } else {
        int previous = m_index;
        if (wanted != previous) {
            if (wanted < previous) {
                if (wanted < (previous + 1) / 2) {
                    m_current = begin();
                    std::advance(m_current, wanted);
                } else
                    std::advance(m_current, wanted - previous);
            } else if (wanted < (previous + count) / 2) {
                std::advance(m_current, wanted - previous);
            } else {
                m_current = end();
                std::advance(m_current, wanted - count);
            }
            m_index = wanted;
        }
    }
}
template<> void SBList<RHElementActorHuman *>::GoTo(int wanted)
{
    GoToForTraversal(wanted);
}

template<> void SBList<RHElementActorSoldier *>::GoTo(int wanted)
{
    GoToForTraversal(wanted);
}

template<> void SBList<RHUnk005594f0 *>::GoTo(int wanted)
{
    GoToForTraversal(wanted);
}

template<> void SBList<RHPathLinkReference>::GoTo(int wanted)
{
    GoToForTraversal(wanted);
}

template<> void SBList<RHPathConfigurationReference>::GoTo(int wanted)
{
    GoToForTraversal(wanted);
}
// TEMPLATE: GAME 0x005c8e40 FOLDED
// ?GoTo@?$SBList@PAVRHMask@@@@QAEXH@Z
template class SBList<RHMask *>;
// TEMPLATE: GAME 0x005c8e40 FOLDED
// ?GoTo@?$SBList@PAVRHUnk005a3450@@@@QAEXH@Z
template class SBList<RHUnk005a3450 *>;
// TEMPLATE: GAME 0x005c8e40 FOLDED
// ?GoTo@?$SBList@URHFastFindSightVertex@@@@QAEXH@Z
template<> void SBList<RHFastFindSightVertex>::GoTo(int wanted)
{
    int count = size();
    if (m_dirty) {
        if (wanted <= (count + 1) / 2) {
            m_current = begin();
            std::advance(m_current, wanted);
        } else {
            m_current = end();
            std::advance(m_current, wanted - count);
        }
        m_dirty = false;
        m_index = wanted;
    } else {
        int previous = m_index;
        if (wanted != previous) {
            if (wanted < previous) {
                if (wanted < (previous + 1) / 2) {
                    m_current = begin();
                    std::advance(m_current, wanted);
                } else
                    std::advance(m_current, wanted - previous);
            } else if (wanted < (previous + count) / 2) {
                std::advance(m_current, wanted - previous);
            } else {
                m_current = end();
                std::advance(m_current, wanted - count);
            }
            m_index = wanted;
        }
    }
}
// TEMPLATE: GAME 0x005c8e40 FOLDED
// ?GoTo@?$SBList@PAVRHUnk0057d3f0@@@@QAEXH@Z
template class SBList<RHUnk0057d3f0 *>;
// TEMPLATE: GAME 0x005c8e40 FOLDED
// ?GoTo@?$SBList@PAVRHUnk0057ee40@@@@QAEXH@Z
template class SBList<RHUnk0057ee40 *>;

template<class T> SBListUnique<T>::SBListUnique() {}
class RHUnk0051f0f0;
template<> SBListUnique<RHUnk0051f0f0 *>::SBListUnique() {}
template<> void SBList<RHUnk0051f0f0 *>::GoTo(int wanted)
{
    GoToForTraversal(wanted);
}
// TEMPLATE: GAME 0x0040f060 FOLDED
// ??0?$SBListUnique@PAVRHSector@@@@QAE@XZ
template class SBListUnique<RHSector *>;

// TEMPLATE: GAME 0x005c8e40 FOLDED
// ?GoTo@?$SBList@PAVRHSector@@@@QAEXH@Z
template class SBList<RHSector *>;

// TEMPLATE: GAME 0x004e5270 FOLDED
// ??0?$list@PAVRHSector@@V?$allocator@PAVRHSector@@@std@@@std@@QAE@ABV?$allocator@PAVRHSector@@@1@@Z

// TEMPLATE: GAME 0x0059f720 FOLDED
// ?_Buynode@?$list@PAVRHSector@@V?$allocator@PAVRHSector@@@std@@@std@@IAEPAU_Node@12@PAU312@0@Z

// TEMPLATE: GAME 0x0046eb30 FOLDED
// ?erase@?$list@PAVRHSector@@V?$allocator@PAVRHSector@@@std@@@std@@QAE?AViterator@12@V312@@Z

// TEMPLATE: GAME 0x0044e8b0 FOLDED
// ?erase@?$list@PAVRHSector@@V?$allocator@PAVRHSector@@@std@@@std@@QAE?AViterator@12@V312@0@Z

// TEMPLATE: GAME 0x0057c9c0 FOLDED
// ??Eiterator@?$list@PAVRHSector@@V?$allocator@PAVRHSector@@@std@@@std@@QAE?AV012@H@Z

// TEMPLATE: GAME 0x0046eb80 FOLDED
// ?begin@?$list@PAVRHUnk0057ee40@@V?$allocator@PAVRHUnk0057ee40@@@std@@@std@@QAE?AViterator@12@XZ

// TEMPLATE: GAME 0x0044e8b0 FOLDED
// ?erase@?$list@PAVRHUnk0057ee40@@V?$allocator@PAVRHUnk0057ee40@@@std@@@std@@QAE?AViterator@12@V312@0@Z

struct RHUnk004b1520VoidList : public std::list<void *>
{
    void *m_cursor;
    bool m_dirty;
    int m_index;
};

DECOMP_SIZE_ASSERT(RHSpriteListRoot, 0x0c)
DECOMP_SIZE_ASSERT(RHUnk00564020, 0x18)
DECOMP_SIZE_ASSERT(SBResourceScalarVector, 0x10)
DECOMP_SIZE_ASSERT(SBResourceSurfaceArray, 0x20)
DECOMP_SIZE_ASSERT(RHPatch, 0x1a0)
DECOMP_STATIC_ASSERT(offsetof(RHPatch, m_1c) == 0x1c)
DECOMP_STATIC_ASSERT(offsetof(RHPatch, m_40) == 0x40)
DECOMP_STATIC_ASSERT(offsetof(RHPatch, m_64) == 0x64)
DECOMP_STATIC_ASSERT(offsetof(RHPatch, m_88) == 0x88)
DECOMP_STATIC_ASSERT(offsetof(RHPatch, m_ac) == 0xac)
DECOMP_STATIC_ASSERT(offsetof(RHPatch, m_d0) == 0xd0)
DECOMP_STATIC_ASSERT(offsetof(RHPatch, m_f4) == 0xf4)
DECOMP_STATIC_ASSERT(offsetof(RHPatch, m_118) == 0x118)
DECOMP_STATIC_ASSERT(offsetof(RHPatch, m_140) == 0x140)
DECOMP_STATIC_ASSERT(offsetof(RHPatch, m_158) == 0x158)
DECOMP_STATIC_ASSERT(offsetof(RHPatch, m_178) == 0x178)
DECOMP_STATIC_ASSERT(offsetof(RHPatch, m_19c) == 0x19c)



#include "RHSectorCore.h"
#include "RHSector.h"
#include "RHSectorMaterial.h"

// FUNCTION: GAME 0x0057ee40
RHUnk0057ee40::RHUnk0057ee40()
{
    m_30 |= 0x90;
}

// SYNTHETIC: GAME 0x0057ee60
// RHUnk0057ee40::`scalar deleting destructor'

// FUNCTION: GAME 0x0057ee80
RHUnk0057ee40::~RHUnk0057ee40()
{
}

#include "VMCore.h"

extern char g_unk0x6c0691;
void RHSerializeName(SBFile &file, const char *name);

// FUNCTION: GAME 0x00551da0
bool RHWaypoint::FUN_00551da0(SBFile &file)
{
    // STRING: GAME 0x006b15a4
    RHSerializeName(file, "RHWayPoint");
    if (g_unk0x6c0691 == 1 && *(unsigned char *)((char *)this + 0x6e) == 1)
        return ((VMCore *)this)->SerializeMemberVariable(file);
    return true;
}
void RHUnk004e51e0::FUN_00454bb0() {}

struct RHbeamMe;

#include "RHEngineSerializationCalls.h"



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

// TEMPLATE: GAME 0x004e5270 FOLDED
// ??0?$list@PAXV?$allocator@PAX@std@@@std@@QAE@ABV?$allocator@PAX@1@@Z

// TEMPLATE: GAME 0x004e5270 FOLDED
// ??0?$RHMotionAreaListStorage@PAX@@QAE@ABV?$allocator@PAX@std@@@Z

// TEMPLATE: GAME 0x004e5270 FOLDED
// ??0RHSpriteListRoot@@QAE@ABD@Z
RHSpriteListRoot::RHSpriteListRoot(const char &allocator)
{
    *(char *)&m_allocator = allocator;
    RHSpriteListNode *node = (RHSpriteListNode *)operator new(0xc);
    node->next = node;
    node->previous = node;
    head = node;
    count = 0;
}

// TEMPLATE: GAME 0x0059f720 FOLDED
// ?_Buynode@?$list@PAVRHMask@@V?$allocator@PAVRHMask@@@std@@@std@@IAEPAU_Node@12@PAU312@0@Z

// TEMPLATE: GAME 0x0059f720 FOLDED
// ?_Buynode@?$list@PAVRHUnk005a3450@@V?$allocator@PAVRHUnk005a3450@@@std@@@std@@IAEPAU_Node@12@PAU312@0@Z

// TEMPLATE: GAME 0x0059f720 FOLDED
// ?_Buynode@?$list@PAVRHUnk0057d3f0@@V?$allocator@PAVRHUnk0057d3f0@@@std@@@std@@IAEPAU_Node@12@PAU312@0@Z

// FUNCTION: GAME 0x0054eab0
RHPatch::RHPatch() : m_f4(std::allocator<void *>()), m_118(std::allocator<void *>()), m_158(std::allocator<unsigned long>())
{
    m_2 = 0;
    m_0 = 0;
    m_1 = 0;
    m_b = 0;
    m_19c = false;
    m_6 = 1;
    m_c = 0;
    m_18 = 0;
}

// TEMPLATE: GAME 0x0059fba0 FOLDED
// ??0SBResourceScalarVector@@QAE@ABV?$allocator@K@std@@@Z
SBResourceScalarVector::SBResourceScalarVector(const std::allocator<unsigned long> &allocator)
    : std::vector<unsigned long>(allocator)
{
}
// STUB: GAME 0x0054eea0
int RHPatch::FUN_0054eea0(SBFile &file, void *grid)
{
    int start = ((ToolboxPositionFile *)&file)->FUN_005f5440();
    RHElementFX *element = new RHElementFX(1);
    *(void **)((char *)this + 0x18) = element;
    element->m_ac = this;
    element->InitializeFromProtoStream(file);
    file.Access((char *)this + 2, 1);
    *(char *)((char *)this + 3) = 1;
    file.Access((char *)this + 0x10, 4);
    if (*(int *)((char *)this + 0x10) != 0)
    {
        file.Access((char *)this + 0x16, 2);
        *(char *)((char *)this + 0xd) = 1;
        file.Access((char *)this + 0x14, 2);
        *(unsigned *)((char *)this + 0x10) = (*(unsigned *)((char *)this + 0x10) - 1) >> 1;
    }
    else
    {
        *(char *)((char *)this + 0xd) = 0;
    }
    file.Access((char *)this + 8, 1);
    file.Access((char *)this + 9, 1);
    file.Access((char *)this + 0xa, 1);
    if (*(char *)((char *)this + 8) != 0)
    {
        (*(RHSprite **)((char *)element + 0x50))->FUN_005b76e0(0x94, 0);
        ((RHUnk005bd5b0 *)*(void **)((char *)element + 0x50))->Unk(false);
    }
    else
    {
        *(char *)((char *)element + 0x12) = 0;
    }
    short first;
    short second;
    file.Access(&first, 2);
    file.Access(&second, 2);
    m_140.m_x = (float)first;
    m_140.m_y = (float)second;
    file.Access((char *)this + 0x13e, 2);
    file.Access((char *)this + 0x13c, 2);
    file.Access((char *)this + 1, 1);
    *(char *)((char *)this + 1) = *(char *)((char *)this + 1) == 0;
    file.Access((char *)this + 7, 1);
    if (*(char *)((char *)this + 7) != 0)
        element->InitializeBackgroundRestoration();

    unsigned short count;
    unsigned short layer;
    unsigned short index;
    unsigned short i;
    void *value;
    RHUnk004b1520List *list;
    RHUnk004b1520VoidList *appendList;
    RHUnk0057d3f0 *sector;

    file.Access(&count, 2);
    list = (RHUnk004b1520List *)&m_1c;
    for (i = 0; i < count; ++i)
    {
        file.Access(&layer, 2);
        file.Access(&index, 2);
        value = (*(void ***)((char *)&((RHFastFindGrid *)grid)->m_layerRecords.First()[layer] + 0x84))[index];
        *(char *)value = 1;
        list->FUN_00424410(list->end(), value);
        list->m_10 = 1;
    }

    file.Access(&count, 2);
    list = (RHUnk004b1520List *)&m_64;
    for (i = 0; i < count; ++i)
    {
        file.Access(&index, 2);
        value = ((RHFastFindGrid *)grid)->m_layerRecords.First()[0].m_obstacles[index];
        *(char *)((char *)value + 8) = 1;
        list->FUN_00424410(list->end(), value);
        list->m_10 = 1;
    }

    sector = new RHUnk0057d3f0;
    sector->m_30 = 0x44;
    sector->Unk0057cd60(file, false);
    if (((RHUnkSectorPoints *)((char *)sector + 4))->Unk0060ce80() > 0)
    {
        m_150 = sector;
        sector->m_34 = 1;
        sector->m_58 = this;
        value = sector;
        list = (RHUnk004b1520List *)&m_ac;
        list->FUN_00424410(list->end(), value);
        list->m_10 = 1;
    }
    else
    {
        m_150 = 0;
        delete sector;
    }

    sector = new RHUnk0057d3f0;
    sector->m_30 = 0x42;
    sector->Unk0057cd60(file, false);
    if (((RHUnkSectorPoints *)((char *)sector + 4))->Unk0060ce80() > 0)
    {
        sector->m_34 = 1;
        sector->m_58 = this;
        value = sector;
        list = (RHUnk004b1520List *)&m_ac;
        list->FUN_00424410(list->end(), value);
        list->m_10 = 1;
    }
    else
    {
        delete sector;
    }

    file.Access(&count, 2);
    list = (RHUnk004b1520List *)&m_40;
    for (i = 0; i < count; ++i)
    {
        file.Access(&layer, 2);
        file.Access(&index, 2);
        value = (*(void ***)((char *)&((RHFastFindGrid *)grid)->m_layerRecords.First()[layer] + 0x84))[index];
        *(char *)value = 0;
        list->FUN_00424410(list->end(), value);
        list->m_10 = 1;
    }

    file.Access(&count, 2);
    appendList = (RHUnk004b1520VoidList *)&m_88;
    for (i = 0; i < count; ++i)
    {
        file.Access(&index, 2);
        value = ((RHFastFindGrid *)grid)->m_layerRecords.First()[0].m_obstacles[index];
        *(char *)((char *)value + 8) = 0;
        appendList->insert(appendList->end(), value);
        appendList->m_dirty = 1;
    }

    sector = new RHUnk0057d3f0;
    sector->m_30 = 0x44;
    sector->Unk0057cd60(file, false);
    if (((RHUnkSectorPoints *)((char *)sector + 4))->Unk0060ce80() > 0)
    {
        m_154 = sector;
        sector->m_34 = 0;
        sector->m_58 = this;
        value = sector;
        appendList = (RHUnk004b1520VoidList *)&m_d0;
        appendList->insert(appendList->end(), value);
        appendList->m_dirty = 1;
    }
    else
    {
        m_154 = 0;
        delete sector;
    }

    sector = new RHUnk0057d3f0;
    sector->m_30 = 0x42;
    sector->Unk0057cd60(file, false);
    if (((RHUnkSectorPoints *)((char *)sector + 4))->Unk0060ce80() > 0)
    {
        sector->m_34 = 0;
        sector->m_58 = this;
        value = sector;
        appendList = (RHUnk004b1520VoidList *)&m_d0;
        appendList->insert(appendList->end(), value);
        appendList->m_dirty = 1;
    }
    else
    {
        delete sector;
    }

    sector = new RHUnk0057d3f0;
    m_148 = sector;
    sector->m_30 = 0x184;
    sector->Unk0057cd60(file, false);
    if (((RHUnkSectorPoints *)((char *)sector + 4))->Unk0060ce80() > 0)
    {
        sector->m_34 = 1;
        sector->m_58 = this;
    }
    else
    {
        delete sector;
        m_148 = 0;
    }

    sector = new RHUnk0057d3f0;
    m_14c = sector;
    sector->m_30 = 0x84;
    sector->Unk0057cd60(file, false);
    if (((RHUnkSectorPoints *)((char *)sector + 4))->Unk0060ce80() > 0)
    {
        sector->m_34 = 1;
        sector->m_58 = this;
    }
    else
    {
        delete sector;
        m_14c = 0;
    }

    file.Access((char *)this + 4, 1);
    file.Access((char *)this + 5, 1);
    RHFastFindPointerArray *gates = &g_unk0x6c0a9c->m_gates;
    file.Access(&count, 2);
    for (i = 0; i < count; ++i)
    {
        file.Access(&index, 2);
        value = (*gates)[index];
        if (*(char *)((char *)this + 4) != 0)
        {
            *(void **)((char *)value + 0xb0) = this;
        }
        else
        {
            m_158.m_values.push_back((unsigned long)value);
            m_158.m_changed = 1;
        }
    }
    file.Access(&count, 2);
    return ((ToolboxPositionFile *)&file)->FUN_005f5440() - start;
}
void RHEngineGridCalls::FUN_004efd10(void *, unsigned short, bool) {}

// FUNCTION: GAME 0x004e9760
short RHEngineGridCalls::FUN_004e9760(const SBGeoPoint2D &point, const SBGeoPoint2D &origin, void *&sector, unsigned short &layer)
{
    for (short i = *(short *)((char *)this + 0x3e9c) - 1; i >= 0; --i)
    {
        short result = ((RHElementGrid *)this)->FUN_004e8fc0(point, origin, i, sector);
        if (result != -2)
        {
            if (result > 0 && (unsigned char)(*(unsigned *)((char *)sector + 0x30) >> 10) & 1)
            {
                sector = *(void **)((char *)sector + 0x58);
                if ((unsigned char)(*(unsigned *)((char *)sector + 0x30) >> 9) & 1)
                {
                    layer = *(unsigned short *)((char *)sector + 0x36);
                    return *(short *)((char *)sector + 0x38);
                }
            }
            layer = i;
            return result;
        }
    }
    layer = 0xffff;
    return -1;
}

// FUNCTION: GAME 0x004e9920
short RHEngineGridCalls::FUN_004e9920(const SBGeoPoint2D &point, const SBGeoPoint2D &origin, void *&sector, unsigned short &layer)
{
    bool first = true;
    short found;
    for (short i = *(short *)((char *)this + 0x3e9c) - 1; i >= 0; --i)
    {
        short result = ((RHElementGrid *)this)->FUN_004e8fc0(point, origin, i, sector);
        if (first)
        {
            if (result != -2)
            {
                found = result;
                first = false;
                layer = i;
            }
        }
        else if (result != -2)
        {
            if (result > 0 && (unsigned char)(*(unsigned *)((char *)sector + 0x30) >> 10) & 1)
            {
                sector = *(void **)((char *)sector + 0x58);
                if ((unsigned char)(*(unsigned *)((char *)sector + 0x30) >> 9) & 1)
                {
                    layer = *(unsigned short *)((char *)sector + 0x36);
                    return *(short *)((char *)sector + 0x38);
                }
            }
            layer = i;
            return result;
        }
    }
    if (!first)
        return found;
    return -2;
}

class RHUnk0048f280
{
public:
    RHUnk0048f280(void *description);
    char m_data[0x60c];
};




#include "RHEngineBackgroundCalls.h"

void RHEngineMissionElementCalls::Unk00() {}
void RHEngineMissionElementCalls::Unk04() {}
void RHEngineMissionElementCalls::Unk08() {}
void RHEngineMissionElementCalls::Unk0c() {}
void RHEngineMissionElementCalls::Unk10() {}
void RHEngineMissionElementCalls::Unk14() {}
void RHEngineMissionElementCalls::Unk18() {}
void RHEngineMissionElementCalls::Unk1c() {}
void RHEngineMissionElementCalls::Unk20() {}
void RHEngineMissionElementCalls::Unk24() {}
void RHEngineMissionElementCalls::Unk28() {}
void RHEngineMissionElementCalls::Unk2c() {}
void RHEngineMissionElementCalls::Unk30() {}
void RHEngineMissionElementCalls::Unk34() {}
void RHEngineMissionElementCalls::Unk38(SBFile &) {}
void RHEngineMissionElementCalls::Unk3c(SBFile &) {}
