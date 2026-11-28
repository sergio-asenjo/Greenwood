#ifndef RHARTIFICIALMALIGNITYCORE_H
#define RHARTIFICIALMALIGNITYCORE_H

#include "RHArtificialIntelligenceCore.h"
#include "RHMalignityTargetList.h"
#include "SBArray.h"
#include "SBList.h"

class SBFile;
class RHUnk00521550;
class RHUnk005fc3b0;
class RHElement;
class RHElementActor;
class RHElementActorHuman;
class RHElementActorSoldier;
class RHSoldierProfile;
struct RHMalignityPosition;
struct RHMalignityStimulus;
struct RHMalignityList;
struct RHUnk00441dd0Record;
struct RHnoise;

typedef SBList<RHUnk00441dd0Record *> RHMalignityRecordList;

class RHArtificialMalignity : public virtual RHArtificialIntelligence
{
public:
    enum RHambushPointStatus { AmbushPointStatusZero = 0, AmbushPointStatusOne = 1, AmbushPointStatusTwo = 2 };
    RHArtificialMalignity();
    ~RHArtificialMalignity();
    virtual void V00(int flags);
    virtual int V0c(SBFile &file);
    virtual void V10(int state, int substate);
    virtual void V04(int mode);
    virtual void V18(unsigned char frame);
    virtual void V1c();
    virtual void V14();
    virtual bool SerializeExactlyThisAI(SBFile &file);
    virtual void DisplayCharacterAttributes(SBDrawManager *draw, unsigned short &line);
    virtual void DisplayBattleInfo(SBDrawManager *draw, unsigned short &line);
    virtual void V40(unsigned short actor, unsigned short delay, unsigned short waypoint);
    void FUN_00439cb0(const RHMalignityPosition &position, unsigned short radius);
    void FUN_00439e70(void *actor, const RHMalignityPosition &position);
    void FUN_00439f60(const RHMalignityStimulus &stimulus);
    void FUN_0043a080(const RHMalignityPosition &position);
    void FUN_0043a170(const RHMalignityPosition &position);
    void FUN_0043afc0(RHMalignityPosition &position, unsigned short heading);
    unsigned short FUN_00438600();
    void FUN_00438620(unsigned short value);
    unsigned short FUN_00438710(unsigned short value, float low, float high, unsigned short maximum);
    void CheckAmbushPoint(RHUnk00521550 *point, bool mode);
    unsigned short FUN_00433010();
    void EventViewStandardProcedure(RHElementActorHuman *actor);
    bool ThinkAlertingEvent(RHMalignityStimulus &stimulus);
    bool FUN_004334b0(void *actor);
    bool FUN_00433680();
    void FUN_0044d9c0();
    void FUN_0044da40();
    bool FUN_0044dc80(void *actor);
    void FUN_00433790(const RHMalignityPosition &position);
    void EventHearStandardProcedure(RHnoise &noise);
    void EventGetArrowStandardProcedure(RHMalignityPosition &position);
    void FUN_00434320(void *actor);
    void FUN_00434710(void *actor);
    bool ThinkExpectedEvent(RHMalignityStimulus &stimulus);
    bool ThinkUnexpectedEvent(RHMalignityStimulus &stimulus);
    void ReconsiderSwordfight(bool checkRange);
    void ReconsiderSwordfightObservation();
    bool ReconsiderPhalanx();
    virtual bool V24(RHMalignityStimulus *stimulus);
    virtual bool V28();
    void SeekArea(RHMalignityPosition position, unsigned short radius, unsigned short flags, unsigned short heading);
    void Consider(signed char amount, unsigned char mode);
    void AddToSeekPointList(RHSeekPoint *point);
    bool AlertSoldiers(RHMalignityPosition position, unsigned short flags);
    bool FUN_0043c1a0(RHMalignityPosition position);
    bool FUN_0043c960(RHMalignityPosition position, int mode);
    void FUN_0043ccc0(RHMalignityPosition position, int mode);
    void FUN_0043cec0();
    short FUN_00440cf0(RHUnk00441dd0Record *record);
    int FUN_00441020(RHUnk00441dd0Record *record, RHMalignityRecordList *list);
    void FUN_00441f20();
    void FUN_00442190(RHElementActorHuman *opponent);
    void FUN_0044d400(int value, bool propagate);
    bool FUN_00443500();
    bool FUN_004436e0(const struct RHUnk00443850Record *source, bool mode);
    bool FUN_00443850(const struct RHUnk00443850Record *source);
    void FUN_004439a0(struct RHUnk004439a0Record *record, unsigned char flags);
    void FUN_00443af0(unsigned value);
    void *FUN_00443c40(void *value);
    void *FUN_00443d10(const RHMalignityPosition *position);
    void *FUN_00443e20(int team, unsigned short radius, unsigned char flags, int type);
    bool CanPutSoldiersInThisDirection(const SBGeoPoint2D &origin, unsigned short heading,
        unsigned short count, SBList<RHMalignityPosition> &positions);
    void ForceAttentiveMode(bool attentive);
    void SearchCharly();
    void EventSeesCharlyStandardProcedure(RHElementActorNPC *actor);
    void FUN_004450a0(void *target);
    void FUN_00445180(void *value);
    bool FUN_00445210(RHMalignityPosition position, unsigned short maxDistance, unsigned short minDistance,
        RHMalignityPosition *out, float scale);
    bool FUN_00445510(RHMalignityPosition position, void *actor);
    void FUN_004457c0(const RHMalignityPosition &position);
    bool FUN_00438cb0(int command, bool mode);
    void FUN_00438f80(const RHMalignityStimulus &stimulus);
    void FUN_004459b0();
    void FUN_00445b40();
    RHElement *FUN_00445d40();
    bool FUN_004460f0();
    void FUN_004461a0(void *target, void *actor);
    RHElementActor *FUN_00446400();
    void FUN_00446700();
    bool FUN_004468a0();
    void FUN_004469e0();
    void FUN_00446a70();
    void FUN_00446d20();
    void FUN_00446eb0(void *actor);
    void FUN_00447030(void *guard);
    bool FUN_00447070(bool flag);
    void FUN_00447420(void *target);
    void FUN_00447490(void *target);
    void *FUN_004474e0();
    bool FUN_00447640(RHMalignityPosition &target);
    bool FUN_004477c0(RHMalignityPosition *position, unsigned short *heading, void **first, void **second);
    void FUN_00447da0(RHMalignityPosition &position, unsigned short &heading);
    unsigned short FUN_00449170();
    void PhalanxReinitializeThemList(SBListUnique<RHElementActorHuman *> &enemies, const SBGeoPoint2D &point);
    bool FUN_00449810(const RHMalignityPosition &position, unsigned short heading);
    bool FUN_00449ac0();
    void FUN_00449940(bool first, bool second);
    bool FUN_00449af0(RHMalignityPosition position, int mode);
    unsigned short FUN_00449d40(void *group);
    bool FUN_00449df0(RHMalignityPosition *out);
    bool FUN_0044a090();
    void FUN_0044a760(void *actor);
    void FUN_0044a2d0(RHMalignityPosition position);
    void FUN_0044a830(void *actor);
    RHElementActor *FUN_0044aa70();
    void FUN_0044b000();
    bool FUN_0044b120(const RHMalignityPosition &position);
    void FUN_0044b270();
    bool FUN_0044b4e0(const struct RHUnk00571160Position &position);
    void *FUN_0044b7b0();
    void FUN_0044b800();
    void FUN_0044b810(void *point);
    void FUN_0044b840(void *point);
    bool FUN_0044b870(void *area, unsigned short id);
    bool GetGoodRiderAttackDestination(RHElementActorHuman *target, RHUnk00571160Position &destination, bool &attackNow);
    void FUN_0044ca90();
    bool FUN_0044c850(RHMalignityPosition &position);
    bool FUN_0044cf00();
    void FUN_0042ff90();
    void FUN_00430020();
    bool FUN_00430170(RHMalignityList &list, int team);
    void BattleDecisions();
    int FUN_00432d30();
    void FUN_0043d530();
    void FUN_0044d0b0();
    bool FUN_0044d1d0();
    unsigned short FUN_0044d6c0();
    void FUN_0044d6a0();
    void FUN_00430300(int mode);
    void FUN_0042fe00();
    void FUN_00432f80(void *value);
    char FUN_0044b940();
    void FUN_0042ef80(char mode);
    RHElementActorHuman *FUN_0043ea70(RHElementActorHuman *owner, RHElementActorHuman *actor);
    bool FUN_0044d750(const RHMalignityStimulus &stimulus);
    bool FUN_0044cb40();
    void *FUN_0043d780(unsigned short flags);
    bool FUN_0043f340(void *actor);
    bool FUN_0043f540(void *actor);
    void FUN_0043f740(void *&left, void *&right);
    void FUN_0043fa80(RHMalignityRecordList *list, RHElementActorHuman *actor);
    void FUN_0043fc60(RHMalignityRecordList *list, RHElementActorHuman *actor);
    void ProposeLinePositionsThere(RHMalignityRecordList &list, RHMalignityPosition position,
                                  const SBGeoVector2D &direction, RHElementActorHuman *left, RHElementActorHuman *right);
    bool GetAvengerOnTheRoofWaitPosition(RHElementActorHuman *actor, RHMalignityPosition &position);
    RHUnk00441dd0Record *FUN_00441dd0();
    RHUnk00441dd0Record *FUN_00441650(RHUnk00441dd0Record *out);
    void FUN_0043ec80(RHMalignityRecordList *list, RHElementActorHuman *actor);
    void FUN_0043fe40(RHMalignityRecordList *list, RHElementActorHuman *left, RHElementActorHuman *right);
    void FUN_004406d0(RHMalignityRecordList *list);
    void FUN_00440470(RHMalignityRecordList *list);
    int FUN_004411a0(RHUnk00441dd0Record *record, RHMalignityRecordList *first, RHMalignityRecordList *second);
    bool FUN_0044afa0(void *actor);
    void Emit(SBFile &file);
    char m_04[0xc];
    unsigned short m_reactionAction;
    char m_12[0x1a];
    RHArtificialIntelligenceCachedList<void *> m_2c;
    char m_50[2];
    unsigned short m_checkpointWaypoint;
    std::list<void *> m_54;
    char m_60[4];
    bool m_64;
    char m_65[0x13];
    std::list<void *> m_78;
    char m_84[4];
    bool m_88;
    char m_89[0x13];
    std::list<RHMalignityPosition> m_9c;
    std::list<RHMalignityPosition>::iterator m_positionCursor;
    bool m_ac;
    char m_ad[0x23];
    std::list<void *> m_d0;
    std::list<void *>::iterator m_seekCursor;
    bool m_seekDirty;
    int m_seekIndex;
    char m_e8[0xc];
    RHSeekPoint *m_f4;
    RHSeekPoint *m_f8;
    RHMalignityPosition m_seekOrigin;
    RHSeekPoint *m_currentSeekPoint;
    std::list<unsigned short> m_seekIndices;
    std::list<unsigned short>::iterator m_indexCursor;
    bool m_seekIndicesDirty;
    char m_121[0x13];
    unsigned short m_reactionFlags;
    char m_136[6];
    RHMalignityPosition m_selectedPosition;
    unsigned short m_selectedHeading;
    bool m_hasSelectedPosition;
    char m_14f;
    SBListAutoDelete<RHMalignityPosition *> m_150;
    char m_168[0xc];
    RHMalignityPosition m_174Position;
    int m_stateBeforeCharly;
    int m_substateBeforeCharly;
    char m_18c[8];
    SBList<RHElement *> m_194;
    std::list<void *> m_1b8;
    char m_1c4[4];
    bool m_1c8;
    char m_1c9[0x13];
    RHArtificialIntelligenceCachedList<void *> m_1dc;
    std::list<void *> m_200;
    char m_20c[4];
    bool m_210;
    char m_211[0x13];
    RHElementActorSoldier *m_protectedArcher;
    RHElementActorSoldier *m_shieldBearer;
    unsigned short m_formationHeading;
    char m_22e[2];
    std::list<void *> m_230;
    char m_23c[4];
    bool m_240;
    char m_241[0x13];
    RHArtificialIntelligenceCachedList<void *> m_254;
    char m_278[0x10];
    int m_288;
    int m_28c;
    int m_290;
    RHMalignityPosition m_294;
    unsigned short m_2a4;
    char m_2a6[0xa];
    RHMalignityStimulus m_stimulus;
    unsigned m_soldierProfileIndex;
    char m_2e0[4];
    RHMalignityTargetList m_targets;
    bool m_308;
    char m_309[3];
    SBArray<RHambushPointStatus> m_30c;
    int m_forcedBattleDecision;
    char m_330[4];
    RHSoldierProfile *m_soldierProfile;
    unsigned short m_company;
    char m_33a[2];
    RHElementActorSoldier *m_33c;
    RHElementActorSoldier *m_340;
    char m_344[0x10];
    RHArtificialIntelligence &VirtualBase()
    {
        return *(RHArtificialIntelligence *)((char *)this + (*(int **)this)[1]);
    }
    RHArtificialIntelligence &Base()
    {
        return *(RHArtificialIntelligence *)((char *)this + (*(int **)((char *)this - 0x358))[1] - 0x358);
    }
};

template<> inline SBArray<RHArtificialMalignity::RHambushPointStatus>::~SBArray()
{
    typedef std::vector<RHArtificialMalignity::RHambushPointStatus> Statuses;
    void (Statuses::*clearStatuses)() = &Statuses::clear;
    (this->*clearStatuses)();
}

// SYNTHETIC: GAME 0x0044ec20
// ?V00@RHArtificialMalignity@@$4PPPPPPPM@A@AEXH@Z

// SYNTHETIC: GAME 0x0044ec40
// ?SerializeExactlyThisAI@RHArtificialMalignity@@$4PPPPPPPM@A@AE_NAAVSBFile@@@Z

// SYNTHETIC: GAME 0x0044ec50
// ?V0c@RHArtificialMalignity@@$4PPPPPPPM@A@AEHAAVSBFile@@@Z

// SYNTHETIC: GAME 0x0044ec60
// ?V10@RHArtificialMalignity@@$4PPPPPPPM@A@AEXHH@Z

// SYNTHETIC: GAME 0x0044ec70
// ?V14@RHArtificialMalignity@@$4PPPPPPPM@A@AEXXZ

// SYNTHETIC: GAME 0x0044ec80
// ?V18@RHArtificialMalignity@@$4PPPPPPPM@A@AEXE@Z

// SYNTHETIC: GAME 0x0044ec90
// ?V1c@RHArtificialMalignity@@$4PPPPPPPM@A@AEXXZ

// SYNTHETIC: GAME 0x0044ecf0
// ?V24@RHArtificialMalignity@@$4PPPPPPPM@A@AE_NPAURHMalignityStimulus@@@Z

// SYNTHETIC: GAME 0x0044ed00
// ?V28@RHArtificialMalignity@@$4PPPPPPPM@A@AE_NXZ

// SYNTHETIC: GAME 0x0044ed20
// ?V40@RHArtificialMalignity@@$4PPPPPPPM@A@AEXGGG@Z

#endif
