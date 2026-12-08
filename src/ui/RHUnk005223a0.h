#ifndef RHUNK005223A0_H
#define RHUNK005223A0_H

#include "RHMalignityPosition.h"

class RHUnk0051a5e0;

struct RHUnk005223a0Source
{
    RHMalignityPosition position;
};

class RHUnk005223a0
{
public:
    RHUnk005223a0(const RHUnk005223a0Source &source, short value);

    unsigned m_00;
    RHUnk005223a0Source m_04;
    short m_14;
    RHUnk0051a5e0 *m_18;
};

#endif
