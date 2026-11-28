#ifndef RHENGINEREINFORCEMENTCALLS_H
#define RHENGINEREINFORCEMENTCALLS_H

struct RHbeamMe;
class RHUnk005a3450;
class SBGeoVector2D;

class RHEngineReinforcementCalls
{
public:
    void *FUN_00452130(void *profile);
    void FUN_004936a0(int value);
    void FUN_00491fd0(const RHbeamMe &beamMe);
    unsigned FUN_004e4460(RHUnk005a3450 *const &value, bool insert);
    SBGeoVector2D FUN_004a49e0();
};

#endif
