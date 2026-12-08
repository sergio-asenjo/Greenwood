#ifndef RHMOBILEVECTORARRAY_H
#define RHMOBILEVECTORARRAY_H

#if !defined(RHFASTFINDGEOMETRY_H) && !defined(SBGEO_VECTOR2D_VIEW)
#include "SBGeoVector2D.h"
#endif
#include <vector>

// SIZE 0x24
class RHMobileVectorArray : public std::vector<SBGeoVector2D>
{
public:
    RHMobileVectorArray() : m_14(true) {}
    explicit RHMobileVectorArray(const std::allocator<SBGeoVector2D> &allocator)
        : std::vector<SBGeoVector2D>(allocator), m_14(true) {}
    // FUNCTION: GAME 0x004afac0
    ~RHMobileVectorArray() { Destroy(); }
    void Destroy() { clear(); }
    const SBGeoVector2D *First() const { return _First; }
    void RemoveAll()
    {
        iterator (std::vector<SBGeoVector2D>::*eraseRange)(iterator, iterator) = &std::vector<SBGeoVector2D>::erase;
        (this->*eraseRange)(begin(), end());
        m_14 = true;
    }
    void InsertLast(const SBGeoVector2D &value)
    {
        void (std::vector<SBGeoVector2D>::*insertCount)(iterator, size_type, const SBGeoVector2D &) = &std::vector<SBGeoVector2D>::insert;
        (this->*insertCount)(end(), 1, value);
        m_14 = true;
    }
    unsigned m_10;
    bool m_14;
    unsigned m_18;
    SBGeoVector2D m_1c;
};

#endif
