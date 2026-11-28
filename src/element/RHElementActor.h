#ifndef RHELEMENTACTOR_H
#define RHELEMENTACTOR_H

#include "RHActorElementBase.h"
#include "RHActorPointList.h"
#include "RHActorString.h"
#include "RHActorScriptContext.h"
#include "RHUnkSectorScript.h"
#include "Decomp.h"

#include "RHActorCommand.h"
#include "RHScriptCore.h"
#include "SBSimpleVirtualMachineCore.h"
#include "VMCoreCustom.h"

class RHSequenceElement;
class RHSequence;
class RHSector;
class RHOrder;
class RHUnk00613e90;
class RHActorTranslationSequenceCalls;
class RHBonusInfo;
class RHBonusInfoBase;
class RHActorGridCalls;
class RHSequenceElementMovement;


#include "RHSequencePropertyPointCalls.h"

// SIZE 0x14
#include "RHMobileUnk00607da0.h"

// SIZE 0x0c
#include "RHUnk0053bf20.h"

#include "RHActorDirectionCalls.h"

#include "SBGeoIntersection2D.h"

// SIZE 0x0c
#include "RHUnk004e52a0.h"

// SIZE 0x58c
class RHUnk004679c0
{
public:
    bool FUN_004679c0(SBGeoPoint2D point, unsigned short value);
    undefined m_0[0x50]; // 0x00
    char *m_info; // 0x50
    undefined m_54[0x580 - 0x54]; // 0x54
    undefined2 m_580; // 0x580
    undefined2 m_582; // 0x582
    SBGeoPoint2D m_584; // 0x584
};

// SIZE 0x1b8
// VTABLE: GAME 0x00677710
// VTABLE: GAME 0x0067770c SBSimpleVirtualMachine
// VTABLE: GAME 0x00677708 RHScript
class RHElementActor : public RHElement, public VMCoreCustom
{
public:
    RHElementActor(unsigned long type, bool flag);
    virtual SBGeoVector2D GetMotionDirection();
    void FUN_00463250(unsigned value);
    virtual ~RHElementActor();
    virtual bool FUN_004b26a0(const SBGeoPoint2D *point, unsigned short flags, RHElementActorPC *actor);
    virtual RHUnk0045aaf0 *MouseFocus(RHElementActorPC *pc);
    void ApplyDominoEffect(RHElement *target);
    virtual bool Serialize(SBFile &file);
    virtual char Instruct(RHSequenceElementCalls *element);
    virtual bool IsIgnored();
    virtual void SetKnife(class RHElementProjectile *) {}
    virtual void SetTomahawk(class RHElementProjectile *) {}
    virtual bool IsInMotion();
    virtual void Translate(RHSequenceElement *element, RHcommand command);
    virtual void GetTransitionFlags(RHSequenceElement *element, unsigned long &first, unsigned long &second, unsigned long &third);
    virtual bool MakeActionTransition(unsigned long flags, RHSequenceElement *element);
    virtual bool MakePostureTransition(unsigned long flags, RHSequenceElement *element);
    virtual bool MakeFinalActionTransition(unsigned long flags, RHSequenceElement *element);
    virtual int Execute(RHOrder *order);
    virtual void DetermineMovementAnimation(RHSequenceElementMovement *movement);
    virtual int DeterminePriority(RHSequenceElement *element);
    virtual void PostProcessPath(RHSequenceElementMovement *movement);
    virtual void SoundIsFinished(unsigned short remark) {}
    virtual void ChangeLayerAndSector(unsigned short layer, RHSector *sector);
    virtual void ShowDetectionPolygon(SBGeoBoundingBox2D &view, float scale, unsigned long surface, bool selected);
    void PostProcessPathToLine(RHSequenceElementMovement *movement);
    void FreezeExecution();
    virtual void ExecuteImmediately(RHSequenceElement *element);
    void CheckForLineCrossing();
    void FUN_0046d5f0(void *door, bool reverse);
    void *FUN_0046d750(const SBGeoPoint2D &origin, unsigned short radius);
    int PerformSeek(RHOrder *order, RHOrder *following, int animation, int method);
    bool FUN_0046d710();
    bool FUN_0046e270();
    int FUN_0046e960();
    void FUN_0046e980(bool first, bool second);
    void FUN_0046ea20();
    unsigned short FUN_004626e0() const;
    void FUN_0046c8e0(RHSequence *sequence);
    void FUN_0046bcb0(int value);
    void Unk0046bcf0(int posture, int value);
    const SBGeoPoint2D &FUN_004679b0() const;
    SBGeoVector2D FUN_00468ee0(int value) const;
    void FUN_00469300(RHSequenceElementMovement *sequence, bool reverse);
    void FUN_00469770(RHSequenceElementMovement *sequence, bool first, bool reverse);
    void TranslatePassDoorWall(RHSequenceElementMovement *sequence, bool first, bool reverse);
    void FUN_00478c20(RHUnk00613e90 &point, int posture);
    void FUN_00478ae0(RHUnk00613e90 &point);
    void FUN_00478e50(RHUnk00613e90 &point);
    void FUN_00462700(unsigned short value);
    int FUN_00462a30(RHElementActor *other);
    float FUN_00464150();
    virtual char FUN_004b9f40();
    void FUN_004645f0();
    void FUN_0046a900(RHActorTranslationSequenceCalls *sequence, bool first, bool reverse);
    int FUN_0046ad00(void *first, void *second);
    bool FUN_0046b210(RHSequenceElement *element);
    void FUN_0046bb80();
    void FUN_0046bab0();
    void FUN_0046bbf0();
    int FUN_0046bd20();
    virtual void SendCondolationCard(RHSequenceElement *element);
    void RefreshSeek(RHElement *target, int animation);
    void FUN_0046c6b0(const SBGeoPoint2D &destination, int style);
    RHSector *FUN_00467200() const;
    bool FUN_00467210();
    void *FUN_00467220() const;
    RHBonusInfo *Info() const { return *(RHBonusInfo *const *)((char *)this + 0x50); }
    RHBonusInfoBase *Position() const { return (RHBonusInfoBase *)((char *)Info() + 4); }
    RHActorGridCalls *Grid() const { return *(RHActorGridCalls *const *)((char *)this + 0x64); }
    char Type() const { return (char)(*(const unsigned *)((char *)this + 4) & 15); }
    void InitializeScript(std::string &name);
    void Emit(SBFile &file, std::string &name);

    RHActorScriptContext m_108; // 0x108
    int m_10c; // 0x10c
    char m_110; // 0x110
    undefined m_111[3]; // 0x111
    int m_114; // 0x114
    char m_118; // 0x118
    char m_119; // 0x119
    undefined m_11a[2]; // 0x11a
    void *m_11c; // 0x11c
    void *m_120; // 0x120
    int m_124; // 0x124
    SBGeoPoint2D m_128; // 0x128
    RHSequenceElement *m_130; // 0x130
    RHOrder *m_134; // 0x134
    RHSequenceElement *m_138; // 0x138
    char m_13c; // 0x13c
    undefined m_13d[3]; // 0x13d
    int m_140; // 0x140
    int m_144; // 0x144
    char m_148; // 0x148
    char m_149; // 0x149
    undefined m_14a[2]; // 0x14a
    int m_14c; // 0x14c
    RHElement *m_150; // 0x150
    SBGeoPoint2D m_154; // 0x154
    RHSequence *m_15c; // 0x15c
    float m_160; // 0x160
    char m_164; // 0x164
    char m_165; // 0x165
    undefined m_166[2]; // 0x166
    RHSector *m_168; // 0x168
    short m_16c; // 0x16c
    char m_16e; // 0x16e
    char m_16f; // 0x16f
    void *m_170; // 0x170
    SBGeoPoint2D m_174; // 0x174
    RHActorPointList m_17c; // 0x17c
    undefined m_194[8]; // 0x194
    SBGeoPoint2D m_19c; // 0x19c
    char m_1a4; // 0x1a4
    char m_1a5; // 0x1a5
    undefined m_1a6[2]; // 0x1a6
    RHActorString m_1a8; // 0x1a8
};

#endif
