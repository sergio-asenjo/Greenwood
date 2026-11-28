#ifndef RHSOUNDSETTINGS_H
#define RHSOUNDSETTINGS_H

#include "Decomp.h"

class RHElementActor;

// SIZE 0x18
struct RHSoundSettings
{
    RHSoundSettings();
    RHSoundSettings(const RHSoundSettings &other);
    ~RHSoundSettings();
    int m_00; // 0x00
    undefined m_04[8]; // 0x04
    union
    {
        void *m_0c;
        unsigned long m_soundId;
        unsigned short m_remark;
    };
    undefined m_10[4]; // 0x10
    union
    {
        void *m_14;
        RHElementActor *m_actor;
    };
};

#endif
