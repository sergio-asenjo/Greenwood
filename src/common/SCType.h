#ifndef SCTYPE_H
#define SCTYPE_H

#include <string>
#include <stdio.h>
#include <list>

class SCFunctionArg;

class SCFunctionArgList : public std::list<SCFunctionArg *>
{
public:
    explicit SCFunctionArgList(const std::allocator<SCFunctionArg *> &allocator = std::allocator<SCFunctionArg *>());
};

class SCType
{
public:
    __forceinline explicit SCType(const std::allocator<char> &allocator = std::allocator<char>())
        : m_type(0), m_01(0), m_04(-1),
          m_name(allocator) {}
    void GetTypeName(std::string &name) const;
    int Serialize(FILE *file, bool writing);
    unsigned char m_type;
    unsigned char m_01;
    int m_04;
    SCFunctionArgList m_08;
    std::string m_name;
};

#endif
