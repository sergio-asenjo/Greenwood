#ifndef RHUNK0055B380_H
#define RHUNK0055B380_H

#include "RHUnk0055b830Values.h"
#include "SBVectorInsert.h"

class RHUnk0055b830
{
public:
    RHUnk0055b830() { m_values.m_dirty = true; }
    RHUnk0055b830(const RHUnk0055b830 &other);
    ~RHUnk0055b830();
    RHUnk0055b830 &operator=(const RHUnk0055b830 &other);
    RHUnk0055b830Values m_values;
};

namespace std
{
    template<> void _Construct(RHUnk0055b830 *, const RHUnk0055b830 &);
    template<> void vector<RHUnk0055b830>::insert(RHUnk0055b830 *, unsigned, const RHUnk0055b830 &);
}

class RHUnk0055b380 : public std::vector<RHUnk0055b830>
{
public:
    RHUnk0055b380();
    ~RHUnk0055b380();
    void FUN_0055b4d0();
    void Append(const RHUnk0055b830 &value);
    RHUnk0055b830 *m_10;
    bool m_14;
    char m_15[3];
    int m_18;
    RHUnk0055b830 m_value;
};

#endif
