#ifndef RHMANAGERLISTINDEX_H
#define RHMANAGERLISTINDEX_H

#include "RHSeqList.h"
#include "RHSequenceManager.h"

template<class T>
inline T &RHManagerList<T>::operator[](int wanted)
{
    ((RHSeqList *)this)->GoTo(wanted);
    return *cursor;
}

#endif
