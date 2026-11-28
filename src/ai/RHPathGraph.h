#ifndef RH_PATH_GRAPH_H
#define RH_PATH_GRAPH_H

#include "RHPathFinderCore.h"
#include "SBArray.h"
#include "SBList.h"
#include "SBGeoVector2D.h"

class RHUnk005595b0;
class RHUnk005595e0;

union RHPathLinkReference
{
    unsigned index;
    RHUnk005595b0 *link;
};

union RHPathConfigurationReference
{
    unsigned index;
    RHUnk005595e0 *configuration;
};

class RHUnk005594f0Array : public std::vector<unsigned char>
{
public:
    RHUnk005594f0Array() : m_dirty(true) {}
    ~RHUnk005594f0Array() { Destroy(); }
    void Destroy() { clear(); }
    void Append(unsigned char value)
    {
        SBVectorAppend(*this, value);
        m_dirty = true;
    }
    unsigned char *m_current;
    bool m_dirty;
    bool m_forward;
    long m_index;
    unsigned char m_value;
};

class RHUnk005594f0
{
public:
    RHUnk005594f0();
    ~RHUnk005594f0();
    SBGeoPoint2D m_0;
    unsigned char m_8;
    float m_c;
    float m_10;
    float m_14;
    RHUnk005595b0 *m_18;
    unsigned char m_1c;
    unsigned char m_1d;
    SBList<RHPathLinkReference> m_20;
    SBList<RHPathLinkReference> m_44;
    unsigned long requiredState;
    SBGeoVector2D m_6c;
    SBGeoVector2D m_74;
    RHUnk005594f0Array m_7c;
};

class RHUnk005595b0
{
public:
    RHUnk005595b0();
    ~RHUnk005595b0();
    RHUnk005594f0 *m_0;
    RHUnk005594f0 *m_4;
    float m_8;
    unsigned long requiredState;
    SBList<RHPathConfigurationReference> m_10;
};

class RHUnk005595e0
{
public:
    RHUnk005595e0();
    ~RHUnk005595e0();
    unsigned char m_0;
    unsigned char m_1;
    SBList<bool> m_4;
    SBList<bool> m_28;
};

DECOMP_SIZE_ASSERT(RHUnk005594f0, 0x9c)
DECOMP_SIZE_ASSERT(RHUnk005595b0, 0x34)
DECOMP_SIZE_ASSERT(RHUnk005595e0, 0x4c)
DECOMP_STATIC_ASSERT(offsetof(RHUnk005594f0, m_20) == 0x20)
DECOMP_STATIC_ASSERT(offsetof(RHUnk005594f0, m_44) == 0x44)
DECOMP_STATIC_ASSERT(offsetof(RHUnk005594f0, m_7c) == 0x7c)
DECOMP_STATIC_ASSERT(offsetof(RHUnk005595b0, m_10) == 0x10)
DECOMP_STATIC_ASSERT(offsetof(RHUnk005595e0, m_4) == 0x4)
DECOMP_STATIC_ASSERT(offsetof(RHUnk005595e0, m_28) == 0x28)
DECOMP_SIZE_ASSERT(RHPathGraphLayers, 0x20)
DECOMP_SIZE_ASSERT(RHPathGraphNodes, 0x24)
DECOMP_SIZE_ASSERT(RHPathSectorConversion, 4)

#endif
