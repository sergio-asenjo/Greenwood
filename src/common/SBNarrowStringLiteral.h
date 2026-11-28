#ifndef SBNARROWSTRINGLITERAL_H
#define SBNARROWSTRINGLITERAL_H

#include <string>

#pragma inline_depth(0)
namespace std {
template<> __forceinline string &string::operator=(const char *source)
{
    size_type length = strlen(source);
    if (_Grow(length, true))
    {
        memcpy(_Ptr, source, length);
        _Eos(length);
    }
    return *this;
}
}
#pragma inline_depth(8)

class SBNarrowStringLiteral
{
public:
    explicit SBNarrowStringLiteral(const char *value, const std::allocator<char> &allocator = std::allocator<char>())
    {
        m_allocator = *(const char *)&allocator;
        m_chars = 0, m_size = 0, m_capacity = 0;
        *(std::string *)this = value;
    }
    ~SBNarrowStringLiteral()
    {
        if (m_chars)
        {
            unsigned char *references = (unsigned char *)m_chars - 1;
            if (*references == 0 || *references == 255)
                operator delete(references);
            else
                --*references;
        }
        m_chars = 0, m_size = 0, m_capacity = 0;
    }
    const std::string &Get() const { return *(const std::string *)this; }

private:
    char m_allocator;
    char *m_chars;
    unsigned m_size;
    unsigned m_capacity;
    SBNarrowStringLiteral(const SBNarrowStringLiteral &);
    SBNarrowStringLiteral &operator=(const SBNarrowStringLiteral &);
};

#endif
