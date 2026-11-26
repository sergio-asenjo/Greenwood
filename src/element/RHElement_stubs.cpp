#include "SBNullstr.h"
#include "RHElement.h"

RHElementAreaListBase::RHElementAreaListBase(const char &) {}
RHElementAreaListBase::~RHElementAreaListBase() {}
void RHElementAreaListBase::Clear() {}
RHElementAreaIter RHElementAreaListBase::begin() { return RHElementAreaIter(m_04->next); }
RHElementAreaIter RHElementAreaListBase::erase(RHElementAreaIter first, RHElementAreaIter) { return first; }
#include "RHTransientPointerListConstruction.h"

template class RHTransientPointerList<RHElementArea>;
template class RHTransientPointerList<RHElevationLine>;
template class RHTransientPointerList<void>;

#include "SBList.h"

class RHElementActorHuman;
class RHUnk005a3450;

// TEMPLATE: GAME 0x0040f060 FOLDED
// ??0?$SBListUnique@PAVRHUnk005a3450@@@@QAE@XZ
template<> SBListUnique<RHUnk005a3450 *>::SBListUnique() {}
// TEMPLATE: GAME 0x0040f060 FOLDED
// ??0?$SBListUnique@PAVRHElementActorHuman@@@@QAE@XZ
template<> SBListUnique<RHElementActorHuman *>::SBListUnique() {}

// TEMPLATE: GAME 0x0040f060 FOLDED
// ??0?$RHTransientPointerList@VRHElementArea@@@@QAE@XZ

// TEMPLATE: GAME 0x0040f060 FOLDED
// ??0?$RHTransientPointerList@VRHElevationLine@@@@QAE@XZ

// TEMPLATE: GAME 0x0040f060 FOLDED
// ??0?$RHTransientPointerList@X@@QAE@XZ
