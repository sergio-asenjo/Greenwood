#ifndef RHELEMENTACTORSOLDIERCORE_H
#define RHELEMENTACTORSOLDIERCORE_H

#include "RHElementActorNPC.h"
#include "RHArtificialMalignityCore.h"

struct RHSoldierTransition;
class RHSoldierActorCalls;
struct RHSoldierSequenceElement;

// VTABLE: GAME 0x00677ff4 RHElementActorHuman
// VTABLE: GAME 0x00677ff0 SBSimpleVirtualMachine
// VTABLE: GAME 0x00677fec RHScript
// VTABLE: GAME 0x00677fa8 RHArtificialIntelligence
class RHElementActorSoldier : public RHElementActorNPC, public RHArtificialMalignity
{
public:
    virtual ~RHElementActorSoldier();
    virtual bool Serialize(SBFile &file);
    virtual bool V08(SBFile &file) { return RHElementActorNPC::V08(file); }
    virtual int V0c(SBFile &file) { return RHElementActorNPC::V0c(file); }
    virtual void V10(int first, int second) { RHElementActorNPC::V10(first, second); }
    virtual void V30(void *target, bool flag) { RHElementActorNPC::V30(target, flag); }
    virtual void V38(bool enabled) { RHElementActorNPC::V38(enabled); }
    virtual unsigned short GetFightingAbility();
    unsigned short FUN_004a1cf0();
    unsigned short FUN_004a1d00();
    virtual bool IsInLineFormation();
    void *FUN_004a1d50();
    void *FUN_004a1d60();
    void FUN_004a1d70(void *neighbour);
    void FUN_004a1d80(void *neighbour);
    int FUN_004a1d90();
    int FUN_004a1da0();
    int FUN_004a1db0();
    void InitializeFromMissionStream(SBFile &file);
    void FUN_004a2550(void *element);
    void Translate(RHSequenceElement *element, RHcommand command);
    void *FUN_004a5190(RHSoldierActorCalls *target);
    void *InteractionSequence(RHSoldierActorCalls *target);
    void FUN_004a4a40();
    bool FUN_004a4aa0(const SBGeoPoint2D &point, RHElementActorHuman *pc, int focus);
    void GetTransitionFlags(RHSequenceElement *element, unsigned long &first, unsigned long &second, unsigned long &third);
    void SetAttentiveMode(bool value, bool flag);
    bool FUN_004a5670();
    virtual bool Vf4() const;
    virtual bool Vf8();
    bool FUN_004a56a0();
    bool FUN_004a5340(unsigned flags, RHSoldierTransition *element);
    bool FUN_004a53d0(unsigned flags, RHSoldierTransition *element);
    bool FUN_004a5460();
    bool FUN_004a54f0();
    void FUN_004a55b0(RHSoldierActorCalls *neighbour);
    void FUN_004a5610(RHSoldierActorCalls *neighbour);
    int FUN_004a56d0(RHSoldierSequenceElement *element);
    void FUN_004a5770(RHSoldierSequenceElement *element);
    void SetAppleSmell(bool enabled);
    void FUN_004a5890();
    void FUN_004a5a00(void *first, void *second);
    void FUN_004a5a50();
    void FUN_004a5b70(void *actor);
    unsigned short FUN_004a5b90();
    unsigned short FUN_004a5ba0();
    void SetOutlineColors();
    virtual int DetectionCamp();
    void FUN_004a5d50(RHMalignityPosition position, unsigned short first, unsigned short second, void *actor);
    class RHArtificialMalignity &Malignity();
    unsigned short Company() const { return *(const unsigned short *)((const char *)this + 0xa20); }
    void ResetReactionFlags()
    {
        ((char *)this)[0xa2d] = 0;
        ((char *)this)[0xa2c] = 0;
    }
    void Emit(SBFile &file);
    friend class RHEngine;

private:
    int m_unkA3c;
};

#endif
