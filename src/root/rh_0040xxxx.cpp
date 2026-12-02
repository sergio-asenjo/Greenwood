// Anonymous cluster at 0x0040bxxx-0x0040exxx.
// No __FILE__ or oracle evidence: class and method identity are unproven.
// Member offsets are exact from Game.exe.

#include "../script/RHScript.h"

#include "launcher.h"

// FUNCTION: GAME 0x0040bc00
RHUnk0040bc00::RHUnk0040bc00(const std::allocator<std::string> &allocator)
    : std::list<std::string>(allocator)
{
}

// FUNCTION: GAME 0x0040eda0
bool FUN_0040eda0(const RHMalignityPosition *value, RHMalignityPosition other)
{
    return value->x == other.x && value->y == other.y && value->area == other.area && value->layer == other.layer;
}

void EmitRHUnk0040ed00(const RHMalignityPosition *object)
{
    FUN_0040eda0(object, *object);
}
