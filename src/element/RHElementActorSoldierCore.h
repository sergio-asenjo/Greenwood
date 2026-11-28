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
    RHElementActorSoldier();
    virtual ~RHElementActorSoldier();
    virtual bool Serialize(SBFile &file);
    virtual bool FUN_004b26a0(const SBGeoPoint2D *point, unsigned short flags, RHElementActorPC *actor);
    virtual unsigned short GetFightingAbility();
    virtual unsigned short GetEndurance();
    virtual unsigned short GetMaxLifePoints();
    virtual bool IsInLineFormation();
    virtual RHElementActorHuman *GetLeftCombatNeighbour();
    virtual RHElementActorHuman *GetRightCombatNeighbour();
    virtual void SetLeftCombatNeighbour(RHElementActorHuman *neighbour);
    virtual void SetRightCombatNeighbour(RHElementActorHuman *neighbour);
    virtual int GetWeaponMaterial();
    virtual int GetArmorMaterial();
    virtual int GetSpeechID();
    virtual void InitializeFromProtoStream(SBFile &) {}
    virtual void InitializeFromMissionStream(SBFile &file);
    virtual void Kill(RHElement *source);
    void Translate(RHSequenceElement *element, RHcommand command);
    virtual int Execute(RHOrder *order);
    virtual void PostProcessPath(RHSequenceElementMovement *movement);
    virtual RHUnk0045aaf0 *MouseFocus(RHElementActorPC *target);
    RHUnk0045aaf0 *InteractionSequence(RHSoldierActorCalls *target);
    void FUN_004a4a40();
    virtual bool IsFocusable(const SBGeoPoint2D &point, RHElementActorPC *pc, RHfocus focus) const;
    void GetTransitionFlags(RHSequenceElement *element, unsigned long &first, unsigned long &second, unsigned long &third);
    void SetAttentiveMode(bool value, bool flag);
    virtual bool IsHeavy() const;
    virtual bool IsRider() const;
    virtual bool IsVIP() const;
    virtual bool IsSoldierObservingSwordfight();
    virtual bool MakeFinalActionTransition(unsigned long flags, RHSequenceElement *element);
    virtual bool MakeActionTransition(unsigned long flags, RHSequenceElement *element);
    virtual bool MakePostureTransition(unsigned long flags, RHSequenceElement *element);
    virtual bool IsAbleToFight();
    virtual bool IsAbleToHelp();
    virtual void UpdateLeftCombatNeighbour(RHElementActorHuman *neighbour);
    virtual void UpdateRightCombatNeighbour(RHElementActorHuman *neighbour);
    virtual int DeterminePriority(RHSequenceElement *element);
    virtual void SendCondolationCard(RHSequenceElement *element);
    void SetAppleSmell(bool enabled);
    virtual char FUN_004b9f40();
    virtual void GetWounded(unsigned long amount, RHElement *source);
    virtual void UpdateShield();
    virtual void WarnForStrike(RHElementActorHuman *actor);
    virtual bool IsHurtableByArrow(RHElementArrow *arrow) const;
    virtual unsigned short GetConcussionHealingSpeed() const;
    virtual unsigned short GetShootingAbility();
    void SetOutlineColors();
    virtual int DetectionCamp();
    virtual void SendBeforeDoorToFight(RHMalignityPosition position, unsigned short heading,
                                       unsigned short delay, RHElementActorHuman *opponent);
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

// SYNTHETIC: GAME 0x004a5e70
// ?V00@RHArtificialMalignity@@W3AEXH@Z

// SYNTHETIC: GAME 0x004a5e80
// ?V04@RHArtificialMalignity@@W3AEXH@Z

// SYNTHETIC: GAME 0x004a5e90
// ?SerializeExactlyThisAI@RHArtificialMalignity@@W3AE_NAAVSBFile@@@Z

// SYNTHETIC: GAME 0x004a5ea0
// ?V0c@RHArtificialMalignity@@W3AEHAAVSBFile@@@Z

// SYNTHETIC: GAME 0x004a5eb0
// ?V10@RHArtificialMalignity@@W3AEXHH@Z

// SYNTHETIC: GAME 0x004a5ec0
// ?V14@RHArtificialMalignity@@W3AEXXZ

// SYNTHETIC: GAME 0x004a5ed0
// ?V18@RHArtificialMalignity@@W3AEXE@Z

// SYNTHETIC: GAME 0x004a5ee0
// ?V1c@RHArtificialMalignity@@W3AEXXZ

// SYNTHETIC: GAME 0x004a5f00
// ?V24@RHArtificialMalignity@@W3AE_NPAURHMalignityStimulus@@@Z

// SYNTHETIC: GAME 0x004a5f10
// ?V28@RHArtificialMalignity@@W3AE_NXZ

// STUB: GAME 0x004a5f20
// ?DisplayCharacterAttributes@RHArtificialMalignity@@W3AEXPAVSBDrawManager@@AAG@Z

// STUB: GAME 0x004a5f30
// ?DisplayBattleInfo@RHArtificialMalignity@@W3AEXPAVSBDrawManager@@AAG@Z

// SYNTHETIC: GAME 0x004a5f40
// ?NonScriptLockAI@RHElementActorNPC@@$4PPPPPPPM@DFI@AEXE@Z

// SYNTHETIC: GAME 0x004a5f50
// ?V40@RHArtificialMalignity@@W3AEXGGG@Z

// GLOBAL: GAME 0x00678170
// RHElementActorSoldier::`vbtable'{for `RHArtificialMalignity'}

// GLOBAL: GAME 0x00678178
// RHElementActorSoldier::`vbtable'{for `RHElementActorNPC'}

#endif
