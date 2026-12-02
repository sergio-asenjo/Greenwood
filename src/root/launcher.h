#ifndef RH_LAUNCHER_H
#define RH_LAUNCHER_H

#include <windows.h>
#include <list>
#include <string>

#include "RHUnk00408f50.h"

class RHUnk0040bc00 : public std::list<std::string>
{
public:
    explicit RHUnk0040bc00(const std::allocator<std::string> &allocator);
};

extern unsigned char g_launcherQuitRequested;
extern bool g_unk0x006c0692;
extern bool g_unk0x006c0699;
extern bool g_unk0x006c069a;

void FUN_004090d0();
void FUN_004096b0();
char **FUN_00409d10(char *command, unsigned *count);
bool FUN_00409d70(char **arguments, unsigned *index, unsigned count);
bool FUN_0040a0d0();
unsigned FUN_005e1440();
bool FUN_005f6400(const std::string &name);
bool FUN_005f5d30(const std::string &name);
void FUN_004013a0(const std::string &name);

#endif
