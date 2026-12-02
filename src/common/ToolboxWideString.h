#ifndef TOOLBOXWIDESTRING_H
#define TOOLBOXWIDESTRING_H

#include <string>

class SBFile;
bool FUN_005e0ea0(SBFile &file, std::wstring &value);

namespace Toolbox
{
    std::wstring Convert(const std::string &text);
    std::wstring TrimWideString(const std::wstring &text);
}

#endif
