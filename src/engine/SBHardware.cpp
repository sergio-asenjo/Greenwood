#include <windows.h>
#include "SBHardware.h"
#include "RHUnk0060f8a0.h"

// STUB: GAME 0x0060f2b0
RHUnk0060f8a0::RHUnk0060f8a0()
    : m_04(), m_14(0x11), m_18(0), m_20(0xffff), m_22(0xffff), m_24(0xffff)
{
    for (int index = 0; index != 6; ++index)
        m_1a[index] = 0;
}

// FUNCTION: GAME 0x0060f880
void *RHUnk0060f8a0::FUN_0060f880(unsigned flags)
{
    this->RHUnk0060f8a0::~RHUnk0060f8a0();
    if (flags & 1)
        operator delete(this);
    return this;
}

// FUNCTION: GAME 0x0060f8a0
RHUnk0060f8a0::~RHUnk0060f8a0()
{
    *(unsigned *)this = 0x67a874;
}

// FUNCTION: GAME 0x0060f8f0
unsigned long SBHardware::GetAmountOfPhysicalMemory()
{
    MEMORYSTATUS status;
    GlobalMemoryStatus(&status);
    return status.dwTotalPhys >> 20;
}

// FUNCTION: GAME 0x0060f910
unsigned long SBHardware::GetAmountOfFreePhysicalMemory()
{
    MEMORYSTATUS status;
    GlobalMemoryStatus(&status);
    return status.dwAvailPhys >> 20;
}

// FUNCTION: GAME 0x0060f930
unsigned long SBHardware::GetAmountOfPageMemory()
{
    MEMORYSTATUS status;
    GlobalMemoryStatus(&status);
    return status.dwTotalPageFile >> 20;
}

// FUNCTION: GAME 0x0060f950
unsigned long SBHardware::GetAmountOfFreePageMemory()
{
    MEMORYSTATUS status;
    GlobalMemoryStatus(&status);
    return status.dwAvailPageFile >> 20;
}

unsigned long SBHardware::Emit()
{
    return GetAmountOfPhysicalMemory() + GetAmountOfFreePhysicalMemory() + GetAmountOfPageMemory() + GetAmountOfFreePageMemory();
}
