#ifndef RHACTORTRANSLATION_H
#define RHACTORTRANSLATION_H

#include <new>

template <class T>
inline T &RHActorField(void *object, int offset)
{
    return *(T *)((char *)object + offset);
}

template <class T>
inline const T &RHActorField(const void *object, int offset)
{
    return *reinterpret_cast<const T *>(static_cast<const char *>(object) + offset);
}

#include "RHOrderCore.h"

#include "RHActorTranslationSequenceCalls.h"

inline void AppendTranslatedOrder(RHUnk00584d60 *sequence, RHOrder *order, int code)
{
    order->m_2a = 0;
    order->m_24 = code;
    sequence->FUN_00585970(order);
}

#endif
