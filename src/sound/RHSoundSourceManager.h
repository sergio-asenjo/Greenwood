#ifndef RHSOUNDSOURCEMANAGER_H
#define RHSOUNDSOURCEMANAGER_H

#include "RHSoundSourceManagerCore.h"
#include "RHSoundSourceCore.h"
#include <vector>

void RHSerializeName(SBFile &, const char *);

inline void RHSoundSourceArray::RemoveAll()
{
    erase(begin(), end());
    m_changed = true;
}

#endif
