#ifndef RHELEMENTACTORCIVILIANCORE_H
#define RHELEMENTACTORCIVILIANCORE_H

#include "SB.h"
#include "Decomp.h"

class RHSequenceElement;
struct RHSoldierSequenceElement;
struct RHCivilianProfile;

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
    RHElementActorCivilian();
    virtual ~RHElementActorCivilian();
    virtual bool Serialize(SBFile &file);
    void Translate(RHSequenceElement *element, RHcommand command);
    void GetTransitionFlags(RHSequenceElement *element, unsigned long &first, unsigned long &second, unsigned long &third);
    virtual int Execute(RHOrder *order);
    bool FUN_00470ca0() const;
    bool FUN_00470cc0();
    bool FUN_00470ce0();
    virtual int GetSpeechID();
    virtual int DetectionCamp();
    bool FUN_00470310();
    void FUN_00470a10(SBFile &file);
    virtual void InitializeFromMissionStream(SBFile &file);
    virtual bool IsFocusable(const SBGeoPoint2D &point, RHElementActorPC *pc, RHfocus kind) const;
    virtual bool FUN_004b26a0(const SBGeoPoint2D *point, unsigned short flags, RHElementActorPC *actor);
    virtual RHUnk0045aaf0 *MouseFocus(RHElementActorPC *pc);
    void FUN_00471090();
    virtual void AddConcussionOfTheBrain(short amount, RHElement *source);
    virtual void GetWounded(unsigned long amount, RHElement *source);
    virtual unsigned short GetConcussionHealingSpeed() const;
    virtual unsigned short GetMaxLifePoints() { return 100; }
    virtual int GetWeaponMaterial() { return 0; }
    virtual int GetArmorMaterial() { return 0; }
    virtual char Instruct(RHSequenceElementCalls *element);
    virtual int DeterminePriority(RHSequenceElement *element);
    void Emit(SBFile &file);

private:
    std::vector<unsigned short> *m_layers;
    int m_704;
    RHCivilianProfile *m_708;
};

// SYNTHETIC: GAME 0x004714f0
// ?SerializeExactlyThisAI@RHArtificialBonhomie@@WM@AE_NAAVSBFile@@@Z

// SYNTHETIC: GAME 0x00471500
// ?V0c@RHArtificialBonhomie@@WM@AEHAAVSBFile@@@Z

// SYNTHETIC: GAME 0x00471510
// ?V10@RHArtificialBonhomie@@WM@AEXHH@Z

// STUB: GAME 0x00471560
// ?DisplayCharacterAttributes@RHArtificialBonhomie@@WM@AEXPAVSBDrawManager@@AAG@Z

// SYNTHETIC: GAME 0x00471570
// ?V38@RHArtificialBonhomie@@WM@AEX_N@Z

// GLOBAL: GAME 0x006779a0
// RHElementActorCivilian::`vbtable'{for `RHArtificialBonhomie'}

// GLOBAL: GAME 0x006779a8
// RHElementActorCivilian::`vbtable'{for `RHElementActorNPC'}

#endif
