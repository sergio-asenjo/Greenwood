#ifndef RHCIVILIANPROFILE_H
#define RHCIVILIANPROFILE_H

#include <string>

class SBFile;

class RHProfileText
{
public:
    __forceinline explicit RHProfileText(char allocator) : m_allocator(allocator)
    {
        FUN_00401ee0(false);
    }
    explicit RHProfileText(const std::allocator<char> &allocator = std::allocator<char>())
    {
        m_allocator = *(const char *)&allocator;
        FUN_00401ee0(false);
    }
    ~RHProfileText() { FUN_00401ee0(true); }
    RHProfileText(const char *value, unsigned count, const std::allocator<char> &allocator = std::allocator<char>())
    {
        m_allocator = *(const char *)&allocator;
        FUN_00401ee0(false);
        std::string &(std::string::*assign)(const char *, unsigned) = &std::string::assign;
        (((std::string *)this)->*assign)(value, count);
    }
    __forceinline explicit RHProfileText(const char *value, const std::allocator<char> &allocator = std::allocator<char>())
    {
        m_allocator = *(const char *)&allocator;
        FUN_00401ee0(false);
        *(std::string *)this = value;
    }
    const char *c_str() const { return m_chars ? m_chars : ""; }
    void FUN_00402260(unsigned int size);
    void FUN_00401ee0(bool release);
    void FUN_00401ce0(const std::string &value, unsigned int first, unsigned int count);
    int FUN_00460900(unsigned int first, unsigned int count, const char *value, unsigned int size) const;

    char m_allocator;
    char *m_chars;
    unsigned int m_size;
    unsigned int m_capacity;

protected:
    enum InitialState { Empty };
    RHProfileText(const std::allocator<char> &allocator, InitialState)
        : m_allocator(*(const char *)&allocator), m_chars(0), m_size(0), m_capacity(0) {}
};

class RHProfileString : public std::string
{
public:
    RHProfileString &operator=(const std::string &value)
    {
        static_cast<std::string &>(*this) = value;
        return *this;
    }
    explicit RHProfileString(const std::allocator<char> &allocator = std::allocator<char>());
};

struct RHCivilianProfile
{
    ~RHCivilianProfile();
    std::string m_00;
    std::string m_10;
    std::string m_20;
    int m_30;
    int m_34;
    int m_38;
};

bool FUN_005e0c90(SBFile &file, std::string &value);

#endif
