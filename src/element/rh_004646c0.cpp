#include "RHElementActor.h"
#include "RHSequenceElementCalls.h"

// FUNCTION: GAME 0x004646c0
void RHElementActor::FreezeExecution()
{
    m_149 = 1;
    if (m_130)
        reinterpret_cast<RHSequenceElementCalls *>(m_130)->Slot0c(6, 1);
}
