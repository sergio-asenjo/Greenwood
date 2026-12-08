#ifndef RHPCSTATUS_H
#define RHPCSTATUS_H

#include "RHHumanStatus.h"
#include "RHPCStatusCore.h"
#include "Decomp.h"
#include <string>
#include <vector>

class RHMapWideText;

#include "RHCampaignValueCalls.h"

// SIZE 0x10
class RHUnk00423b10
{
public:
    void FUN_00423b10(unsigned int);
    undefined m_allocator; // 0x00
    unsigned short *m_chars; // 0x04
    unsigned int m_size; // 0x08
    unsigned int m_capacity; // 0x0c
};

// SIZE 0x10
class RHPCWideText
{
public:
    void FUN_004239c0(unsigned count);
    bool FUN_004239e0(unsigned count, bool trim);
    RHPCWideText &FUN_0055c680(const std::wstring &text, unsigned first, unsigned count);
    void Tidy(bool built = false)
    {
        if (built && m_chars)
        {
            unsigned char &refs = ((unsigned char *)m_chars)[-1];
            if (refs == 0 || refs == 255)
                operator delete(m_chars - 1);
            else
                --refs;
        }
        m_chars = 0;
        m_size = 0;
        m_capacity = 0;
    }
    void Copy(unsigned count)
    {
        ((RHUnk00423b10 *)this)->FUN_00423b10(count);
    }
    bool Grow(unsigned count)
    {
        if (count > 0x7ffffffd)
            std::_Xlen();
        if (m_chars && ((unsigned char *)m_chars)[-1] != 0 && ((unsigned char *)m_chars)[-1] != 255)
        {
            if (count == 0)
            {
                --((unsigned char *)m_chars)[-1];
                TidyExternal(false);
                return false;
            }
            Copy(count);
            return true;
        }
        if (count == 0)
        {
            if (m_chars)
                m_chars[m_size = count] = 0;
            return false;
        }
        if (m_capacity < count)
            Copy(count);
        return true;
    }
    void TidyExternal(bool built);
    undefined m_allocator; // 0x00
    unsigned short *m_chars; // 0x04
    unsigned m_size; // 0x08
    unsigned m_capacity; // 0x0c
};

#include "RHMapWideText.h"

inline void RHPCWideText::TidyExternal(bool built)
{
    ((RHMapWideText *)this)->Tidy(built);
}

std::wstring FUN_0055bdf0(unsigned long first, unsigned long count);
std::wstring FUN_005e23d0(unsigned long id);
bool FUN_005e0ea0(SBFile &file, std::wstring &value);
extern RHUnk00452030 *g_unk0x6c07fc;

#endif
