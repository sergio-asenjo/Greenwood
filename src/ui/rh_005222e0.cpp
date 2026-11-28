#include "RHSeekPoint.h"

class RHEngine;
extern RHEngine *g_pEngine;

// FUNCTION: GAME 0x005222e0
char RHSeekPoint::CalculateInterest()
{
    int delta = (int)(*(unsigned *)((char *)g_pEngine + 0x4a94) - m_14);
    if (delta >= 0)
        m_38 = 100;
    else if (delta <= -10000)
        m_38 = 0;
    else
        m_38 = (char)(delta * 100 / 10000 + 100);
    return m_38;
}

// FUNCTION: GAME 0x00522330
void RHSeekPoint::SubtractInterest(unsigned char amount)
{
    unsigned now = *(unsigned *)((char *)g_pEngine + 0x4a94);
    if (m_14 < now)
        m_14 = now;
    m_14 += amount * 100;
    unsigned maximum = now + 10000;
    if (m_14 > maximum)
        m_14 = maximum;
}
