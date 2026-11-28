#ifndef SBNARROWSTRINGASSIGNMENT_H
#define SBNARROWSTRINGASSIGNMENT_H

#include "SBNullstr.h"

namespace std {
template<> inline string &string::assign(const string &source)
{
    size_type count = npos;
    size_type length = source.size();
    if (count < length)
        length = count;
    bool (string::*grow)(size_type, bool) = &string::_Grow;
    void (string::*eos)(size_type) = &string::_Eos;
    if (this == &source)
    {
        size_type originalLength = _Len;
        count = npos;
        if (originalLength < length)
            _Xran();
        void (string::*split)() = &string::_Split;
        (this->*split)();
        if (_Len - length < count)
            count = _Len - length;
        if (count > 0)
        {
            traits_type::move(_Ptr + length, _Ptr + length + count, _Len - length - count);
            size_type remaining = _Len - count;
            if ((this->*grow)(remaining, false))
                (this->*eos)(remaining);
        }
        string &(string::*eraseFront)(size_type, size_type) = &string::erase;
        (this->*eraseFront)(0, 0);
    }
    else if (length > 0 && length == source.size() &&
             _Refcnt(source.c_str()) < _FROZEN - 1 && allocator == source.allocator)
    {
#ifdef SB_NARROW_STRING_OUTLINE_TIDY
#pragma inline_depth(0)
#endif
        _Tidy(true);
#ifdef SB_NARROW_STRING_OUTLINE_TIDY
#pragma inline_depth(8)
#endif
        _Ptr = (char *)source.c_str();
        _Len = source.size();
        _Res = source.capacity();
        ++_Refcnt(_Ptr);
    }
    else if ((this->*grow)(length, true))
    {
        traits_type::copy(_Ptr, source.c_str(), length);
        (this->*eos)(length);
    }
    return *this;
}

template<> inline string &string::operator=(const string &source)
{
    return assign(source, 0, npos);
}
}

#endif
