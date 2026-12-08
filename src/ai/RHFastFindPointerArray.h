#ifndef RHFASTFINDPOINTERARRAY_H
#define RHFASTFINDPOINTERARRAY_H

#include "SBArray.h"

struct RHFastFindPointerArray : public SBArray<void *>
{
    RHFastFindPointerArray() {}
    explicit RHFastFindPointerArray(const std::allocator<void *> &allocator) : SBArray<void *>(allocator) {}
    int size() const { return _First == 0 ? 0 : _Last - _First; }
    inline void RemoveAll();
    void AppendMaterial(void *const &value);
    RHFastFindPointerArray &FUN_004ff0a0(const RHFastFindPointerArray &source);
};

#endif
