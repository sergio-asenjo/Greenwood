#ifndef SBLISTTRAVERSAL_H
#define SBLISTTRAVERSAL_H

#include "SBList.h"

template<class T> inline void SBList<T>::GoToForTraversal(int wanted)
{
#include "SBListSeek.inl"
}

template<class T> inline void SBListAutoDeleteStorage<T>::Seek(int wanted)
{
#include "SBListSeek.inl"
}

#endif
