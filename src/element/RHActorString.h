#ifndef RHACTORSTRING_H
#define RHACTORSTRING_H

#include <string>
#include <memory.h>

class RHActorString
{
public:
    char m_0;
    char *m_4;
    unsigned m_8;
    unsigned m_c;

    const char *c_str() const { return m_4 ? m_4 : ""; }
    void FUN_00402260(unsigned length);
    void FUN_00401ee0(bool release);
};

#endif
