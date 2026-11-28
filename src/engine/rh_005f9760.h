#ifndef RH_005F9760_H
#define RH_005F9760_H

#include <windows.h>
#include <stdio.h>

class RHUnk005f9760
{
public:
    RHUnk005f9760();
    ~RHUnk005f9760();
    bool FUN_005f9780(const char *path);
    bool FUN_005f97f0(FILE *file, unsigned long start, unsigned long kind, unsigned long end,
        int flags, HANDLE process, const char *name, const void *context);
    unsigned long m_0;
    unsigned long m_4;
};

#endif
