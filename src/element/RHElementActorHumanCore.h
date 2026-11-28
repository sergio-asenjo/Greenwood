#ifndef RHELEMENTACTORHUMANCORE_H
#define RHELEMENTACTORHUMANCORE_H

#include "RHHumanListCore.h"
#include "RHHumanStatus.h"
#include "RHAction.h"
#include "RHActorCommand.h"
#include "RHRepulsivePoint.h"
#include "RHElementActor.h"
#include "RHUnk005a3450.h"

class SBFile;
class SBGeoPoint2D;
class RHSequenceElement;
class RHOrder;
class RHActorTranslationSequenceCalls;
class RHUnk00613e90;
class RHSequenceElementDamage;
class RHSword;
class RHBow;
class RHSightObstacle;
class RHElementArrow;
class RHUnk0051e1e0;
struct RHMalignityPosition;

struct RHHumanUnk001ec
{
    SBGeoPoint2D m_0;
    SBGeoPoint2D m_8;
    char m_10[0x10];
};

// VTABLE: GAME 0x006779d0
// VTABLE: GAME 0x006779cc SBSimpleVirtualMachine
// VTABLE: GAME 0x006779c8 RHScript
class RHElementActorHuman : public RHElementActor
{
public:
    RHElementActorHuman(unsigned long type, bool flag, RHHumanStatus *status);
    virtual ~RHElementActorHuman();
    virtual void FUN_00462940(int value);
    virtual char IsDead() const;
    virtual char Instruct(RHSequenceElementCalls *element);
    virtual void FUN_004621d0(RHUnk00613e90 &point) const;
    __forceinline bool IsUnconscious() const { return *(const char *)((const char *)this + 0x1ce) != 0; }
    unsigned ElementTypeBits() const { return (unsigned)RHElement::m_04 & 7; }
    virtual bool IsInMotion();
    bool IsRollNeeded(RHSightObstacle *area);
    bool FindRollPoint(SBGeoPoint2D &point, RHSightObstacle *area, bool checkDirection);
    void UpdateRoll();
    void FUN_00479430(RHUnk00613e90 &point, float height);
    void ComputeBowPoint(RHUnk00613e90 &point, int type, short direction);
    int CanShootWithBowAt(const RHUnk00613e90 &point, int &type, bool extended);
    void ShootWithBowAt(const RHElement *target);
    virtual char FUN_004b9f40();
    void FUN_0047ef70();
    unsigned short GetNewConcussionValue(unsigned short amount) const;
    void TranslateLadderWallFall(RHSequenceElement *element);
    virtual bool MakePostureTransition(unsigned long flags, RHSequenceElement *element);
    virtual bool MakeActionTransition(unsigned long flags, RHSequenceElement *element);
    virtual bool MakeFinalActionTransition(unsigned long flags, RHSequenceElement *element);
    virtual int Execute(RHOrder *order);
    int ExecuteFallingHit(RHOrder *order, int animation, bool inPlace);
    int ExecuteFallingPushed(RHOrder *order, int animation);
    void FUN_00479920(RHElementActorHuman *actor);
    virtual void SendCondolationCard(RHSequenceElement *element);
    void Translate(RHSequenceElement *element, RHcommand command);
    void GetTransitionFlags(RHSequenceElement *element, unsigned long &first, unsigned long &second, unsigned long &third);
    virtual bool Serialize(SBFile &file);
    virtual void DetermineMovementAnimation(RHSequenceElementMovement *movement);
    virtual int DeterminePriority(RHSequenceElement *element);
    virtual void PostProcessPath(RHSequenceElementMovement *movement);
    virtual void ChangeLayerAndSector(unsigned short layer, RHSector *sector);
    virtual void TranslateDamage(RHSequenceElementDamage *damage);
    virtual void TranslateArrowDamage(RHSequenceElementDamage *damage);
    virtual void TranslateHitDamage(RHSequenceElementDamage *damage);
    virtual void TranslatePushDamage(RHSequenceElementDamage *damage, unsigned long flags);
    virtual void TranslateSwordDamage(RHSequenceElementDamage *damage, unsigned long flags);
    virtual void GetWounded(unsigned long amount, RHElement *source);
    virtual unsigned short GetConcussionHealingSpeed() const = 0;
    virtual void StoreLifePoints(short value) = 0;
    virtual void AddExperience(RHHumanStatus::RHSkillName skill, unsigned long amount);
    virtual short GetLifePoints() const = 0;
    virtual unsigned short GetMaxLifePoints() = 0;
    virtual void SetLifePoints(short value, RHElement *source, bool notify);
    virtual void AddConcussionOfTheBrain(short amount, RHElement *source);
    virtual void SetConcussionOfTheBrain(unsigned short amount, RHElement *source, bool force);
    virtual void DecreaseAmmoAmount(RHaction action, unsigned short amount, bool notify) = 0;
    virtual unsigned short GetAmmoAmount(RHaction action) const = 0;
    virtual void IncreaseAmmoAmount(RHaction action, unsigned short amount) = 0;
    virtual void SetAmmoAmount(RHaction action, unsigned short amount) = 0;
    virtual bool IsHeavy() const { return false; }
    virtual bool IsRider() const { return false; }
    virtual bool IsVIP() const { return false; }
    virtual void UpdateShield() {}
    virtual void SayRemark(int remark, unsigned short flags) {}
    virtual void HeroSpeaking(unsigned short action, unsigned short flags, unsigned short variant) {}
    virtual bool CheckSequenceElementValidity(RHSequenceElement *element, bool checkRange);
    virtual bool IsHurtableByArrow(RHElementArrow *arrow) const;
    virtual int GetWeaponMaterial() = 0;
    virtual int GetArmorMaterial() = 0;
    virtual bool EnterSwordFight(RHElementActorHuman *actor, bool single, RHUnk0051e1e0 *line);
    virtual bool IsAbleToFight() { return false; }
    virtual bool IsAbleToHelp() { return false; }
    virtual unsigned short GetFightingAbility();
    virtual unsigned short GetShootingAbility() { return 0; }
    virtual unsigned short GetEndurance() { return 0; }
    virtual int DetectionCamp();
    virtual bool IsInLineFormation() { return false; }
    virtual RHElementActorHuman *GetLeftCombatNeighbour() { return 0; }
    virtual RHElementActorHuman *GetRightCombatNeighbour() { return 0; }
    virtual void SetLeftCombatNeighbour(RHElementActorHuman *) {}
    virtual void SetRightCombatNeighbour(RHElementActorHuman *) {}
    virtual void UpdateLeftCombatNeighbour(RHElementActorHuman *) {}
    virtual void UpdateRightCombatNeighbour(RHElementActorHuman *) {}
    virtual bool IsSoldierObservingSwordfight() { return false; }
    virtual void TranslateRoll(RHSequenceElement *element);
    virtual unsigned char GetBloodAlcohol() { return 0; }
    virtual void WarnForStrike(RHElementActorHuman *) {}
    virtual void SendBeforeDoorToFight(RHMalignityPosition position, unsigned short heading,
                                       unsigned short delay, RHElementActorHuman *opponent);
    virtual void SayOuch() {}
    virtual char IsRobin() const { return false; }
    bool FUN_004860b0() const;
    bool IsTrueOrFalseBeggar();
    void FUN_00479320(RHUnk00613e90 &point);
    void FUN_00479770(RHUnk00613e90 &point, short offset, int animation, int posture);
    bool AvailableForReaction()
    {
        typedef bool (__fastcall *Available)(RHElementActorHuman *);
        return (*reinterpret_cast<Available **>(this))[0x11c / sizeof(void *)](this);
    }
    virtual bool IsDangerousAsMenacer(RHElementActor *other);
    virtual void GetRepulsiveObjects(RHRepulsivePointList &points, RHRepulsiveLineList &lines, RHElementActor *actor);
    virtual void Kill(RHElement *source);
    bool FUN_0047f420();
    virtual void ExecuteImmediately(RHSequenceElement *element);
    virtual float GetAverageSpeed() const;
    unsigned char FUN_0047ac60();
    void FUN_0047a8a0();
    void FUN_0047ab00(int first, int second);
    void FUN_0047aba0();
    void FUN_0047a960(void *first, void *second, char force);
    int FUN_004838f0(bool alternate);
    unsigned short FUN_00482240(int index, RHElementActorHuman *other);
    void FUN_00482390(RHHumanList *result, int weaponData, bool alternate);
    void FUN_00482600(RHHumanList *result, int weaponData);
    void FUN_004828b0(RHHumanList *result, int weaponData);
    void FUN_00482b90(RHHumanList *result, int weaponData);
    void FUN_00482e50(RHHumanList *result, int weaponData);
    void FUN_00482fd0(RHHumanList *result, int weaponData, bool alternate);
    bool FUN_00483070(RHElementActorHuman *other);
    virtual bool IsFocusable(const SBGeoPoint2D &point, RHElementActorPC *target, RHfocus type) const;
    virtual bool FUN_004b26a0(const SBGeoPoint2D *point, unsigned short flags, RHElementActorPC *actor);
    virtual RHUnk0045aaf0 *MouseFocus(RHElementActorPC *target);
    int FUN_0047b760(void *actor, int *value);
    void FUN_0047b660(const RHUnk00613e90 &point);
    int FUN_00481050(void *first, void *second, int weaponData);
    int FUN_00480e90(void *first, void *second, int weaponData);
    int FUN_00481d40(void *first, void *second);
    int FUN_00481ef0(RHOrder *order, int animation, int weaponData);
    void FUN_0047f520(int mode, int weaponData);
    void FUN_0047faf0(int mode, int weaponData);
    int FUN_004801d0(void *first, void *second, int weaponData);
    int FUN_004808f0(void *first, void *second, int weaponData);
    int ExecuteRiderCharge(RHOrder *order);
    int FUN_0047c130(const SBGeoPoint2D &point, bool);
    void FUN_0047c420(void *value);
    int FUN_0047c4c0(RHElementActorHuman *actor);
    void FUN_0047ca50();
    void FUN_0047cb00();
    void FUN_0047cd40();
    bool FUN_0047ce70(RHElementActorHuman *actor, void *line);
    bool FUN_0047cf80(RHElementActorHuman *actor, void *line);
    void FUN_0047d1b0();
    bool FUN_0047d320(RHElementActorHuman *actor);
    bool FUN_0047d560();
    void FUN_0047d670();
    void FUN_0047d920(RHElementActorHuman *actor);
    void EvaluateSwordfight();
    bool UpdateSwordfightDistance();
    unsigned long ReceiveSwordDamage(const RHSequenceElementDamage *element);
    void ReceivePiercingDamage(const RHSequenceElementDamage *element);
    unsigned short FUN_0047ea20();
    void FUN_0047ebc0();
    bool IsStepBackNeeded(SBGeoPoint2D &destination);
    int FUN_00484a70(void *value);
    void *FUN_004847c0(float maximum, void *filter) const;
    void *FUN_00484870(RHElementActorHuman *actor);
    bool FUN_00484bb0(SBGeoPoint2D &result, RHElementActorHuman *actor, void *line);
    int FUN_00485240(bool flag);
    short FUN_00485590(int weaponData, short *outCount);
    void FUN_004857b0(RHHumanListStorage &result);
    void FUN_00485940(int color, unsigned short value, bool completed, float duration);
    void FUN_00485a40(void *result, unsigned short &heading);
    void FUN_00485d20(RHSequenceElement *element);
    void FUN_00485d90();
    int FUN_00485e00();
    void FUN_00485f20();
    bool FUN_0049b6a0();
    void Emit(SBFile &file, RHSequenceElement *element, RHcommand command);

    RHHumanListStd m_1b8;
    class RHHumanStatus *m_status;
    unsigned short m_1c8;
    unsigned short m_1ca;
    unsigned short m_1cc;
    char m_1ce;
    char m_1cf;
    char m_1d0[0x1c];
    RHHumanUnk001ec m_1ec;
    RHHumanList m_20c;
    undefined m_224[0xc];
    float m_230;
    float m_234;
    float m_238;
    short m_23c;
    undefined m_23e;
    undefined m_23f;
    unsigned short m_240[9];
    undefined m_252[2];
    void *m_254;
    RHBow *m_bow;
    RHSword *m_25c;
    RHHumanList m_260;
    undefined m_278[0x10];
    undefined m_288;
    undefined m_289;
    short m_28a;
    int m_28c;
    void *m_290;
    RHUnk005a3450 m_294;
    RHUnk00520ae0 m_43c;
    undefined m_47c;
    undefined m_47d[3];
    int m_480;
    int m_484;
    short m_488;
    undefined m_48a;
    undefined m_48b;
    float m_48c;
    undefined m_490;
    undefined m_491;
    short m_492;
    short m_494;
    undefined m_496;
    undefined m_497;
    void *m_498;
};

#endif
