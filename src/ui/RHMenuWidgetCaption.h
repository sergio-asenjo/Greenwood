#ifndef RHMENUWIDGETCAPTION_H
#define RHMENUWIDGETCAPTION_H

#include "RHMapWideText.h"

class RHMenuWidgetCaption
{
public:
    std::allocator<unsigned short> m_allocator;
    unsigned short *m_chars;
    unsigned m_size;
    unsigned m_capacity;

    explicit RHMenuWidgetCaption(const wchar_t *value, const std::allocator<unsigned short> &allocator = std::allocator<unsigned short>())
        : m_allocator(allocator)
    {
        reinterpret_cast<RHMapWideText *>(this)->Tidy(false);
        *reinterpret_cast<std::wstring *>(this) = value;
    }
    ~RHMenuWidgetCaption() { reinterpret_cast<std::wstring *>(this)->~basic_string(); }
    const std::wstring &Text() const { return *reinterpret_cast<const std::wstring *>(this); }
};

#endif
