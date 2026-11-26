#ifndef RHUIRENDERERSHIFTINGTITBITCLASS_H
#define RHUIRENDERERSHIFTINGTITBITCLASS_H

#include "RHUIRendererShiftingClass.h"

// VTABLE: GAME 0x00679ecc
class RHUIRendererShiftingTitbit : public RHUIRendererShifting
{
public:
    RHUIRendererShiftingTitbit();
    ~RHUIRendererShiftingTitbit();
    bool Render(unsigned);
    void Emit();
    unsigned m_54;
    bool m_58;
    bool m_59;
};

#endif
