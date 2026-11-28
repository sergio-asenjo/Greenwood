#ifndef RHUNK004E49F0ENTRY_H
#define RHUNK004E49F0ENTRY_H

#include "RHUnk004e4500.h"

class RHPathArray;

class RHUnk004e49f0Indices : public std::vector<unsigned short>
{
public:
    RHUnk004e49f0Indices() : m_dirty(true) {}
    ~RHUnk004e49f0Indices() { Clear(); }
    void Clear() { clear(); }
    void Append(const unsigned short &value)
    {
        push_back(value);
        m_dirty = true;
    }
    undefined4 m_10;
    bool m_dirty;
    undefined m_15[0xb];
};

class RHUnk004e49f0Entry : public RHUnk004e4500
{
public:
    RHUnk004e49f0Indices m_2c;
    RHPathArray *m_4c;
};

#endif
