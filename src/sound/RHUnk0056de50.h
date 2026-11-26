#ifndef RHUNK0056DE50_H
#define RHUNK0056DE50_H

#include "RHMotionAreaList.h"
#include "RHMalignityPosition.h"

class RHUnk0056de50
{
public:
    RHUnk0056de50();
    ~RHUnk0056de50();
    RHMalignityPosition m_position;
    int m_priority;
    void SetPosition(const RHMalignityPosition &position, int priority)
    {
        if (m_priority <= priority)
        {
            m_priority = priority;
            m_position = position;
        }
    }
    RHMotionAreaList<void *> m_14;
    int m_38;
    char m_3c;
    char m_3d[3];
};

#endif
