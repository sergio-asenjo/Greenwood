#include "SBNullstr.h"
#include "RHElementNet.h"
#include "RHPlaneCalls.h"
#include "RHFastFindGridCore.h"
#include "SBGeoVectorRotation.h"
#include "RHSpriteCore.h"
#include "RHUnk005a3450.h"

// STUB: GAME 0x004b1730
void RHElementNet::FUN_004b1730()
{
    int frames = (int)ComputeNumberOfFramesLeft() + (-15);
    m_1c0 = frames;
    if (!(frames > 0))
        m_1c0 = 1;

    if (m_50->Layer() == 0xffff)
    {
        m_1c4 = 1;
        return;
    }
    m_1c4 = 0;

    RHUnk005a3450 *ground = static_cast<RHUnk005a3450 *>(m_50->m_e8);
    if (ground != 0)
    {
        if (ground->FirstPlane().Normal().z <= 0.87f)
        {
            m_1c4 = 1;
            return;
        }
    }

    RHUnk00613e90 displaced;
    RHUnk00613e90 raised;
    RHUnk00613e90 nearPoint;
    RHUnk00613e90 farPoint;
    const RHUnk00613e90 landing = m_10c;
    SBGeoPoint2D mapPoint;
    SBGeoVector2D direction(40.0f, 0.0f);
    float raisedHeight = landing.z + 20.0f;

    for (unsigned i = 0; i < 8; ++i)
    {
        ((RHEngineCameraRotationCalls *)&direction)->FUN_005fc9a0(0.7853981633974483f, 1.0f);
        displaced = landing;
        displaced.x = landing.x + direction.m_x;
        displaced.y += direction.m_y;
        mapPoint.m_x = displaced.x;
        mapPoint.m_y = displaced.y - displaced.z;
        if (ground)
        {
            RHUnk005df860 &plane = ground->FirstPlane();
            raised.x = mapPoint.m_x;
            raised.z = (raised.x * plane.m_4c + mapPoint.m_y * plane.m_50 + plane.m_54) /
                (1.0f - plane.m_50);
            raised.y = raised.z + mapPoint.m_y;
        }
        else
        {
            raised.x = displaced.x;
            raised.y = displaced.y;
            raised.z = 0.0f;
        }
        nearPoint = raised;
        nearPoint.z += 20.0f;
        farPoint = landing;
        farPoint.z = raisedHeight;
        if (!m_64->FUN_004eff80(nearPoint, farPoint, 1))
        {
            m_1c4 = 1;
            break;
        }
        farPoint = raised;
        farPoint.z -= 40.0f;
        if (m_64->FUN_004eff80(nearPoint, farPoint, 1))
        {
            m_1c4 = 1;
            break;
        }
    }
}

// TEMPLATE: GAME 0x0044e8b0 FOLDED
// ?FUN_0044e8b0@RHNetListStorage@@QAE?AURHScriptIter@@U2@0@Z
RHScriptIter RHNetListStorage::FUN_0044e8b0(RHScriptIter first, RHScriptIter last)
{
    RHScriptNode *node = first.node;
    while (node != last.node)
    {
        RHScriptNode *erased = node;
        node = node->next;
        erased->prev->next = erased->next;
        erased->next->prev = erased->prev;
        operator delete(erased);
        --m_08;
    }
    return RHScriptIter(node);
}

// TEMPLATE: GAME 0x00424410 FOLDED
// ?FUN_00424410@RHNetListStorage@@QAE?AURHScriptIter@@U2@ABQAX@Z
RHScriptIter RHNetListStorage::FUN_00424410(RHScriptIter position, void *const &value)
{
    RHScriptNode *next = position.node;
    RHScriptNode *previous = next->prev;
    RHScriptNode *node = (RHScriptNode *)operator new(sizeof(RHScriptNode));
    node->next = next ? next : node;
    node->prev = previous ? previous : node;
    next->prev = node;
    node->prev->next = node;
    new (&node->data) void *(value);
    ++m_08;
    return RHScriptIter(node);
}
