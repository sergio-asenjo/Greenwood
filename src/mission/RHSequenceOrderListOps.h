#ifndef RHSEQUENCEORDERLISTOPS_H
#define RHSEQUENCEORDERLISTOPS_H

#include "RHOrderCore.h"
#include "RHSequenceGenericCalls.h"

inline void RHSequenceOrderList::DeleteAll()
{
    for (m_cursor = begin(); m_cursor != end(); ++m_cursor)
        delete *m_cursor;
    clear();
}

#endif
