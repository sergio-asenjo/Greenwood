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
#include "RHMask.h"
#include "RHUnk005a3450.h"
#include <stddef.h>
#include <math.h>
#include "SBDrawManagerCore.h"
#include "RHMessenger.h"
#include "RHMouseMessage.h"
#include "RHSoundCore.h"
#include "RHviewParameters.h"

SBGeoVector2D FUN_005fc580(const SBGeoVector2D &point, float factor);

// STUB: GAME 0x004c8380
int RHEngine::Draw()
{
    char *engine = (char *)this;
    SBGeoPoint2D origin;
    SBGeoVector2D visible;
    SBGeoVector2D shift;
    SBGeoPoint2D position;
    SBGeoVector2D unused;
    PerformDirectorWork();
    if (*(char *)(engine + 0xd1) == 1 && (*(unsigned char *)(engine + 0x4a94) & 0x1f) != 0)
        return true;
    if (*(char *)(engine + 0x48d0) == 0 && *(char *)(engine + 0x48c0) != 4 &&
        *(char *)(engine + 0x48c0) != 3)
        *(char *)(engine + 0x48c0) = 5;
    if (*(char *)(engine + 0x48d1) == 0)
    {
        if ((unsigned char)FUN_004c7cc0() != 0)
        {
            unsigned first = FUN_004c7cd0();
            unsigned second = FUN_004c7cf0();
            if (*(char *)(engine + 0x4790) == 1)
                m_0068->RHUnk005460c0(RHUnk5490f0(9, (first << 16) | second));
            if (*(char *)(engine + 0x4791) == 1)
                m_0068->RHUnk005460c0(RHUnk5490f0(9, (first << 16) | second));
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
            if (m_scroll.m_reverseX == 0)
                m_scroll.m_138.m_x = m_scroll.m_offsetsX[index] / m_475c;
            else
                m_scroll.m_138.m_x = -(m_scroll.m_offsetsX[index] / m_475c);
        }
        if (*(char *)(engine + 0x6d) == 0 && *(char *)(engine + 0x70) == 0 &&
            *(unsigned short *)(engine + 0x4784) != 0)
        {
            unsigned short index = *(unsigned short *)(engine + 0x4784) - 1;
            *(unsigned short *)(engine + 0x4784) = index;
            *(char *)(engine + 0x48c0) = 2;
            if (m_scroll.m_reverseY == 0)
                m_scroll.m_138.m_y = m_scroll.m_offsetsY[index] / m_475c;
            else
                m_scroll.m_138.m_y = -(m_scroll.m_offsetsY[index] / m_475c);
        }
    }
    switch (*(unsigned char *)(engine + 0x48c0))
    {
    case 5:
        FUN_004c9b30(m_viewSurface);
        m_48d0 = m_draw->FUN_005e6440(m_viewSurface, 0, 0, 0, 0) == 1;
        *(SBGeoPoint2D *)(engine + 0x4740) = m_viewOrigin;
        *(float *)(engine + 0x4760) = *(float *)(engine + 0x475c);
        PerformRefreshAllElements(0);
        break;
    case 2:
        FUN_004cec60();
        *(char *)(engine + 0x471a) = 0;
        {
            FUN_004db7f0(m_viewOrigin.Unk005fc190(m_scroll.m_138));
        }
        FUN_004cede0();
        *(char *)(engine + 0x48d0) = 1;
        *(SBGeoPoint2D *)(engine + 0x4740) = m_viewOrigin;
        *(float *)(engine + 0x4760) = *(float *)(engine + 0x475c);
        if (*(char *)(engine + 0x6c) != 0)
        {
            FUN_004dee70((float *)&position);
            FUN_004debf0(position);
        }
        PerformRefreshAllElements(0);
        break;
    case 3:
        if (!*((char *)m_0068 + 0x24) && !engine[0x4769]) {
            shift = FUN_005fc580(
                FUN_005fc580(m_viewSize.Unk005fc190(SBGeoVector2D(0, -80)), 0.5f)
                    .Unk005fc190(FUN_005fc580(*(SBGeoPoint2D *)((char *)m_0068 + 0x84), -1)),
                1.0f / m_475c);
        } else {
            shift.Set(0.f, 0.f);
        }
        if (m_scroll.m_10 == 1) {
            m_475c = m_scroll.m_zoomLevels[m_scroll.m_zoomIndex - 1];
        } else {
            origin = m_viewOrigin;
            m_475c = m_scroll.m_zoomLevels[m_scroll.m_zoomIndex + 1];
            visible = m_viewSize.Unk005fc190(SBGeoVector2D(0, -80));
            origin.FUN_005fc1e0(visible.FUN_005fc5d0(2 * m_475c));
            const float currentScale = m_scroll.m_zoomLevels[m_scroll.m_zoomIndex];
            m_475c = currentScale;
            origin.FUN_005fc250(visible.FUN_005fc5d0(2 * currentScale));
            origin.FUN_005fc1e0(shift);
            m_scroll.m_128 = shift;
            m_scroll.m_130.Set(0.f, 0.f);
            if (origin.GetX() < 0.f) {
                m_scroll.m_130.m_x = origin.GetX();
                origin.m_x = 0.f;
            }
            if (origin.Unk005fc190(visible.FUN_005fc5d0(m_475c)).GetX() >= m_mapSize.GetX()) {
                m_scroll.m_130.m_x = origin.Unk005fc190(visible.FUN_005fc5d0(m_475c)).GetX() - m_mapSize.GetX();
                origin.m_x = m_mapSize.GetX() - visible.FUN_005fc5d0(m_475c).GetX();
            }
            if (origin.m_y < 0) {
                m_scroll.m_130.m_y = origin.m_y;
                origin.m_y = 0;
            }
            if (origin.GetY() + visible.FUN_005fc5d0(m_475c).GetY() >= m_mapSize.GetY()) {
                m_scroll.m_130.m_y = origin.GetY() + visible.FUN_005fc5d0(m_475c).GetY() - m_mapSize.GetY();
                origin.m_y = m_mapSize.GetY() - visible.FUN_005fc5d0(m_475c).GetY();
            }
            origin.m_x = (float)floor(origin.m_x);
            origin.m_y = (float)floor(origin.m_y);
            FUN_004db7f0(origin);
            if (engine[0x6c]) {
                FUN_004dee70((float *)&position);
                FUN_004debf0(position);
            }
        }
        if (m_scroll.m_10 == 1) {
            m_scroll.m_zoomSurfaces[0] = m_draw->Unk005e4ed0(m_viewSize.GetX(), m_viewSize.GetY(), 0, false);
            FUN_004c9b30(m_scroll.m_zoomSurfaces[0]);
            PerformRefreshAllElements(m_scroll.m_zoomSurfaces[0]);
            m_475c = m_scroll.m_zoomLevels[m_scroll.m_zoomIndex - 1];
            visible = m_viewSize.Unk005fc190(SBGeoVector2D(0, -80));
            FUN_004db7f0(m_viewOrigin.Unk005fc190(visible.FUN_005fc5d0(2 * m_475c)));
            m_475c = m_scroll.m_zoomLevels[m_scroll.m_zoomIndex];
            SBGeoPoint2D adjusted;
            adjusted = m_viewOrigin.FUN_005fc200(visible.FUN_005fc5d0(2 * m_475c));
            adjusted.FUN_005fc250(shift.FUN_005fc5d0(2));
            FUN_004db7f0(adjusted);
            m_scroll.m_128 = shift.FUN_005fc5d0(2);
            m_scroll.m_zoomSurfaces[1] = m_viewSurface;
            if (engine[0x6c]) {
                FUN_004dee70((float *)&position);
                FUN_004debf0(position);
            }
            FUN_004c9b30(m_viewSurface);
            m_0068->RHUnk005460c0(RHUnk5490f0(7));
        } else {
            m_scroll.m_zoomSurfaces[0] = m_viewSurface;
            m_scroll.m_zoomSurfaces[1] = m_draw->Unk005e4ed0(m_viewSize.GetX(), m_viewSize.GetY(), 0, false);
            FUN_004c9b30(m_scroll.m_zoomSurfaces[0]);
            m_draw->FUN_005e6440(m_scroll.m_zoomSurfaces[0], 0, m_scroll.m_zoomSurfaces[1], 0, 0);
            PerformRefreshAllElements(m_scroll.m_zoomSurfaces[0]);
            m_0068->RHUnk005460c0(RHUnk5490f0(8));
        }
        *(unsigned short *)(engine + 0x4794) = 0;
        *(unsigned short *)(engine + 0x4796) = 8;
        *(char *)(engine + 0x4768) = 1;
    case 4:
        if (!(m_scroll.m_11 == 1 ? FUN_004cf610() : FUN_004cfce0()))
        {
            unsigned first = FUN_004c7cd0();
            unsigned second = FUN_004c7cf0();
            *(char *)(engine + 0x48c0) = 1;
            *(char *)(engine + 0x4768) = 0;
            if (*(char *)(engine + 0x4790) == 1)
            {
                m_0068->RHUnk005460c0(RHUnk5490f0(9, (first << 16) | second));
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
                m_0068->RHUnk005460c0(RHUnk5490f0(10, (first << 16) | second));
                m_draw->FUN_005e6440(m_scroll.m_zoomSurfaces[1], 0, 0, 0, 0);
                m_draw->FUN_005e5160(m_scroll.m_zoomSurfaces[1]);
                m_scroll.m_zoomSurfaces[1] = 0;
                m_scroll.m_11 = false;
                m_48d0 = false;
            }
            PerformRefreshAllElements(0);
            *(SBGeoPoint2D *)(engine + 0x4740) = m_viewOrigin;
            *(float *)(engine + 0x4760) = *(float *)(engine + 0x475c);
        }
        else
            FUN_004db8c0(4);
        break;
    case 1:
        m_draw->FUN_005e6440(m_viewSurface, 0, 0, 0, 0);
        m_48d0 = true;
        m_lastViewOrigin = m_viewOrigin;
        m_4760 = m_475c;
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

// TEMPLATE: GAME 0x004e5270 FOLDED
// ??0RHElementListRoot@@QAE@ABV?$allocator@PAVRHElement@@@std@@@Z
RHElementListRoot::RHElementListRoot(const std::allocator<RHElement *> &allocator)
    : std::list<RHElement *>(allocator) {}

template<class T> RHEngineDrawListRoot<T>::RHEngineDrawListRoot(const std::allocator<T> &allocator)
    : std::list<T>(allocator) {}

// TEMPLATE: GAME 0x004e5270 FOLDED
// ??0?$RHEngineDrawListRoot@PAURHUnk004e4660Entry@@@@QAE@ABV?$allocator@PAURHUnk004e4660Entry@@@std@@@Z
template class RHEngineDrawListRoot<RHUnk004e4660Entry *>;
// TEMPLATE: GAME 0x004e5270 FOLDED
// ??0?$RHEngineDrawListRoot@PAURHEngineDrawEntry@@@@QAE@ABV?$allocator@PAURHEngineDrawEntry@@@std@@@Z
template class RHEngineDrawListRoot<RHEngineDrawEntry *>;
// TEMPLATE: GAME 0x004e5270 FOLDED
// ??0?$RHEngineDrawListRoot@PAURHUnk004e48b0Entry@@@@QAE@ABV?$allocator@PAURHUnk004e48b0Entry@@@std@@@Z
template class RHEngineDrawListRoot<RHUnk004e48b0Entry *>;
// TEMPLATE: GAME 0x004e5270 FOLDED
// ??0?$RHEngineDrawListRoot@PAVRHUnk004e49f0Entry@@@@QAE@ABV?$allocator@PAVRHUnk004e49f0Entry@@@std@@@Z
template class RHEngineDrawListRoot<RHUnk004e49f0Entry *>;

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

class RHSectorBuilding;
// TEMPLATE: GAME 0x005c8e40 FOLDED
// ?GoTo@?$SBList@PAVRHSectorBuilding@@@@QAEXH@Z
template class SBList<RHSectorBuilding *>;

// TEMPLATE: GAME 0x005c8e40 FOLDED
// ?GoTo@?$SBList@PAVRHElementActorHuman@@@@QAEXH@Z

// TEMPLATE: GAME 0x005c8e40 FOLDED
// ?GoTo@?$SBList@PAVRHElementActorSoldier@@@@QAEXH@Z

// TEMPLATE: GAME 0x005c8e40 FOLDED
// ?GoTo@?$SBList@PAVRHUnk005594f0@@@@QAEXH@Z

// TEMPLATE: GAME 0x005c8e40 FOLDED
// ?GoTo@?$SBList@TRHPathLinkReference@@@@QAEXH@Z

// TEMPLATE: GAME 0x005c8e40 FOLDED
// ?GoTo@?$SBList@TRHPathConfigurationReference@@@@QAEXH@Z

void EmitSBListGoTo(SBList<RHElementActorHuman *> &humans, SBList<RHElementActorSoldier *> &soldiers,
    SBList<RHUnk005594f0 *> &nodes, SBList<RHPathLinkReference> &links,
    SBList<RHPathConfigurationReference> &configurations, int wanted)
{
    void (SBList<RHElementActorHuman *>::*humanGoTo)(int) = &SBList<RHElementActorHuman *>::GoTo;
    void (SBList<RHElementActorSoldier *>::*soldierGoTo)(int) = &SBList<RHElementActorSoldier *>::GoTo;
    void (SBList<RHUnk005594f0 *>::*nodeGoTo)(int) = &SBList<RHUnk005594f0 *>::GoTo;
    void (SBList<RHPathLinkReference>::*linkGoTo)(int) = &SBList<RHPathLinkReference>::GoTo;
    void (SBList<RHPathConfigurationReference>::*configurationGoTo)(int) = &SBList<RHPathConfigurationReference>::GoTo;
    (humans.*humanGoTo)(wanted);
    (soldiers.*soldierGoTo)(wanted);
    (nodes.*nodeGoTo)(wanted);
    (links.*linkGoTo)(wanted);
    (configurations.*configurationGoTo)(wanted);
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
// TEMPLATE: GAME 0x005c8e40 FOLDED
// ?GoTo@?$SBList@PAVRHUnk0051f0f0@@@@QAEXH@Z

void EmitSBListGoTo(SBList<RHUnk0051f0f0 *> &list, int wanted)
{
    void (SBList<RHUnk0051f0f0 *>::*goTo)(int) = &SBList<RHUnk0051f0f0 *>::GoTo;
    (list.*goTo)(wanted);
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

DECOMP_SIZE_ASSERT(RHSpriteListRoot, 0x0c)
DECOMP_SIZE_ASSERT(RHUnk00564020, 0x18)
DECOMP_SIZE_ASSERT(SBResourceScalarVector, 0x10)
DECOMP_SIZE_ASSERT(SBResourceScalarArray, 0x20)
DECOMP_SIZE_ASSERT(SBResourceSurfaceArray, 0x20)
DECOMP_SIZE_ASSERT(RHPatchGateVector, 0x10)
DECOMP_SIZE_ASSERT(RHPatchGateArray, 0x20)
DECOMP_STATIC_ASSERT(offsetof(RHPatchGateArray, m_changed) == 0x14)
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
// ??0RHSectorActorListRoot@@QAE@ABV?$allocator@PAVRHElementActor@@@std@@@Z

// TEMPLATE: GAME 0x004e5270 FOLDED
// ??0?$list@PAVRHElementActor@@V?$allocator@PAVRHElementActor@@@std@@@std@@QAE@ABV?$allocator@PAVRHElementActor@@@1@@Z

// TEMPLATE: GAME 0x004e5270 FOLDED
// ??0?$list@PAVRHUnk00520ae0@@V?$allocator@PAVRHUnk00520ae0@@@std@@@std@@QAE@ABV?$allocator@PAVRHUnk00520ae0@@@1@@Z

// TEMPLATE: GAME 0x004e5270 FOLDED
// ??0?$list@PAVRHMobileUnk0051fd10@@V?$allocator@PAVRHMobileUnk0051fd10@@@std@@@std@@QAE@ABV?$allocator@PAVRHMobileUnk0051fd10@@@1@@Z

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

// TEMPLATE: GAME 0x0046eb80 FOLDED
// ?Begin@RHSpriteListRoot@@QAE?AURHSpriteListIterator@@XZ
RHSpriteListIterator RHSpriteListRoot::Begin()
{
    return RHSpriteListIterator(head->next);
}

// TEMPLATE: GAME 0x0044e8b0 FOLDED
// ?Erase@RHSpriteListRoot@@QAE?AURHSpriteListIterator@@U2@0@Z
RHSpriteListIterator RHSpriteListRoot::Erase(RHSpriteListIterator first, RHSpriteListIterator last)
{
    RHSpriteListNode *current = first.node;
    while (current != last.node)
    {
        RHSpriteListNode *node = current;
        current = current->next;
        node->previous->next = node->next;
        node->next->previous = node->previous;
        operator delete(node);
        --count;
    }
    return RHSpriteListIterator(current);
}

// TEMPLATE: GAME 0x0059f720 FOLDED
// ?_Buynode@?$list@PAVRHMask@@V?$allocator@PAVRHMask@@@std@@@std@@IAEPAU_Node@12@PAU312@0@Z

// TEMPLATE: GAME 0x0059f720 FOLDED
// ?_Buynode@?$list@PAVRHUnk005a3450@@V?$allocator@PAVRHUnk005a3450@@@std@@@std@@IAEPAU_Node@12@PAU312@0@Z

// TEMPLATE: GAME 0x0059f720 FOLDED
// ?_Buynode@?$list@PAVRHUnk0057d3f0@@V?$allocator@PAVRHUnk0057d3f0@@@std@@@std@@IAEPAU_Node@12@PAU312@0@Z

// TEMPLATE: GAME 0x0059fb00 FOLDED
// ?_Construct@std@@YAXPAPAVRHUnk0057d3f0@@ABQAV2@@Z

// FUNCTION: GAME 0x0054eab0
RHPatch::RHPatch() : m_f4(std::allocator<void *>()), m_118(std::allocator<void *>()), m_158(std::allocator<RHUnk0051aa00 *>())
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
// ??0RHPatchGateVector@@QAE@ABV?$allocator@PAVRHUnk0051aa00@@@std@@@Z
RHPatchGateVector::RHPatchGateVector(const std::allocator<RHUnk0051aa00 *> &allocator)
    : std::vector<RHUnk0051aa00 *>(allocator)
{
}

// TEMPLATE: GAME 0x0059fba0 FOLDED
// ??0SBResourceScalarVector@@QAE@ABV?$allocator@K@std@@@Z
SBResourceScalarVector::SBResourceScalarVector(const std::allocator<unsigned long> &allocator) throw()
    : std::vector<unsigned long>(allocator)
{
}
// STUB: GAME 0x0054eea0
int RHPatch::FUN_0054eea0(SBFile &file, RHFastFindGrid *grid)
{
    int start = ((ToolboxPositionFile *)&file)->FUN_005f5440();
    m_18 = new RHElementFX(1);
    m_18->m_ac = this;
    m_18->InitializeFromProtoStream(file);
    file.Access(&m_2, 1);
    m_3 = 1;
    file.Access(&m_10, 4);
    if (m_10 != 0)
    {
        m_d = 1;
        file.Access(&m_16, 2);
        file.Access(&m_14, 2);
        m_10 = (m_10 - 1) >> 1;
    }
    else
    {
        m_d = 0;
    }
    file.Access(&m_8, 1);
    file.Access(&m_9, 1);
    file.Access(&m_a, 1);
    RHElementFX *element = m_18;
    if (m_8)
    {
        element->m_50->FUN_005b76e0(0x94, 0);
        element = m_18;
        ((RHUnk005bd5b0 *)element->m_50)->Unk(false);
    }
    else
    {
        element->m_12 = 0;
    }
    short x;
    short y;
    file.Access(&x, 2);
    file.Access(&y, 2);
    m_140.Set(x, y);
    file.Access(&m_13e, 2);
    file.Access(&m_13c, 2);
    file.Access(&m_1, 1);
    m_1 = !m_1;
    file.Access(&m_7, 1);
    if (m_7 != 0)
        m_18->InitializeBackgroundRestoration();

    unsigned short count;
    unsigned short layer;
    unsigned short index;
    RHMask *mask;

    unsigned i = 0;
    file.Access(&count, 2);
    for (; static_cast<unsigned short>(i) < count; ++i)
    {
        RHUnk004b1520List *list = (RHUnk004b1520List *)&m_1c;
        file.Access(&layer, 2);
        file.Access(&index, 2);
        RHMask *const *masks = grid->m_layerRecords[layer].m_masks.begin();
        mask = masks[index];
        mask->m_00 = true;
        list->FUN_00424410(list->end(), reinterpret_cast<void *const &>(mask));
        list->m_10 = 1;
    }

    file.Access(&count, 2);
    for (i = 0; static_cast<unsigned short>(i) < count; ++i)
    {
        file.Access(&index, 2);
        RHUnk005a3450 *obstacle = grid->m_layerRecords.First()->m_obstacles[index];
        obstacle->m_enabled = true;
        m_64.InsertLast(obstacle);
    }

    void *closedPolygon;
    RHUnk0057d3f0 *closed = new RHUnk0057d3f0;
    closed->m_30 = 0x44;
    closed->Unk0057cd60(file, false);
    if (closed->Unk0060ce80() > 0)
    {
        m_150 = closed;
        closed->m_34 = 1;
        closed->m_58 = this;
        closedPolygon = closed;
        RHUnk004b1520List *list = (RHUnk004b1520List *)&m_ac;
        list->FUN_00424410(list->end(), closedPolygon);
        list->m_10 = 1;
    }
    else
    {
        m_150 = 0;
        delete closed;
    }

    RHUnk0057d3f0 *closedAux = new RHUnk0057d3f0;
    closedAux->m_30 = 0x42;
    closedAux->Unk0057cd60(file, false);
    if (closedAux->Unk0060ce80() > 0)
    {
        closedAux->m_34 = 1;
        closedAux->m_58 = this;
        closedPolygon = closedAux;
        RHUnk004b1520List *list = (RHUnk004b1520List *)&m_ac;
        list->FUN_00424410(list->end(), closedPolygon);
        list->m_10 = 1;
    }
    else
    {
        delete closedAux;
    }

    file.Access(&count, 2);
    for (i = 0; static_cast<unsigned short>(i) < count; ++i)
    {
        RHUnk004b1520List *list = (RHUnk004b1520List *)&m_40;
        file.Access(&layer, 2);
        file.Access(&index, 2);
        RHMask *const *masks = grid->m_layerRecords[layer].m_masks.begin();
        mask = masks[index];
        mask->m_00 = false;
        list->FUN_00424410(list->end(), reinterpret_cast<void *const &>(mask));
        list->m_10 = 1;
    }

    file.Access(&count, 2);
    for (i = 0; static_cast<unsigned short>(i) < count; ++i)
    {
        file.Access(&index, 2);
        RHUnk005a3450 *obstacle = grid->m_layerRecords.First()->m_obstacles[index];
        obstacle->m_enabled = false;
        m_88.InsertLastWithNodeAllocator(obstacle);
    }

    RHUnk0057d3f0 *opened = new RHUnk0057d3f0;
    opened->m_30 = 0x44;
    opened->Unk0057cd60(file, false);
    if (opened->Unk0060ce80() > 0)
    {
        m_154 = opened;
        opened->m_34 = 0;
        opened->m_58 = this;
        RHUnk0057d3f0 *value = opened;
        m_d0.InsertLastWithNodeAllocator(value);
    }
    else
    {
        m_154 = 0;
        delete opened;
    }

    RHUnk0057d3f0 *openedAux = new RHUnk0057d3f0;
    openedAux->m_30 = 0x42;
    openedAux->Unk0057cd60(file, false);
    if (openedAux->Unk0060ce80() > 0)
    {
        openedAux->m_34 = 0;
        openedAux->m_58 = this;
        RHUnk0057d3f0 *value = openedAux;
        m_d0.InsertLastWithConstruct(value);
    }
    else
    {
        delete openedAux;
    }

    m_148 = new RHUnk0057d3f0;
    m_148->m_30 = 0x184;
    m_148->Unk0057cd60(file, false);
    if (m_148->Unk0060ce80() > 0)
    {
        m_148->m_34 = 1;
        m_148->m_58 = this;
    }
    else
    {
        delete m_148;
        m_148 = 0;
    }

    m_14c = new RHUnk0057d3f0;
    m_14c->m_30 = 0x84;
    m_14c->Unk0057cd60(file, false);
    if (m_14c->Unk0060ce80() > 0)
    {
        m_14c->m_34 = 1;
        m_14c->m_58 = this;
    }
    else
    {
        delete m_14c;
        m_14c = 0;
    }

    file.Access(&m_4, 1);
    file.Access(&m_5, 1);
    RHFastFindPointerArray *gates = &g_unk0x6c0a9c->m_gates;
    unsigned short gateIndex;
    file.Access(&count, 2);
    for (i = 0; static_cast<unsigned short>(i) < count; ++i)
    {
        file.Access(&gateIndex, 2);
        RHUnk0051aa00 *gate = static_cast<RHUnk0051aa00 *>((*gates)[gateIndex]);
        if (m_4 != 0)
        {
            gate->m_patch = this;
        }
        else
        {
            m_158.m_values.push_back(gate);
            m_158.m_changed = 1;
        }
    }
    file.Access(&m_13c, 2);
    return ((ToolboxPositionFile *)&file)->FUN_005f5440() - start;
}
void RHEngineGridCalls::FUN_004efd10(void *value, unsigned short layer, bool mode)
{
    ((RHFastFindGrid *)this)->FUN_004efd10((RHPatch *)value, layer, mode);
}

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
