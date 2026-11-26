#ifndef RHELEMENTACTORCIVILIANCORE_H
#define RHELEMENTACTORCIVILIANCORE_H

#include "SB.h"
#include "Decomp.h"

class RHSequenceElement;
struct RHSoldierSequenceElement;
struct RHCivilianProfileView;

#include "RHElementActorNPC.h"
#include "RHArtificialBonhomie.h"

// VTABLE: GAME 0x00677824 RHElementActorHuman
// VTABLE: GAME 0x00677820 SBSimpleVirtualMachine
// VTABLE: GAME 0x0067781c RHScript
// VTABLE: GAME 0x006777d8 RHArtificialIntelligence
// SIZE 0xa9c
class RHElementActorCivilian : public RHElementActorNPC, public RHArtificialBonhomie
{
public:
    virtual ~RHElementActorCivilian();
    virtual bool Serialize(SBFile &file);
    virtual bool V08(SBFile &file) { return RHElementActorNPC::V08(file); }
    virtual int V0c(SBFile &file) { return RHElementActorNPC::V0c(file); }
    virtual void V10(int first, int second) { RHElementActorNPC::V10(first, second); }
    virtual void V30(void *target, bool flag) { RHElementActorNPC::V30(target, flag); }
    virtual void V38(bool enabled) { RHElementActorNPC::V38(enabled); }
    void Translate(RHSequenceElement *element, RHcommand command);
    void GetTransitionFlags(RHSequenceElement *element, unsigned long &first, unsigned long &second, unsigned long &third);
    int FUN_00470390(class RHOrder *order);
    bool FUN_00470ca0();
    bool FUN_00470cc0();
    bool FUN_00470ce0();
    void FUN_00470190(unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned);
    char FUN_004701a0();
    void FUN_004701c0(int remark, unsigned flags);
    int FUN_004701f0();
    virtual int DetectionCamp();
    bool FUN_00470310();
    void FUN_00470a10(SBFile &file);
    void FUN_00470480(SBFile &file);
    bool FUN_00470d00(const SBGeoPoint2D &point, RHElementActorHuman *pc, int kind);
    bool FUN_00470e50(void *context, unsigned flags, RHElementActorHuman *target);
    void *FUN_00470f70(void *element);
    void FUN_00471090();
    void FUN_00471400(int first, int second);
    void FUN_00471420(int first, int second);
    bool FUN_00471240(RHElementActorCivilian *arg);
    int FUN_004712b0(RHSoldierSequenceElement *element);
    bool FUN_00475810(RHElementActorCivilian *arg);
    bool FUN_004646e0(RHElementActorCivilian *arg);
    void Emit(SBFile &file);

private:
    std::vector<unsigned short> *m_layers;
    int m_704;
    RHCivilianProfileView *m_708;
};

#endif
