#ifndef RHFASTFINDARRAYOPS_H
#define RHFASTFINDARRAYOPS_H

#include <vector>

#include "RHScriptFXArray.h"

class RHFastFindGateArray : public RHScriptFXArray
{
public:
    unsigned int FUN_0059fbc0()
    {
        typedef unsigned (std::vector<unsigned long>::*Size)() const;
        Size size = &std::vector<unsigned long>::size;
        return (((const std::vector<unsigned long> *)this)->*size)();
    }
    void InsertLast(void *const &value, bool inlineCopy = true, bool externalSize = false, bool sourceFirst = false);
};

#endif
