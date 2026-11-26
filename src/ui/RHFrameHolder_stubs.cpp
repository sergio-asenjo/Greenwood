#include "SBNullstr.h"
#include "RHFrameHolder.h"


namespace std
{
// Unannotated: binding this _Construct regresses eight counted callers.
template <>
void _Construct(RHUnk005074d0::Value *destination, const RHUnk005074d0::Value &value)
{
    new ((void *)destination) RHUnk005074d0::Value(value);
}
}

template <>
std::map<unsigned short, unsigned short>::_Pairib
std::map<unsigned short, unsigned short>::insert(const value_type &value)
{
    return _Tr.insert(value);
}
