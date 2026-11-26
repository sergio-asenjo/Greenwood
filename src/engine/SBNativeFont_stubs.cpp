#include "SBNativeFont.h"

#include "SBGeoBoundingBox2DCore.h"

// FUNCTION: GAME 0x006090a0
bool SBGeoBoundingBox2D::FUN_006090a0() const
{
    if (m_flag)
        return m_p0.m_x <= m_p1.m_x && m_p0.m_y <= m_p1.m_y;
    return true;
}

// FUNCTION: GAME 0x00617e20
SBResourceUnkKeyIterator SBNativeFontCharacterTree::FUN_00617e20(const unsigned short &character)
{
    return SBResourceUnkKeyIterator(FUN_00618280(character));
}
