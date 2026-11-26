#include "RHElementActorAnimal.h"

// Target 0x005883a0.

// FUNCTION: GAME 0x005fc4d0
SBGeoVector2D &SBGeoVector2D::FUN_005fc4d0(float factor)
{
    m_x *= factor;
    m_y *= factor;
    return *this;
}

// FUNCTION: GAME 0x005fc7c0
void SBGeoVector2D::FUN_005fc7c0(float value)
{
    float factor = Unk005fc6a0(value);
    m_x /= factor;
    m_y /= factor;
}
