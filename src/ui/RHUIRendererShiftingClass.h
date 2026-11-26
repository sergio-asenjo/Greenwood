#ifndef RHUIRENDERERSHIFTINGCLASS_H
#define RHUIRENDERERSHIFTINGCLASS_H

#include "RHPortraitRenderer0060dab0.h"

// VTABLE: GAME 0x00679ebc
class RHUIRendererShifting : public RHPortraitRenderer0060dab0
{
public:
    RHUIRendererShifting();
    ~RHUIRendererShifting();
    bool Render(unsigned int id);
    void SetCounter(unsigned short value) { m_counter = value; }
    void Emit();
    unsigned short m_counter;
};

#endif
