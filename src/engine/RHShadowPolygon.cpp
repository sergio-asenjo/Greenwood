#include "SBNullstr.h"
#include "RHShadowPolygon.h"
#include "RHPlaneCalls.h"

#include <math.h>
#include <stddef.h>

DECOMP_SIZE_ASSERT(RHUnk005c9010Node, 0x0c)
DECOMP_STATIC_ASSERT(offsetof(RHUnk005c9010Node, m_iterator) == 0x08)
DECOMP_SIZE_ASSERT(RHShadowEvent, 0x14)
DECOMP_STATIC_ASSERT(offsetof(RHShadowEvent, m_limit) == 0x00)
DECOMP_SIZE_ASSERT(RHUnk005c9010Iterator, 0x04)
DECOMP_SIZE_ASSERT(RHUnk0058e7f0List, 0x0c)
DECOMP_SIZE_ASSERT(RHShadowAreaNodeList, 0x0c)
DECOMP_SIZE_ASSERT(RHShadowEraseNodeList, 0x0c)
DECOMP_SIZE_ASSERT(RHShadowPolygonList, 0x18)
DECOMP_SIZE_ASSERT(RHShadowPolygonEraseList, 0x18)
DECOMP_SIZE_ASSERT(RHShadowPolygonFindList, 0x24)
DECOMP_SIZE_ASSERT(SBDrawViewport, 0x18)
DECOMP_SIZE_ASSERT(RHShadowRawPair18, 0x18)
DECOMP_SIZE_ASSERT(RHShadowPointListBase, 0x0c)
DECOMP_SIZE_ASSERT(RHUnk0060bd40, 0x30)
DECOMP_SIZE_ASSERT(RHUnk00597a70, 0xa8)
DECOMP_SIZE_ASSERT(RHShadowPolygonEraseFindList, 0x24)
DECOMP_SIZE_ASSERT(RHShadowProjectionList, 0x24)
DECOMP_SIZE_ASSERT(RHShadowPointIterator, 0x04)
DECOMP_STATIC_ASSERT(offsetof(RHUnk005c9010Node, m_projection) == 0x08)
DECOMP_STATIC_ASSERT(offsetof(RHShadowProjection, m_index) == 0x14)
DECOMP_SIZE_ASSERT(RHUnk005977e0, 0x58)
DECOMP_SIZE_ASSERT(RHShadowPointNode, 0x14)
DECOMP_SIZE_ASSERT(RHShadowPointNodeList, 0x0c)
DECOMP_SIZE_ASSERT(RHShadowProjection, 0x2c)
DECOMP_STATIC_ASSERT(offsetof(RHShadowPointNode, m_data) == 0x08)
DECOMP_STATIC_ASSERT(offsetof(RHShadowProjection, m_current) == 0x0c)
DECOMP_STATIC_ASSERT(offsetof(RHShadowProjection, m_dirty) == 0x10)
DECOMP_STATIC_ASSERT(offsetof(RHShadowProjection, m_20) == 0x20)
DECOMP_STATIC_ASSERT(offsetof(RHUnk005977e0, m_10) == 0x10)
DECOMP_STATIC_ASSERT(offsetof(RHUnk005977e0, m_34) == 0x34)
DECOMP_SIZE_ASSERT(RHShadowPolygonActorPosition, 0x1c)
DECOMP_SIZE_ASSERT(RHUnk004a96a0, 0x54)
DECOMP_SIZE_ASSERT(SBGeoPoint2D, 0x08)
DECOMP_SIZE_ASSERT(RHUnk005fc3b0, 0x08)
DECOMP_SIZE_ASSERT(SBGeoBoundingBox2D, 0x14)
DECOMP_SIZE_ASSERT(RHUnk00613e90, 0x0c)
DECOMP_SIZE_ASSERT(RHShadowUnk0060c260, 0x30)
DECOMP_SIZE_ASSERT(RHMapBox, 0x14)
DECOMP_SIZE_ASSERT(RHShadowPolygon, 0x21c)
DECOMP_SIZE_ASSERT(std::vector<RHElement *>, 0x10)
DECOMP_SIZE_ASSERT(RHEngine, 0x4d9c)
DECOMP_STATIC_ASSERT(offsetof(RHEngine, m_elements) == 0x48d8)
DECOMP_STATIC_ASSERT(offsetof(RHEngine, m_475c) == 0x475c)
DECOMP_STATIC_ASSERT(offsetof(RHEngine, m_48c4) == 0x48c4)
DECOMP_STATIC_ASSERT(offsetof(RHEngine, m_pcs) == 0x4938)
DECOMP_STATIC_ASSERT(offsetof(RHShadowPolygon, m_8) == 0x08)
DECOMP_STATIC_ASSERT(offsetof(RHShadowPolygon, m_2c) == 0x2c)
DECOMP_STATIC_ASSERT(offsetof(RHShadowPolygon, m_50) == 0x50)
DECOMP_STATIC_ASSERT(offsetof(RHShadowPolygon, m_64) == 0x64)
DECOMP_STATIC_ASSERT(offsetof(RHShadowPolygon, m_78) == 0x78)
DECOMP_STATIC_ASSERT(offsetof(RHShadowPolygon, m_98) == 0x98)
DECOMP_STATIC_ASSERT(offsetof(RHShadowPolygon, m_b0) == 0xb0)
DECOMP_STATIC_ASSERT(offsetof(RHShadowPolygon, m_c8) == 0xc8)
DECOMP_STATIC_ASSERT(offsetof(RHShadowPolygon, m_d0) == 0xd0)
DECOMP_STATIC_ASSERT(offsetof(RHShadowPolygon, m_d8) == 0xd8)
DECOMP_STATIC_ASSERT(offsetof(RHShadowPolygon, m_108) == 0x108)
DECOMP_STATIC_ASSERT(offsetof(RHShadowPolygon, m_11c) == 0x11c)
DECOMP_STATIC_ASSERT(offsetof(RHShadowPolygon, m_134) == 0x134)
DECOMP_STATIC_ASSERT(offsetof(RHShadowPolygon, m_158) == 0x158)
DECOMP_STATIC_ASSERT(offsetof(RHShadowPolygon, m_190) == 0x190)
DECOMP_STATIC_ASSERT(offsetof(RHShadowPolygon, m_194) == 0x194)
DECOMP_STATIC_ASSERT(offsetof(RHShadowPolygon, m_198) == 0x198)
DECOMP_STATIC_ASSERT(offsetof(RHShadowPolygon, m_1bc) == 0x1bc)
DECOMP_STATIC_ASSERT(offsetof(RHShadowPolygon, m_1e0) == 0x1e0)
DECOMP_STATIC_ASSERT(offsetof(RHShadowRawPair18, m_14) == 0x14)
DECOMP_STATIC_ASSERT(offsetof(RHShadowPolygon, m_184) == 0x184)
DECOMP_STATIC_ASSERT(offsetof(RHShadowPolygon, m_188) == 0x188)
DECOMP_STATIC_ASSERT(offsetof(RHShadowPolygon, m_18c) == 0x18c)
DECOMP_STATIC_ASSERT(offsetof(RHShadowPolygon, m_18e) == 0x18e)
DECOMP_STATIC_ASSERT(offsetof(RHShadowPolygon, m_218) == 0x218)
DECOMP_STATIC_ASSERT(offsetof(RHShadowPolygon, m_219) == 0x219)

// FUNCTION: GAME 0x0058c360
RHShadowPolygon::~RHShadowPolygon()
{
    FUN_005973f0();
    delete (char *)m_50;
    delete m_194;
    delete m_190;
}

void EmitRHShadowPolygonLifetime(RHShadowPolygon *polygon)
{
    polygon->~RHShadowPolygon();
}

// TEMPLATE: GAME 0x0044e7d0 FOLDED
// ??1RHShadowVectorStdList@@QAE@XZ
RHShadowVectorStdList::~RHShadowVectorStdList()
{
    RHUnk005c9010Node *last = (RHUnk005c9010Node *)m_head;
    RHUnk005c9010Node *current = last->m_next;
    while (current != last)
    {
        RHUnk005c9010Node *node = current;
        current = current->m_next;
        node->m_prev->m_next = node->m_next;
        node->m_next->m_prev = node->m_prev;
        ((SBGeoPoint2D *)((char *)node + 8))->~SBGeoPoint2D();
        operator delete(node);
        --m_count;
    }
    operator delete(m_head);
    m_head = 0;
    m_count = 0;
}

// TEMPLATE: GAME 0x0044e850 FOLDED
// ?FUN_0044e850@RHShadowPointListBase@@QAE?AURHScriptIter@@U2@0@Z
RHScriptIter RHShadowPointListBase::FUN_0044e850(RHScriptIter first, RHScriptIter last)
{
    RHUnk005c9010Node *current = (RHUnk005c9010Node *)first.node;
    RHUnk005c9010Node *end = (RHUnk005c9010Node *)last.node;
    while (current != end)
    {
        RHUnk005c9010Node *node = current;
        current = current->m_next;
        node->m_prev->m_next = node->m_next;
        node->m_next->m_prev = node->m_prev;
        ((SBGeoPoint2D *)((char *)node + 8))->~SBGeoPoint2D();
        operator delete(node);
        --m_count;
    }
    return RHScriptIter((RHScriptNode *)current);
}

// TEMPLATE: GAME 0x0044e900 FOLDED
// ?FUN_0044e900@RHShadowPointListBase@@QAE?AURHScriptIter@@U2@@Z
RHScriptIter RHShadowPointListBase::FUN_0044e900(RHScriptIter position)
{
    RHUnk005c9010Node *node = (RHUnk005c9010Node *)(position++).node;
    node->m_prev->m_next = node->m_next;
    node->m_next->m_prev = node->m_prev;
    ((SBGeoPoint2D *)((char *)node + 8))->~SBGeoPoint2D();
    operator delete(node);
    --m_count;
    return position;
}

// TEMPLATE: GAME 0x0044e9b0
// ?clear@?$list@VSBGeoPoint2D@@V?$allocator@VSBGeoPoint2D@@@std@@@std@@QAEXXZ

void EmitShadowPointListOperations(RHShadowPointListBase &list, RHScriptIter position)
{
    list.FUN_0044e900(position);
}

inline void RHShadowDestroyCachedList(RHUnk0058e7f0List &list)
{
    RHUnk005c9010Node *last = list.m_head;
    RHUnk005c9010Node *current = last->m_next;
    while (current != last)
    {
        RHUnk005c9010Node *node = current;
        current = current->m_next;
        node->m_prev->m_next = node->m_next;
        node->m_next->m_prev = node->m_prev;
        operator delete(node);
        --list.m_count;
    }
    {
        typedef RHProfilePointerList::iterator Native;
        typedef Native (Native::*Increment)(int);
        typedef RHSectorActorIter (RHSectorActorIter::*Forward)(int);
        Increment increment = &Native::operator++;
        RHUnk005c9010Node *end = list.m_head;
        RHUnk005c9010Node *cursor = end->m_next;
        while (cursor != end)
        {
            RHUnk005c9010Node *value = cursor;
            cursor = cursor->m_next;
            RHSectorActorIter position((RHSectorActorNode *)value);
            RHUnk005c9010Node *node = (RHUnk005c9010Node *)(position.*(Forward)increment)(0).m_p;
            node->m_prev->m_next = node->m_next;
            node->m_next->m_prev = node->m_prev;
            operator delete(node);
            --list.m_count;
        }
    }
    operator delete(list.m_head);
    list.m_head = 0;
    list.m_count = 0;
}

// FUNCTION: GAME 0x004c9d20
void RHEngine::FUN_004c9d20(void *box)
{
    unsigned short count = (unsigned short)m_elements.size();
    for (unsigned short index = 0; index < count; ++index)
    {
        RHUnk004a96a0 *actor = (RHUnk004a96a0 *)m_elements[index];
        if (actor->m_10 == 0x1001 && actor->m_50->m_18 == 0.0f)
            actor->FUN_004a96a0(m_48c4, m_475c, box, false);
    }
}

// TEMPLATE: GAME 0x00564020 FOLDED
// ??1RHUnk00564020@@QAE@XZ
RHUnk00564020::~RHUnk00564020()
{
    RHShadowDestroyCachedList(*(RHUnk0058e7f0List *)this);
}

RHSpriteListIterator RHShadowEdgeList::InsertBefore(RHSpriteListIterator position, const RHShadowEdge &edge)
{
    RHSpriteListNode *next = position.node;
    RHSpriteListNode *previous = next->previous;
    RHSpriteListNode *node = new RHSpriteListNode;
    node->next = next ? next : node;
    node->previous = previous ? previous : node;
    next->previous = node;
    node->previous->next = node;
    new (&node->edge) RHShadowEdge(edge);
    ++count;
    return RHSpriteListIterator(node);
}

// FUNCTION: GAME 0x0058c590
void RHShadowPolygon::FUN_0058c590(bool flag, unsigned short width, unsigned short height)
{
    ((RHMobileUnk00607da0 *)&m_64)->FUN_00607da0(*(RHMobileUnk00607da0 *)((char *)g_unk0x6c0a9c + 0x3e84));
    m_4c = *(undefined4 *)((char *)g_pEngine + 0x48c4);
    FUN_0058c6f0(flag);
    FUN_0058c630(width, height);
    m_c2 = 0xff;
    m_c4 = 0xff;
    m_c6 = 0xff;
    int value = *(int *)((char *)g_pEngine + 0x4ad0);
    m_60 = value == 4 || value == 2;
    if (m_60)
        m_c0 = 0x78;
    else
        m_c0 = 0xc0;
}

// FUNCTION: GAME 0x0058c630
void RHShadowPolygon::FUN_0058c630(unsigned short width, unsigned short height)
{
    if (m_50)
        operator delete((void *)m_50);
    m_50 = (int)operator new(width * height);
    m_54 = width;
    FUN_0058fe30((const SBGeoBoundingBox2D &)RHMapBox(0.0f, 0.0f, (float)(width - 1), (float)(height - 1)));
}

// FUNCTION: GAME 0x0058c6f0
void RHShadowPolygon::FUN_0058c6f0(bool doubled)
{
    if (doubled == true)
    {
        if (m_4->m_depth == 0xf)
        {
            m_20c = &RHShadowPolygon::FUN_0058cd00;
            m_210 = &RHShadowPolygon::FUN_0058d450;
            m_214 = &RHShadowPolygon::FUN_0058d7e0;
        }
        else
        {
            m_20c = &RHShadowPolygon::FUN_0058c960;
            m_210 = &RHShadowPolygon::FUN_0058d0a0;
            m_214 = &RHShadowPolygon::FUN_0058d630;
        }
    }
    else if (m_4->m_depth == 0xf)
    {
        m_20c = &RHShadowPolygon::FUN_0058cb40;
        m_210 = &RHShadowPolygon::FUN_0058d290;
        m_214 = &RHShadowPolygon::FUN_0058d7e0;
    }
    else
    {
        m_20c = &RHShadowPolygon::FUN_0058c7a0;
        m_210 = &RHShadowPolygon::FUN_0058cee0;
        m_214 = &RHShadowPolygon::FUN_0058d630;
    }
}

// FUNCTION: GAME 0x0058c7a0
void RHShadowPolygon::FUN_0058c7a0(unsigned short color, int x, int y1, int y2, int intensity, int intensityDelta)
{
    if (y2 <= y1)
        return;
    unsigned short *pDest = (unsigned short *)(m_20 + (m_24 * y1 + x) * 2);

    char *pMask = (char *)((m_4->FUN_005e56c0(m_28) & 0xffff) * y1 + m_50 + x);
    unsigned short *pSrc = (unsigned short *)(m_44 + ((m_94 + y1) * m_48 + m_90 + x) * 2);
    unsigned int dRed = m_c2 * intensityDelta;
    unsigned int dGreen = m_c4 * intensityDelta;
    unsigned int dBlue = m_c6 * intensityDelta;
    unsigned int red = m_c2 * intensity;
    unsigned int green = m_c4 * intensity;
    unsigned int blue = m_c6 * intensity;
    unsigned int weight = 0x1000000 - intensity;
    for (int y = y1; y <= y2; ++y)
    {
        if (*pMask < (char)color)
        {
            unsigned short pixel = *pSrc;
            *pDest = (unsigned short)(((((pixel >> 5) & 0x3f) * weight >> 0xe) + (green >> 0x10)) >> 5 & 0x7c0
                | ((((pixel & 0x1f) * weight >> 0xd) + (blue >> 0x10)) >> 0xb & 0x1f)
                | ((((pixel >> 0xb) * weight >> 0xd) + (red >> 0x10)) & 0xf800));
        }
        pMask += m_54;
        pSrc += m_48;
        pDest += m_24;
        weight -= intensityDelta;
        red += dRed;
        green += dGreen;
        blue += dBlue;
    }
}

// FUNCTION: GAME 0x0058c960
void RHShadowPolygon::FUN_0058c960(unsigned short color, int x, int y1, int y2, int intensity, int intensityDelta)
{
    if ((x ^ y1) & 1)
    {
        ++y1;
        intensity += intensityDelta;
    }
    if (y2 <= y1)
        return;
    unsigned short *pDest = (unsigned short *)(m_20 + (m_24 * y1 + x) * 2);
    char *pMask = (char *)((m_4->FUN_005e56c0(m_28) & 0xffff) * y1 + m_50 + x);
    unsigned short *pSrc = (unsigned short *)(m_44 + ((m_94 + y1) * m_48 + m_90 + x) * 2);
    unsigned int dRed = m_c2 * intensityDelta << 1;
    unsigned int dGreen = m_c4 * intensityDelta << 1;
    unsigned int dBlue = m_c6 * intensityDelta << 1;
    unsigned int red = m_c2 * intensity;
    unsigned int green = m_c4 * intensity;
    unsigned int blue = m_c6 * intensity;
    unsigned int weight = 0x1000000 - intensity;
    intensityDelta <<= 1;
    for (int y = y1; y <= y2; y += 2)
    {
        if (*pMask < (char)color)
        {
            unsigned short pixel = *pSrc;
            *pDest = (unsigned short)(((((pixel >> 5) & 0x3f) * weight >> 0xe) + (green >> 0x10)) >> 5 & 0x7c0
                | ((((pixel & 0x1f) * weight >> 0xd) + (blue >> 0x10)) >> 0xb & 0x1f)
                | ((((pixel >> 0xb) * weight >> 0xd) + (red >> 0x10)) & 0xf800));
        }
        pSrc += m_48 * 2;
        pDest += m_24 * 2;
        pMask += m_54 * 2;
        weight -= intensityDelta;
        red += dRed;
        green += dGreen;
        blue += dBlue;
    }
}

// FUNCTION: GAME 0x0058cb40
void RHShadowPolygon::FUN_0058cb40(unsigned short color, int x, int y1, int y2, int intensity, int intensityDelta)
{
    if (y2 <= y1)
        return;
    unsigned short *pDest = (unsigned short *)(m_20 + (m_24 * y1 + x) * 2);

    char *pMask = (char *)((m_4->FUN_005e56c0(m_28) & 0xffff) * y1 + m_50 + x);
    unsigned short *pSrc = (unsigned short *)(m_44 + ((m_94 + y1) * m_48 + m_90 + x) * 2);
    unsigned int dRed = m_c2 * intensityDelta;
    unsigned int dGreen = m_c4 * intensityDelta;
    unsigned int dBlue = m_c6 * intensityDelta;
    unsigned int red = m_c2 * intensity;
    unsigned int green = m_c4 * intensity;
    unsigned int blue = m_c6 * intensity;
    unsigned int weight = 0x1000000 - intensity;
    for (int y = y1; y <= y2; ++y)
    {
        if (*pMask < (char)color)
        {
            unsigned short pixel = *pSrc;
            *pDest = (unsigned short)(((((pixel >> 5) & 0x1f) * weight >> 0xd) + (green >> 0x10)) >> 6 & 0x3e0
                | ((((pixel & 0x1f) * weight >> 0xd) + (blue >> 0x10)) >> 0xb & 0x1f)
                | ((((pixel >> 0xa) * weight >> 0xd) + (red >> 0x10)) >> 1 & 0x7c00));
        }
        pMask += m_54;
        pSrc += m_48;
        pDest += m_24;
        weight -= intensityDelta;
        red += dRed;
        green += dGreen;
        blue += dBlue;
    }
}

// FUNCTION: GAME 0x0058cd00
void RHShadowPolygon::FUN_0058cd00(unsigned short color, int x, int y1, int y2, int intensity, int intensityDelta)
{
    if ((x ^ y1) & 1)
    {
        ++y1;
        intensity += intensityDelta;
    }
    if (y2 <= y1)
        return;
    unsigned short *pDest = (unsigned short *)(m_20 + (m_24 * y1 + x) * 2);
    char *pMask = (char *)((m_4->FUN_005e56c0(m_28) & 0xffff) * y1 + m_50 + x);
    unsigned short *pSrc = (unsigned short *)(m_44 + ((m_94 + y1) * m_48 + m_90 + x) * 2);
    unsigned int dRed = m_c2 * intensityDelta << 1;
    unsigned int dGreen = m_c4 * intensityDelta << 1;
    unsigned int dBlue = m_c6 * intensityDelta << 1;
    unsigned int red = m_c2 * intensity;
    unsigned int green = m_c4 * intensity;
    unsigned int blue = m_c6 * intensity;
    unsigned int weight = 0x1000000 - intensity;
    intensityDelta <<= 1;
    for (int y = y1; y <= y2; y += 2)
    {
        if (*pMask < (char)color)
        {
            unsigned short pixel = *pSrc;
            *pDest = (unsigned short)(((((pixel >> 5) & 0x1f) * weight >> 0xd) + (green >> 0x10)) >> 6 & 0x3e0
                | ((((pixel & 0x1f) * weight >> 0xd) + (blue >> 0x10)) >> 0xb & 0x1f)
                | ((((pixel >> 0xa) * weight >> 0xd) + (red >> 0x10)) >> 1 & 0x7c00));
        }
        pSrc += m_48 * 2;
        pDest += m_24 * 2;
        pMask += m_54 * 2;
        weight -= intensityDelta;
        red += dRed;
        green += dGreen;
        blue += dBlue;
    }
}

// FUNCTION: GAME 0x0058cee0
void RHShadowPolygon::FUN_0058cee0(unsigned short color, int x, int y1, int y2, int intensity, int intensityDelta)
{
    if (y2 <= y1)
        return;
    unsigned short *pDest = (unsigned short *)(m_20 + (m_24 * y1 + x) * 4);
    char *pMask = (char *)(m_54 * y1 + m_50 + x);
    unsigned short *pSrc = (unsigned short *)(m_44 + ((m_94 + y1) * m_48 + m_90 + x) * 2);
    unsigned int dRed = m_c2 * intensityDelta;
    unsigned int dGreen = m_c4 * intensityDelta;
    unsigned int dBlue = m_c6 * intensityDelta;
    unsigned int red = m_c2 * intensity;
    unsigned int green = m_c4 * intensity;
    unsigned int blue = m_c6 * intensity;
    unsigned int weight = 0x1000000 - intensity;
    for (int y = y1; y <= y2; ++y)
    {
        if (*pMask < (char)color)
        {
            unsigned short pixel = *pSrc;
            unsigned int value = ((((((pixel & 0x1f) * weight >> 0xd) + (blue >> 0x10)) >> 6) & 0x3e0
                | ((((pixel >> 5) & 0x3f) * weight >> 0xe) + (green >> 0x10)) & 0xf800) >> 5)
                | ((((pixel >> 0xb) * weight >> 0xd) + (red >> 0x10)) & 0xf800);
            value |= value << 0x10;
            *(unsigned int *)pDest = value;
            *(unsigned int *)(pDest + m_24) = value;
        }
        pSrc += m_48;
        pDest += m_24 * 2;
        pMask += m_54;
        weight -= intensityDelta;
        red += dRed;
        green += dGreen;
        blue += dBlue;
    }
}

// FUNCTION: GAME 0x0058d0a0
void RHShadowPolygon::FUN_0058d0a0(unsigned short color, int x, int y1, int y2, int intensity, int intensityDelta)
{
    if ((x ^ y1) & 1)
    {
        ++y1;
        intensity += intensityDelta;
    }
    if (y2 <= y1)
        return;
    unsigned short *pDest = (unsigned short *)(m_20 + (m_24 * y1 + x) * 4);
    char *pMask = (char *)(m_54 * y1 + m_50 + x);
    unsigned short *pSrc = (unsigned short *)(m_44 + ((m_94 + y1) * m_48 + m_90 + x) * 2);
    unsigned int dRed = m_c2 * intensityDelta << 1;
    unsigned int dGreen = m_c4 * intensityDelta << 1;
    unsigned int dBlue = m_c6 * intensityDelta << 1;
    unsigned int red = m_c2 * intensity;
    unsigned int green = m_c4 * intensity;
    unsigned int blue = m_c6 * intensity;
    unsigned int weight = 0x1000000 - intensity;
    intensityDelta <<= 1;
    for (int y = y1; y <= y2; y += 2)
    {
        if (*pMask < (char)color)
        {
            unsigned short pixel = *pSrc;
            unsigned int value = ((((((pixel & 0x1f) * weight >> 0xd) + (blue >> 0x10)) >> 6) & 0x3e0
                | ((((pixel >> 5) & 0x3f) * weight >> 0xe) + (green >> 0x10)) & 0xf800) >> 5)
                | ((((pixel >> 0xb) * weight >> 0xd) + (red >> 0x10)) & 0xf800);
            value |= value << 0x10;
            *(unsigned int *)pDest = value;
            *(unsigned int *)(pDest + m_24) = value;
        }
        pSrc += m_48 * 2;
        pDest += m_24 * 4;
        pMask += m_54 * 2;
        weight -= intensityDelta;
        red += dRed;
        green += dGreen;
        blue += dBlue;
    }
}

// FUNCTION: GAME 0x0058d290
void RHShadowPolygon::FUN_0058d290(unsigned short color, int x, int y1, int y2, int intensity, int intensityDelta)
{
    if (y2 <= y1)
        return;
    unsigned short *pDest = (unsigned short *)(m_20 + (m_24 * y1 + x) * 4);
    char *pMask = (char *)(m_54 * y1 + m_50 + x);
    unsigned short *pSrc = (unsigned short *)(m_44 + ((m_94 + y1) * m_48 + m_90 + x) * 2);
    unsigned int dRed = m_c2 * intensityDelta;
    unsigned int dGreen = m_c4 * intensityDelta;
    unsigned int dBlue = m_c6 * intensityDelta;
    unsigned int red = m_c2 * intensity;
    unsigned int green = m_c4 * intensity;
    unsigned int blue = m_c6 * intensity;
    unsigned int weight = 0x1000000 - intensity;
    for (int y = y1; y <= y2; ++y)
    {
        if (*pMask < (char)color)
        {
            unsigned short pixel = *pSrc;
            unsigned int value = (((((((pixel & 0x1f) * weight >> 0xd) + (blue >> 0x10)) >> 5) & 0x7c0
                | ((((pixel >> 5) & 0x1f) * weight >> 0xd) + (green >> 0x10)) & 0xf800) >> 5)
                | ((((pixel >> 0xa) * weight >> 0xd) + (red >> 0x10)) & 0xf800)) >> 1;
            value |= value << 0x10;
            *(unsigned int *)pDest = value;
            *(unsigned int *)(pDest + m_24) = value;
        }
        pSrc += m_48;
        pDest += m_24 * 2;
        pMask += m_54;
        weight -= intensityDelta;
        red += dRed;
        green += dGreen;
        blue += dBlue;
    }
}

// FUNCTION: GAME 0x0058d450
void RHShadowPolygon::FUN_0058d450(unsigned short color, int x, int y1, int y2, int intensity, int intensityDelta)
{
    if ((x ^ y1) & 1)
    {
        ++y1;
        intensity += intensityDelta;
    }
    if (y2 <= y1)
        return;
    unsigned short *pDest = (unsigned short *)(m_20 + (m_24 * y1 + x) * 4);
    char *pMask = (char *)(m_54 * y1 + m_50 + x);
    unsigned short *pSrc = (unsigned short *)(m_44 + ((m_94 + y1) * m_48 + m_90 + x) * 2);
    unsigned int dRed = m_c2 * intensityDelta << 1;
    unsigned int dGreen = m_c4 * intensityDelta << 1;
    unsigned int dBlue = m_c6 * intensityDelta << 1;
    unsigned int red = m_c2 * intensity;
    unsigned int green = m_c4 * intensity;
    unsigned int blue = m_c6 * intensity;
    unsigned int weight = 0x1000000 - intensity;
    intensityDelta <<= 1;
    for (int y = y1; y <= y2; y += 2)
    {
        if (*pMask < (char)color)
        {
            unsigned short pixel = *pSrc;
            unsigned int value = (((((((pixel & 0x1f) * weight >> 0xd) + (blue >> 0x10)) >> 5) & 0x7c0
                | ((((pixel >> 5) & 0x1f) * weight >> 0xd) + (green >> 0x10)) & 0xf800) >> 5)
                | ((((pixel >> 0xa) * weight >> 0xd) + (red >> 0x10)) & 0xf800)) >> 1;
            value |= value << 0x10;
            *(unsigned int *)pDest = value;
            *(unsigned int *)(pDest + m_24) = value;
        }
        pSrc += m_48 * 2;
        pDest += m_24 * 4;
        pMask += m_54 * 2;
        weight -= intensityDelta;
        red += dRed;
        green += dGreen;
        blue += dBlue;
    }
}

// FUNCTION: GAME 0x0058d630
void RHShadowPolygon::FUN_0058d630(unsigned short color, int x, int y1, int y2, int intensity, int intensityDelta)
{
    if (y2 <= y1)
        return;
    unsigned short *pDest = (unsigned short *)(m_20 + (m_24 * (y1 >> 1) + (x >> 1)) * 2);
    unsigned short *pSrc = (unsigned short *)(m_44 + ((m_94 + y1 + 1) * m_48 + m_90 + x + 1) * 2);
    char *pMask = (char *)(m_54 * (y1 >> 1) + m_50 + (x >> 1));
    intensityDelta <<= 1;
    unsigned int dRed = m_c2 * intensityDelta;
    unsigned int dGreen = m_c4 * intensityDelta;
    unsigned int dBlue = m_c6 * intensityDelta;
    unsigned int red = m_c2 * intensity;
    unsigned int green = m_c4 * intensity;
    unsigned int blue = m_c6 * intensity;
    unsigned int weight = 0x1000000 - intensity;
    for (int y = y1; y <= y2; y += 2)
    {
        if (*pMask < (char)color)
        {
            unsigned short pixel = *pSrc;
            *pDest = (unsigned short)(((((pixel >> 5) & 0x3f) * weight >> 0xe) + (green >> 0x10)) >> 5 & 0x7c0
                | ((((pixel & 0x1f) * weight >> 0xd) + (blue >> 0x10)) >> 0xb & 0x1f)
                | ((((pixel >> 0xb) * weight >> 0xd) + (red >> 0x10)) & 0xf800));
        }
        pSrc += m_48 * 2;
        pDest += m_24;
        pMask += m_54;
        weight -= intensityDelta;
        red += dRed;
        green += dGreen;
        blue += dBlue;
    }
}

// FUNCTION: GAME 0x0058d7e0
void RHShadowPolygon::FUN_0058d7e0(unsigned short color, int x, int y1, int y2, int intensity, int intensityDelta)
{
    if (y2 <= y1)
        return;
    unsigned short *pDest = (unsigned short *)(m_20 + (m_24 * (y1 >> 1) + (x >> 1)) * 2);
    unsigned short *pSrc = (unsigned short *)(m_44 + ((m_94 + y1 + 1) * m_48 + m_90 + x + 1) * 2);
    char *pMask = (char *)(m_54 * (y1 >> 1) + m_50 + (x >> 1));
    intensityDelta <<= 1;
    unsigned int dRed = m_c2 * intensityDelta;
    unsigned int dGreen = m_c4 * intensityDelta;
    unsigned int dBlue = m_c6 * intensityDelta;
    unsigned int red = m_c2 * intensity;
    unsigned int green = m_c4 * intensity;
    unsigned int blue = m_c6 * intensity;
    unsigned int weight = 0x1000000 - intensity;
    for (int y = y1; y <= y2; y += 2)
    {
        if (*pMask < (char)color)
        {
            unsigned short pixel = *pSrc;
            *pDest = (unsigned short)(((((pixel >> 5) & 0x1f) * weight >> 0xd) + (green >> 0x10)) >> 6 & 0x3e0
                | ((((pixel & 0x1f) * weight >> 0xd) + (blue >> 0x10)) >> 0xb & 0x1f)
                | ((((pixel >> 0xa) * weight >> 0xd) + (red >> 0x10)) >> 1 & 0x7c00));
        }
        pSrc += m_48 * 2;
        pDest += m_24;
        pMask += m_54;
        weight -= intensityDelta;
        red += dRed;
        green += dGreen;
        blue += dBlue;
    }
}

// FUNCTION: GAME 0x0058e7f0
void RHShadowPolygon::DisplayDebug(const SBGeoBoundingBox2D &box, float zoom, RHElementActor *actor, RHUnk00613e90 &point, RHviewParameters &view, unsigned long flags)
{
    const float *bounds = (const float *)&box;
    if (bounds[0] < 0.0f || bounds[1] < 0.0f)
        SBAssert(1,
                 // STRING: GAME 0x006b7728
                 "P:\\Robin Hood\\rhshadowpolygon.cpp",
                 3928,
                 // STRING: GAME 0x006b774c
                 "Shadow polygon : unable to zoom in because of too small map !");

    m_28 = flags;
    FUN_00594bf0(box, zoom, actor, point, view);
    FUN_005973f0();
    FUN_0058d990();
    FUN_00595020();
    BuildBoundaries();
    FUN_005971f0();
    FUN_0058ec60();
    g_pEngine->FUN_004c9d20(&m_11c);

    for (unsigned short index = 0; index < (int)m_134.m_list.size(); ++index)
    {
        FUN_00597910();
        RHUnk00597a70 *area = m_134[index];
        if (FUN_00597a70(area))
        {
            FUN_0058ffa0(area);
            if (*(unsigned long *)&m_8c == 0x3f800000)
                DisplaySlice(area);
            else if (m_8c > 1.0f)
                FUN_005934b0(area);
            else
                DisplaySliceHalf(area);
        }
    }
}

// FUNCTION: GAME 0x0058ea70
void RHShadowPolygon::FUN_0058ea70()
{
    SBDrawViewport viewport;
    if (((SBDrawManager *)g_unk0x6c11d0)->FUN_005e5a00(0, viewport, 0))
    {
        SBGeoPoint2D center;
        for (short index = -50; index <= 50; ++index)
        {
            float offset = index * 10.0f;
            float limit = m_a0 * 0.35f;
            if (offset < limit && -offset < limit)
            {
                float radius = sqrt(m_a0 * m_a0 - offset * offset * 8.163265228271484f);
                center.m_x = m_a4.m_0;
                center.m_y = m_a4.m_4 - m_a4.m_8 - offset;
                RHDrawManager::mpDrawManager->DrawEllipse(viewport, center, (unsigned short)radius, index ? 0 : 0xfa00);
            }
        }
        float limit = m_a0 * 0.35f;
        if (limit > m_a4.m_8 && -m_a4.m_8 < limit)
        {
            float radius = sqrt(m_a0 * m_a0 - m_a4.m_8 * m_a4.m_8 * 8.163265228271484f);
            float y = m_a4.m_4;
            center.m_x = m_a4.m_0;
            center.m_y = y;
            RHDrawManager::mpDrawManager->DrawEllipse(viewport, center, (unsigned short)radius, 0xffff);
        }
        ((SBDrawManager *)g_unk0x6c11d0)->FUN_005e5ea0(viewport);
    }
}

#pragma optimize("", off)
// FUNCTION: GAME 0x0058f200
void RHShadowPolygon::FUN_0058f200(RHMask *mask, SBGeoBoundingBox2D &box, unsigned short xOffset, unsigned short lineOffset, unsigned char value)
{
    unsigned char *pDst;
    bool compressed;
    unsigned char *nextRow;
    unsigned short excess;
    unsigned short leftToDo;
    unsigned short xSize;
    unsigned short length;
    int lineSkip;
    unsigned short lineCount;
    unsigned char bitMask;
    unsigned char *pData;
    unsigned short position;
    unsigned short line;
    unsigned char control;

    xSize = (unsigned short)(box.m_p1.m_x - box.m_p0.m_x);
    lineCount = (unsigned short)(box.m_p1.m_y - box.m_p0.m_y);
    lineSkip = m_54 - xSize;
    pDst = (unsigned char *)(m_50 + (unsigned short)box.Value4() * m_54 + (unsigned short)box.Value0());
    pData = mask->m_data;
    for (line = 0; line < lineOffset; line++)
        pData = pData + *pData + 1;
    for (line = 0; line < lineCount; line++)
    {
        nextRow = pData + *pData + 1;
        pData++;
        position = 0;
        if (xOffset == 0)
        {
            control = *pData++;
            compressed = (control & 0x80) != 0;
            length = (control & 0x7f) << 3;
            control = *pData++;
            bitMask = 0x80;
        }
        else
        {
            while (position < xOffset)
            {
                control = *pData++;
                length = (control & 0x7f) << 3;
                if (position + length < xOffset)
                {
                    if (control & 0x80)
                        pData++;
                    else
                        pData += control & 0x7f;
                    position += length;
                }
                else
                {
                    excess = xOffset - position;
                    length -= excess;
                    compressed = (control & 0x80) != 0;
                    if (!compressed)
                        pData += excess >> 3;
                    control = *pData++;
                    bitMask = 0x80 >> (xOffset & 7);
                    break;
                }
            }
        }
        leftToDo = xSize;
        while (leftToDo > 0)
        {
            if (length > leftToDo)
                length = leftToDo;
            if (compressed)
            {
                switch (control)
                {
                case 0:
                    pDst += length;
                    break;
                case 0xff:
                    for (position = 0; position < length; position++)
                        *pDst++ = value;
                    break;
                default:
                    for (position = 0; position < length; position++)
                    {
                        if (control & bitMask)
                            *pDst = value;
                        __asm ror bitMask, 1
                        pDst++;
                    }
                    break;
                }
                control = *pData++;
            }
            else
            {
                for (position = 0; position < length; position++)
                {
                    if (control & bitMask)
                        *pDst = value;
                    __asm ror bitMask, 1
                    __asm jnc next
                    control = *pData++;
                next:
                    pDst++;
                }
            }
            leftToDo -= length;
            if (leftToDo == 0)
                break;
            compressed = (control & 0x80) != 0;
            length = (control & 0x7f) << 3;
            control = *pData++;
            bitMask = 0x80;
        }
        pData = nextRow;
        pDst += lineSkip;
    }
}
#pragma optimize("", on)

#pragma optimize("", off)
// FUNCTION: GAME 0x0058f6b0
void RHShadowPolygon::FUN_0058f6b0(RHMask *mask, SBGeoBoundingBox2D &box, unsigned short xOffset, unsigned short lineOffset, unsigned char value)
{
    unsigned short num;
    unsigned char *pDst;
    bool compressed;
    unsigned char *nextRow;
    unsigned short startCol;
    unsigned short maxRow;
    unsigned short excess;
    unsigned short xEnd;
    unsigned short leftToDo;
    unsigned short xSize;
    unsigned short length;
    int lineSkip;
    bool write;
    unsigned short lineCount;
    unsigned char bitMask;
    unsigned short yMin;
    unsigned char *pData;
    unsigned short position;
    unsigned short line;
    unsigned char control;

    startCol = (unsigned short)box.Value0();
    xEnd = (unsigned short)box.Value8();
    yMin = (unsigned short)box.Value4();
    maxRow = (unsigned short)box.ValueC();
    xSize = xEnd - startCol;
    lineCount = maxRow - yMin;
    if (xSize == 0 || lineCount == 0)
        return;
    if (startCol & 1)
    {
        xOffset++;
        startCol++;
        xSize--;
    }
    if (yMin & 1)
    {
        lineOffset++;
        yMin++;
        lineCount--;
    }
    lineSkip = m_54 - ((xSize + 1) >> 1);
    pDst = (unsigned char *)(m_50 + (yMin >> 1) * m_54 + (startCol >> 1));
    pData = mask->m_data;
    for (line = 0; line < lineOffset; line++)
        pData = pData + *pData + 1;
    for (line = 0; line < lineCount; line += 2)
    {
        write = true;
        nextRow = pData + *pData + 1;
        pData++;
        nextRow = nextRow + *nextRow + 1;
        position = 0;
        if (xOffset == 0)
        {
            control = *pData++;
            compressed = (control & 0x80) != 0;
            length = (control & 0x7f) << 3;
            control = *pData++;
            bitMask = 0x80;
        }
        else
        {
            while (position < xOffset)
            {
                control = *pData++;
                length = (control & 0x7f) << 3;
                if (position + length < xOffset)
                {
                    if (control & 0x80)
                        pData++;
                    else
                        pData += control & 0x7f;
                    position += length;
                }
                else
                {
                    excess = xOffset - position;
                    length -= excess;
                    compressed = (control & 0x80) != 0;
                    if (!compressed)
                        pData += excess >> 3;
                    control = *pData++;
                    bitMask = 0x80 >> (xOffset & 7);
                    break;
                }
            }
        }
        leftToDo = xSize;
        while (leftToDo > 0)
        {
            if (length > leftToDo)
                length = leftToDo;
            if (compressed)
            {
                switch (control)
                {
                case 0:
                    if (write)
                    {
                        if (length & 1)
                        {
                            pDst += (length >> 1) + 1;
                            write = false;
                        }
                        else
                        {
                            pDst += length >> 1;
                            write = true;
                        }
                    }
                    else
                    {
                        if (length & 1)
                        {
                            pDst += length >> 1;
                            write = true;
                        }
                        else
                        {
                            pDst += length >> 1;
                            write = false;
                        }
                    }
                    break;
                case 0xff:
                    if (write)
                    {
                        if (length & 1)
                        {
                            num = (length >> 1) + 1;
                            for (position = 0; position < num; position++)
                                *pDst++ = value;
                            write = false;
                        }
                        else
                        {
                            num = length >> 1;
                            for (position = 0; position < num; position++)
                                *pDst++ = value;
                            write = true;
                        }
                    }
                    else
                    {
                        if (length & 1)
                        {
                            num = length >> 1;
                            for (position = 0; position < num; position++)
                                *pDst++ = value;
                            write = true;
                        }
                        else
                        {
                            num = length >> 1;
                            for (position = 0; position < num; position++)
                                *pDst++ = value;
                            write = false;
                        }
                    }
                    break;
                default:
                    for (position = 0; position < length; position++)
                    {
                        if (write)
                        {
                            if (control & bitMask)
                                *pDst = value;
                            pDst++;
                        }
                        __asm ror bitMask, 1
                        write = !write;
                    }
                    break;
                }
                control = *pData++;
            }
            else
            {
                for (position = 0; position < length; position++)
                {
                    if (write)
                    {
                        if (control & bitMask)
                            *pDst = value;
                        pDst++;
                    }
                    __asm ror bitMask, 1
                    __asm jnc next
                    control = *pData++;
                next:
                    write = !write;
                }
            }
            leftToDo -= length;
            if (leftToDo == 0)
                break;
            compressed = (control & 0x80) != 0;
            length = (control & 0x7f) << 3;
            control = *pData++;
            bitMask = 0x80;
        }
        pData = nextRow;
        pDst += lineSkip;
    }
}
#pragma optimize("", on)

#pragma optimize("", off)
// FUNCTION: GAME 0x0058fe30
void RHShadowPolygon::FUN_0058fe30(const SBGeoBoundingBox2D &box)
{
    unsigned short firstX = (unsigned short)box.Value0();
    unsigned short maxX = (unsigned short)box.Value8();
    unsigned short yStart = (unsigned short)box.Value4();
    unsigned short maxY = (unsigned short)box.ValueC();
    unsigned short dwordCount = maxX - firstX;
    unsigned short lineCount = maxY - yStart;
    unsigned char *pMask = (unsigned char *)(m_50 + yStart * m_54 + firstX);
    unsigned short misalign = firstX & 3;
    if (misalign)
    {
        pMask -= misalign;
        dwordCount += misalign;
    }
    misalign = maxX & 3;
    if (misalign)
        dwordCount += 4 - misalign;
    int lineSkip = m_54 - dwordCount;
    dwordCount >>= 2;
    __asm
    {
        cld
        movzx edx, lineCount
        inc edx
        mov edi, pMask
        mov ebx, lineSkip
        movzx esi, dwordCount
        xor eax, eax
        not eax
    next:
        mov ecx, esi
        rep stosd
        add edi, ebx
        dec edx
        jne next
    }
}
#pragma optimize("", on)

// FUNCTION: GAME 0x00594800
void RHShadowPolygon::FUN_00594800(RHUnk00597a70 *item)
{
    unsigned short count = (unsigned short)m_1bc.m_list.size();
    int key = ((RHShadowUnk00594800Item *)item)->m_14;
    for (unsigned short index = 0; index < count; ++index)
    {
        RHShadowPolygonFindList &list = m_1bc;
        list.FUN_005c8e40(index);
        RHShadowUnk00594800Item *current = (RHShadowUnk00594800Item *)*list.m_current;
        if (key < current->m_14 || (key == current->m_14 && ((RHShadowUnk00594800Item *)item)->m_18 < current->m_18))
        {
            m_1bc.InsertAt(index, item);
            return;
        }
    }
    m_1bc.InsertLast(item);
}

// FUNCTION: GAME 0x005949e0
void RHShadowPolygon::FUN_005949e0(RHUnk00597a70 *item)
{
    m_1bc.RemoveAt(m_1bc.Find(item));
}

// FUNCTION: GAME 0x00594b40
void RHShadowPolygon::FUN_00594b40(RHUnk00597a70 *item)
{
    unsigned short index = m_1bc.Find(item);
    if (index + 1 < m_1bc.m_list.m_count)
        m_1bc.SwapWithNext(index);
}

// Parked at 0.7417: unannotated park from the asymmetric-comparator era; residual scheduling/registers.
// STUB: GAME 0x00594bf0
void RHShadowPolygon::FUN_00594bf0(const SBGeoBoundingBox2D &box, float zoom, RHElementActor *actor, RHUnk00613e90 &point, RHviewParameters &view)
{
    RHUnk005fc3b0 temporary;
    RHUnk005fc3b0 initial;
    RHShadowField<SBGeoBoundingBox2D>(this, 0x78).SetValue0(box.Value0());
    RHShadowField<SBGeoBoundingBox2D>(this, 0x78).SetValue8(box.Value8() - 1.0f);
    const float top = box.Value4();
    RHShadowField<SBGeoBoundingBox2D>(this, 0x78).FirstY() = top;
    RHShadowField<SBGeoBoundingBox2D>(this, 0x78).SetValueC(box.ValueC() - 1.0f);
    m_8c = zoom;
    RHShadowField<int>(this, 0x90) = (int)RHShadowField<SBGeoBoundingBox2D>(this, 0x78).Value0();
    RHShadowField<int>(this, 0x94) = (int)RHShadowField<SBGeoBoundingBox2D>(this, 0x78).Value4();
    RHShadowField<RHElementActor *>(this, 0xbc) = actor;
    m_a4.m_0 = point.m_0;
    m_a4.m_4 = point.m_4;
    m_a4.m_8 = point.m_8;
    RHShadowField<float>(this, 0xb0) = point.m_0;
    RHShadowField<float>(this, 0xb4) = point.m_4;
    RHUnk005fc3b0 &direction = RHShadowField<RHUnk005fc3b0>(this, 0x98);
    direction.FUN_005fc430(RHShadowField<SBGeoPoint2D>(&view, 0x48));
    if (direction.m_x == 0.0f && direction.m_y == 0.0f)
    {
        direction.m_x = 1.0f;
        direction.m_y = 0.0f;
    }
    else
        direction.FUN_005fc7c0(1.0f);
    m_61 = RHShadowField<bool>(&view, 0);
    m_a0 = (float)RHShadowField<unsigned short>(&view, 0x78);
    float extent = RHShadowField<float>(&view, 0x24) + RHShadowField<float>(&view, 0x24);
    RHShadowField<RHUnk005fc3b0>(this, 0xc8).FUN_005fc430(direction.FUN_005fc9e0(-RHShadowField<float>(&view, 0x24), 1.0f));
    initial.FUN_005fc430(RHShadowField<RHUnk005fc3b0>(this, 0xc8));
    RHShadowField<RHUnk005fc3b0>(this, 0xc8).m_y = RHShadowField<RHUnk005fc3b0>(this, 0xc8).m_y * 0.573576450347900390625f;
    RHShadowField<RHUnk005fc3b0>(this, 0xd0).FUN_005fc430(direction.FUN_005fc9e0(RHShadowField<float>(&view, 0x24), 1.0f));
    RHShadowField<RHUnk005fc3b0>(this, 0xd0).m_y = RHShadowField<RHUnk005fc3b0>(this, 0xd0).m_y * 0.573576450347900390625f;
    RHShadowField<RHShadowUnk0060c260>(this, 0xd8).FUN_0060c280();
    RHShadowField<SBGeoBoundingBox2D>(this, 0x108).FUN_00607d90();
    float sector = 90.0f / m_a0;
    unsigned short count = (unsigned short)(int)ceil(extent / sector);
    float step = extent / (count + 1);
    RHShadowField<RHShadowUnk0060c260>(this, 0xd8).FUN_0060c260(RHShadowField<SBGeoPoint2D>(this, 0xb0));
    RHShadowField<RHShadowUnk0060c260>(this, 0xd8).FUN_0060c260(RHShadowField<RHUnk005fc3b0>(this, 0xc8));
    float rotation = 0.0f;
    for (unsigned remaining = count; remaining != 0; --remaining)
    {
        rotation += step;
        temporary.FUN_005fc430(initial.FUN_005fc9e0(rotation, 1.0f));
        temporary.m_y = temporary.m_y * 0.573576450347900390625f;
        RHShadowField<RHShadowUnk0060c260>(this, 0xd8).FUN_0060c260(temporary);
    }
    RHShadowField<RHShadowUnk0060c260>(this, 0xd8).FUN_0060c260(RHShadowField<RHUnk005fc3b0>(this, 0xd0));
    SBGeoPoint2D origin;
    SBGeoPoint2D projected;
    origin = RHShadowField<RHShadowUnk0060c260>(this, 0xd8).FUN_0060c2b0(0);
    RHShadowField<SBGeoBoundingBox2D>(this, 0x108).Unk00607dc0(origin);
    for (unsigned short index = 1; index < (int)count + 3; ++index)
    {
        SBGeoPoint2D vector(RHShadowField<RHShadowUnk0060c260>(this, 0xd8).FUN_0060c2b0(index));
        projected = origin.Unk005fc190(operator*(m_a0, (const SBGeoVector2D &)vector));
        RHShadowField<SBGeoBoundingBox2D>(this, 0x108).Unk00607dc0(projected);
    }
}

#include "RHFastFindGridCore.h"
#include "RHFastFindUniqueList.h"
#include "RHMalignityGeometryCalls.h"
#include "RHMobileUnk00607da0.h"
#include "RHSectorObstacle.h"
#include "RHUnk005a3450.h"

// STUB: GAME 0x0058ffa0
void RHShadowPolygon::FUN_0058ffa0(RHUnk00597a70 *)
{
    SBGeoPoint2D previous;
    SBGeoPoint2D current;
    SBListUnique<RHSector *> found((std::allocator<RHSector *>()));
    unsigned short lines;
    int count;
    int index;
    int remaining;
    int key;
    bool ordered;
    bool flag;

    lines = (unsigned short)m_11c.m_14->m_70.FUN_0060c250();
    if (lines != 0)
    {
        previous = m_11c.m_14->m_70.FUN_0060c2b0(lines - 1).Unk005fc110(m_78.Min());
        index = 0;
        remaining = lines;
        do
        {
            current = m_11c.m_14->m_70.FUN_0060c2b0(index).Unk005fc110(m_78.Min());
            FUN_0059a770(previous, current);
            previous = current;
            ++index;
        } while (--remaining != 0);
    }
    ((RHFastFindGrid *)m_grid)->FUN_004e8ae0(found, 0, m_11c.m_14->m_18, 0x20);

    if (m_b8 <= 0.0f)
    {
        {
            RHUnk0057d3a0 *motion = (RHUnk0057d3a0 *)((RHUnk005a3450 *)m_11c.m_14->m_0)->m_motionArea;
            count = (unsigned short)motion->Unk0060ce80();
            previous = motion->Unk0060cef0(0).Unk005fc110(m_78.Min());
            short step = (short)(count - 1);
            if (step >= 0)
            {
                key = (short)(count - 1) + 1;
                do
                {
                    current = motion->Unk0060cef0(step).Unk005fc110(m_78.Min());
                    FUN_00599920(previous, current, true);
                    previous = current;
                    --step;
                } while (--key != 0);
            }
        }
        count = (unsigned short)found.size();
        if (count != 0)
        {
            index = 0;
            remaining = count;
            do
            {
                RHUnk0057d3a0 *other = static_cast<RHUnk0057d3a0 *>(found.At(index));
                if (other != (RHUnk0057d3a0 *)((RHUnk005a3450 *)m_11c.m_14->m_0)->m_motionArea
                    && other->m_58->m_layer >= ((RHUnk005a3450 *)m_11c.m_14->m_0)->m_layer
                    && other->m_58->m_layer != (unsigned short)(((RHFastFindGrid *)m_grid)->m_layerCount - 1))
                {
                    count = (unsigned short)other->Unk0060ce80();
                    previous = other->Unk0060cef0(count - 1).Unk005fc110(m_78.Min());
                    if (count != 0)
                    {
                        int edge = 0;
                        key = count;
                        do
                        {
                            current = other->Unk0060cef0(edge).Unk005fc110(m_78.Min());
                            FUN_00599920(previous, current, true);
                            previous = current;
                            ++edge;
                        } while (--key != 0);
                    }
                }
                ++index;
            } while (--remaining != 0);
        }
    }
    else if (m_11c.m_14->m_0 == 0)
    {
        count = (unsigned short)found.size();
        if (count != 0)
        {
            index = 0;
            key = count;
            do
            {
                RHUnk0057d3a0 *other = static_cast<RHUnk0057d3a0 *>(found.At(index));
                count = (unsigned short)other->Unk0060ce80();
                previous = other->Unk0060cef0(count - 1).Unk005fc110(m_78.Min());
                if (count != 0)
                {
                    int edge = 0;
                    remaining = count;
                    do
                    {
                        current = other->Unk0060cef0(edge).Unk005fc110(m_78.Min());
                        FUN_00599920(previous, current, true);
                        previous = current;
                        ++edge;
                    } while (--remaining != 0);
                }
                ++index;
            } while (--key != 0);
        }
    }
    else
    {
        {
            RHUnk0057d3a0 *motion = (RHUnk0057d3a0 *)((RHUnk005a3450 *)m_11c.m_14->m_0)->m_motionArea;
            count = (unsigned short)motion->Unk0060ce80();
            previous = motion->Unk0060cef0(0).Unk005fc110(m_78.Min());
            short step = (short)(count - 1);
            if (step >= 0)
            {
                index = (short)(count - 1) + 1;
                do
                {
                    current = motion->Unk0060cef0(step).Unk005fc110(m_78.Min());
                    FUN_00599920(previous, current, true);
                    FUN_00599920(previous, current, false);
                    previous = current;
                    --step;
                } while (--index != 0);
            }
        }
        count = (unsigned short)found.size();
        if (count != 0)
        {
            index = 0;
            remaining = count;
            do
            {
                RHUnk0057d3a0 *other = static_cast<RHUnk0057d3a0 *>(found.At(index));
                if (other != (RHUnk0057d3a0 *)((RHUnk005a3450 *)m_11c.m_14->m_0)->m_motionArea
                    && other->m_58->m_layer >= ((RHUnk005a3450 *)m_11c.m_14->m_0)->m_layer
                    && other->m_58->m_layer != (unsigned short)(((RHFastFindGrid *)m_grid)->m_layerCount - 1))
                {
                    count = (unsigned short)other->Unk0060ce80();
                    previous = other->Unk0060cef0(count - 1).Unk005fc110(m_78.Min());
                    if (count != 0)
                    {
                        int edge = 0;
                        do
                        {
                            current = other->Unk0060cef0(edge).Unk005fc110(m_78.Min());
                            FUN_00599920(previous, current, true);
                            previous = current;
                            ++edge;
                        } while (--count != 0);
                    }
                }
                ++index;
            } while (--remaining != 0);
        }
    }

    if (m_11c.m_14->m_a4 < m_a0)
    {
        count = (int)((float)(unsigned short)m_c0 * m_11c.m_14->m_a4 / m_a0);
        if (count < 4)
            count = 4;
    }
    else
        count = m_c0;

    remaining = (unsigned short)m_11c.m_14->m_40.FUN_0060c250();
    previous = m_11c.m_14->m_40.FUN_0060c2b0(remaining - 1).Unk005fc110(m_78.Min());
    if (remaining != 0)
    {
        index = 0;
        key = remaining;
        do
        {
            current = m_11c.m_14->m_40.FUN_0060c2b0(index).Unk005fc110(m_78.Min());
            if (index == 0)
                FUN_0059ada0(previous, 4, current, count);
            else if (index == 1)
                FUN_0059ada0(previous, count, current, 4);
            else
                FUN_0059ada0(previous, 4, current, 4);
            previous = current;
            ++index;
        } while (--key != 0);
    }

    count = (unsigned short)m_1bc.m_list.size();
    if (count > 1)
    {
        do
        {
            ordered = true;
            RHShadowIterator *first = (RHShadowIterator *)*m_1bc.m_list.begin();
            key = first->m_14;
            remaining = first->m_18;
            flag = first->m_2;
            for (index = 0; index < count; ++index)
            {
                RHShadowIterator *next = (RHShadowIterator *)m_1bc.GetAt(index + 1);
                if (next->m_14 < key || (next->m_14 == key && ((flag && !next->m_2)
                    || (flag == next->m_2 && next->m_18 < remaining))))
                {
                    RHUnk00597a70 *entry = m_1bc.GetAt(index);
                    m_1bc.GetAt(index + 1);
                    RHUnk00597a70 *saved = m_1bc.m_current.m_node->m_data;
                    m_1bc.m_current.m_node->m_data = entry;
                    m_1bc.LocateCached(index);
                    m_1bc.m_current.m_node->m_data = saved;
                    ordered = false;
                }
                else
                {
                    key = next->m_14;
                    remaining = next->m_18;
                }
            }
            if (ordered)
                break;
            --count;
        } while (count != 0);
    }
}

// STUB: GAME 0x0058ec60
void RHShadowPolygon::FUN_0058ec60()
{
    SBGeoBoundingBox2D box;
    SBGeoBoundingBox2D maskBox;
    RHShadowAllocator allocator;
    RHFastFindUniqueList found((const char &)allocator);

    SBGeoBoundingBox2D &shadowBox = RHShadowField<SBGeoBoundingBox2D>(this, 0x11c);
    SBGeoBoundingBox2D &displayBox = RHShadowField<SBGeoBoundingBox2D>(this, 0x78);

    if (((RHUnk00608f10 *)&shadowBox)->FUN_00608f10(&displayBox))
    {
        shadowBox.SetValue0((unsigned short)shadowBox.Value0());
        shadowBox.SetValue8((unsigned short)shadowBox.Value8() + 1);
        shadowBox.SetValue4((unsigned short)shadowBox.Value4());
        shadowBox.SetValueC((unsigned short)shadowBox.ValueC() + 1);

        box = shadowBox.FUN_006092c0(displayBox);

        if (m_8c < 1.0f)
        {
            SBGeoVector2D offset((const SBGeoVector2D &)displayBox.Min());
            SBGeoBoundingBox2D half = box - offset;
            half.m_p0.m_x = (unsigned short)((unsigned short)half.m_p0.m_x >> 1);
            half.m_p0.m_y = (unsigned short)((unsigned short)half.m_p0.m_y >> 1);
            half.m_p1.m_x = (unsigned short)((unsigned short)half.m_p1.m_x >> 1);
            half.m_flag = true;
            half.m_p1.m_y = (unsigned short)((unsigned short)half.m_p1.m_y >> 1);
            FUN_0058fe30(half);
        }
        else
        {
            SBGeoVector2D offset((const SBGeoVector2D &)displayBox.Min());
            FUN_0058fe30(box - offset);
        }

        unsigned short count = (unsigned short)m_134.m_list.size();
        if (count > 0)
        {
            int index = 0;
            unsigned remaining = count;
            unsigned short lastLayer = 0xffff;
            do
            {
                m_134.FUN_005c8e40(index);
                RHUnk00597a70 *area = *m_134.m_current;
                unsigned short layer = 0;
                if (area->m_0)
                    layer = *(unsigned short *)((char *)area->m_0 + 0x15a);
                if (layer != lastLayer)
                {
                    RHShadowField<RHFastFindGrid *>(this, 0)->FUN_004ee470(found, layer, box);
                    unsigned short itemCount = (unsigned short)found.GetSize();
                    if (itemCount > 0)
                    {
                        int item = 0;
                        unsigned remainingItems = itemCount;
                        do
                        {
                            ((RHSectorActorList *)&found)->Unk005c8e40(item);
                            void *entry = *found.m_current;
                            maskBox = RHShadowField<SBGeoBoundingBox2D>(entry, 8);
                            short xOffset = -(short)maskBox.Value0();
                            short yOffset = -(short)maskBox.Value4();
                            if (((RHUnk00608f10 *)&box)->FUN_00608f10(&maskBox))
                            {
                                maskBox = maskBox.FUN_006092c0(box);
                                xOffset += (short)maskBox.Value0();
                                yOffset += (short)maskBox.Value4();
                                SBGeoVector2D origin((const SBGeoVector2D &)displayBox.Min());
                                maskBox -= origin;
                                if (m_8c < 1.0f)
                                    FUN_0058f6b0((RHMask *)entry, maskBox, xOffset, yOffset, (unsigned char)layer);
                                else
                                    FUN_0058f200((RHMask *)entry, maskBox, xOffset, yOffset, (unsigned char)layer);
                            }
                            ++item;
                        } while (--remainingItems != 0);
                    }
                    RHFastFindUniqueNode *head = found.Head();
                    RHFastFindUniqueNode *node = head->next;
                    while (node != head)
                    {
                        RHFastFindUniqueNode *removed = node;
                        node = node->next;
                        removed->previous->next = removed->next;
                        removed->next->previous = removed->previous;
                        operator delete(removed);
                        --found.count;
                    }
                    found.m_changed = true;
                }
                lastLayer = layer;
                ++index;
            } while (--remaining != 0);
        }
    }
}

// STUB: GAME 0x0059e080
float RHShadowPolygon::FUN_0059e080(float scale, RHUnk0059df10Object *area)
{
    SBGeoPoint2D probe;
    SBGeoBoundingBox2D box;
    SBListUnique<RHSector *> found((std::allocator<RHSector *>()));

    float half = scale * 0.5f;
    probe = m_b0.Unk005fc190(operator*(half, (const SBGeoVector2D &)m_98));
    if (area->m_0)
    {
        probe.m_y = probe.m_y - ((RHShadowUnk005df9e0 *)(area->m_0 + 0xa8))->FUN_005df9e0(probe.m_x, probe.m_y);
        box.SetValue0(probe.m_x - 400.0f);
        box.SetValue4(probe.m_y - 400.0f);
        box.SetValue8(probe.m_x + 400.0f);
        box.SetValueC(probe.m_y + 400.0f);
        ((RHMobileUnk00607da0 *)&box)->FUN_00607da0((const RHMobileUnk00607da0 &)
            RHShadowField<SBGeoBoundingBox2D>(this, 0x64).FUN_006092c0(box));
        if (box.Unk00608f30())
        {
            unsigned short layer = *(unsigned short *)(area->m_0 + 0x15a);
            RHShadowField<RHFastFindGrid *>(this, 0)->FUN_004e8ae0(found, layer, box, 0x4000);
        }
    }
    else
    {
        box.SetValue0(probe.m_x - 400.0f);
        box.SetValue4(probe.m_y - 400.0f);
        box.SetValue8(probe.m_x + 400.0f);
        box.SetValueC(probe.m_y + 400.0f);
        ((RHMobileUnk00607da0 *)&box)->FUN_00607da0((const RHMobileUnk00607da0 &)
            RHShadowField<SBGeoBoundingBox2D>(this, 0x64).FUN_006092c0(box));
        if (box.Unk00608f30())
            RHShadowField<RHFastFindGrid *>(this, 0)->FUN_004e8ae0(found, 0, box, 0x4000);
    }

    SBGeoPoint2D left;
    SBGeoPoint2D right;
    left = m_b0.Unk005fc190(operator*(half, (const SBGeoVector2D &)m_c8));
    right = m_b0.Unk005fc190(operator*(half, (const SBGeoVector2D &)m_d0));
    if (area->m_0)
    {
        left.m_y = left.m_y - ((RHShadowUnk005df9e0 *)(area->m_0 + 0xa8))->FUN_005df9e0(left.m_x, left.m_y);
        right.m_y = right.m_y - ((RHShadowUnk005df9e0 *)(area->m_0 + 0xa8))->FUN_005df9e0(right.m_x, right.m_y);
    }

    float factor = 0.5f;
    if ((unsigned short)found.size() > 0)
    {
        int index = 0;
        unsigned remaining = (unsigned short)found.size();
        do
        {
            RHSector *entry = found.At(index);
            if (RHShadowField<RHElementActor *>(this, 0xbc) == 0
                || ((RHMalignityGeometryCalls *)RHShadowField<RHFastFindGrid *>(this, 0))->FUN_004eff80(
                       m_a4, RHShadowField<RHUnk00613e90>(entry, 0x64), 2))
            {
                SBGeoPoint2D &position = RHShadowField<SBGeoPoint2D>(entry, 0x5c);
                float distance = ((RHUnk005fc3b0 *)&probe.Unk005fc110(position))->Unk005fc6a0(1.0f);
                float limit;
                if (distance < 10.0f)
                    limit = 1.0f;
                else if (distance > 110.0f)
                    limit = 0.5f;
                else
                    limit = 1.05f - distance * 0.005f;
                if (limit > factor)
                    factor = limit;
                distance = ((RHUnk005fc3b0 *)&left.Unk005fc110(position))->Unk005fc6a0(1.0f);
                if (distance < 10.0f)
                    limit = 1.0f;
                else if (distance > 110.0f)
                    limit = 0.5f;
                else
                    limit = 1.05f - distance * 0.005f;
                if (limit > factor)
                    factor = limit;
                distance = ((RHUnk005fc3b0 *)&right.Unk005fc110(position))->Unk005fc6a0(1.0f);
                if (distance < 10.0f)
                    limit = 1.0f;
                else if (distance > 110.0f)
                    limit = 0.5f;
                else
                    limit = 1.05f - distance * 0.005f;
                if (limit > factor)
                    factor = limit;
            }
            ++index;
        } while (--remaining != 0);
        if (factor > 1.0f)
            factor = 1.0f;
        else if (factor < 0.5f)
            factor = 0.5f;
    }
    factor = (factor + factor - 1.0f) * 400.0f + (1.0f - (factor + factor - 1.0f)) * scale;
    return factor;
}

class RHSightObstacle;

// STUB: GAME 0x0059d7f0
void RHShadowPolygon::FUN_0059d7f0(RHUnk005977e0 *area)
{
    RHUnk005fc3b0 scratch;
    RHUnk00613e90 first;
    RHUnk00613e90 second;
    RHUnk00613e90 third;

    RHSightObstacle *obstacle = (RHSightObstacle *)area->m_0;
    RHShadowPolygonList &vertices = RHShadowField<RHShadowPolygonList>(obstacle, 0x4c);
    unsigned short count = (unsigned short)area->m_10.m_list.m_count;
    if (count > 0)
    {
        int index = 0;
        unsigned remaining = count;
        do
        {
            RHUnk00564020 *boundary = (RHUnk00564020 *)area->m_10.GetAt(index);
            RHShadowProjection *projection = new RHShadowProjection();

            unsigned short nodeCount = (unsigned short)boundary->count;
            RHSpriteListNode *last = boundary->head->previous;
            unsigned short startVertex = *(unsigned short *)&last->value;
            unsigned char startFlag = *((unsigned char *)&last->value + 2);
            float previousX = vertices.VertexAt(startVertex).m_00;
            float previousY = vertices.VertexAt(startVertex).m_04;
            float previousZ = startFlag ? vertices.VertexAt(startVertex).m_08 : vertices.VertexAt(startVertex).m_0c;
            bool previousInside = previousZ >= 40.0f;
            if (nodeCount > 0)
            {
                int node = 0;
                unsigned left = nodeCount;
                do
                {
                    ((RHSectorActorList *)boundary)->Unk005c8e40(node);
                    unsigned char flag = *((unsigned char *)&*boundary->current + 2);
                    ((RHSectorActorList *)boundary)->Unk005c8e40(node);
                    unsigned short vertex = *(unsigned short *)&*boundary->current;
                    float x = vertices.VertexAt(vertex).m_00;
                    float y = vertices.VertexAt(vertex).m_04;
                    float z = flag ? vertices.VertexAt(vertex).m_08 : vertices.VertexAt(vertex).m_0c;
                    bool inside = z >= 40.0f;
                    if (z < 40.0f)
                    {
                        if (previousInside && flag == startFlag)
                        {
                            float t = (previousZ - 40.0f) / (previousZ - z);
                            projection->Insert(RHUnk00613e90(
                                (x - previousX) * t + previousX, (y - previousY) * t + previousY, 0.0f));
                        }
                        if (flag == 0)
                        {
                            float upper = vertices.VertexAt(vertex).m_08;
                            if (upper >= 40.0f)
                            {
                                if (startFlag == 0)
                                {
                                    float previousUpper = vertices.VertexAt(startVertex).m_08;
                                    if (previousUpper < 40.0f)
                                    {
                                        float t = (previousUpper - 40.0f) / (previousUpper - upper);
                                        projection->Insert(RHUnk00613e90(
                                            (x - previousX) * t + previousX, (y - previousY) * t + previousY, 0.0f));
                                    }
                                }
                                projection->InsertCopy(RHUnk00613e90(x, y, 0.0f));
                            }
                            else if (startFlag == 0)
                            {
                                float previousUpper = vertices.VertexAt(startVertex).m_08;
                                if (previousUpper > 40.0f)
                                {
                                    float t = (previousUpper - 40.0f) / (previousUpper - upper);
                                    projection->InsertCopy(RHUnk00613e90(
                                        (x - previousX) * t + previousX, (y - previousY) * t + previousY, 0.0f));
                                }
                            }
                        }
                    }
                    else if (!previousInside)
                    {
                        if (flag == startFlag)
                        {
                            float t = (previousZ - 40.0f) / (previousZ - z);
                            projection->Insert(RHUnk00613e90(
                                (x - previousX) * t + previousX, (y - previousY) * t + previousY, 0.0f));
                        }
                        projection->Insert(RHUnk00613e90(x, y, z - 40.0f));
                    }
                    else
                    {
                        projection->Insert(RHUnk00613e90(x, y, z - 40.0f));
                    }
                    previousZ = z;
                    previousInside = inside;
                    ++node;
                    --left;
                    startFlag = flag;
                    previousX = x;
                    previousY = y;
                    startVertex = vertex;
                } while (left != 0);
            }
            area->m_34.InsertLast(projection);
            ++index;
        } while (--remaining != 0);
    }
}

// STUB: GAME 0x00595020
void RHShadowPolygon::FUN_00595020()
{
    SBGeoPoint2D previousPoint;
    SBGeoPoint2D point;
    SBGeoPoint2D unused;
    RHUnk00613e90 direction;
    RHUnk00613e90 other;
    RHUnk00613e90 normal;
    RHUnk00613e90 offset;
    RHShadowAllocator allocator;
    std::allocator<RHUnk005a3450 *> obstacleAllocator;
    RHObstaclePointerList obstacles(obstacleAllocator);
    m_grid->FUN_004eec20(obstacles, 0, m_108, 2);
    unsigned short count = (unsigned short)obstacles.size();
    if (count > 0)
    {
        int index = 0;
        unsigned remaining = count;
        do
        {
            obstacles.GoTo(index);
            RHUnk005a3450 *obstacle = *obstacles.m_current;
            if (FUN_00595630(obstacle->m_bounds))
            {
                bool upperNeeded = obstacle->m_158[0] || obstacle->m_box.m_10 < m_a4.m_8 ||
                    obstacle->SecondPlane().FUN_005df9e0(m_a4.m_0, m_a4.m_4) < m_a4.m_8;
                bool lowerNeeded = obstacle->m_box.m_14 + 40.0f > m_a4.m_8 ||
                    obstacle->FirstPlane().FUN_005df9e0(m_a4.m_0, m_a4.m_4) + 40.0f > m_a4.m_8;
                RHFastFindSightList &vertices = obstacle->m_vertices;
                int verticesCount = (unsigned short)vertices.size();
                vertices.GoTo(verticesCount - 2);
                RHFastFindSightVertex previous = *vertices.m_current;
                vertices.GoTo(--verticesCount);
                RHFastFindSightVertex current = *vertices.m_current;
                vertices.GoTo(0);
                RHFastFindSightVertex first = *vertices.m_current;
                direction.m_0 = previous.x - current.x;
                direction.m_4 = previous.y - current.y;
                previousPoint.Set(previous.x, previous.y);
                point.Set(current.x, current.y);
                direction.m_8 = previous.upper - current.upper;
                other.m_0 = first.x - current.x;
                other.m_4 = first.y - current.y;
                other.m_8 = first.upper - current.upper;
                normal = other.FUN_005df610(direction);
                offset.Set(current.x - m_a4.m_0, current.y - m_a4.m_4, current.upper - m_a4.m_8);
                bool upperFacing = offset.m_8 * normal.m_8 + offset.m_4 * normal.m_4 + offset.m_0 * normal.m_0 < 0.0f;
                if (normal.m_8 < 0.0f)
                    upperFacing = !upperFacing;
                bool lowerFacing;
                if (obstacle->m_158[0])
                    lowerFacing = false;
                else
                {
                    direction.m_8 = previous.lower - current.lower;
                    other.m_8 = first.lower - current.lower;
                    normal = direction.FUN_005df610(other);
                    offset.m_8 = current.lower - m_a4.m_8;
                    lowerFacing = offset.m_8 * normal.m_8 + offset.m_4 * normal.m_4 + offset.m_0 * normal.m_0 < 0.0f;
                    if (normal.m_8 > 0.0f)
                        lowerFacing = !lowerFacing;
                }
                RHUnk005977e0 *area = new RHUnk005977e0(allocator);
                m_158.InsertLast((RHUnk00597a70 *)area);
                area->m_0 = (undefined *)obstacle;
                area->m_upperFacing = upperFacing;
                RHShadowField<unsigned long>(area, 4) = 0;
                area->m_lowerFacing = lowerFacing;
                RHShadowField<bool>(area, 0xa) = upperNeeded;
                RHShadowField<bool>(area, 0xb) = lowerNeeded;
            }
            ++index;
        } while (--remaining != 0);
    }
}

// STUB: GAME 0x0058d990
void RHShadowPolygon::FUN_0058d990()
{
    std::allocator<RHUnk005a3450 *> allocator;
    RHObstaclePointerList obstacles(allocator);
    SBGeoPoint2D point;
    SBGeoPoint2D base;
    SBGeoBoundingBox2D bounds;
    RHUnk0060bd40 &rays = m_d8;
    unsigned lineCount = rays.FUN_0060c250();
    SBGeoBoundingBox2D &query = m_108;
    SBGeoBoundingBox2D &clip = m_78;
    if ((unsigned char)((RHUnk00608f10 *)&clip)->FUN_00608f10(&query))
    {
        RHUnk00597a70 *area = new RHUnk00597a70;
        area->m_0 = 0;
        base = rays.FUN_0060c2b0(0);
        area->m_40.FUN_0060c260(base);
        bounds.Unk00607dc0(base);
        float radius = FUN_0059df10((RHUnk0059df10Object *)area);
        if (radius != 0.0f)
        {
            if (m_60)
            {
                area->m_a4 = radius;
                radius = FUN_0059e080(radius, (RHUnk0059df10Object *)area);
                area->m_a0 = radius;
            }
            else
            {
                area->m_a4 = radius;
                area->m_a0 = radius;
            }
            if ((unsigned short)lineCount > 1)
            {
                unsigned remaining = (unsigned short)lineCount - 1;
                int index = 1;
                do
                {
                    point = base.Unk005fc190(operator*(
                        radius, SBGeoVector2D(rays.FUN_0060c2b0(index))));
                    area->m_40.FUN_0060c260(point);
                    bounds.Unk00607dc0(point);
                    ++index;
                } while (--remaining != 0);
            }
            clip.ClipAttached(area->m_40, area->m_70);
            if (area->m_70.FUN_0060c250() != 0)
            {
                area->m_4.FUN_00607e50(&area->m_70);
                ((RHMobileUnk00607da0 *)&area->m_18)->FUN_00607da0((const RHMobileUnk00607da0 &)area->m_4);
                ((RHMobileUnk00607da0 *)&area->m_2c)->FUN_00607da0((const RHMobileUnk00607da0 &)(area->m_18 - SBGeoVector2D(clip.Min())));
                area->m_4.Unk00607dc0(m_b0);
                m_134.m_list.FUN_00424410(m_134.m_list.end(), area);
                m_134.m_dirty = true;
                ((RHMobileUnk00607da0 *)&m_11c.m_bounds)->FUN_00607da0((const RHMobileUnk00607da0 &)area->m_18);
            }
            else
                delete area;
        }
        else
            delete area;
        m_11c.m_bounds.FUN_00607d90();
    }

    m_grid->FUN_004eec20(obstacles, 0, query, 0x24);
    unsigned short count = (unsigned short)obstacles.size();
    if (count != 0)
    {
        int index = 0;
        unsigned remaining = count;
        do
        {
            obstacles.GoTo(index);
            RHUnk005a3450 *obstacle = *obstacles.m_current;
            RHUnk00597a70 *area = new RHUnk00597a70;
            area->m_0 = (unsigned char *)obstacle;
            ((RHMobileUnk00607da0 *)&area->m_4)->FUN_00607da0(
                (const RHMobileUnk00607da0 &)obstacle->m_bounds.FUN_006092c0(query));
            if (!FUN_00595630(area->m_4))
                delete area;
            else
            {
                area->m_4.Unk00607dc0(m_b0);
                ((RHMobileUnk00607da0 *)&area->m_18)->FUN_00607da0((const RHMobileUnk00607da0 &)clip.FUN_006092c0(
                    obstacle->m_otherBounds));
                if (!area->m_18.Unk00608f30())
                    delete area;
                else
                {
                    bounds.FUN_00607d90();
                    base = rays.FUN_0060c2b0(0);
                    point.m_x = base.m_x;
                    point.m_y = base.m_y - obstacle->FirstPlane().FUN_005df9e0(base.m_x, base.m_y);
                    area->m_40.FUN_0060c260(point);
                    bounds.Unk00607dc0(point);
                    float radius = FUN_0059df10((RHUnk0059df10Object *)area);
                    if (radius != 0.0f)
                    {
                        if (m_60)
                        {
                            area->m_a4 = radius;
                            radius = FUN_0059e080(radius, (RHUnk0059df10Object *)area);
                            area->m_a0 = radius;
                        }
                        else
                        {
                            area->m_a4 = radius;
                            area->m_a0 = radius;
                        }
                        if ((unsigned short)lineCount > 1)
                        {
                            unsigned steps = (unsigned short)lineCount - 1;
                            int step = 1;
                            do
                            {
                                point = base.Unk005fc190(operator*(
                                    radius, SBGeoVector2D(rays.FUN_0060c2b0(step))));
                                point.m_y -= obstacle->FirstPlane().FUN_005df9e0(point.m_x, point.m_y);
                                area->m_40.FUN_0060c260(point);
                                bounds.Unk00607dc0(point);
                                ++step;
                            } while (--steps != 0);
                        }
                        ((RHMobileUnk00607da0 *)&bounds)->FUN_00607da0((const RHMobileUnk00607da0 &)area->m_18.FUN_006092c0(bounds));
                        if (!bounds.Unk00608f30())
                            delete area;
                        else
                        {
                            bounds.ClipAttached(area->m_40, area->m_70);
                            if (area->m_70.FUN_0060c250() == 0)
                                delete area;
                            else
                            {
                                area->m_18.FUN_00607d90();
                                area->m_18.FUN_00607e50(&area->m_70);
                                ((RHMobileUnk00607da0 *)&area->m_2c)->FUN_00607da0((const RHMobileUnk00607da0 &)(area->m_18 - SBGeoVector2D(clip.Min())));
                                m_134.InsertNode(m_134.m_list.m_head, area);
                                m_11c.m_bounds.FUN_00607e90(area->m_18);
                            }
                        }
                    }
                    else
                        delete area;
                }
            }
            ++index;
        } while (--remaining);
    }

    unsigned short areaCount = (unsigned short)m_134.m_list.m_count;
    if (areaCount > 1)
    {
        for (unsigned short pass = (unsigned short)(areaCount - 1); pass != 0; --pass)
        {
            bool ordered = true;
            RHUnk00597a70 *first = *m_134.m_list.begin();
            unsigned short key = first->m_0 == 0 ? 0 :
                *(unsigned short *)((char *)first->m_0 + 0x15a);
            int index = 0;
            unsigned remaining = pass;
            do
            {
                int nextIndex = index + 1;
                RHUnk00597a70 *next = m_134.GetAt(nextIndex);
                unsigned short nextKey = *(unsigned short *)(next->m_0 + 0x15a);
                if (nextKey < key)
                {
                    RHUnk00597a70 *current = m_134.GetAt(index);
                    m_134.GetAt(nextIndex);
                    RHUnk00597a70 *saved = m_134.m_current.m_node->m_data;
                    m_134.m_current.m_node->m_data = current;
                    m_134.LocateCached(index);
                    m_134.m_current.m_node->m_data = saved;
                    ordered = false;
                }
                else
                    key = nextKey;
                index = nextIndex;
            } while (--remaining);
            if (ordered)
                break;
        }
    }
}

// FUNCTION: GAME 0x00595630
bool RHShadowPolygon::FUN_00595630(const SBGeoBoundingBox2D &box)
{
    SBGeoPoint2D corner;
    if (RHShadowField<RHUnk005fc3b0>(this, 0xc8).m_x > 0.0f)
    {
        if (RHShadowField<RHUnk005fc3b0>(this, 0xc8).m_y > 0.0f)
        {
            float y = box.ValueC();
            corner.m_x = box.Value0();
            corner.m_y = y;
            if (RHShadowField<RHUnk005fc3b0>(this, 0xc8).FUN_005fc680((const RHUnk005fc3b0 &)corner.Unk005fc110(RHShadowField<SBGeoPoint2D>(this, 0xb0)), 1.0f) < 0.0f)
                return false;
        }
        else if (RHShadowField<RHUnk005fc3b0>(this, 0xc8).FUN_005fc680((const RHUnk005fc3b0 &)box.Max().Unk005fc110(RHShadowField<SBGeoPoint2D>(this, 0xb0)), 1.0f) < 0.0f)
            return false;
    }
    else
    {
        if (RHShadowField<RHUnk005fc3b0>(this, 0xc8).m_y > 0.0f)
        {
            if (RHShadowField<RHUnk005fc3b0>(this, 0xc8).FUN_005fc680((const RHUnk005fc3b0 &)box.Min().Unk005fc110(RHShadowField<SBGeoPoint2D>(this, 0xb0)), 1.0f) < 0.0f)
                return false;
        }
        else
        {
            float y = box.Value4();
            corner.m_x = box.Value8();
            corner.m_y = y;
            if (RHShadowField<RHUnk005fc3b0>(this, 0xc8).FUN_005fc680((const RHUnk005fc3b0 &)corner.Unk005fc110(RHShadowField<SBGeoPoint2D>(this, 0xb0)), 1.0f) < 0.0f)
                return false;
        }
    }
    if (RHShadowField<RHUnk005fc3b0>(this, 0xd0).m_x > 0.0f)
    {
        if (RHShadowField<RHUnk005fc3b0>(this, 0xd0).m_y > 0.0f)
        {
            float y = box.Value4();
            corner.m_x = box.Value8();
            corner.m_y = y;
            if (RHShadowField<RHUnk005fc3b0>(this, 0xd0).FUN_005fc680((const RHUnk005fc3b0 &)corner.Unk005fc110(RHShadowField<SBGeoPoint2D>(this, 0xb0)), 1.0f) > 0.0f)
                return false;
        }
        else if (RHShadowField<RHUnk005fc3b0>(this, 0xd0).FUN_005fc680((const RHUnk005fc3b0 &)box.Min().Unk005fc110(RHShadowField<SBGeoPoint2D>(this, 0xb0)), 1.0f) > 0.0f)
            return false;
    }
    else
    {
        if (RHShadowField<RHUnk005fc3b0>(this, 0xd0).m_y > 0.0f)
        {
            if (RHShadowField<RHUnk005fc3b0>(this, 0xd0).FUN_005fc680((const RHUnk005fc3b0 &)box.Max().Unk005fc110(RHShadowField<SBGeoPoint2D>(this, 0xb0)), 1.0f) > 0.0f)
                return false;
        }
        else
        {
            float y = box.ValueC();
            corner.m_x = box.Value0();
            corner.m_y = y;
            if (RHShadowField<RHUnk005fc3b0>(this, 0xd0).FUN_005fc680((const RHUnk005fc3b0 &)corner.Unk005fc110(RHShadowField<SBGeoPoint2D>(this, 0xb0)), 1.0f) > 0.0f)
                return false;
        }
    }
    return true;
}

#include "RHSequenceManager.h"

// FUNCTION: GAME 0x005971f0
void RHShadowPolygon::FUN_005971f0()
{
    unsigned short count = (unsigned short)m_158.m_list.size();
    if (count > 0)
    {
        int index = 0;
        unsigned remaining = count;
        do
        {
            RHUnk005977e0 *area = (RHUnk005977e0 *)m_158.GetAt(index);
            undefined *field = area->m_0 + 0x4c;
            unsigned short limit = (unsigned short)area->m_10.m_list.size();
            for (unsigned short item = 0; item < limit; ++item)
            {
                RHShadowEdgeList *boundary = (RHShadowEdgeList *)area->m_10.GetAt(item);
                if (!FUN_0059e7e0(field, boundary))
                {
                    RHShadowEdgeList::Destroy(boundary);
                    reinterpret_cast<RHManagerListSeek<RHShadowEdgeList *, true, true, true> &>(area->m_10).Remove(item);
                    --item;
                    --limit;
                }
            }
            ++index;
        } while (--remaining != 0);
    }
}

// FUNCTION: GAME 0x005973f0
void RHShadowPolygon::FUN_005973f0()
{
    unsigned short count = (unsigned short)m_134.m_list.size();
    if (count > 0)
    {
        int index = 0;
        RHShadowPolygonList &projections = m_134;
        unsigned remaining = count;
        do
        {
            projections.FUN_005c8e40(index);
            delete *projections.m_current;
            ++index;
        } while (--remaining != 0);
    }
    m_134.ClearAll();

    count = (unsigned short)m_158.m_list.size();
    if (count > 0)
    {
        int index = 0;
        unsigned remaining = count;
        do
        {
            RHShadowPolygonList &areas = m_158;
            areas.FUN_005c8e40(index);
            RHUnk005977e0 *area = (RHUnk005977e0 *)*areas.m_current;
            unsigned short items = (unsigned short)area->m_10.m_list.size();
            if (items > 0)
            {
                RHShadowPolygonEraseList &boundaries = area->m_10;
                int item = 0;
                unsigned left = items;
                do
                {
                    boundaries.FUN_005c8e40(item);
                    RHShadowEdgeList::Destroy((RHShadowEdgeList *)*boundaries.m_current);
                    ++item;
                } while (--left != 0);
            }
            area->m_10.ClearAll();
            items = (unsigned short)area->m_34.m_list.size();
            if (items > 0)
            {
                RHShadowPolygonEraseList &projected = area->m_34;
                int item = 0;
                unsigned left = items;
                do
                {
                    projected.FUN_005c8e40(item);
                    delete (RHUnk00564020 *)*projected.m_current;
                    ++item;
                } while (--left != 0);
            }
            area->m_34.ClearAll();
            delete area;
            ++index;
        } while (--remaining != 0);
    }
    m_158.ClearNodes();
    m_190->FUN_0059f000();
    m_198.ClearNodes();
    m_1bc.ClearNodes();
    m_194->FUN_0059ec90();
    m_1e0.EraseAll();
}

// SYNTHETIC: GAME 0x00597690
// RHUnk00597a70::~RHUnk00597a70

// FUNCTION: GAME 0x005977e0
RHUnk005977e0::~RHUnk005977e0()
{
}

// FUNCTION: GAME 0x00597910
void RHShadowPolygon::FUN_00597910()
{
    m_190->FUN_0059f000();
    m_198.ClearNodes();
    m_1bc.ClearNodes();
    m_194->FUN_0059ec90();
    m_1e0.ClearNodes();
    unsigned short count = (unsigned short)m_158.m_list.size();
    if (count > 0)
    {
        RHShadowPolygonList &areas = m_158;
        int index = 0;
        unsigned remaining = count;
        do
        {
            areas.FUN_005c8e40(index);
            RHUnk005977e0 *area = (RHUnk005977e0 *)*areas.m_current;
            unsigned short itemCount = (unsigned short)area->m_34.m_list.size();
            if (itemCount > 0)
            {
                int item = 0;
                RHShadowPolygonEraseList &boundaries = area->m_34;
                unsigned items = itemCount;
                do
                {
                    boundaries.FUN_005c8e40(item);
                    delete (RHUnk00564020 *)*boundaries.m_current;
                    ++item;
                } while (--items != 0);
            }
            RHUnk005c9010Node *head = area->m_34.m_list.m_head;
            RHUnk005c9010Node *current = head->m_next;
            while (current != head)
            {
                RHUnk005c9010Node *node = current;
                current = current->m_next;
                node->m_prev->m_next = node->m_next;
                node->m_next->m_prev = node->m_prev;
                operator delete(node);
                --area->m_34.m_list.m_count;
            }
            area->m_34.m_dirty = true;
            ++index;
        } while (--remaining != 0);
    }
}

// Parked at 0.3162: unannotated park from the asymmetric-comparator era; residual scheduling/registers.
// STUB: GAME 0x00597a70
bool RHShadowPolygon::FUN_00597a70(RHUnk00597a70 *area)
{
    m_11c.m_14 = area;
    int &left = RHShadowField<int>(this, 0x17c);
    int &right = RHShadowField<int>(this, 0x180);
    int &top = m_184;
    int &bottom = m_188;
    left = (int)area->m_2c.m_p0.m_x;
    right = (int)area->m_2c.m_p1.m_x;
    top = (int)area->m_2c.m_p0.m_y;
    bottom = (int)area->m_2c.m_p1.m_y;
    if (*(undefined4 *)&m_8c == 0x3f000000)
    {
        if (left & 1)
            ++left;
        if (top & 1)
            ++top;
        if (right & 1)
            --right;
        if (bottom & 1)
            --bottom;
        if (right < left || bottom < top)
            return false;
    }
    float &height = RHShadowField<float>(this, 0xb8);
    RHShadowUnk005df9e0 *plane;
    if (area->m_0 == 0)
    {
        m_18c = 1;
        m_18e = 1;
        height = RHShadowField<float>(this, 0xac);
        plane = 0;
    }
    else
    {
        m_18c = 2;
        m_18e = 2;
        plane = (RHShadowUnk005df9e0 *)(area->m_0 + 0xa8);
        height = RHShadowField<float>(this, 0xac) - plane->FUN_005df9e0(
            RHShadowField<float>(this, 0xa4), RHShadowField<float>(this, 0xa8));
        plane = (RHShadowUnk005df9e0 *)(RHShadowField<RHUnk00597a70 *>(this, 0x130)->m_0 + 0xa8);
    }
    unsigned short count = (unsigned short)m_158.m_list.size();
    if (height <= 0.0f)
    {
        height -= 40.0f;
        for (unsigned short index = 0; index < count; ++index)
        {
            RHUnk005977e0 *obstacle = (RHUnk005977e0 *)m_158[index];
            undefined *object = obstacle->m_0;
            if (RHShadowField<undefined>(obstacle, 0x0b) && FUN_0059b6b0(object, plane))
            {
                FUN_0059c720(obstacle, plane);
                if (!ProjectObstacleUp(obstacle, plane))
                    return false;
            }
        }
        return true;
    }
    if (plane == 0)
    {
        for (unsigned short index = 0; index < count; ++index)
        {
            m_158.FUN_005c8e40(index);
            RHUnk005977e0 *obstacle = (RHUnk005977e0 *)*m_158.m_current;
            undefined *object = obstacle->m_0;
            if (RHShadowField<undefined>(obstacle, 0x0a))
            {
                FUN_0059d5b0(obstacle);
                if (!FUN_00598230(obstacle, 0, false))
                    return false;
            }
            height -= 40.0f;
            bool above = height > 0.0f;
            unsigned remaining = (unsigned short)obstacle->m_34.m_list.size();
            while (remaining != 0)
            {
                obstacle->m_34.FUN_005c8e40(0);
                delete (RHUnk00564020 *)*obstacle->m_34.m_current;
                RHUnk005c9010Node *node = obstacle->m_34.m_list.m_head->m_next;
                node->m_prev->m_next = node->m_next;
                node->m_next->m_prev = node->m_prev;
                operator delete(node);
                --obstacle->m_34.m_list.m_count;
                obstacle->m_34.m_dirty = true;
                --remaining;
            }
            if (above)
            {
                if (RHShadowField<undefined>(obstacle, 0x0a) && FUN_0059b1f0(object))
                {
                    FUN_0059d7f0(obstacle);
                    if (!FUN_00598230(obstacle, 0, true))
                        return false;
                }
            }
            else if (RHShadowField<undefined>(obstacle, 0x0b) && FUN_0059b380(object))
            {
                FUN_0059ce90(obstacle);
                if (!ProjectObstacleUp(obstacle, 0))
                    return false;
            }
            height += 40.0f;
        }
        return true;
    }
    for (unsigned short index = 0; index < count; ++index)
    {
        m_158.FUN_005c8e40(index);
        RHUnk005977e0 *obstacle = (RHUnk005977e0 *)*m_158.m_current;
        undefined *object = obstacle->m_0;
        if (RHShadowField<undefined>(obstacle, 0x0a) && object != area->m_0)
        {
            FUN_0059b850(obstacle, plane);
            if (!FUN_00598230(obstacle, plane, false))
                return false;
        }
        height -= 40.0f;
        bool above = height > 0.0f;
        unsigned remaining = (unsigned short)obstacle->m_34.m_list.size();
        while (remaining != 0)
        {
            delete (RHUnk00564020 *)obstacle->m_34[0];
            RHUnk005c9010Node *node = obstacle->m_34.m_list.m_head->m_next;
            node->m_prev->m_next = node->m_next;
            node->m_next->m_prev = node->m_prev;
            operator delete(node);
            --obstacle->m_34.m_list.m_count;
            obstacle->m_34.m_dirty = true;
            --remaining;
        }
        if (above)
        {
            if (RHShadowField<undefined>(obstacle, 0x0a) && object != area->m_0 && FUN_0059b510(object, plane))
            {
                FUN_0059bfb0(obstacle, plane);
                if (!FUN_00598230(obstacle, plane, true))
                    return false;
            }
        }
        else if (RHShadowField<undefined>(obstacle, 0x0b) && object != area->m_0 && FUN_0059b6b0(object, plane))
        {
            FUN_0059c720(obstacle, plane);
            if (!ProjectObstacleUp(obstacle, plane))
                return false;
        }
        height += 40.0f;
    }
    return true;
}

// FUNCTION: GAME 0x00598230
bool RHShadowPolygon::FUN_00598230(RHUnk005977e0 *area, RHShadowUnk005df9e0 *plane, bool limit)
{
    SBGeoVector2D direction;
    SBGeoPoint2D from;
    SBGeoPoint2D to;
    SBGeoPoint2D previousProjected;
    SBGeoPoint2D currentProjected;
    SBGeoPoint2D spare;
    SBGeoPoint2D crossing;
    SBGeoPoint2D lastBoundary;
    SBGeoPoint2D firstBoundary;
    RHUnk00613e90 previous;
    RHUnk00613e90 current;
    SBGeoPoint2D spareEnd;
    unsigned short count = (unsigned short)area->m_34.m_list.size();
    if (count > 0)
    {
        RHShadowProjectionList &projections = area->m_34;
        int index = 0;
        unsigned remaining = count;
        do
        {
            RHShadowProjection *points = projections.ProjectionAt(index);
            if (FUN_0059e9b0(points))
            {
                unsigned short items = (unsigned short)points->size();
                previous = points->back();
                unsigned char previousState = FUN_005994f0(previous, previousProjected, true, true);
                bool closeBoundary;
                unsigned char side;
                unsigned char firstSide;
                unsigned char nextSide;
                switch (previousState)
                {
                case 0:
                    FUN_0059e780(from, previousProjected, plane);
                    closeBoundary = false;
                    break;
                case 1:
                case 2:
                case 3:
                    closeBoundary = true;
                    side = 0;
                    break;
                }
                if (items > 0)
                {
                    int item = 0;
                    unsigned left = items;
                    do
                    {
                        current = points->GetAt(item);
                        unsigned char currentState;
                        switch (previousState)
                        {
                        case 0:
                            currentState = FUN_005994f0(current, currentProjected, true, true);
                            switch (currentState)
                            {
                            case 0:
                                FUN_0059e780(to, currentProjected, plane);
                                FUN_00599920(from, to, limit);
                                from = to;
                                break;
                            case 1:
                                side = FUN_0059afc0(crossing, previousProjected, currentProjected.Unk005fc110(previousProjected));
                                FUN_0059e780(to, crossing, plane);
                                FUN_00599920(from, to, limit);
                                from = to;
                                lastBoundary = to;
                                break;
                            case 2:
                                side = FUN_0059afc0(crossing, previousProjected, previousProjected.Unk005fc110(currentProjected));
                                FUN_0059e780(to, crossing, plane);
                                FUN_00599920(from, to, limit);
                                from = to;
                                lastBoundary = to;
                                break;
                            case 3:
                                direction.Set(current.x - m_b0.m_x, current.y - m_b0.m_y);
                                side = FUN_0059afc0(crossing, previousProjected, direction);
                                FUN_0059e780(to, crossing, plane);
                                FUN_00599920(from, to, limit);
                                from = to;
                                lastBoundary = to;
                                break;
                            }
                            break;
                        case 1:
                            currentState = FUN_005994f0(current, currentProjected, true, true);
                            if (currentState == 0)
                            {
                                if (side == 0)
                                {
                                    side = FUN_0059afc0(crossing, currentProjected, previousProjected.Unk005fc110(currentProjected));
                                    FUN_0059e780(from, crossing, plane);
                                    FUN_0059e780(to, currentProjected, plane);
                                    FUN_00599920(from, to, limit);
                                    firstBoundary = from;
                                    from = to;
                                    firstSide = side;
                                }
                                else
                                {
                                    nextSide = FUN_0059afc0(crossing, currentProjected, previousProjected.Unk005fc110(currentProjected));
                                    FUN_0059e780(to, crossing, plane);
                                    FUN_0059a950(from, side, to, nextSide, limit);
                                    side = nextSide;
                                    from = to;
                                    FUN_0059e780(to, currentProjected, plane);
                                    FUN_00599920(from, to, limit);
                                    from = to;
                                }
                            }
                            break;
                        case 2:
                            currentState = FUN_005994f0(current, currentProjected, true, true);
                            if (currentState == 0)
                            {
                                if (side == 0)
                                {
                                    side = FUN_0059afc0(crossing, currentProjected, currentProjected.Unk005fc110(previousProjected));
                                    FUN_0059e780(from, crossing, plane);
                                    FUN_0059e780(to, currentProjected, plane);
                                    FUN_00599920(from, to, limit);
                                    firstBoundary = from;
                                    from = to;
                                    firstSide = side;
                                }
                                else
                                {
                                    nextSide = FUN_0059afc0(crossing, currentProjected, currentProjected.Unk005fc110(previousProjected));
                                    FUN_0059e780(to, crossing, plane);
                                    FUN_0059a950(from, side, to, nextSide, limit);
                                    side = nextSide;
                                    from = to;
                                    FUN_0059e780(to, currentProjected, plane);
                                    FUN_00599920(from, to, limit);
                                    from = to;
                                }
                            }
                            break;
                        case 3:
                            currentState = FUN_005994f0(current, currentProjected, true, true);
                            if (currentState == 0)
                            {
                                if (side == 0)
                                {
                                    side = FUN_0059afc0(crossing, currentProjected, currentProjected.Unk005fc110(m_b0));
                                    FUN_0059e780(from, crossing, plane);
                                    FUN_0059e780(to, currentProjected, plane);
                                    FUN_00599920(from, to, limit);
                                    firstBoundary = from;
                                    from = to;
                                    firstSide = side;
                                }
                                else
                                {
                                    direction.Set(previous.x - m_b0.m_x, previous.y - m_b0.m_y);
                                    nextSide = FUN_0059afc0(crossing, currentProjected, direction);
                                    FUN_0059e780(to, crossing, plane);
                                    FUN_0059a950(from, side, to, nextSide, limit);
                                    side = nextSide;
                                    from = to;
                                    FUN_0059e780(to, currentProjected, plane);
                                    FUN_00599920(from, to, limit);
                                    from = to;
                                }
                            }
                            break;
                        }
                        previousState = currentState;
                        previous = current;
                        previousProjected = currentProjected;
                        ++item;
                    } while (--left != 0);
                }
                if (closeBoundary)
                    FUN_0059a950(lastBoundary, side, firstBoundary, firstSide, limit);
            }
            ++index;
        } while (--remaining != 0);
    }
    return true;
}

// FUNCTION: GAME 0x00598b90
bool RHShadowPolygon::ProjectObstacleUp(RHUnk005977e0 *obstacle, RHShadowUnk005df9e0 *plane)
{
    SBGeoVector2D direction;
    SBGeoPoint2D from;
    SBGeoPoint2D to;
    SBGeoPoint2D previousProjected;
    SBGeoPoint2D currentProjected;
    SBGeoPoint2D spare;
    SBGeoPoint2D crossing;
    SBGeoPoint2D lastBoundary;
    SBGeoPoint2D firstBoundary;
    RHUnk00613e90 previous;
    RHUnk00613e90 current;
    SBGeoPoint2D spareEnd;
    unsigned short count = (unsigned short)obstacle->m_34.m_list.size();
    if (count > 0)
    {
        RHShadowProjectionList &projections = obstacle->m_34;
        int index = 0;
        unsigned remaining = count;
        do
        {
            RHShadowProjection *points = projections.ProjectionAt(index);
            if (FUN_0059e9b0(points))
            {
                int items = points->size();
                previous = points->front();
                unsigned char previousState = FUN_005994f0(previous, previousProjected, true, false);
                bool closeBoundary;
                unsigned char side;
                unsigned char firstSide;
                unsigned char nextSide;
                switch (previousState)
                {
                case 0:
                    FUN_0059e780(from, previousProjected, plane);
                    closeBoundary = false;
                    break;
                case 1:
                case 2:
                case 3:
                    closeBoundary = true;
                    side = 0;
                    break;
                }
                short last = (short)(items - 1);
                if (last >= 0)
                {
                    int item = (unsigned short)last;
                    unsigned left = last + 1;
                    do
                    {
                        current = points->GetAt(item);
                        unsigned char currentState;
                        switch (previousState)
                        {
                        case 0:
                            currentState = FUN_005994f0(current, currentProjected, true, false);
                            switch (currentState)
                            {
                            case 0:
                                FUN_0059e780(to, currentProjected, plane);
                                FUN_00599920(from, to, true);
                                from = to;
                                break;
                            case 1:
                                side = FUN_0059afc0(crossing, previousProjected, currentProjected.Unk005fc110(previousProjected));
                                FUN_0059e780(to, crossing, plane);
                                FUN_00599920(from, to, true);
                                from = to;
                                lastBoundary = to;
                                break;
                            case 2:
                                side = FUN_0059afc0(crossing, previousProjected, previousProjected.Unk005fc110(currentProjected));
                                FUN_0059e780(to, crossing, plane);
                                FUN_00599920(from, to, true);
                                from = to;
                                lastBoundary = to;
                                break;
                            case 3:
                                direction.Set(current.x - m_b0.m_x, current.y - m_b0.m_y);
                                side = FUN_0059afc0(crossing, previousProjected, direction);
                                FUN_0059e780(to, crossing, plane);
                                FUN_00599920(from, to, true);
                                from = to;
                                lastBoundary = to;
                                break;
                            }
                            break;
                        case 1:
                            currentState = FUN_005994f0(current, currentProjected, true, false);
                            if (currentState == 0)
                            {
                                if (side == 0)
                                {
                                    side = FUN_0059afc0(crossing, currentProjected, previousProjected.Unk005fc110(currentProjected));
                                    FUN_0059e780(from, crossing, plane);
                                    FUN_0059e780(to, currentProjected, plane);
                                    FUN_00599920(from, to, true);
                                    firstBoundary = from;
                                    from = to;
                                    firstSide = side;
                                }
                                else
                                {
                                    nextSide = FUN_0059afc0(crossing, currentProjected, previousProjected.Unk005fc110(currentProjected));
                                    FUN_0059e780(to, crossing, plane);
                                    FUN_0059a950(from, side, to, nextSide, true);
                                    side = nextSide;
                                    from = to;
                                    FUN_0059e780(to, currentProjected, plane);
                                    FUN_00599920(from, to, true);
                                    from = to;
                                }
                            }
                            break;
                        case 2:
                            currentState = FUN_005994f0(current, currentProjected, true, false);
                            if (currentState == 0)
                            {
                                if (side == 0)
                                {
                                    side = FUN_0059afc0(crossing, currentProjected, currentProjected.Unk005fc110(previousProjected));
                                    FUN_0059e780(from, crossing, plane);
                                    FUN_0059e780(to, currentProjected, plane);
                                    FUN_00599920(from, to, true);
                                    firstBoundary = from;
                                    from = to;
                                    firstSide = side;
                                }
                                else
                                {
                                    nextSide = FUN_0059afc0(crossing, currentProjected, currentProjected.Unk005fc110(previousProjected));
                                    FUN_0059e780(to, crossing, plane);
                                    FUN_0059a950(from, side, to, nextSide, true);
                                    side = nextSide;
                                    from = to;
                                    FUN_0059e780(to, currentProjected, plane);
                                    FUN_00599920(from, to, true);
                                    from = to;
                                }
                            }
                            break;
                        case 3:
                            currentState = FUN_005994f0(current, currentProjected, true, false);
                            if (currentState == 0)
                            {
                                if (side == 0)
                                {
                                    side = FUN_0059afc0(crossing, currentProjected, currentProjected.Unk005fc110(previousProjected));
                                    FUN_0059e780(from, crossing, plane);
                                    FUN_0059e780(to, currentProjected, plane);
                                    FUN_00599920(from, to, true);
                                    firstBoundary = from;
                                    from = to;
                                    firstSide = side;
                                }
                                else
                                {
                                    direction.Set(previous.x - m_b0.m_x, previous.y - m_b0.m_y);
                                    nextSide = FUN_0059afc0(crossing, currentProjected, direction);
                                    FUN_0059e780(to, crossing, plane);
                                    FUN_0059a950(from, side, to, nextSide, true);
                                    side = nextSide;
                                    from = to;
                                    FUN_0059e780(to, currentProjected, plane);
                                    FUN_00599920(from, to, true);
                                    from = to;
                                }
                            }
                            break;
                        }
                        previousState = currentState;
                        previous = current;
                        previousProjected = currentProjected;
                        --item;
                    } while (--left != 0);
                }
                if (closeBoundary)
                    FUN_0059a950(lastBoundary, side, firstBoundary, firstSide, true);
            }
            ++index;
        } while (--remaining != 0);
    }
    return true;
}

// Parked: VC6 keeps the second shared `return 1` EH tail (target keeps the first, after the above-branch range check).
// STUB: GAME 0x005994f0
unsigned char RHShadowPolygon::FUN_005994f0(const RHUnk00613e90 &point, SBGeoPoint2D &out, bool project, bool above)
{
    if (point.m_8 != 0.0f)
    {
        float height = point.m_8 - m_b8;
        if (height < 0.5f && height > -0.5f)
            return 3;
        if (above)
        {
            if (point.m_8 > 0.0f)
            {
                if (point.m_8 > m_b8)
                {
                    if (project)
                        out = RHShadowField<SBGeoPoint2D>(this, 0xb0).Unk005fc190(operator*(m_b8 / (m_b8 - point.m_8), SBGeoVector2D(point.m_0 - m_a4.m_0, point.m_4 - m_a4.m_4)));
                    return 2;
                }
                if (point.m_8 < m_b8)
                {
                    out = RHShadowField<SBGeoPoint2D>(this, 0xb0).Unk005fc190(operator*(m_b8 / (m_b8 - point.m_8), SBGeoVector2D(point.m_0 - m_a4.m_0, point.m_4 - m_a4.m_4)));
                    float offset = out.m_x - RHShadowField<SBGeoPoint2D>(this, 0xb0).m_x;
                    if (offset > 10000.0f || offset < -10000.0f)
                        return 1;
                    return 0;
                }
            }
        }
        else if (point.m_8 < 0.0f)
        {
            if (point.m_8 < m_b8)
            {
                if (project)
                    out = RHShadowField<SBGeoPoint2D>(this, 0xb0).Unk005fc190(operator*(m_b8 / (m_b8 - point.m_8), SBGeoVector2D(point.m_0 - m_a4.m_0, point.m_4 - m_a4.m_4)));
                return 2;
            }
            if (point.m_8 > m_b8)
            {
                out = RHShadowField<SBGeoPoint2D>(this, 0xb0).Unk005fc190(operator*(m_b8 / (m_b8 - point.m_8), SBGeoVector2D(point.m_0 - m_a4.m_0, point.m_4 - m_a4.m_4)));
                float offset = out.m_x - RHShadowField<SBGeoPoint2D>(this, 0xb0).m_x;
                if (offset > 10000.0f || offset < -10000.0f)
                    return 1;
                return 0;
            }
        }
    }
    out.Set(point.m_0, point.m_4);
    return 0;
}

// STUB: GAME 0x00599920
void RHShadowPolygon::FUN_00599920(const SBGeoPoint2D &a, const SBGeoPoint2D &b, bool limit)
{
    bool reversed;
    int x0;
    int y0;
    int x1;
    int y1;
    if (a.m_x > b.m_x)
    {
        reversed = true;
        x0 = (int)b.m_x;
        y0 = (int)b.m_y;
        x1 = (int)a.m_x;
        y1 = (int)a.m_y;
    }
    else
    {
        reversed = false;
        x0 = (int)a.m_x;
        y0 = (int)a.m_y;
        x1 = (int)b.m_x;
        y1 = (int)b.m_y;
    }
    if (x0 > m_180 || x1 < m_17c || x0 == x1)
        return;
    if (y0 > m_188 && y1 > m_188)
        return;
    if (y0 <= m_184 && y1 <= m_184)
    {
        if (x0 <= m_17c)
        {
            if (reversed)
            {
                if (limit)
                    --m_18e;
                else
                    --m_18c;
            }
            else
            {
                if (limit)
                    ++m_18e;
                else
                    ++m_18c;
            }
        }
        else
        {
            RHShadowEvent *event = m_194->FUN_0059ee30();
            event->m_limit = limit;
            event->m_4 = 1;
            event->m_10 = x0;
            event->m_8 = reversed ? 4 : 3;
            FUN_0059eab0(event);
        }
        if (x1 <= m_180)
        {
            RHShadowEvent *event = m_194->FUN_0059ee30();
            event->m_limit = limit;
            event->m_10 = x1;
            event->m_4 = 1;
            event->m_8 = reversed ? 3 : 4;
            FUN_0059eab0(event);
        }
        return;
    }
    int rise = y1 - y0;
    int run = x1 - x0;
    RHShadowIterator *iterator;
    if (rise <= 0x7fff && rise >= -0x7fff)
    {
        iterator = m_190->FUN_0059f1a0();
        m_198.InsertIteratorLastCopy(iterator);
        iterator->m_2 = limit;
        iterator->m_0 = reversed;
        iterator->m_1 = false;
        iterator->m_4 = x0;
        iterator->m_8 = y0;
        iterator->m_c = x1;
        iterator->m_10 = y1;
        iterator->m_18 = (rise << 16) / run;
    }
    else if (a.m_y < 0.0f)
    {
        RHMobileUnk006100e0 line(SBGeoPoint2D(0.0f, 0.0f), SBGeoPoint2D(0.0f, 0.0f));
        line.SBGeoPoint2D::operator=(a);
        line.Second() = b;
        float x = line.FUN_006104f0(0.0f);
        FUN_00599920(SBGeoPoint2D(a.m_x, 0.0f), SBGeoPoint2D(x, 0.0f), limit);
        FUN_00599920(SBGeoPoint2D(x, 0.0f), b, limit);
        return;
    }
    else if (a.m_y > 1000.0f)
    {
        RHMobileUnk006100e0 line(SBGeoPoint2D(0.0f, 0.0f), SBGeoPoint2D(0.0f, 0.0f));
        line.SBGeoPoint2D::operator=(a);
        line.Second() = b;
        FUN_00599920(SBGeoPoint2D(line.FUN_006104f0(1000.0f), 1000.0f), b, limit);
        return;
    }
    else if (b.m_y < 0.0f)
    {
        RHMobileUnk006100e0 line(SBGeoPoint2D(0.0f, 0.0f), SBGeoPoint2D(0.0f, 0.0f));
        line.SBGeoPoint2D::operator=(a);
        line.Second() = b;
        float x = line.FUN_006104f0(0.0f);
        FUN_00599920(a, SBGeoPoint2D(x, 0.0f), limit);
        FUN_00599920(SBGeoPoint2D(x, 0.0f), SBGeoPoint2D(b.m_x, 0.0f), limit);
        return;
    }
    else if (b.m_y > 1000.0f)
    {
        RHMobileUnk006100e0 line(SBGeoPoint2D(0.0f, 0.0f), SBGeoPoint2D(0.0f, 0.0f));
        line.SBGeoPoint2D::operator=(a);
        line.Second() = b;
        FUN_00599920(a, SBGeoPoint2D(line.FUN_006104f0(1000.0f), 1000.0f), limit);
        return;
    }
    if (x0 <= m_17c)
    {
        iterator->m_14 = (m_17c - x0) * iterator->m_18 + (y0 << 16);
        m_1bc.InsertIteratorLastCopy(iterator);
    }
    else
    {
        iterator->m_14 = y0 << 16;
        RHShadowEvent *event = m_194->FUN_0059ee30();
        event->m_limit = limit;
        event->m_10 = x0;
        event->m_c = iterator;
        event->m_4 = 0;
        event->m_8 = 3;
        FUN_0059eab0(event);
    }
    if (x1 < m_180)
    {
        RHShadowEvent *event = m_194->FUN_0059ee30();
        event->m_limit = limit;
        event->m_c = iterator;
        event->m_10 = x1;
        event->m_4 = 0;
        event->m_8 = 4;
        FUN_0059eab0(event);
    }
}

// FUNCTION: GAME 0x0059a770
void RHShadowPolygon::FUN_0059a770(const SBGeoPoint2D &a, const SBGeoPoint2D &b)
{
    bool reversed;
    int x0;
    int y0;
    int x1;
    int y1;
    if (a.m_x > b.m_x)
    {
        reversed = false;
        x0 = (int)b.m_x;
        y0 = (int)b.m_y;
        x1 = (int)a.m_x;
        y1 = (int)a.m_y;
    }
    else
    {
        reversed = true;
        x0 = (int)a.m_x;
        y0 = (int)a.m_y;
        x1 = (int)b.m_x;
        y1 = (int)b.m_y;
    }
    if (x0 == x1)
        return;
    RHShadowIterator *iterator = m_190->FUN_0059f1a0();
    m_198.InsertLast((RHUnk00597a70 *)iterator);
    iterator->m_0 = reversed;
    iterator->m_1 = true;
    iterator->m_2 = true;
    iterator->m_4 = x0;
    iterator->m_8 = y0;
    iterator->m_c = x1;
    iterator->m_10 = y1;
    iterator->m_18 = ((y1 - y0) << 16) / (x1 - x0);
    if (x0 <= m_17c)
    {
        iterator->m_14 = (m_17c - x0) * iterator->m_18 + (y0 << 16);
        m_1bc.InsertLast((RHUnk00597a70 *)iterator);
    }
    else
    {
        iterator->m_14 = y0 << 16;
        RHShadowEvent *event = m_194->FUN_0059ee30();
        event->m_c = iterator;
        event->m_10 = x0;
        event->m_4 = 0;
        event->m_8 = 3;
        FUN_0059eab0(event);
    }
    if (x1 <= m_180)
    {
        RHShadowEvent *event = m_194->FUN_0059ee30();
        event->m_c = iterator;
        event->m_10 = x1;
        event->m_4 = 0;
        event->m_8 = 4;
        FUN_0059eab0(event);
    }
}

extern float g_unk0x006774cc;

// FUNCTION: GAME 0x0059a950
void RHShadowPolygon::FUN_0059a950(SBGeoPoint2D &a, unsigned char &sideA, SBGeoPoint2D &b, unsigned char &sideB, bool limit)
{
    switch (sideA)
    {
    case 1:
        switch (sideB)
        {
        case 1:
        {
            double x = b.m_x;
            x += g_unk0x006774cc;
            if ((float)x >= a.m_x)
                FUN_00599920(a, b, limit);
            else
            {
                FUN_00599920(a, SBGeoPoint2D(m_11c.m_14->m_2c.Value8(), m_11c.m_14->m_2c.Value4()), limit);
                FUN_00599920(m_11c.m_14->m_2c.m_p0, b, limit);
            }
            break;
        }
        case 2:
        case 4:
        case 8:
            FUN_00599920(a, SBGeoPoint2D(m_11c.m_14->m_2c.Value8(), m_11c.m_14->m_2c.Value4()), limit);
            break;
        }
        break;
    case 2:
        switch (sideB)
        {
        case 1:
            FUN_00599920(m_11c.m_14->m_2c.m_p0, b, limit);
            break;
        case 2:
            if (a.m_y - g_unk0x006774cc > b.m_y)
                FUN_00599920(m_11c.m_14->m_2c.m_p0,
                    SBGeoPoint2D(m_11c.m_14->m_2c.Value8(), m_11c.m_14->m_2c.Value4()), limit);
            break;
        }
        break;
    case 4:
        switch (sideB)
        {
        case 1:
            FUN_00599920(m_11c.m_14->m_2c.m_p0, b, limit);
            break;
        case 2:
            FUN_00599920(m_11c.m_14->m_2c.m_p0,
                SBGeoPoint2D(m_11c.m_14->m_2c.Value8(), m_11c.m_14->m_2c.Value4()), limit);
            break;
        case 4:
        {
            double x = a.m_x;
            x += g_unk0x006774cc;
            if ((float)x < b.m_x)
                FUN_00599920(m_11c.m_14->m_2c.m_p0,
                    SBGeoPoint2D(m_11c.m_14->m_2c.Value8(), m_11c.m_14->m_2c.Value4()), limit);
            break;
        }
        }
        break;
    case 8:
        switch (sideB)
        {
        case 1:
            FUN_00599920(m_11c.m_14->m_2c.m_p0, b, limit);
            break;
        case 2:
        case 4:
            FUN_00599920(m_11c.m_14->m_2c.m_p0,
                SBGeoPoint2D(m_11c.m_14->m_2c.Value8(), m_11c.m_14->m_2c.Value4()), limit);
            break;
        case 8:
        {
            double y = a.m_y;
            y += g_unk0x006774cc;
            if ((float)y < b.m_y)
                FUN_00599920(m_11c.m_14->m_2c.m_p0,
                    SBGeoPoint2D(m_11c.m_14->m_2c.Value8(), m_11c.m_14->m_2c.Value4()), limit);
            break;
        }
        }
        break;
    }
}

void EmitRHShadowBoundary(RHShadowPolygon *polygon, SBGeoPoint2D &a, unsigned char &sideA,
    SBGeoPoint2D &b, unsigned char &sideB)
{
    polygon->FUN_0059a950(a, sideA, b, sideB, false);
}

// Parked 93.57%: VC6 stores the list count before the dirty flag and loads x1 straight into ecx (target: dirty first, x1 via eax copy).
// STUB: GAME 0x0059ada0
void RHShadowPolygon::FUN_0059ada0(const SBGeoPoint2D &a, long alphaA, const SBGeoPoint2D &b, long alphaB)
{
    bool reversed;
    int x0;
    int y0;
    int x1;
    int y1;
    if (a.m_x > b.m_x)
    {
        reversed = false;
        x0 = (int)b.m_x;
        y0 = (int)b.m_y;
        x1 = (int)a.m_x;
        y1 = (int)a.m_y;
        long swap = alphaA;
        alphaA = alphaB;
        alphaB = swap;
    }
    else
    {
        reversed = true;
        x0 = (int)a.m_x;
        y0 = (int)a.m_y;
        x1 = (int)b.m_x;
        y1 = (int)b.m_y;
    }
    if (x0 == x1 || x0 > m_180 || x1 <= m_17c)
        return;
    RHShadowAlphaIterator *iterator = (RHShadowAlphaIterator *)m_190->FUN_0059f1a0();
    m_198.InsertLast((RHUnk00597a70 *)iterator);
    iterator->m_0 = reversed;
    iterator->m_1 = false;
    iterator->m_4 = x0;
    iterator->m_8 = y0;
    iterator->m_c = x1;
    iterator->m_10 = y1;
    iterator->m_18 = ((y1 - y0) << 16) / (x1 - x0);
    iterator->m_20 = ((alphaB - alphaA) << 16) / (x1 - x0);
    iterator->m_1c = alphaA << 16;
    if (x0 <= m_17c)
    {
        iterator->m_14 = (m_17c - x0) * iterator->m_18 + (y0 << 16);
        iterator->m_1c += (m_17c - x0) * iterator->m_20;
        if (reversed)
            m_204 = iterator;
        else
            m_208 = iterator;
    }
    else
    {
        iterator->m_14 = y0 << 16;
        iterator->m_1c = alphaA << 16;
        RHShadowEvent *event = m_194->FUN_0059ee30();
        event->m_c = iterator;
        event->m_10 = x0;
        event->m_4 = 2;
        if (reversed)
            event->m_8 = 3;
        else
            event->m_8 = 4;
        FUN_0059eab0(event);
    }
}

// Parked 96.10%: VC6 slots the line ctor's two temporaries above the unused point local (target: below).
// STUB: GAME 0x0059afc0
unsigned char RHShadowPolygon::FUN_0059afc0(SBGeoPoint2D &out, SBGeoPoint2D &in, SBGeoPoint2D &direction)
{
    RHMobileUnk006100e0 line(SBGeoPoint2D(0.0f, 0.0f), SBGeoPoint2D(0.0f, 0.0f));
    SBGeoPoint2D result;
    line.SBGeoPoint2D::operator=(in);
    line.FUN_00610160(direction);
    unsigned char side = FUN_0059ec40(&in, &direction);
    float x;
    float y;
    for (;;)
    {
        switch (side)
        {
        case 1:
        {
            y = Bounds().Value4() - 100.0f;
            x = line.FUN_006104f0(y);
            out.m_x = x;
            out.m_y = y;
            if (x > Bounds().Value8() + 1000.0f)
                side = 2;
            else if (x < Bounds().Value0() - 1000.0f)
                side = 8;
            else
                return side;
            break;
        }
        case 2:
        {
            x = RHShadowField<float>(this, 0xb0) + 10000.0f;
            y = line.FUN_00610520(x);
            out.m_x = x;
            out.m_y = y;
            return side;
        }
        case 4:
        {
            y = Bounds().ValueC();
            y += 100.0f;
            x = line.FUN_006104f0(y);
            out.m_x = x;
            out.m_y = y;
            if (x > Bounds().Value8() + 1000.0f)
                side = 2;
            else if (x < Bounds().Value0() - 1000.0f)
                side = 8;
            else
                return side;
            break;
        }
        case 8:
        {
            x = RHShadowField<float>(this, 0xb0) - 10000.0f;
            y = line.FUN_00610520(x);
            out.m_x = x;
            out.m_y = y;
            return side;
        }
        }
    }
}

// FUNCTION: GAME 0x0059b1f0
bool RHShadowPolygon::FUN_0059b1f0(undefined *object)
{
    RHShadowSight *sight = (RHShadowSight *)object;
    unsigned short count = (unsigned short)sight->m_4c.size();
    for (unsigned short index = 0; index < count; ++index)
    {
        sight->m_4c.Locate(index);
        RHShadowVertex vertex = *(RHShadowVertex *)&sight->m_4c.m_current.m_node->m_data;
        if (vertex.m_08 >= 40.0f)
            return true;
    }
    return false;
}

// FUNCTION: GAME 0x0059b380
bool RHShadowPolygon::FUN_0059b380(undefined *object)
{
    RHShadowSight *sight = (RHShadowSight *)object;
    unsigned short count = (unsigned short)sight->m_4c.size();
    for (unsigned short index = 0; index < count; ++index)
    {
        sight->m_4c.Locate(index);
        RHShadowVertex vertex = *(RHShadowVertex *)&sight->m_4c.m_current.m_node->m_data;
        if (40.0f >= vertex.m_0c)
            return true;
    }
    return false;
}

// FUNCTION: GAME 0x0059b510
bool RHShadowPolygon::FUN_0059b510(undefined *object, RHShadowUnk005df9e0 *plane)
{
    RHShadowSight *sight = (RHShadowSight *)object;
    unsigned short count = (unsigned short)sight->m_4c.size();
    for (unsigned short index = 0; index < count; ++index)
    {
        sight->m_4c.Locate(index);
        RHShadowVertex vertex = *(RHShadowVertex *)&sight->m_4c.m_current.m_node->m_data;
        if (plane->FUN_005df9e0(vertex.m_00, vertex.m_04) + 40.0f <= vertex.m_08)
            return true;
    }
    return false;
}

// FUNCTION: GAME 0x0059b6b0
bool RHShadowPolygon::FUN_0059b6b0(undefined *object, RHShadowUnk005df9e0 *plane)
{
    RHShadowSight *sight = (RHShadowSight *)object;
    unsigned short count = (unsigned short)sight->m_4c.size();
    for (unsigned short index = 0; index < count; ++index)
    {
        sight->m_4c.Locate(index);
        RHShadowVertex vertex = *(RHShadowVertex *)&sight->m_4c.m_current.m_node->m_data;
        if (plane->FUN_005df9e0(vertex.m_00, vertex.m_04) + 40.0f >= vertex.m_0c)
            return true;
    }
    return false;
}

// STUB: GAME 0x0059b850
void RHShadowPolygon::FUN_0059b850(RHUnk005977e0 *area, RHShadowUnk005df9e0 *plane)
{
    SBGeoVector2D direction;
    RHUnk00613e90 first;
    RHUnk00613e90 current;
    RHUnk00613e90 previous;
    RHShadowPolygonList &vertices = *(RHShadowPolygonList *)&((RHShadowSight *)area->m_0)->m_4c;
    unsigned short count = (unsigned short)area->m_10.m_list.size();
    if (count > 0)
    {
        int index = 0;
        unsigned remaining = count;
        do
        {
            RHShadowPolygonEraseList &boundaries = area->m_10;
            boundaries.FUN_005c8e40(index);
            RHShadowEdgeList *edges = (RHShadowEdgeList *)*boundaries.m_current;
            RHShadowProjection *projection = new RHShadowProjection;
            unsigned short items = (unsigned short)edges->size();
            bool previousUpper = edges->back().upper;
            unsigned short previousVertex = edges->back().vertex;
            previous.m_0 = vertices.VertexAt(previousVertex).m_00;
            previous.m_4 = vertices.VertexAt(previousVertex).m_04;
            if (previousUpper)
                previous.m_8 = vertices.VertexAt(previousVertex).m_08;
            else
                previous.m_8 = vertices.VertexAt(previousVertex).m_0c;
            first = previous;
            float previousHeight = plane->FUN_005df9e0(previous.m_0, previous.m_4);
            bool previousAbove = previous.m_8 >= previousHeight;
            if (items > 0)
            {
                int item = 0;
                unsigned left = items;
                do
                {
                    ((RHShadowPolygonList *)edges)->FUN_005c8e40(item);
                    bool currentUpper = edges->current.node->edge.upper;
                    ((RHShadowPolygonList *)edges)->FUN_005c8e40(item);
                    unsigned short currentVertex = edges->current.node->edge.vertex;
                    current.m_0 = vertices.VertexAt(currentVertex).m_00;
                    current.m_4 = vertices.VertexAt(currentVertex).m_04;
                    if (currentUpper)
                        current.m_8 = vertices.VertexAt(currentVertex).m_08;
                    else
                        current.m_8 = vertices.VertexAt(currentVertex).m_0c;
                    float currentHeight = plane->FUN_005df9e0(current.m_0, current.m_4);
                    bool currentAbove = current.m_8 >= currentHeight;
                    if (currentAbove)
                    {
                        if (previousAbove)
                            projection->InsertPoint(current.m_0, current.m_4, current.m_8 - currentHeight);
                        else
                        {
                            if (currentUpper == previousUpper)
                            {
                                direction.Set(current.m_0 - previous.m_0, current.m_4 - previous.m_4);
                                float height = previous.m_8 - previousHeight;
                                float t = height / (height - current.m_8 + currentHeight);
                                projection->InsertPoint(previous.m_0 + direction.m_x * t, previous.m_4 + direction.m_y * t, 0.0f);
                            }
                            projection->InsertPoint(current.m_0, current.m_4, current.m_8 - currentHeight);
                        }
                    }
                    else
                    {
                        if (previousAbove && currentUpper == previousUpper)
                        {
                            direction.Set(current.m_0 - previous.m_0, current.m_4 - previous.m_4);
                            float height = previous.m_8 - previousHeight;
                            float t = height / (height - current.m_8 + currentHeight);
                            projection->InsertPoint(previous.m_0 + direction.m_x * t, previous.m_4 + direction.m_y * t, 0.0f);
                        }
                        if (currentUpper == false)
                        {
                            float top = vertices.VertexAt(currentVertex).m_08;
                            if (top >= currentHeight)
                            {
                                if (previousUpper == false)
                                {
                                    float previousTop = vertices.VertexAt(previousVertex).m_08;
                                    if (previousTop < previousHeight)
                                    {
                                        direction.Set(current.m_0 - previous.m_0, current.m_4 - previous.m_4);
                                        float height = previousTop - previousHeight;
                                        float t = height / (height - top + currentHeight);
                                        projection->InsertPoint(previous.m_0 + direction.m_x * t, previous.m_4 + direction.m_y * t, 0.0f);
                                    }
                                }
                                projection->InsertAllocatedPoint(current.m_0, current.m_4, 0.0f);
                            }
                            else if (previousUpper == false)
                            {
                                float previousTop = vertices.VertexAt(previousVertex).m_08;
                                if (previousTop > previousHeight)
                                {
                                    direction.Set(current.m_0 - previous.m_0, current.m_4 - previous.m_4);
                                    float height = previousTop - previousHeight;
                                    float t = height / (height - top + currentHeight);
                                    projection->InsertPointCopy(previous.m_0 + direction.m_x * t, previous.m_4 + direction.m_y * t, 0.0f);
                                }
                            }
                        }
                    }
                    previousUpper = currentUpper;
                    previous = current;
                    previousHeight = currentHeight;
                    previousAbove = currentAbove;
                    previousVertex = currentVertex;
                    ++item;
                } while (--left != 0);
            }
            area->m_34.InsertLast(projection);
            ++index;
        } while (--remaining != 0);
    }
}

// STUB: GAME 0x0059bfb0
void RHShadowPolygon::FUN_0059bfb0(RHUnk005977e0 *area, RHShadowUnk005df9e0 *plane)
{
    SBGeoVector2D direction;
    RHUnk00613e90 first;
    RHUnk00613e90 current;
    RHUnk00613e90 previous;
    RHShadowPolygonList &vertices = *(RHShadowPolygonList *)&((RHShadowSight *)area->m_0)->m_4c;
    unsigned short count = (unsigned short)area->m_10.m_list.size();
    if (count > 0)
    {
        int index = 0;
        unsigned remaining = count;
        do
        {
            RHShadowPolygonEraseList &boundaries = area->m_10;
            boundaries.FUN_005c8e40(index);
            RHShadowEdgeList *edges = (RHShadowEdgeList *)*boundaries.m_current;
            RHShadowProjection *projection = new RHShadowProjection;
            unsigned short items = (unsigned short)edges->size();
            bool previousUpper = edges->back().upper;
            unsigned short previousVertex = edges->back().vertex;
            previous.m_0 = vertices.VertexAt(previousVertex).m_00;
            previous.m_4 = vertices.VertexAt(previousVertex).m_04;
            if (previousUpper)
                previous.m_8 = vertices.VertexAt(previousVertex).m_08;
            else
                previous.m_8 = vertices.VertexAt(previousVertex).m_0c;
            first = previous;
            float previousHeight = plane->FUN_005df9e0(previous.m_0, previous.m_4) + 40.0f;
            bool previousAbove = previous.m_8 >= previousHeight;
            if (items > 0)
            {
                int item = 0;
                unsigned left = items;
                do
                {
                    ((RHShadowPolygonList *)edges)->FUN_005c8e40(item);
                    bool currentUpper = edges->current.node->edge.upper;
                    ((RHShadowPolygonList *)edges)->FUN_005c8e40(item);
                    unsigned short currentVertex = edges->current.node->edge.vertex;
                    current.m_0 = vertices.VertexAt(currentVertex).m_00;
                    current.m_4 = vertices.VertexAt(currentVertex).m_04;
                    if (currentUpper)
                        current.m_8 = vertices.VertexAt(currentVertex).m_08;
                    else
                        current.m_8 = vertices.VertexAt(currentVertex).m_0c;
                    float currentHeight = plane->FUN_005df9e0(current.m_0, current.m_4) + 40.0f;
                    bool currentAbove = current.m_8 >= currentHeight;
                    if (currentAbove)
                    {
                        if (previousAbove)
                            projection->InsertPoint(current.m_0, current.m_4, current.m_8 - currentHeight);
                        else
                        {
                            if (currentUpper == previousUpper)
                            {
                                direction.Set(current.m_0 - previous.m_0, current.m_4 - previous.m_4);
                                float height = previous.m_8 - previousHeight;
                                float t = height / (height - current.m_8 + currentHeight);
                                projection->InsertPoint(previous.m_0 + direction.m_x * t, previous.m_4 + direction.m_y * t, 0.0f);
                            }
                            projection->InsertPoint(current.m_0, current.m_4, current.m_8 - currentHeight);
                        }
                    }
                    else
                    {
                        if (previousAbove && currentUpper == previousUpper)
                        {
                            direction.Set(current.m_0 - previous.m_0, current.m_4 - previous.m_4);
                            float height = previous.m_8 - previousHeight;
                            float t = height / (height - current.m_8 + currentHeight);
                            projection->InsertPoint(previous.m_0 + direction.m_x * t, previous.m_4 + direction.m_y * t, 0.0f);
                        }
                        if (currentUpper == false)
                        {
                            float top = vertices.VertexAt(currentVertex).m_08;
                            if (top >= currentHeight)
                            {
                                if (previousUpper == false)
                                {
                                    float previousTop = vertices.VertexAt(previousVertex).m_08;
                                    if (previousTop < previousHeight)
                                    {
                                        direction.Set(current.m_0 - previous.m_0, current.m_4 - previous.m_4);
                                        float height = previousTop - previousHeight;
                                        float t = height / (height - top + currentHeight);
                                        projection->InsertPoint(previous.m_0 + direction.m_x * t, previous.m_4 + direction.m_y * t, 0.0f);
                                    }
                                }
                                projection->InsertAllocatedPoint(current.m_0, current.m_4, 0.0f);
                            }
                            else if (previousUpper == false)
                            {
                                float previousTop = vertices.VertexAt(previousVertex).m_08;
                                if (previousTop > previousHeight)
                                {
                                    direction.Set(current.m_0 - previous.m_0, current.m_4 - previous.m_4);
                                    float height = previousTop - previousHeight;
                                    float t = height / (height - top + currentHeight);
                                    projection->InsertPointCopy(previous.m_0 + direction.m_x * t, previous.m_4 + direction.m_y * t, 0.0f);
                                }
                            }
                        }
                    }
                    previousUpper = currentUpper;
                    previous = current;
                    previousHeight = currentHeight;
                    previousAbove = currentAbove;
                    previousVertex = currentVertex;
                    ++item;
                } while (--left != 0);
            }
            area->m_34.InsertLast(projection);
            ++index;
        } while (--remaining != 0);
    }
}

// STUB: GAME 0x0059c720
void RHShadowPolygon::FUN_0059c720(RHUnk005977e0 *area, RHShadowUnk005df9e0 *plane)
{
    SBGeoVector2D direction;
    RHUnk00613e90 first;
    RHUnk00613e90 current;
    RHUnk00613e90 previous;
    int probe;

    RHSightObstacle *obstacle = (RHSightObstacle *)area->m_0;
    RHShadowPolygonList &vertices = RHShadowField<RHShadowPolygonList>(obstacle, 0x4c);
    unsigned short count = (unsigned short)area->m_10.m_list.size();
    if (count > 0)
    {
        int index = 0;
        unsigned remaining = count;
        do
        {
            RHShadowPolygonEraseList &boundaries = area->m_10;
            boundaries.FUN_005c8e40(index);
            RHShadowEdgeList *edges = (RHShadowEdgeList *)*boundaries.m_current;
            RHShadowProjection *projection = new RHShadowProjection;
            unsigned short items = (unsigned short)edges->size();
            bool previousUpper = edges->back().upper;
            unsigned short previousVertex = edges->back().vertex;
            previous.m_0 = vertices.VertexAt(previousVertex).m_00;
            previous.m_4 = vertices.VertexAt(previousVertex).m_04;
            if (previousUpper)
            {
                previous.m_8 = vertices.VertexAt(previousVertex).m_08;
            }
            else
            {
                previous.m_8 = vertices.VertexAt(previousVertex).m_0c;
            }
            first = previous;
            float previousHeight = plane->FUN_005df9e0(previous.m_0, previous.m_4) + 40.0f;
            bool previousBelow = previous.m_8 < previousHeight;
            if (items > 0)
            {
                int item = 0;
                unsigned left = items;
                do
                {
                    ((RHShadowPolygonList *)edges)->FUN_005c8e40(item);
                    bool currentUpper = edges->current.node->edge.upper;
                    ((RHShadowPolygonList *)edges)->FUN_005c8e40(item);
                    unsigned short currentVertex = edges->current.node->edge.vertex;
                    current.m_0 = vertices.VertexAt(currentVertex).m_00;
                    current.m_4 = vertices.VertexAt(currentVertex).m_04;
                    if (currentUpper)
                    {
                        current.m_8 = vertices.VertexAt(currentVertex).m_08;
                    }
                    else
                    {
                        current.m_8 = vertices.VertexAt(currentVertex).m_0c;
                    }
                    float currentHeight = plane->FUN_005df9e0(current.m_0, current.m_4) + 40.0f;
                    bool currentBelow = current.m_8 < currentHeight;
                    if (currentBelow)
                    {
                        if (previousBelow)
                            projection->InsertPoint(current.m_0, current.m_4, current.m_8 - currentHeight);
                        else
                        {
                            if (currentUpper == previousUpper)
                            {
                                direction.Set(current.m_0 - previous.m_0, current.m_4 - previous.m_4);
                                float height = previous.m_8 - previousHeight;
                                float t = height / (height - current.m_8 + currentHeight);
                                projection->InsertPoint(previous.m_0 + direction.m_x * t,
                                    previous.m_4 + direction.m_y * t, 0.0f);
                            }
                            projection->InsertPoint(current.m_0, current.m_4, current.m_8 - currentHeight);
                        }
                    }
                    else
                    {
                        if (previousBelow && currentUpper == previousUpper)
                        {
                            direction.Set(current.m_0 - previous.m_0, current.m_4 - previous.m_4);
                            float height = previous.m_8 - previousHeight;
                            float t = height / (height - current.m_8 + currentHeight);
                            projection->InsertPoint(previous.m_0 + direction.m_x * t,
                                previous.m_4 + direction.m_y * t, 0.0f);
                        }
                        if (currentUpper == true)
                        {
                            float bottom = vertices.VertexAt(currentVertex).m_0c;
                            if (bottom <= currentHeight)
                            {
                                if (previousUpper == true)
                                {
                                    float previousBottom = vertices.VertexAt(previousVertex).m_0c;
                                    if (previousBottom > previousHeight)
                                    {
                                        direction.Set(current.m_0 - previous.m_0, current.m_4 - previous.m_4);
                                        float height = previousBottom - previousHeight;
                                        float t = height / (height - bottom + currentHeight);
                                        projection->InsertPoint(previous.m_0 + direction.m_x * t,
                                            previous.m_4 + direction.m_y * t, 0.0f);
                                    }
                                }
                                projection->InsertAllocatedPoint(current.m_0, current.m_4, 0.0f);
                            }
                            else if (previousUpper == true)
                            {
                                float previousBottom = vertices.VertexAt(previousVertex).m_0c;
                                if (previousBottom < previousHeight)
                                {
                                    direction.Set(current.m_0 - previous.m_0, current.m_4 - previous.m_4);
                                    float height = previousBottom - previousHeight;
                                    float t = height / (height - bottom + currentHeight);
                                    projection->InsertPointCopy(previous.m_0 + direction.m_x * t,
                                        previous.m_4 + direction.m_y * t, 0.0f);
                                }
                            }
                        }
                    }
                    previousUpper = currentUpper;
                    previous = current;
                    previousBelow = currentBelow;
                    previousVertex = currentVertex;
                    ++item;
                } while (--left != 0);
            }
            area->m_34.InsertLast(projection);
            ++index;
        } while (--remaining != 0);
    }
}

// Parked: same instruction stream modulo register coloring; target keeps vertices in ebp, the zero constant with the previous index in ebx and packs flags around temporaries (frame 0xcc vs 0xc8).
// STUB: GAME 0x0059ce90
void RHShadowPolygon::FUN_0059ce90(RHUnk005977e0 *area)
{
    SBGeoVector2D direction;
    RHUnk00613e90 first;
    RHUnk00613e90 current;
    RHUnk00613e90 previous;
    RHShadowPolygonList &vertices = *(RHShadowPolygonList *)&((RHShadowSight *)area->m_0)->m_4c;
    unsigned short count = (unsigned short)area->m_10.m_list.size();
    if (count > 0)
    {
        int index = 0;
        unsigned remaining = count;
        do
        {
            RHShadowPolygonEraseList &boundaries = area->m_10;
            boundaries.FUN_005c8e40(index);
            RHShadowEdgeList *edges = (RHShadowEdgeList *)*boundaries.m_current;
            RHShadowProjection *projection = new RHShadowProjection;
            unsigned short items = (unsigned short)edges->size();
            bool previousUpper = edges->back().upper;
            unsigned short previousVertex = edges->back().vertex;
            previous.m_0 = vertices.VertexAt(previousVertex).m_00;
            previous.m_4 = vertices.VertexAt(previousVertex).m_04;
            if (previousUpper)
            {
                previous.m_8 = vertices.VertexAt(previousVertex).m_08;
            }
            else
            {
                previous.m_8 = vertices.VertexAt(previousVertex).m_0c;
            }
            first = previous;
            bool previousBelow = previous.m_8 <= 40.0f;
            if (items > 0)
            {
                int item = 0;
                unsigned left = items;
                do
                {
                    ((RHShadowPolygonList *)edges)->FUN_005c8e40(item);
                    bool currentUpper = edges->current.node->edge.upper;
                    ((RHShadowPolygonList *)edges)->FUN_005c8e40(item);
                    unsigned short currentVertex = edges->current.node->edge.vertex;


                    current.m_0 = vertices.VertexAt(currentVertex).m_00;
                    current.m_4 = vertices.VertexAt(currentVertex).m_04;
                    if (currentUpper)
                    {
                        current.m_8 = vertices.VertexAt(currentVertex).m_08;
                    }
                    else
                    {
                        current.m_8 = vertices.VertexAt(currentVertex).m_0c;
                    }
                    bool currentBelow = current.m_8 <= 40.0f;
                    if (currentBelow)
                    {
                        if (previousBelow)
                            projection->InsertPoint(current.m_0, current.m_4, current.m_8 - 40.0f);
                        else
                        {
                            if (currentUpper == previousUpper)
                            {
                                direction.Set(current.m_0 - previous.m_0, current.m_4 - previous.m_4);
                                float height = previous.m_8 - 40.0f;
                                float t = height / (previous.m_8 - current.m_8);
                                projection->InsertPoint(previous.m_0 + direction.m_x * t, previous.m_4 + direction.m_y * t, 0.0f);
                            }
                            projection->InsertPoint(current.m_0, current.m_4, current.m_8 - 40.0f);
                        }
                    }
                    else
                    {
                        if (previousBelow && currentUpper == previousUpper)

                        {
                            direction.Set(current.m_0 - previous.m_0, current.m_4 - previous.m_4);
                            float height = previous.m_8 - 40.0f;
                            float t = height / (previous.m_8 - current.m_8);
                            projection->InsertPoint(previous.m_0 + direction.m_x * t, previous.m_4 + direction.m_y * t, 0.0f);
                        }
                        if (currentUpper == true)
                        {
                            float bottom = vertices.VertexAt(currentVertex).m_0c;
                            if (bottom <= 40.0f)
                            {
                                if (previousUpper == true)
                                {
                                    float previousBottom = vertices.VertexAt(previousVertex).m_0c;
                                    if (previousBottom > 40.0f)
                                    {
                                        direction.Set(current.m_0 - previous.m_0, current.m_4 - previous.m_4);
                                        float height = previousBottom - 40.0f;
                                        float t = height / (previousBottom - bottom);
                                        projection->InsertPoint(previous.m_0 + direction.m_x * t, previous.m_4 + direction.m_y * t, 0.0f);
                                    }
                                }
                                projection->InsertPoint(current.m_0, current.m_4, 0.0f);
                            }
                            else if (previousUpper == true)
                            {
                                float previousBottom = vertices.VertexAt(previousVertex).m_0c;
                                if (previousBottom < 40.0f)
                                {
                                    direction.Set(current.m_0 - previous.m_0, current.m_4 - previous.m_4);
                                    float height = previousBottom - 40.0f;
                                    float t = height / (previousBottom - bottom);
                                    projection->InsertPointCopy(previous.m_0 + direction.m_x * t, previous.m_4 + direction.m_y * t, 0.0f);
                                }
                            }
                        }
                    }
                    previousUpper = currentUpper;
                    previous = current;
                    previousBelow = currentBelow;
                    previousVertex = currentVertex;
                    ++item;
                } while (--left != 0);
            }
            area->m_34.InsertLast(projection);
            ++index;
        } while (--remaining != 0);
    }
}

// FUNCTION: GAME 0x0059d5b0
void RHShadowPolygon::FUN_0059d5b0(RHUnk005977e0 *area)
{
    RHUnk00613e90 point;
    RHShadowPolygonList &vertices = *(RHShadowPolygonList *)&((RHShadowSight *)area->m_0)->m_4c;
    unsigned short count = (unsigned short)area->m_10.m_list.size();
    if (count > 0)
    {
        int index = 0;
        unsigned remaining = count;
        do
        {
            RHShadowPolygonEraseList &boundaries = area->m_10;
            boundaries.FUN_005c8e40(index);
            RHShadowEdgeList *edges = (RHShadowEdgeList *)*boundaries.m_current;
            RHShadowProjection *projection = new RHShadowProjection;
            unsigned short items = (unsigned short)edges->size();
            if (items > 0)
            {
                int item = 0;
                unsigned left = items;
                do
                {
                    ((RHShadowPolygonList *)edges)->FUN_005c8e40(item);
                    bool upper = edges->current.node->edge.upper;
                    ((RHShadowPolygonList *)edges)->FUN_005c8e40(item);
                    unsigned short vertex = edges->current.node->edge.vertex;
                    vertices.FUN_005c8e40(vertex);
                    point.m_0 = ((RHShadowVertex *)&vertices.m_current.m_node->m_data)->m_00;
                    vertices.FUN_005c8e40(vertex);
                    point.m_4 = ((RHShadowVertex *)&vertices.m_current.m_node->m_data)->m_04;
                    if (upper)
                    {
                        vertices.FUN_005c8e40(vertex);
                        point.m_8 = ((RHShadowVertex *)&vertices.m_current.m_node->m_data)->m_08;
                    }
                    else
                    {
                        vertices.FUN_005c8e40(vertex);
                        point.m_8 = ((RHShadowVertex *)&vertices.m_current.m_node->m_data)->m_0c;
                    }
                    projection->InsertLast(point);
                    ++item;
                } while (--left != 0);
            }
            area->m_34.InsertLastCopy(projection);
            ++index;
        } while (--remaining != 0);
    }
}

// FUNCTION: GAME 0x0059df10
float RHShadowPolygon::FUN_0059df10(RHUnk0059df10Object *object)
{
    if (object->m_0 == 0)
    {
        if (!m_61)
        {
            if (m_a0 * 0.35f >= m_a4.m_8)
                return sqrt(m_a0 * m_a0 - m_a4.m_8 * m_a4.m_8 * 8.163265228271484f);
        }
        else if (m_a4.m_8 <= m_a0)
            return m_a4.m_8 * 0.8f;
    }
    else
    {
        RHUnk00613e90 offset;
        RHUnk005df860 *plane = (RHUnk005df860 *)(object->m_0 + 0xa8);
        offset = ((const RHUnk00613e90 &)m_a4).FUN_005df550(*(const RHUnk00613e90 *)plane);
        float height = offset.FUN_005df5f0(plane->Normal());
        if (!m_61)
        {
            float limit = m_a0 * 0.35f;
            if (height < limit && -height < limit)
                return sqrt(m_a0 * m_a0 - height * height * 8.163265228271484f);
            return 0.0f;
        }
        if (height < m_a0 && height > 0.0f)
            return height * 0.8f;
    }
    return 0.0f;
}

// FUNCTION: GAME 0x0059e780
void RHShadowPolygon::FUN_0059e780(SBGeoPoint2D &out, SBGeoPoint2D &in, RHShadowUnk005df9e0 *plane)
{
    if (plane == 0)
    {
        float mx = RHShadowField<float>(this, 0x78);
        out.m_x = in.m_x - mx;
        float my = RHShadowField<float>(this, 0x7c);
        out.m_y = in.m_y - my;
    }
    else
    {
        float mx = RHShadowField<float>(this, 0x78);
        out.m_x = in.m_x - mx;
        float y = RHShadowField<float>(this, 0x7c);
        out.m_y = in.m_y - plane->FUN_005df9e0(in.m_x, in.m_y) - y;
    }
}

// FUNCTION: GAME 0x0059e7e0
bool RHShadowPolygon::FUN_0059e7e0(undefined *field, RHUnk00564020 *boundary)
{
    bool left = true;
    bool right = true;
    SBGeoPoint2D point;
    RHShadowPolygonList *vertices = (RHShadowPolygonList *)field;
    RHShadowEdgeList *edges = (RHShadowEdgeList *)boundary;
    unsigned short count = (unsigned short)edges->size();
    for (unsigned short index = 0; index < count; ++index)
    {
        ((RHShadowPolygonList *)edges)->FUN_005c8e40(index);
        unsigned short corner = edges->current.node->edge.vertex;
        vertices->FUN_005c8e40(corner);
        RHShadowVertex vertex = *(RHShadowVertex *)&vertices->m_current.m_node->m_data;
        point.Set(vertex.m_00, vertex.m_04);
        if (left && RHShadowField<RHUnk005fc3b0>(this, 0xc8).FUN_005fc680((const RHUnk005fc3b0 &)point.Unk005fc110(RHShadowField<SBGeoPoint2D>(this, 0xb0)), 1.0f) > 0.0f)
        {
            if (!right)
                return true;
            left = false;
        }
        if (right && RHShadowField<RHUnk005fc3b0>(this, 0xd0).FUN_005fc680((const RHUnk005fc3b0 &)point.Unk005fc110(RHShadowField<SBGeoPoint2D>(this, 0xb0)), 1.0f) < 0.0f)
        {
            if (!left)
                return true;
            right = false;
        }
    }
    return !left && !right;
}

// FUNCTION: GAME 0x0059e9b0
unsigned char RHShadowPolygon::FUN_0059e9b0(RHShadowProjection *points)
{
    RHUnk00613e90 point;
    SBGeoPoint2D flat;
    SBGeoBoundingBox2D box;
    unsigned short count = (unsigned short)points->size();
    if (count > 0)
    {
        int index = 0;
        unsigned remaining = count;
        do
        {
            points->GoTo(index);
            point = points->m_current->m_data;
            float x = point.m_0;
            flat.m_x = x;
            float y = point.m_4;
            flat.m_y = y;
            ((SBGeoBoundingBox2D &)box).Unk00607dc0(flat);
            ++index;
        } while (--remaining != 0);
    }
    return (unsigned char)((RHUnk00608f10 *)(RHShadowField<undefined *>(this, 0x130) + 4))->FUN_00608f10(&box);
}

// Parked 58%: VC6 gives the loop's list base edi and pos esi (target: esi/edi), so the empty-list InsertNode tail is not cross-jumped.
// STUB: GAME 0x0059eab0
void RHShadowPolygon::FUN_0059eab0(RHShadowEvent *event)
{
    unsigned short count = (unsigned short)m_1e0.m_list.size();
    if (count == 0)
    {
        m_1e0.InsertNode(m_1e0.m_list.m_head, *(RHUnk00597a70 **)&event);
        return;
    }
    unsigned short pos = count >> 1;
    unsigned short below = pos;
    unsigned short size = pos;
    unsigned short above;
    if (count & 1)
        above = pos;
    else
        above = pos - 1;
    while (true)
    {
        RHShadowEvent *current = (RHShadowEvent *)m_1e0.GetAt(pos);
        if (event->m_10 == current->m_10)
        {
            m_1e0.InsertAtIndex(pos, *(RHUnk00597a70 **)&event);
            return;
        }
        if (event->m_10 > current->m_10)
        {
            if (above == 0)
            {
                m_1e0.InsertAtIndex(pos + 1, *(RHUnk00597a70 **)&event);
                return;
            }
            below = above >> 1;
            pos += below + 1;
            if (above & 1)
            {
                size = below;
                above = below;
            }
            else
            {
                size = below;
                above = below - 1;
            }
        }
        else
        {
            if (below == 0)
            {
                m_1e0.InsertAtCurrent(pos, *(RHUnk00597a70 **)&event);
                return;
            }
            below >>= 1;
            if (size & 1)
            {
                above = below;
                size = below;
                pos -= below + 1;
            }
            else
            {
                pos -= below;
                size = below;
                above = below - 1;
            }
        }
    }
}

// FUNCTION: GAME 0x0059ec40
unsigned char RHShadowPolygon::FUN_0059ec40(SBGeoPoint2D *a, SBGeoPoint2D *b)
{
    if (b->m_x != 0.0f)
    {
        if (b->m_x > 0.0f)
            return 2;
        return 8;
    }
    if (b->m_y > 0.0f)
        return 4;
    return 1;
}

// FUNCTION: GAME 0x0059f4e0
void RHShadowMemoryBlock::FUN_0059f4e0()
{
    RHShadowDestroyCachedList(*(RHUnk0058e7f0List *)((char *)this + 4));
}

// FUNCTION: GAME 0x0059fbe0
void RHShadowMemoryList::FUN_0059fbe0(const RHShadowMemoryRange &value)
{
    RHShadowMemoryNode *next = m_head;
    RHShadowMemoryNode *previous = next->m_previous;
    RHShadowMemoryNode *node = (RHShadowMemoryNode *)operator new(sizeof(RHShadowMemoryNode));
    node->m_next = next ? next : node;
    node->m_previous = previous ? previous : node;
    next->m_previous = node;
    node->m_previous->m_next = node;
    new (&node->m_value) RHShadowMemoryRange(value);
    ++m_count;
}

// FUNCTION: GAME 0x0059fc40
void RHShadowMemoryVector::FUN_0059fc40()
{
    RHShadowMemoryBlock *last = m_last;
    for (RHShadowMemoryBlock *first = m_first; first != last; ++first)
        first->FUN_0059f4e0();
    operator delete(m_first);
    m_first = 0;
    m_last = 0;
    m_end = 0;
}

// FUNCTION: GAME 0x0059fc80
void **RHShadowPointerVector::FUN_0059fc80(void **position)
{
    std::copy(position + 1, m_last, position);
    Destroy(m_last - 1, m_last);
    --m_last;
    return position;
}

// TEMPLATE: GAME 0x0059fcc0 FOLDED
// ?FUN_0059fcc0@RHShadowMemoryList@@QAEPAURHShadowMemoryNode@@PAU2@0@Z
RHShadowMemoryNode *RHShadowMemoryList::FUN_0059fcc0(RHShadowMemoryNode *next, RHShadowMemoryNode *previous)
{
    RHShadowMemoryNode *node = (RHShadowMemoryNode *)operator new(sizeof(RHShadowMemoryNode));
    node->m_next = next ? next : node;
    node->m_previous = previous ? previous : node;
    return node;
}

void FUN_005a0d10(RHShadowMemoryBlock *destination, const RHShadowMemoryBlock &source);
void FUN_005a0df0(RHShadowMemoryBlock *destination, const RHShadowMemoryBlock &source);
void FUN_005a0a30(RHShadowMemoryBlock *first, RHShadowMemoryBlock *last, const RHShadowMemoryBlock &value);
RHShadowMemoryBlock *FUN_005a0b90(RHShadowMemoryBlock *first, RHShadowMemoryBlock *last, RHShadowMemoryBlock *destination);

// FUNCTION: GAME 0x0059fcf0
RHShadowMemoryBlock *RHShadowMemoryVector::FUN_0059fcf0(RHShadowMemoryBlock *position, const RHShadowMemoryBlock &value)
{
    unsigned offset = position - m_first;
    if ((unsigned)(m_end - m_last) < 1)
    {
        unsigned growth = (m_first != 0 && (unsigned)(m_last - m_first) > 1) ? m_last - m_first : 1;
        unsigned capacity = (m_first == 0 ? 0 : m_last - m_first) + growth;
        RHShadowMemoryBlock *allocation = std::_Allocate((int)capacity, (RHShadowMemoryBlock *)0);
        RHShadowMemoryBlock *destination = allocation;
        for (RHShadowMemoryBlock *first = m_first; first != position; ++first, ++destination)
            FUN_005a0d10(destination, *first);
        FUN_005a0d10(destination, value);
        FUN_005a0920(position, m_last, destination + 1);
        FUN_0059fef0(m_first, m_last);
        operator delete(m_first);
        m_end = allocation + capacity;
        unsigned (RHShadowMemoryVector::*size)() const = &RHShadowMemoryVector::FUN_005a0990;
        m_last = allocation + (this->*size)() + 1;
        m_first = allocation;
    }
    else if ((unsigned)(m_last - position) < 1)
    {
        FUN_005a0920(position, m_last, position + 1);
        FUN_005a0960(m_last, 1 - (m_last - position), value);
        FUN_005a0a30(position, m_last, value);
        ++m_last;
    }
    else
    {
        FUN_005a0920(m_last - 1, m_last, m_last);
        FUN_005a0b90(position, m_last - 1, m_last);
        FUN_005a0a30(position, position + 1, value);
        ++m_last;
    }
    return m_first + offset;
}

// FUNCTION: GAME 0x0059fef0
void RHShadowMemoryVector::FUN_0059fef0(RHShadowMemoryBlock *first, RHShadowMemoryBlock *last)
{
    for (; first != last; ++first)
        first->FUN_0059f4e0();
}

#include <stdexcept>

// Parked: exception base construction uses a pooled empty string instead of the target's shared empty-data object.
// LIBRARY: GAME 0x0059ff20
void RHShadowMemoryVector::FUN_0059ff20() const
{
    throw std::out_of_range(
        // STRING: GAME 0x006afb90
        "invalid vector<T> subscript");
}

// FUNCTION: GAME 0x005a0000
RHShadowMemoryBlock *RHShadowMemoryVector::FUN_005a0000(RHShadowMemoryBlock *position, const RHShadowMemoryBlock &value)
{
    unsigned offset = position - m_first;
    if ((unsigned)(m_end - m_last) < 1)
    {
        unsigned growth = (m_first != 0 && (unsigned)(m_last - m_first) > 1) ? m_last - m_first : 1;
        unsigned capacity = (m_first == 0 ? 0 : m_last - m_first) + growth;
        RHShadowMemoryBlock *allocation = std::_Allocate((int)capacity, (RHShadowMemoryBlock *)0);
        RHShadowMemoryBlock *destination = allocation;
        for (RHShadowMemoryBlock *first = m_first; first != position; ++first, ++destination)
            FUN_005a0df0(destination, *first);
        FUN_005a0df0(destination, value);
        FUN_005a09c0(position, m_last, destination + 1);
        FUN_0059fef0(m_first, m_last);
        operator delete(m_first);
        m_end = allocation + capacity;
        unsigned (RHShadowMemoryVector::*size)() const = &RHShadowMemoryVector::FUN_005a0990;
        m_last = allocation + (this->*size)() + 1;
        m_first = allocation;
    }
    else if ((unsigned)(m_last - position) < 1)
    {
        FUN_005a09c0(position, m_last, position + 1);
        FUN_005a0a00(m_last, 1 - (m_last - position), value);
        FUN_005a0a30(position, m_last, value);
        ++m_last;
    }
    else
    {
        FUN_005a09c0(m_last - 1, m_last, m_last);
        FUN_005a0b90(position, m_last - 1, m_last);
        FUN_005a0a30(position, position + 1, value);
        ++m_last;
    }
    return m_first + offset;
}

// Parked: exception base construction uses a pooled empty string instead of the target's shared empty-data object.
// LIBRARY: GAME 0x005a0200
void RHShadowMemoryVector::FUN_005a0200() const
{
    throw std::out_of_range("invalid vector<T> subscript");
}

inline RHShadowMemoryBlock *RHShadowCopyBlocks0(const RHShadowMemoryBlock *first, const RHShadowMemoryBlock *last, RHShadowMemoryBlock *destination)
{
    for (; first != last; ++destination, ++first)
        FUN_005a0d10(destination, *first);
    return destination;
}
inline void RHShadowFillBlocks0(RHShadowMemoryBlock *destination, unsigned count, const RHShadowMemoryBlock &value)
{
    for (; count > 0; --count, ++destination)
        FUN_005a0d10(destination, value);
}
inline RHShadowMemoryBlock *RHShadowCopyBlocks1(const RHShadowMemoryBlock *first, const RHShadowMemoryBlock *last, RHShadowMemoryBlock *destination)
{
    for (; first != last; ++destination, ++first)
        FUN_005a0df0(destination, *first);
    return destination;
}
inline void RHShadowFillBlocks1(RHShadowMemoryBlock *destination, unsigned count, const RHShadowMemoryBlock &value)
{
    for (; count > 0; --count, ++destination)
        FUN_005a0df0(destination, value);
}
inline void RHShadowAssignBlocks(RHShadowMemoryBlock *first, RHShadowMemoryBlock *last, const RHShadowMemoryBlock &value);
inline void RHShadowMoveBlocks(RHShadowMemoryBlock *first, RHShadowMemoryBlock *last, RHShadowMemoryBlock *destination);

// FUNCTION: GAME 0x005a02e0
void RHShadowMemoryVector::FUN_005a02e0(RHShadowMemoryBlock *position, unsigned count, const RHShadowMemoryBlock &value)
{
    if ((unsigned)(m_end - m_last) < count)
    {
        unsigned growth = (m_first != 0 && count < (unsigned)(m_last - m_first)) ? m_last - m_first : count;
        unsigned capacity = (m_first == 0 ? 0 : m_last - m_first) + growth;
        RHShadowMemoryBlock *allocation = std::_Allocate((int)capacity, (RHShadowMemoryBlock *)0);
        RHShadowMemoryBlock *destination = RHShadowCopyBlocks0(m_first, position, allocation);
        RHShadowFillBlocks0(destination, count, value);
        RHShadowCopyBlocks0(position, m_last, destination + count);
        RHShadowMemoryBlock *last = m_last;
        for (RHShadowMemoryBlock *first = m_first; first != last; ++first)
            first->FUN_0059f4e0();
        operator delete(m_first);
        m_end = allocation + capacity;
        m_last = allocation + (m_first == 0 ? 0 : m_last - m_first) + count;
        m_first = allocation;
    }
    else if ((unsigned)(m_last - position) < count)
    {
        RHShadowCopyBlocks0(position, m_last, position + count);
        RHShadowFillBlocks0(m_last, count - (m_last - position), value);
        RHShadowAssignBlocks(position, m_last, value);
        m_last += count;
    }
    else if (count > 0)
    {
        RHShadowCopyBlocks0(m_last - count, m_last, m_last);
        RHShadowMoveBlocks(position, m_last - count, m_last);
        RHShadowAssignBlocks(position, position + count, value);
        m_last += count;
    }
}

// FUNCTION: GAME 0x005a0600
void RHShadowMemoryVector::FUN_005a0600(RHShadowMemoryBlock *position, unsigned count, const RHShadowMemoryBlock &value)
{
    if ((unsigned)(m_end - m_last) < count)
    {
        unsigned growth = (m_first != 0 && count < (unsigned)(m_last - m_first)) ? m_last - m_first : count;
        unsigned capacity = (m_first == 0 ? 0 : m_last - m_first) + growth;
        RHShadowMemoryBlock *allocation = std::_Allocate((int)capacity, (RHShadowMemoryBlock *)0);
        RHShadowMemoryBlock *destination = RHShadowCopyBlocks1(m_first, position, allocation);
        RHShadowFillBlocks1(destination, count, value);
        RHShadowCopyBlocks1(position, m_last, destination + count);
        RHShadowMemoryBlock *last = m_last;
        for (RHShadowMemoryBlock *first = m_first; first != last; ++first)
            first->FUN_0059f4e0();
        operator delete(m_first);
        m_end = allocation + capacity;
        m_last = allocation + (m_first == 0 ? 0 : m_last - m_first) + count;
        m_first = allocation;
    }
    else if ((unsigned)(m_last - position) < count)
    {
        RHShadowCopyBlocks1(position, m_last, position + count);
        RHShadowFillBlocks1(m_last, count - (m_last - position), value);
        RHShadowAssignBlocks(position, m_last, value);
        m_last += count;
    }
    else if (count > 0)
    {
        RHShadowCopyBlocks1(m_last - count, m_last, m_last);
        RHShadowMoveBlocks(position, m_last - count, m_last);
        RHShadowAssignBlocks(position, position + count, value);
        m_last += count;
    }
}

// FUNCTION: GAME 0x005a0920
RHShadowMemoryBlock *RHShadowMemoryVector::FUN_005a0920(const RHShadowMemoryBlock *first,
    const RHShadowMemoryBlock *last, RHShadowMemoryBlock *destination)
{
    for (; first != last; ++first, ++destination)
        FUN_005a0d10(destination, *first);
    return destination;
}

// FUNCTION: GAME 0x005a0960
void RHShadowMemoryVector::FUN_005a0960(RHShadowMemoryBlock *destination, unsigned count,
    const RHShadowMemoryBlock &value)
{
    for (; count > 0; --count, ++destination)
        FUN_005a0d10(destination, value);
}

// FUNCTION: GAME 0x005a0990
unsigned RHShadowMemoryVector::FUN_005a0990() const
{
    return m_first == 0 ? 0 : m_last - m_first;
}

// FUNCTION: GAME 0x005a09c0
RHShadowMemoryBlock *RHShadowMemoryVector::FUN_005a09c0(const RHShadowMemoryBlock *first,
    const RHShadowMemoryBlock *last, RHShadowMemoryBlock *destination)
{
    for (; first != last; ++first, ++destination)
        FUN_005a0df0(destination, *first);
    return destination;
}

// FUNCTION: GAME 0x005a0a00
void RHShadowMemoryVector::FUN_005a0a00(RHShadowMemoryBlock *destination, unsigned count,
    const RHShadowMemoryBlock &value)
{
    for (; count > 0; --count, ++destination)
        FUN_005a0df0(destination, value);
}

inline void RHShadowAssignBlock(RHShadowMemoryBlock &destination, const RHShadowMemoryBlock &source);

// Parked: descriptor assignment inlining and cursor scheduling remain under comparison.
// STUB: GAME 0x005a0a30
void FUN_005a0a30(RHShadowMemoryBlock *first, RHShadowMemoryBlock *last, const RHShadowMemoryBlock &value)
{
    while (first != last)
    {
        RHShadowAssignBlock(*first, value);
        first = first + 1;
    }
}

// Parked: descriptor assignment inlining and cursor scheduling remain under comparison.
// STUB: GAME 0x005a0b90
RHShadowMemoryBlock *FUN_005a0b90(RHShadowMemoryBlock *first, RHShadowMemoryBlock *last, RHShadowMemoryBlock *destination)
{
    while (first != last)
    {
        --last;
        --destination;
        RHShadowAssignBlock(*destination, *last);
    }
    return destination;
}

template<int Kind>
class RHShadowMemoryCopyList : public RHShadowMemoryList
{
public:
    RHShadowMemoryCopyList(const std::allocator<RHShadowMemoryRange> &allocator)
    {
        m_allocator = *(const unsigned char *)&allocator;
        RHShadowMemoryNode *head = (RHShadowMemoryNode *)operator new(sizeof(RHShadowMemoryNode));
        head->m_next = head;
        head->m_previous = head;
        m_head = head;
        m_count = 0;
    }
    ~RHShadowMemoryCopyList()
    {
        RHShadowMemoryNode *last = m_head;
        RHShadowMemoryNode *first = last->m_next;
        while (first != last)
        {
            RHShadowMemoryNode *node = first;
            first = first->m_next;
            node->m_previous->m_next = node->m_next;
            node->m_next->m_previous = node->m_previous;
            operator delete(node);
            --m_count;
        }
        operator delete(m_head);
        m_head = 0;
        m_count = 0;
    }
};

template<int Kind>
class RHShadowMemoryCachedList
{
public:
    RHShadowMemoryCachedList(const RHShadowMemoryCachedList &source)
        : m_list(std::allocator<RHShadowMemoryRange>())
    {
        RHShadowMemoryNode *position = m_list.m_head->m_next;
        m_current = position;
        RHShadowMemoryNode *last = source.m_list.m_head;
        for (RHShadowMemoryNode *first = last->m_next; first != last; first = first->m_next)
        {
            RHShadowMemoryNode *previous = position->m_previous;
            RHShadowMemoryNode *node = (RHShadowMemoryNode *)operator new(sizeof(RHShadowMemoryNode));
            node->m_next = position ? position : node;
            node->m_previous = previous ? previous : node;
            position->m_previous = node;
            node->m_previous->m_next = node;
            new (&node->m_value) RHShadowMemoryRange(first->m_value);
            ++m_list.m_count;
        }
        m_dirty = true;
    }
    RHShadowMemoryCopyList<Kind> m_list;
    RHShadowMemoryNode *m_current;
    bool m_dirty;
    unsigned char m_unknown[23];
};

template<int Kind>
class RHShadowMemoryCopyBlock
{
public:
    RHShadowMemoryCopyBlock(const RHShadowMemoryCopyBlock &source)
        : m_tag(source.m_tag), m_ranges(source.m_ranges) {}
    unsigned long m_tag;
    RHShadowMemoryCachedList<Kind> m_ranges;
};

DECOMP_SIZE_ASSERT(RHShadowMemoryCopyBlock<0>, 0x2c)

// FUNCTION: GAME 0x005a0d10
void FUN_005a0d10(RHShadowMemoryBlock *destination, const RHShadowMemoryBlock &source)
{
    new (destination) RHShadowMemoryCopyBlock<0>((const RHShadowMemoryCopyBlock<0> &)source);
}

// FUNCTION: GAME 0x005a0df0
void FUN_005a0df0(RHShadowMemoryBlock *destination, const RHShadowMemoryBlock &source)
{
    new (destination) RHShadowMemoryCopyBlock<1>((const RHShadowMemoryCopyBlock<1> &)source);
}

// FUNCTION: GAME 0x005a0ed0
RHShadowMemoryBlock *RHShadowMemoryBlock::FUN_005a0ed0(unsigned flags)
{
    FUN_0059f4e0();
    if (flags & 1)
        operator delete(this);
    return this;
}

struct RHsoundGroup;
void *FUN_0048f170(void *value);

struct RHHumanOpponent
{
    void *m_actor;
    void *m_line;
};
struct RHHumanOpponentNode;
struct RHHumanOpponentIterator
{
    RHHumanOpponentNode *node;
    RHHumanOpponentIterator(RHHumanOpponentNode *value) : node(value) {}
};
class RHHumanOpponentListCalls
{
public:
    RHHumanOpponentIterator FUN_00486110(RHHumanOpponentIterator position, const RHHumanOpponent &value);
};

class RHShadowMemoryAssignmentList : public RHShadowMemoryList
{
public:
    RHShadowMemoryRange &At(int index)
    {
        ((RHShadowPolygonList *)this)->FUN_005c8e40(index);
        return m_current->m_value;
    }
    void RemoveFirst()
    {
        RHShadowMemoryNode *node = m_head->m_next;
        node->m_previous->m_next = node->m_next;
        node->m_next->m_previous = node->m_previous;
        operator delete(node);
        --m_count;
        m_dirty = true;
    }
    void Assign(const RHShadowMemoryAssignmentList &source, bool constructValue, bool destroyNode = false)
    {
        if (&source != this)
        {
            RHShadowMemoryNode *last = m_head;
            RHShadowMemoryNode *first = last->m_next;
            while (first != last)
            {
                RHShadowMemoryNode *node = first;
                first = first->m_next;
                if (destroyNode)
                    FUN_0048f170(node);
                node->m_previous->m_next = node->m_next;
                node->m_next->m_previous = node->m_previous;
                operator delete(node);
                --m_count;
            }
            if (m_count == 0)
            {
                int count = source.m_count;
                for (int index = 0; index < count; ++index)
                {
                    ((RHShadowPolygonList *)&source)->FUN_005c8e40(index);
                    void (RHShadowMemoryList::*append)(const RHShadowMemoryRange &) = &RHShadowMemoryList::FUN_0059fbe0;
                    (this->*append)(source.m_current->m_value);
                }
            }
            else
            {
                ((RHShadowPolygonList *)this)->FUN_005c8e40(0);
                int count = source.m_count;
                for (int index = 0; index < count; ++index)
                {
                    ((RHShadowPolygonList *)&source)->FUN_005c8e40(index);
                    RHShadowMemoryNode *position = m_current;
                    const RHShadowMemoryRange &value = source.m_current->m_value;
                    RHShadowMemoryNode *previous = position->m_previous;
                    RHShadowMemoryNode *node = (RHShadowMemoryNode *)operator new(sizeof(RHShadowMemoryNode));
                    node->m_next = position ? position : node;
                    node->m_previous = previous ? previous : node;
                    position->m_previous = node;
                    node->m_previous->m_next = node;
                    if (constructValue)
                    {
                        typedef std::pair<const unsigned long, RHsoundGroup *> Pair;
                        void (__cdecl *construct)(Pair *, const Pair &) = &std::_Construct;
                        construct((Pair *)&node->m_value, (const Pair &)value);
                    }
                    else
                        new (&node->m_value) RHShadowMemoryRange(value);
                    ++m_count;
                }
            }
            m_dirty = true;
        }
    }
    RHShadowMemoryAssignmentList &FUN_005a1020(const RHShadowMemoryAssignmentList &source);
    void FUN_005a1140(const RHShadowMemoryAssignmentList &source, int index);
    struct Position
    {
        RHShadowMemoryNode *node;
        Position(RHShadowMemoryNode *value) : node(value) {}
    };
    Position InlineBegin()
    {
        RHShadowMemoryNode *first = m_head->m_next;
        return Position(first);
    }
    Position InlineEnd()
    {
        return Position(m_head);
    }
    RHShadowMemoryNode *&SetCurrent(Position position)
    {
        m_current = position.node;
        return m_current;
    }
    void LocateForInsert(int index)
    {
        int size = m_count;
        if (m_dirty)
        {
            if (index <= (size + 1) / 2)
            {
                SetCurrent(InlineBegin());
                std::bidirectional_iterator_tag category;
                RHAdvanceProfileCursor((RHProfilePointerList::iterator &)m_current, index, category);
            }
            else
            {
                SetCurrent(InlineEnd());
                std::bidirectional_iterator_tag category;
                RHAdvanceProfileCursor((RHProfilePointerList::iterator &)m_current, index - size, category);
            }
            m_dirty = false;
            m_index = index;
        }
        else
        {
            int previous = m_index;
            if (index != previous)
            {
                if (index < previous)
                {
                    if (index < (previous + 1) / 2)
                    {
                        SetCurrent(InlineBegin());
                        std::bidirectional_iterator_tag category;
                        RHAdvanceProfileCursor((RHProfilePointerList::iterator &)m_current, index, category);
                    }
                    else
                    {
                        std::bidirectional_iterator_tag category;
                        RHAdvanceProfileCursor((RHProfilePointerList::iterator &)m_current, index - previous, category);
                    }
                }
                else if (index < (previous + size) / 2)
                {
                    std::bidirectional_iterator_tag category;
                    RHAdvanceProfileCursor((RHProfilePointerList::iterator &)m_current, index - previous, category);
                }
                else
                {
                    SetCurrent(InlineEnd());
                    std::bidirectional_iterator_tag category;
                    RHAdvanceProfileCursor((RHProfilePointerList::iterator &)m_current, index - size, category);
                }
                m_index = index;
            }
        }
    }
    RHShadowMemoryNode *m_current;
    bool m_dirty;
    char m_11[3];
    int m_index;
    unsigned char m_unknown[16];
};

class RHShadowMemoryAssignmentBlock
{
public:
    unsigned long m_tag;
    RHShadowMemoryAssignmentList m_ranges;
    RHShadowMemoryAssignmentBlock &operator=(const RHShadowMemoryAssignmentBlock &source)
    {
        m_tag = source.m_tag;
        m_ranges.Assign(source.m_ranges, true, true);
        return *this;
    }
};

inline void RHShadowAssignBlock(RHShadowMemoryBlock &destination, const RHShadowMemoryBlock &source)
{
    (RHShadowMemoryAssignmentBlock &)destination = (const RHShadowMemoryAssignmentBlock &)source;
}

DECOMP_SIZE_ASSERT(RHShadowMemoryNode, 0x10)
DECOMP_SIZE_ASSERT(RHShadowMemoryList, 0x0c)
DECOMP_SIZE_ASSERT(RHShadowMemoryVector, 0x10)
DECOMP_SIZE_ASSERT(RHShadowMemoryBlock, 0x2c)
DECOMP_SIZE_ASSERT(RHShadowMemoryAssignmentList, 0x28)

// FUNCTION: GAME 0x005a0ef0
RHShadowMemoryBlock &RHShadowMemoryBlock::FUN_005a0ef0(const RHShadowMemoryBlock &source)
{
    m_tag = source.m_tag;
    const RHShadowMemoryAssignmentList &sourceRanges = (const RHShadowMemoryAssignmentList &)source.m_ranges;
    RHShadowMemoryAssignmentList &ranges = (RHShadowMemoryAssignmentList &)m_ranges;
    if (&sourceRanges != &ranges)
    {
        RHShadowMemoryNode *last = ranges.m_head;
        RHShadowMemoryNode *first = last->m_next;
        while (first != last)
        {
            RHShadowMemoryNode *node = first;
            first = first->m_next;
            node->m_previous->m_next = node->m_next;
            node->m_next->m_previous = node->m_previous;
            operator delete(node);
            --ranges.m_count;
        }
        int index = 0;
        if (ranges.m_count == 0)
        {
            int count = sourceRanges.m_count;
            for (; index < count; ++index)
            {
                ((RHShadowPolygonList *)&sourceRanges)->FUN_005c8e40(index);
                ranges.FUN_0059fbe0(sourceRanges.m_current->m_value);
            }
            ranges.m_dirty = true;
            return *this;
        }
        ((RHShadowPolygonList *)&ranges)->FUN_005c8e40(index);
        int count = sourceRanges.m_count;
        for (int currentIndex = 0; currentIndex < count; ++currentIndex)
        {
            ((RHShadowPolygonList *)&sourceRanges)->FUN_005c8e40(currentIndex);
            RHShadowMemoryNode *position = ranges.m_current;
            const RHShadowMemoryRange &value = sourceRanges.m_current->m_value;
            RHShadowMemoryNode *previous = position->m_previous;
            RHShadowMemoryNode *node = (RHShadowMemoryNode *)operator new(sizeof(RHShadowMemoryNode));
            node->m_next = position ? position : node;
            node->m_previous = previous ? previous : node;
            position->m_previous = node;
            node->m_previous->m_next = node;
            typedef std::pair<const unsigned long, RHsoundGroup *> Pair;
            void (__cdecl *construct)(Pair *, const Pair &) = &std::_Construct;
            construct((Pair *)&node->m_value, (const Pair &)value);
            ++ranges.m_count;
        }
        ranges.m_dirty = true;
    }
    return *this;
}

// FUNCTION: GAME 0x005a1020
RHShadowMemoryAssignmentList &RHShadowMemoryAssignmentList::FUN_005a1020(const RHShadowMemoryAssignmentList &source)
{
    if (&source != this)
    {
        RHShadowMemoryNode *last = m_head;
        RHShadowMemoryNode *first = last->m_next;
        while (first != last)
        {
            RHShadowMemoryNode *node = first;
            first = first->m_next;
            node->m_previous->m_next = node->m_next;
            node->m_next->m_previous = node->m_previous;
            operator delete(node);
            --m_count;
        }
        int index = 0;
        if (m_count == 0)
        {
            int count = source.m_count;
            if (count > 0)
            {
                do
                {
                    ((RHShadowPolygonList *)&source)->FUN_005c8e40(index);
                    FUN_0059fbe0(source.m_current->m_value);
                } while (++index < count);
                m_dirty = true;
                return *this;
            }
        }
        else
        {
            ((RHShadowPolygonList *)this)->FUN_005c8e40(index);
            int count = source.m_count;
            int currentIndex = 0;
            for (; currentIndex < count; ++currentIndex)
            {
                ((RHShadowPolygonList *)&source)->FUN_005c8e40(currentIndex);
                RHShadowMemoryNode *position = m_current;
                const RHShadowMemoryRange &value = source.m_current->m_value;
                RHShadowMemoryNode *previous = position->m_previous;
                RHShadowMemoryNode *node = (RHShadowMemoryNode *)operator new(sizeof(RHShadowMemoryNode));
                node->m_next = position ? position : node;
                node->m_previous = previous ? previous : node;
                position->m_previous = node;
                node->m_previous->m_next = node;
                new (&node->m_value) RHShadowMemoryRange(value);
                ++m_count;
            }
        }
        m_dirty = true;
    }
    return *this;
}

// FUNCTION: GAME 0x005a1140
void RHShadowMemoryAssignmentList::FUN_005a1140(const RHShadowMemoryAssignmentList &source, int index)
{
    if (index == (int)m_count)
    {
        int count = source.m_count;
        for (int i = 0; i < count; ++i)
        {
            ((RHShadowPolygonList *)&source)->FUN_005c8e40(i);
            ((RHHumanOpponentListCalls *)this)->FUN_00486110(
                RHHumanOpponentIterator((RHHumanOpponentNode *)m_head),
                (const RHHumanOpponent &)source.m_current->m_value);
        }
    }
    else
    {
        LocateForInsert(index);
        int count = source.m_count;
        for (int i = 0; i < count; ++i)
        {
            ((RHShadowPolygonList *)&source)->FUN_005c8e40(i);
            const RHShadowMemoryRange &value = source.m_current->m_value;
            RHShadowMemoryNode *position = m_current;
            RHShadowMemoryNode *previous = position->m_previous;
            RHShadowMemoryNode *node = (RHShadowMemoryNode *)operator new(sizeof(RHShadowMemoryNode));
            node->m_next = position ? position : node;
            node->m_previous = previous ? previous : node;
            position->m_previous = node;
            node->m_previous->m_next = node;
            new (&node->m_value) RHShadowMemoryRange(value);
            ++m_count;
        }
    }
    m_dirty = true;
}

inline void RHShadowAssignBlocks(RHShadowMemoryBlock *first, RHShadowMemoryBlock *last, const RHShadowMemoryBlock &value)
{
    for (; first != last; ++first)
    {
        RHShadowMemoryAssignmentBlock &destination = (RHShadowMemoryAssignmentBlock &)*first;
        const RHShadowMemoryAssignmentBlock &source = (const RHShadowMemoryAssignmentBlock &)value;
        destination.m_tag = source.m_tag;
        RHShadowMemoryAssignmentList &(RHShadowMemoryAssignmentList::*assign)(const RHShadowMemoryAssignmentList &) = &RHShadowMemoryAssignmentList::FUN_005a1020;
        (destination.m_ranges.*assign)(source.m_ranges);
    }
}

#include <list>

class RHMission;

inline void RHShadowMoveBlocks(RHShadowMemoryBlock *first, RHShadowMemoryBlock *last, RHShadowMemoryBlock *destination)
{
    while (first != last)
    {
        const RHShadowMemoryAssignmentBlock &from = (const RHShadowMemoryAssignmentBlock &)*--last;
        RHShadowMemoryAssignmentBlock &to = (RHShadowMemoryAssignmentBlock &)*--destination;
        to.m_tag = from.m_tag;
        if (&from.m_ranges != &to.m_ranges)
        {
            void (RHProfilePointerList::*clear)() = &RHProfilePointerList::clear;
            (((RHProfilePointerList *)&to.m_ranges)->*clear)();
            void (RHShadowMemoryAssignmentList::*insert)(const RHShadowMemoryAssignmentList &, int) = &RHShadowMemoryAssignmentList::FUN_005a1140;
            (to.m_ranges.*insert)(from.m_ranges, 0);
        }
    }
}

#include "RHShadowPoolLifetime.h"
#include "RHUnk004e52a0.h"
#include <vector>

class RHShadowPoolClearList : public RHUnk004e3fd0
{
public:
    RHShadowPoolClearList(const std::allocator<RHShadowMemoryRange> &allocator) : RHUnk004e3fd0((const char *)&allocator) {}
    ~RHShadowPoolClearList()
    {
        ((RHShadowUnk0044e8b0 *)this)->FUN_0044e8b0(
            RHScriptIter((RHScriptNode *)m_4->m_next), RHScriptIter((RHScriptNode *)m_4));
        operator delete(m_4);
        m_4 = 0;
        m_8 = 0;
    }
};

class RHShadowPoolClearRanges
{
public:
    RHShadowPoolClearRanges() : m_list(std::allocator<RHShadowMemoryRange>()), m_dirty(true) {}
    ~RHShadowPoolClearRanges()
    {
        ((RHShadowUnk0044e8b0 *)&m_list)->FUN_0044e8b0(
            RHScriptIter((RHScriptNode *)m_list.m_4->m_next), RHScriptIter((RHScriptNode *)m_list.m_4));
    }
    RHShadowPoolClearList m_list;
    RHShadowMemoryNode *m_current;
    bool m_dirty;
    char m_unknown[23];
};

class RHShadowPoolAllocatedList : public RHUnk0059f900
{
public:
    ~RHShadowPoolAllocatedList()
    {
        ((RHUnk004e52a0 *)this)->FUN_004e52a0();
    }
};

class RHShadowPoolAllocatedRanges
{
public:
    ~RHShadowPoolAllocatedRanges()
    {
        void (RHProfilePointerList::*clear)() = &RHProfilePointerList::clear;
        (((RHProfilePointerList *)&m_list)->*clear)();
    }
    RHShadowPoolAllocatedList m_list;
    char m_unknown[20];
};

template<class Ranges>
class RHShadowPoolDescriptor
{
public:
    unsigned long m_available;
    Ranges m_ranges;
};

inline RHShadowMemoryBlock *RHShadowPoolCopy(RHShadowMemoryBlock *first, RHShadowMemoryBlock *last, RHShadowMemoryBlock *destination)
{
    for (; first != last; ++first, ++destination)
    {
        RHShadowMemoryBlock &(RHShadowMemoryBlock::*assign)(const RHShadowMemoryBlock &) = &RHShadowMemoryBlock::FUN_005a0ef0;
        (destination->*assign)(*first);
    }
    return destination;
}

// TEMPLATE: GAME 0x0046eb80 FOLDED
// ?begin@?$list@URHShadowMemoryRange@@V?$allocator@URHShadowMemoryRange@@@std@@@std@@QAE?AViterator@12@XZ

// TEMPLATE: GAME 0x0044e8b0 FOLDED
// ?erase@?$list@URHShadowMemoryRange@@V?$allocator@URHShadowMemoryRange@@@std@@@std@@QAE?AViterator@12@V312@0@Z

// TEMPLATE: GAME 0x004e52a0 FOLDED
// ??1?$list@URHShadowMemoryRange@@V?$allocator@URHShadowMemoryRange@@@std@@@std@@QAE@XZ

// TEMPLATE: GAME 0x0057c9c0 FOLDED
// ??Eiterator@?$list@URHShadowMemoryRange@@V?$allocator@URHShadowMemoryRange@@@std@@@std@@QAE?AV012@H@Z

// TEMPLATE: GAME 0x0046eb80 FOLDED
// ?begin@?$list@URHShadowIteratorMemoryRange@@V?$allocator@URHShadowIteratorMemoryRange@@@std@@@std@@QAE?AViterator@12@XZ

// TEMPLATE: GAME 0x0044e8b0 FOLDED
// ?erase@?$list@URHShadowIteratorMemoryRange@@V?$allocator@URHShadowIteratorMemoryRange@@@std@@@std@@QAE?AViterator@12@V312@0@Z

// TEMPLATE: GAME 0x004e52a0 FOLDED
// ??1?$list@URHShadowIteratorMemoryRange@@V?$allocator@URHShadowIteratorMemoryRange@@@std@@@std@@QAE@XZ

// TEMPLATE: GAME 0x0057c9c0 FOLDED
// ??Eiterator@?$list@URHShadowIteratorMemoryRange@@V?$allocator@URHShadowIteratorMemoryRange@@@std@@@std@@QAE?AV012@H@Z

inline RHShadowMemoryBlockRanges::~RHShadowMemoryBlockRanges()
{
    m_list.clear();
}

inline RHShadowIteratorMemoryBlockRanges::~RHShadowIteratorMemoryBlockRanges()
{
    m_list.clear();
}

inline RHShadowPoolVectorStorage::~RHShadowPoolVectorStorage()
{
    RHShadowMemoryBlock *last = m_last;
    for (RHShadowMemoryBlock *first = m_first; first != last; ++first)
        first->FUN_005a0ed0(0);
    m_allocator.deallocate(m_first, m_end - m_first);
    m_first = 0;
    m_last = 0;
    m_end = 0;
}
// STUB: GAME 0x0059f7c0
inline RHShadowPoolBlocks::~RHShadowPoolBlocks() { Destroy(); }

// FUNCTION: GAME 0x0059f750
RHShadowPoolBlocks::RHShadowPoolBlocks() : m_dirty(true) {}

void rh_shadow_pool_blocks_ctor_emit()
{
    new RHShadowPoolBlocks;
    new RHShadowIteratorPoolBlocks;
}

// FUNCTION: GAME 0x0059f930
RHShadowIteratorPoolBlocks::RHShadowIteratorPoolBlocks() : m_dirty(true) {}

inline RHShadowIteratorPoolVectorStorage::~RHShadowIteratorPoolVectorStorage()
{
    RHShadowIteratorMemoryBlock *last = m_last;
    for (RHShadowIteratorMemoryBlock *first = m_first; first != last; ++first)
        ((RHShadowMemoryBlock *)first)->FUN_005a0ed0(0);
    m_allocator.deallocate(m_first, m_end - m_first);
    m_first = 0;
    m_last = 0;
    m_end = 0;
}
// STUB: GAME 0x0059f9a0
inline RHShadowIteratorPoolBlocks::~RHShadowIteratorPoolBlocks() { Destroy(); }

inline void RHShadowIteratorPoolBlocks::Destroy()
{
    RHShadowMemoryBlock *destination = RHShadowPoolCopy(
        (RHShadowMemoryBlock *)end(), (RHShadowMemoryBlock *)end(), (RHShadowMemoryBlock *)begin());
    ((RHShadowMemoryVector *)this)->FUN_0059fef0(destination, (RHShadowMemoryBlock *)end());
    m_last = (RHShadowIteratorMemoryBlock *)destination;
}

inline void RHShadowIteratorPoolBlocks::Clear()
{
    Destroy();
    m_dirty = true;
}

inline void RHShadowIteratorPoolBlocks::Append(const RHShadowMemoryBlock &block, bool second)
{
    if (second)
        ((RHShadowMemoryVector *)this)->FUN_005a0000((RHShadowMemoryBlock *)m_last, block);
    else
        ((RHShadowMemoryVector *)this)->FUN_0059fcf0((RHShadowMemoryBlock *)m_last, block);
    m_dirty = true;
}

inline void RHShadowIteratorPoolBlocks::FUN_005a0600(RHShadowIteratorMemoryBlock *position, unsigned count, const RHShadowMemoryBlock &value)
{
    ((RHShadowMemoryVector *)this)->FUN_005a0600((RHShadowMemoryBlock *)position, count, value);
}

inline void RHShadowPoolBlocks::Append(const RHShadowMemoryBlock &block, bool second)
{
    if (second)
        FUN_005a0000(m_last, block);
    else
        FUN_0059fcf0(m_last, block);
    m_dirty = true;
}

inline void RHShadowPoolBlocks::Clear()
{
    Destroy();
    m_dirty = true;
}

inline void RHShadowPoolBlocks::Destroy()
{
    RHShadowMemoryBlock *destination = RHShadowPoolCopy(end(), end(), begin());
    FUN_0059fef0(destination, end());
    m_last = destination;
}

inline RHShadowPoolPointers::~RHShadowPoolPointers()
{
    clear();
}

inline void RHShadowPoolPointers::Remove(unsigned index, bool second)
{
    if (_First == 0 || Size() <= index)
    {
        if (second)
            ((RHShadowMemoryVector *)this)->FUN_005a0200();
        else
            ((RHShadowMemoryVector *)this)->FUN_0059ff20();
    }
    ((RHShadowPointerVector *)this)->FUN_0059fc80(_First + index);
    m_dirty = true;
}

inline void RHShadowPoolPointers::Append(void *const &allocation)
{
    typedef std::vector<unsigned long> Vector;
    unsigned long *(Vector::*insert)(unsigned long *, const unsigned long &) = &Vector::insert;
    (((Vector *)this)->*insert)((unsigned long *)_Last, (const unsigned long &)allocation);
    m_dirty = true;
}

DECOMP_SIZE_ASSERT(RHShadowPoolClearRanges, 0x28)
DECOMP_SIZE_ASSERT(RHShadowPoolAllocatedRanges, 0x28)
DECOMP_SIZE_ASSERT(RHShadowPoolDescriptor<RHShadowPoolClearRanges>, 0x2c)
DECOMP_SIZE_ASSERT(RHShadowPoolBlocks, 0x48)
DECOMP_SIZE_ASSERT(RHShadowIteratorMemoryRange, 0x08)
DECOMP_SIZE_ASSERT(RHShadowAlphaIterator, 0x24)
DECOMP_SIZE_ASSERT(RHShadowIteratorMemoryBlock, 0x2c)
DECOMP_SIZE_ASSERT(RHShadowIteratorPoolBlocks, 0x48)
DECOMP_SIZE_ASSERT(RHShadowPoolPointers, 0x20)
DECOMP_SIZE_ASSERT(RHUnk0059ec90, 0x70)
DECOMP_SIZE_ASSERT(RHUnk0059f000, 0x70)
DECOMP_STATIC_ASSERT(offsetof(RHUnk0059ec90, m_blocks) == 8)
DECOMP_STATIC_ASSERT(offsetof(RHUnk0059ec90, m_pointers) == 0x50)

__forceinline RHUnk0059ec90::RHUnk0059ec90(unsigned capacity)
{
    RHShadowMemoryBlock block;
    m_capacity = capacity;
    void *allocation = operator new(capacity * sizeof(RHShadowEvent));
    void **(std::vector<void *>::*insert)(void **, void *const &) = &std::vector<void *>::insert;
    (m_pointers.*insert)(m_pointers.end(), allocation);
    m_pointers.m_dirty = true;
    RHShadowMemoryRange range = {0, capacity};
    block.m_tag = capacity;
    typedef std::list<RHShadowMemoryRange> RangeList;
    void (RangeList::*append)(const RHShadowMemoryRange &) = &RangeList::push_back;
    (block.m_ranges.m_list.*append)(range);
    block.m_ranges.m_dirty = true;
    m_blocks.FUN_0059fcf0(m_blocks.end(), block);
    m_blocks.m_dirty = true;
}

__forceinline RHUnk0059f000::RHUnk0059f000(unsigned capacity)
{
    m_capacity = capacity;
    void *allocation = operator new(capacity * sizeof(RHShadowAlphaIterator));
    void **(std::vector<void *>::*insert)(void **, void *const &) = &std::vector<void *>::insert;
    (m_pointers.*insert)(m_pointers.end(), allocation);
    m_pointers.m_dirty = true;
    RHShadowIteratorMemoryBlock *storage = m_blocks.m_allocator.allocate(1, 0);
    try
    {
        new (storage) RHShadowIteratorMemoryBlock;
    }
    catch (...)
    {
        m_blocks.m_allocator.deallocate(storage, 1);
        throw;
    }
    m_blocks.m_first = storage;
    m_blocks.m_last = storage + 1;
    m_blocks.m_end = storage + 1;
    RHShadowIteratorMemoryRange range = {0, capacity};
    storage->m_tag = capacity;
    storage->m_ranges.m_list.push_back(range);
    m_blocks.m_dirty = true;
}

// STUB: GAME 0x0058bff0
RHShadowPolygon::RHShadowPolygon()
    : m_134(RHShadowAllocator()), m_158(RHShadowAllocator()),
      m_198(RHShadowAllocator()), m_1bc(RHShadowAllocator()),
      m_1e0(RHShadowAllocator())
{
    m_218 = false;
    m_219 = false;
    m_194 = new RHUnk0059ec90(500);
    m_190 = new RHUnk0059f000(500);
    m_50 = 0;
    m_grid = g_unk0x6c0a9c;
    m_4 = g_unk0x6c11d0;
}

// TEMPLATE: GAME 0x0059f720 FOLDED
// ?AllocateNode@RHShadowAreaNodeList@@QAEPAURHUnk005c9010Node@@PAU2@0@Z
RHUnk005c9010Node *RHShadowAreaNodeList::AllocateNode(RHUnk005c9010Node *next, RHUnk005c9010Node *previous)
{
    RHUnk005c9010Node *node = new RHUnk005c9010Node;
    node->m_next = next ? next : node;
    node->m_prev = previous ? previous : node;
    return node;
}

RHUnk005c9010Node *RHShadowEraseNodeList::AllocateNode(RHUnk005c9010Node *next, RHUnk005c9010Node *previous)
{
    RHUnk005c9010Node *node = new RHUnk005c9010Node;
    node->m_next = next ? next : node;
    node->m_prev = previous ? previous : node;
    return node;
}

// SYNTHETIC: GAME 0x0059f370
// RHUnk0059ec90::`scalar deleting destructor'

// FUNCTION: GAME 0x0059f390
RHUnk0059ec90::~RHUnk0059ec90()
{
    unsigned count = m_pointers.Size();
    for (unsigned index = 0; index < count; ++index)
        operator delete(m_pointers[index]);
}

// SYNTHETIC: GAME 0x0059f580
// RHUnk0059f000::`scalar deleting destructor'

// FUNCTION: GAME 0x0059f5a0
RHUnk0059f000::~RHUnk0059f000()
{
    unsigned count = m_pointers.Size();
    for (unsigned index = 0; index < count; ++index)
        operator delete(m_pointers[index]);
}

void rh_shadow_pool_lifetime_emit(RHUnk0059ec90 *events, RHUnk0059f000 *iterators)
{
    events->RHUnk0059ec90::~RHUnk0059ec90();
    iterators->RHUnk0059f000::~RHUnk0059f000();
}

// Parked: pointer-loop strength reduction, descriptor-copy induction and destructor temporaries differ.
// STUB: GAME 0x0059ec90
void RHUnk0059ec90::FUN_0059ec90()
{
    RHUnk0059ec90 &pool = *this;
    RHShadowPoolDescriptor<RHShadowPoolClearRanges> block;
    for (unsigned index = pool.m_pointers.Size() - 1; index > 0; --index)
    {
        operator delete(pool.m_pointers[index]);
        pool.m_pointers.Remove(index, false);
    }
    pool.m_blocks.Clear();
    block.m_available = pool.m_capacity;
    RHShadowMemoryRange range;
    range.m_first = 0;
    range.m_last = pool.m_capacity;
    RHShadowMemoryList &list = *(RHShadowMemoryList *)&block.m_ranges.m_list;
    RHShadowMemoryNode *head = list.m_head;
    RHShadowMemoryNode *node = list.FUN_0059fcc0(head, head->m_previous);
    head->m_previous = node;
    node->m_previous->m_next = node;
    typedef std::pair<const unsigned long, RHsoundGroup *> Pair;
    void (__cdecl *construct)(Pair *, const Pair &) = &std::_Construct;
    construct((Pair *)&node->m_value, (const Pair &)range);
    ++list.m_count;
    block.m_ranges.m_dirty = true;
    pool.m_blocks.FUN_005a02e0(pool.m_blocks.m_last, 1, (const RHShadowMemoryBlock &)block);
    pool.m_blocks.m_dirty = true;
}

// Parked: iterator-result slot coloring and scalar register scheduling differ.
// STUB: GAME 0x0059ee30
RHShadowEvent *RHUnk0059ec90::FUN_0059ee30()
{
    RHUnk0059ec90 &pool = *this;
    unsigned index;
    for (index = 0; index < pool.m_pointers.Size(); ++index)
        if (((RHShadowPoolDescriptor<RHShadowMemoryAssignmentList> *)pool.m_blocks.m_first)[index].m_available > 0)
            goto foundEvent;
    {
        RHShadowPoolDescriptor<RHShadowPoolAllocatedRanges> block;
        block.m_available = pool.m_capacity;
        RHShadowMemoryRange range;
        range.m_first = 0;
        range.m_last = pool.m_capacity;
        ((RHHumanOpponentListCalls *)&block.m_ranges)->FUN_00486110(
                RHHumanOpponentIterator((RHHumanOpponentNode *)block.m_ranges.m_list.m_4), (const RHHumanOpponent &)range);
        block.m_ranges.m_list.m_10 = true;
        pool.m_blocks.Append((const RHShadowMemoryBlock &)block, false);
        RHShadowEvent *allocation = (RHShadowEvent *)operator new(sizeof(RHShadowEvent) * pool.m_capacity);
        pool.m_pointers.Append((void *const &)allocation);
        index = pool.m_pointers.Size() - 1;
    }
foundEvent:
    RHShadowEvent *allocation = (RHShadowEvent *)pool.m_pointers[index];
    --((RHShadowPoolDescriptor<RHShadowMemoryAssignmentList> *)pool.m_blocks.m_first)[index].m_available;
    unsigned offset = ((RHShadowPoolDescriptor<RHShadowMemoryAssignmentList> *)pool.m_blocks.m_first)[index].m_ranges.m_head->m_next->m_value.m_first;
    ((RHShadowPoolDescriptor<RHShadowMemoryAssignmentList> *)pool.m_blocks.m_first)[index].m_ranges.At(0).m_first = offset + 1;
    --((RHShadowPoolDescriptor<RHShadowMemoryAssignmentList> *)pool.m_blocks.m_first)[index].m_ranges.At(0).m_last;
    if (((RHShadowPoolDescriptor<RHShadowMemoryAssignmentList> *)pool.m_blocks.m_first)[index].m_ranges.At(0).m_last == 0)
    {
        ((RHShadowPoolDescriptor<RHShadowMemoryAssignmentList> *)pool.m_blocks.m_first)[index].m_ranges.RemoveFirst();
    }
    return allocation + offset;
}

// Parked: pointer-loop strength reduction, descriptor-copy induction and destructor temporaries differ.
// STUB: GAME 0x0059f000
void RHUnk0059f000::FUN_0059f000()
{
    RHUnk0059f000 &pool = *this;
    RHShadowPoolDescriptor<RHShadowPoolClearRanges> block;
    for (unsigned index = pool.m_pointers.Size() - 1; index > 0; --index)
    {
        operator delete(pool.m_pointers[index]);
        pool.m_pointers.Remove(index, true);
    }
    pool.m_blocks.Clear();
    block.m_available = pool.m_capacity;
    RHShadowMemoryRange range;
    range.m_first = 0;
    range.m_last = pool.m_capacity;
    RHShadowMemoryList &list = *(RHShadowMemoryList *)&block.m_ranges.m_list;
    RHShadowMemoryNode *head = list.m_head;
    RHShadowMemoryNode *node = list.FUN_0059fcc0(head, head->m_previous);
    head->m_previous = node;
    node->m_previous->m_next = node;
    typedef std::pair<const unsigned long, RHsoundGroup *> Pair;
    void (__cdecl *construct)(Pair *, const Pair &) = &std::_Construct;
    construct((Pair *)&node->m_value, (const Pair &)range);
    ++list.m_count;
    block.m_ranges.m_dirty = true;
    pool.m_blocks.FUN_005a0600(pool.m_blocks.m_last, 1, (const RHShadowMemoryBlock &)block);
    pool.m_blocks.m_dirty = true;
}

// Parked: iterator-result slot coloring and scalar register scheduling differ.
// STUB: GAME 0x0059f1a0
RHShadowIterator *RHUnk0059f000::FUN_0059f1a0()
{
    RHUnk0059f000 &pool = *this;
    unsigned index;
    for (index = 0; index < pool.m_pointers.Size(); ++index)
        if (((RHShadowPoolDescriptor<RHShadowMemoryAssignmentList> *)pool.m_blocks.m_first)[index].m_available > 0)
            goto foundIterator;
    {
        RHShadowPoolDescriptor<RHShadowPoolAllocatedRanges> block;
        block.m_available = pool.m_capacity;
        RHShadowMemoryRange range;
        range.m_first = 0;
        range.m_last = pool.m_capacity;
        ((RHHumanOpponentListCalls *)&block.m_ranges)->FUN_00486110(
                RHHumanOpponentIterator((RHHumanOpponentNode *)block.m_ranges.m_list.m_4), (const RHHumanOpponent &)range);
        block.m_ranges.m_list.m_10 = true;
        pool.m_blocks.Append((const RHShadowMemoryBlock &)block, true);
        RHShadowAlphaIterator *allocation = (RHShadowAlphaIterator *)operator new(sizeof(RHShadowAlphaIterator) * pool.m_capacity);
        pool.m_pointers.Append((void *const &)allocation);
        index = pool.m_pointers.Size() - 1;
    }
foundIterator:
    RHShadowAlphaIterator *allocation = (RHShadowAlphaIterator *)pool.m_pointers[index];
    --((RHShadowPoolDescriptor<RHShadowMemoryAssignmentList> *)pool.m_blocks.m_first)[index].m_available;
    unsigned offset = ((RHShadowPoolDescriptor<RHShadowMemoryAssignmentList> *)pool.m_blocks.m_first)[index].m_ranges.m_head->m_next->m_value.m_first;
    ((RHShadowPoolDescriptor<RHShadowMemoryAssignmentList> *)pool.m_blocks.m_first)[index].m_ranges.At(0).m_first = offset + 1;
    --((RHShadowPoolDescriptor<RHShadowMemoryAssignmentList> *)pool.m_blocks.m_first)[index].m_ranges.At(0).m_last;
    if (((RHShadowPoolDescriptor<RHShadowMemoryAssignmentList> *)pool.m_blocks.m_first)[index].m_ranges.At(0).m_last == 0)
    {
        ((RHShadowPoolDescriptor<RHShadowMemoryAssignmentList> *)pool.m_blocks.m_first)[index].m_ranges.RemoveFirst();
    }
    return allocation + offset;
}

void rh_shadow_memory_emit(RHShadowMemoryList *list, RHShadowMemoryVector *blocks,
    RHShadowPointerVector *pointers, RHShadowMemoryBlock *first, RHShadowMemoryBlock *last,
    RHShadowMemoryNode *node, const RHShadowMemoryRange &value)
{
    list->FUN_0059fbe0(value);
    blocks->FUN_0059fc40();
    blocks->FUN_0059fcf0(first, *last);
    blocks->FUN_005a0000(first, *last);
    blocks->FUN_005a02e0(first, 2, *last);
    blocks->FUN_005a0600(first, 2, *last);
    pointers->FUN_0059fc80(pointers->m_first);
    list->FUN_0059fcc0(node, node);
    blocks->FUN_0059fef0(first, last);
    blocks->FUN_005a0990();
    blocks->FUN_005a0920(first, last, first);
    blocks->FUN_005a0960(first, 1, *last);
    blocks->FUN_005a09c0(first, last, first);
    blocks->FUN_005a0a00(first, 1, *last);
    FUN_005a0a30(first, last, *last);
    FUN_005a0b90(first, last, last);
    first->FUN_005a0ed0(0);
    first->FUN_005a0ef0(*last);
    ((RHShadowMemoryAssignmentList *)list)->FUN_005a1020(*(RHShadowMemoryAssignmentList *)list);
    ((RHShadowMemoryAssignmentList *)list)->FUN_005a1140(*(RHShadowMemoryAssignmentList *)list, 0);
}

void rh_shadowpolygon_emit(RHShadowPolygon *polygon, const SBGeoBoundingBox2D &box, float zoom, RHElementActor *actor, RHUnk00613e90 &point, RHviewParameters &view, unsigned long flags)
{
    polygon->DisplayDebug(box, zoom, actor, point, view, flags);
}

void rh_shadow_memory_range_error_emit(const RHShadowMemoryVector *blocks, bool second)
{
    if (second)
        blocks->FUN_005a0200();
    else
        blocks->FUN_0059ff20();
}

// FUNCTION: GAME 0x005df9e0
float RHUnk005df860::FUN_005df9e0(float x, float y)
{
    return x * m_4c + y * m_50 + m_54;
}

void rh_shadow_plane_emit(RHShadowUnk005df9e0 *plane)
{
    plane->FUN_005df9e0(0.0f, 0.0f);
}
