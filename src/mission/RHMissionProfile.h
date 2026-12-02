#ifndef RHMISSIONPROFILE_H
#define RHMISSIONPROFILE_H

#include "RHCivilianProfile.h"
#include <vector>
#include "SBVectorInsert.h"
#include "RHProfileArrayStorage.h"

class RHCharacterProfile;

#include "RHMissionArrayStorage.h"

template <class T>
class RHMissionArray : public RHProfileArrayStorage<T>
{
public:
    explicit RHMissionArray(const std::allocator<T> &allocator = std::allocator<T>());
    ~RHMissionArray()
    {
        DestroyRange(m_first, m_last);
        m_allocator.deallocate(m_first, m_end - m_first);
        m_first = 0;
        m_last = 0;
        m_end = 0;
    }
    unsigned int GetSize() { return begin() == 0 ? 0 : end() - begin(); }
    void FUN_004609a0(void *first, void *last)
    {
        ((RHMissionArrayStorage *)this)->FUN_004609a0(first, last);
    }
    void FUN_004e5820(void *position, const unsigned long &value)
    {
        ((RHMissionArrayStorage *)this)->FUN_004e5820(position, value);
    }
    void InsertLast(const T &value)
    {
        Insert(end(), 1, value);
    }
};

template<> RHMissionArray<RHCharacterProfile *>::RHMissionArray(const std::allocator<RHCharacterProfile *> &);
template<> RHMissionArray<unsigned long>::RHMissionArray(const std::allocator<unsigned long> &);

class RHMissionProtoName
{
public:
    explicit RHMissionProtoName(const std::allocator<char> &allocator = std::allocator<char>())
    {
        m_allocator = *(const char *)&allocator;
        ((RHProfileText *)this)->FUN_00401ee0(false);
    }

    ~RHMissionProtoName()
    {
        if (m_chars)
        {
            unsigned char *refs = (unsigned char *)m_chars - 1;
            if (*refs == 0 || *refs == 255)
                operator delete(refs);
            else
                --*refs;
        }
        m_chars = 0;
        m_size = 0;
        m_capacity = 0;
    }

    std::string &Text() { return *(std::string *)this; }
    const std::string &Text() const { return *(const std::string *)this; }
    const char *c_str() const { return Text().c_str(); }

private:
    RHMissionProtoName(const RHMissionProtoName &);
    RHMissionProtoName &operator=(const RHMissionProtoName &);
    char m_allocator;
    char *m_chars;
    unsigned m_size;
    unsigned m_capacity;
};

class RHMissionProfile
{
public:
    char ObligationFlag() const { return m_obligation; }
    ~RHMissionProfile();
    RHMissionProfile()
    {
        m_00 = 0;
        m_34 = 7;
        m_38 = false;
        m_40 = 0;
        m_44 = 0;
        m_48 = 0;
        m_4a = 0;
        m_4c = 0;
        m_4e = 0;
        m_50 = 0;
        m_52 = 0;
        m_54 = false;
        memset(m_55, 0, sizeof(m_55));
        m_obligation = false;
        m_60 = 0;
        m_61 = 0;
        m_62 = 0;
        m_64 = 0;
        m_66 = 0;
        m_68 = 0;
        m_6a = 0;
        m_6c = 0;
        m_6e = 0;
        m_70 = 0;
        m_72 = 0;
    }

    int m_00; // [0x00]
    RHMissionProtoName m_04; // [0x04]
    RHProfileString m_14; // [0x14]
    RHProfileString m_24; // [0x24]
    int m_34; // [0x34]
    bool m_38;
    unsigned m_location;
    int m_40;
    int m_44;
    short m_48;
    short m_4a;
    short m_4c;
    short m_4e;
    short m_50;
    short m_52;
    bool m_54;
    bool m_55[10];
    bool m_obligation;
    char m_60;
    char m_61;
    char m_62;
    short m_64;
    short m_66;
    short m_68;
    short m_6a;
    short m_6c;
    short m_6e;
    short m_70;
    unsigned short m_72;
    RHMissionArray<RHCharacterProfile *> m_74; // [0x74]
    RHMissionArray<unsigned long> m_84; // [0x84]
    RHMissionArray<unsigned long> m_94; // [0x94]
    RHMissionArray<unsigned long> m_a4; // [0xa4]
    RHMissionArray<unsigned long> m_b4; // [0xb4]
    RHProfileString m_c4; // [0xc4]
    RHProfileString m_d4; // [0xd4]
    RHProfileString m_e4; // [0xe4]
};

#endif
