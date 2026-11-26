// Stub definitions for the external symbols RHMenuLoadSave.cpp calls.
//
// These are NOT decompiled implementations; they only give the linker a local
// target so the calls are direct `call rel32` in a separate translation unit.

#include "SBNullstr.h"
#include "RHMenuLoadSave.h"

// FUNCTION: GAME 0x00463d80
bool RHMenuLoadSave::FUN_00463d80(int, void *, void *) { return false; }










// FUNCTION: GAME 0x00459bc0
void RHConstructWideString(std::wstring *destination, const std::wstring &source)
{
    new (destination) std::wstring(source, 0, unsigned(-1), (const std::allocator<wchar_t> &)source);
}
