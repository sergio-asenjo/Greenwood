#include "SBGeoVector2D.h"

// FUNCTION: GAME 0x005fc400
SBGeoVector2D::SBGeoVector2D(const SBGeoPoint2D &first, const SBGeoPoint2D &second)
    : SBGeoPoint2D(second.m_x - first.m_x, second.m_y - first.m_y)
{
}
