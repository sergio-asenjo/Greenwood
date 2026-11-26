#ifndef RHELEMENTACTORHUMANCORE_H
#define RHELEMENTACTORHUMANCORE_H

#include "RHHumanListCore.h"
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
class RHUnk00588530;

struct RHHumanUnk001ec
{
    SBGeoPoint2D m_0;
    SBGeoPoint2D m_8;
    char m_10[0x10];
};

class RHElementActorHuman : public RHElementActor
{
public:
    virtual ~RHElementActorHuman();
    virtual void FUN_00462940(int value);
    virtual char IsDead() const;
    virtual void FUN_004621d0(RHUnk00613e90 &point) const;
    __forceinline bool IsUnconscious() const { return *(const char *)((const char *)this + 0x1ce) != 0; }
    unsigned ElementTypeBits() const { return (unsigned)RHElement::m_04 & 7; }
    bool FUN_00471a50();
    bool IsRollNeeded(RHSightObstacle *area);
    bool FindRollPoint(SBGeoPoint2D &point, RHSightObstacle *area, bool checkDirection);
    void UpdateRoll();
    void FUN_00479430(RHUnk00613e90 &point, float height);
    void ComputeBowPoint(RHUnk00613e90 &point, int type, short direction);
    int CanShootWithBowAt(const RHUnk00613e90 &point, int &type, bool extended);
    bool FUN_00471b00();
    void FUN_00471c00(unsigned short amount, void *source, bool force);
    void FUN_0047ef70();
    unsigned short GetNewConcussionValue(unsigned short amount) const;
    void FUN_00471e50(int amount, int source);
    void FUN_0047e9a0(int amount, int source);
    void FUN_00474890(void *value);
    void FUN_004748f0(RHActorTranslationSequenceCalls *sequence);
    void FUN_00474ad0(RHActorTranslationSequenceCalls *sequence);
    void FUN_00474d60(RHActorTranslationSequenceCalls *sequence, unsigned flags);
    void FUN_00483c90(RHActorTranslationSequenceCalls *sequence);
    void FUN_004752d0(RHActorTranslationSequenceCalls *sequence);
    bool FUN_00475750(unsigned flags, RHActorTranslationSequenceCalls *sequence);
    bool FUN_00475970(unsigned flags, void *element);
    bool FUN_00475b00(unsigned flags, void *value);
    int FUN_00475bd0(RHOrder *order);
    int ExecuteFallingHit(RHOrder *order, int animation, bool inPlace);
    int ExecuteFallingPushed(RHOrder *order, int animation);
    void FUN_00479920(RHElementActorHuman *actor);
    void FUN_00479970(RHSequenceElement *element);
    void Translate(RHSequenceElement *element, RHcommand command);
    void GetTransitionFlags(RHSequenceElement *element, unsigned long &first, unsigned long &second, unsigned long &third);
    virtual bool Serialize(SBFile &file);
    virtual bool V68() = 0;
    virtual void V6c() = 0;
    virtual bool V70() = 0;
    virtual void V74() = 0;
    virtual void V78() = 0;
    virtual bool V7c() = 0;
    virtual void V80() = 0;
    virtual void V84() = 0;
    virtual void V88() = 0;
    virtual void V8c() = 0;
    virtual void V90() = 0;
    virtual void V94() = 0;
    virtual void V98() = 0;
    virtual void V9c() = 0;
    virtual void Va0() = 0;
    virtual void Va4() = 0;
    virtual void Va8() = 0;
    virtual void Vac() = 0;
    virtual void Vb0() = 0;
    virtual void Vb4() = 0;
    virtual void Vb8() = 0;
    virtual void Vbc() = 0;
    virtual void Vc0() = 0;
    virtual void Vc4() = 0;
    virtual void Vc8() = 0;
    virtual short GetLifePoints() const = 0;
    virtual void Vd0() = 0;
    virtual void Vd4() = 0;
    virtual void Vd8() = 0;
    virtual void Vdc() = 0;
    virtual void Ve0() = 0;
    virtual unsigned short FUN_0049ec20(unsigned action) = 0;
    virtual void Ve8() = 0;
    virtual void Vec() = 0;
    virtual void Vf0() = 0;
    virtual bool Vf4() const { return false; }
    virtual bool Vf8() = 0;
    virtual void Vfc() = 0;
    virtual void V100(int remark, unsigned flags) = 0;
    virtual void FUN_0049bfd0(unsigned short action, unsigned short flags, unsigned short variant) = 0;
    virtual bool V108(void *element, bool checkRange) = 0;
    virtual bool V10c(void *element) = 0;
    virtual unsigned V110() = 0;
    virtual unsigned V114() = 0;
    virtual bool V118(RHElementActorHuman *actor, int mode, bool flag) = 0;
    virtual bool V11c() = 0;
    virtual bool V120() = 0;
    virtual unsigned short GetFightingAbility();
    virtual unsigned short V128() = 0;
    virtual unsigned short V12c() = 0;
    virtual int DetectionCamp();
    virtual bool IsInLineFormation() { return false; }
    bool FUN_004860b0();
    bool IsTrueOrFalseBeggar();
    void FUN_00479320(RHUnk00613e90 &point);
    void FUN_00479770(RHUnk00613e90 &point, short offset, int animation, int posture);
    bool AvailableForReaction()
    {
        typedef bool (__fastcall *Available)(RHElementActorHuman *);
        return (*reinterpret_cast<Available **>(this))[0x11c / sizeof(void *)](this);
    }
    void FUN_0047a870(void *value);
    bool FUN_0047a450(RHElementActorHuman *other);
    virtual void GetRepulsiveObjects(RHRepulsivePointList &points, RHRepulsiveLineList &lines, RHElementActor *actor);
    void FUN_0047f4f0(void *value);
    bool FUN_0047f420();
    void FUN_0047a880(RHSequenceElement *element);
    float FUN_0047a890();
    unsigned char FUN_0047ac60();
    void FUN_0047a8a0();
    void FUN_0047ab00(int first, int second);
    void FUN_0047aba0();
    void FUN_0047a960(void *first, void *second, char force);
    bool FUN_0047ac90(void *element, bool checkRange);
    void FUN_0046e2e0(void *value);
    void FUN_0046e560(RHUnk00588530 *movement);
    int FUN_004838f0(bool alternate);
    void FUN_00483d90(RHActorTranslationSequenceCalls *sequence, unsigned flags);
    void FUN_00482150(int value, int unused, bool flag);
    unsigned short FUN_00482240(int index, RHElementActorHuman *other);
    void FUN_00482390(RHHumanList *result, int weaponData, bool alternate);
    void FUN_00482600(RHHumanList *result, int weaponData);
    void FUN_004828b0(RHHumanList *result, int weaponData);
    void FUN_00482b90(RHHumanList *result, int weaponData);
    void FUN_00482e50(RHHumanList *result, int weaponData);
    void FUN_00482fd0(RHHumanList *result, int weaponData, bool alternate);
    bool FUN_00483070(RHElementActorHuman *other);
    bool FUN_00483160(void *context, RHElementActorHuman *target, unsigned type);
    bool FUN_00483500(void *context, unsigned command, RHElementActorHuman *target);
    void *FUN_004837f0(RHElementActorHuman *target);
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
    int FUN_00481150(int weaponData);
    int FUN_0047c130(const SBGeoPoint2D &point, bool);
    void FUN_0047c420(void *value);
    int FUN_0047c4c0(RHElementActorHuman *actor);
    void FUN_0047ca50();
    bool FUN_0047c600(RHElementActorHuman *actor, int mode, bool flag);
    void FUN_0047cb00();
    void FUN_0047cd40();
    bool FUN_0047ce70(RHElementActorHuman *actor, void *line);
    bool FUN_0047cf80(RHElementActorHuman *actor, void *line);
    void FUN_0047d1b0();
    bool FUN_0047d320(RHElementActorHuman *actor);
    bool FUN_0047d560();
    void FUN_0047d670();
    void FUN_0047d920(RHElementActorHuman *actor);
    int FUN_0047e7d0(RHSequenceElementDamage *element);
    void FUN_0047e9d0(RHSequenceElementDamage *element);
    unsigned short FUN_0047ea20();
    void FUN_0047ebc0();
    bool IsStepBackNeeded(SBGeoPoint2D &destination);
    int FUN_00484a70(void *value);
    void FUN_00484610(RHActorTranslationSequenceCalls *sequence);
    void *FUN_004847c0(float maximum, void *filter) const;
    void *FUN_00484870(RHElementActorHuman *actor);
    bool FUN_00484bb0(RHElementActorHuman *actor, SBGeoPoint2D &result, void *line);
    void FUN_004851b0(unsigned short value, void *owner);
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
    int m_48c;
    undefined m_490;
    undefined m_491;
    short m_492;
    short m_494;
    undefined m_496;
    undefined m_497;
    void *m_498;
};

#endif
