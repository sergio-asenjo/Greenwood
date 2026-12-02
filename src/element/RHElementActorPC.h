#ifndef RHELEMENTACTORPC_H
#define RHELEMENTACTORPC_H

#include "Decomp.h"
#include "RHElementActorHumanCore.h"
#include <string>

class SBFile;
class RHSequenceElement;
class RHSequence;
class RHUnk00585ea0;
class RHActorTranslationSequenceCalls;
class SBGeoPoint2D;
class SBGeoBoundingBox2D;
class RHElementActorHuman;
class RHUnk00613e90;
class RHBonusInfo;
class RHPCDescription;
class RHCharacterProfile;
class RHPortraitRootLifetime;
struct RHBonusGlobalView;
class RHUnk005a3450;
typedef RHUnk005a3450 RHBonusProjection;

#include "RHMessage.h"
#include "RHActorSequenceStorage.h"
#include "SBGeoPoint2D.h"
#include "RHUnk00613e90.h"
#include <iterator>
#include <new>

struct RHPCSpeechValue
{
    unsigned short action;
    unsigned short time;
};

struct RHPCSpeechNode
{
    RHPCSpeechNode *next;
    RHPCSpeechNode *previous;
    unsigned short action;
    unsigned short time;
};

struct RHUnk005c9010Iterator;
void FUN_005c9010(RHUnk005c9010Iterator &, int, std::bidirectional_iterator_tag);

class RHPCSpeechList
{
public:
    RHPCSpeechList(const std::allocator<RHPCSpeechValue> &value = std::allocator<RHPCSpeechValue>());
    void Advance(int distance)
    {
        while (distance > 0) { current = current->next; --distance; }
        while (distance < 0) { current = current->previous; ++distance; }
    }
    void AdvanceCall(int distance)
    {
        std::bidirectional_iterator_tag category;
        FUN_005c9010(*(RHUnk005c9010Iterator *)&current, distance, category);
    }
    void Seek(int index)
    {
        if (dirty)
        {
            if (index <= (count + 1) / 2)
            {
                current = head->next;
                AdvanceCall(index);
            }
            else
            {
                current = head;
                AdvanceCall(index - count);
            }
            dirty = false;
            position = index;
        }
        else if (index != position)
        {
            if (index < position)
            {
                if (index < (position + 1) / 2)
                {
                    current = head->next;
                    AdvanceCall(index);
                }
                else
                    AdvanceCall(index - position);
            }
            else if (index < (position + count) / 2)
                Advance(index - position);
            else
            {
                current = head;
                Advance(index - count);
            }
            position = index;
        }
    }
    void Erase()
    {
        RHPCSpeechNode *node = current;
        node->previous->next = node->next;
        node->next->previous = node->previous;
        operator delete(node);
        --count;
        dirty = true;
    }
    ~RHPCSpeechList()
    {
        while (head->next != head)
        {
            RHPCSpeechNode *node = head->next;
            node->previous->next = node->next;
            node->next->previous = node->previous;
            operator delete(node);
            --count;
        }
        operator delete(head);
        head = 0;
        count = 0;
    }
    std::allocator<RHPCSpeechValue> allocator;
    RHPCSpeechNode *head;
    int count;
    RHPCSpeechNode *current;
    bool dirty;
    int position;
};

// SIZE 0x60c
// VTABLE: GAME 0x00677dfc
// VTABLE: GAME 0x00677df8 SBSimpleVirtualMachine
// VTABLE: GAME 0x00677df4 RHScript
class RHElementActorPC : public RHElementActorHuman
{
public:
    explicit RHElementActorPC(RHPCDescription *description);
    virtual ~RHElementActorPC();
    virtual void InitializeFromProtoStream(SBFile &) {}
    virtual void InitializeFromMissionStream(SBFile &) {}
    virtual bool Serialize(SBFile &file);
    virtual void *Refresh(unsigned long surface, float scale, const SBGeoBoundingBox2D &view, unsigned long flags);
    void GetTransitionFlags(RHSequenceElement *element, unsigned long &first, unsigned long &second, unsigned long &third);
    void FUN_0049c270();
    bool FUN_0049c4b0(unsigned short action);
    virtual unsigned short GetMaxLifePoints();
    char FUN_0048f920();
    bool FUN_0048f930();
    static bool FUN_0048f980();
    virtual unsigned short GetFightingAbility();
    virtual unsigned short GetShootingAbility();
    virtual unsigned short GetEndurance();
    virtual bool IsVIP() const;
    virtual int GetWeaponMaterial();
    virtual int GetArmorMaterial();
    void Initialize();
    void AbortQuickAction(unsigned short action);
    void StartQuickAction(unsigned short action);
    int GetResourceForCharacter(const std::string &name);
    int GetFightingResourceForCharacter();
    std::wstring GetTooltipTextForAction(int action);
    int ConvertActionToResource(const std::string &name, int action, unsigned short slot);
    int CanExecuteCommands(bool allow, bool checkRange) const;
    virtual bool CheckSequenceElementValidity(RHSequenceElement *element, bool checkRange);
    virtual char FUN_004b9f40();
    virtual bool IsFocusable(const SBGeoPoint2D &point, RHElementActorPC *target, RHfocus focus) const;
    virtual int DeterminePriority(RHSequenceElement *element);
    float FUN_0049d520();
    virtual void DetermineMovementAnimation(RHSequenceElementMovement *movement);
    virtual void Translate(RHSequenceElement *element, RHcommand command);
    virtual bool MakeActionTransition(unsigned long flags, RHSequenceElement *element);
    virtual bool MakePostureTransition(unsigned long flags, RHSequenceElement *element);
    virtual void SetLifePoints(short amount, RHElement *source, bool notify);
    virtual void SetConcussionOfTheBrain(unsigned short amount, RHElement *source, bool force);
    bool CheckSequenceValidity(RHSequence *sequence, bool checkRange);
    virtual bool FUN_004b26a0(const SBGeoPoint2D *point, unsigned short flags, RHElementActorPC *actor);
    void FUN_004909a0(RHSequence *sequence);
    virtual RHUnk0045aaf0 *MouseFocus(RHElementActorPC *target);
    void FUN_004913f0(const SBGeoBoundingBox2D &view, float scale);
    virtual void Kill(RHElement *source);
    virtual char Instruct(RHSequenceElementCalls *element);
    virtual int Execute(RHOrder *order);
    virtual void ExecuteImmediately(RHSequenceElement *element);
    virtual void SendCondolationCard(RHSequenceElement *element);
    virtual void SoundIsFinished(unsigned short remark);
    virtual short GetLifePoints() const;
    virtual unsigned short GetConcussionHealingSpeed() const;
    virtual void StoreLifePoints(short value);
    static RHElementActorPC *CreatePCFromMissionStream(SBFile &file);
    void ApplyProjection(RHBonusProjection *projection);
    void InitializeAction(int action);
    bool FUN_004a16c0(int action, RHUnk00613e90 &position, const void *target);
    virtual bool IsHurtableByArrow(RHElementArrow *arrow) const;
    void FUN_004a1900(unsigned short action);
    int FUN_0049d590(int action);
    int FUN_0049d5c0(unsigned short action);
    unsigned short FUN_0049d5e0(int action);
    void FUN_0049d680(int action);
    void FUN_0049d6c0();
    void FUN_0049d890(unsigned short action);
    void FUN_0049d960(unsigned short action);
    void FUN_0049da00(unsigned short action);
    void FUN_0049dad0(unsigned short action);
    void TranslateJump(RHSequenceElement *element);
    virtual bool IsAbleToFight();
    virtual void TranslateArrowDamage(RHSequenceElementDamage *damage);
    virtual void TranslateDamage(RHSequenceElementDamage *damage);
    virtual void TranslateHitDamage(RHSequenceElementDamage *damage);
    virtual void TranslatePushDamage(RHSequenceElementDamage *damage, unsigned long flags);
    virtual void TranslateSwordDamage(RHSequenceElementDamage *damage, unsigned long flags);
    void TranslateShoulderDamage(RHSequenceElementDamage *damage);
    void DropCorpse(unsigned short turn, bool atCarrier);
    bool FUN_0049eab0(SBGeoPoint2D &result);
    virtual void IncreaseAmmoAmount(RHaction action, unsigned short amount);
    virtual unsigned short GetAmmoAmount(RHaction action) const;
    void FUN_0049ece0(const void *target);
    void FUN_0049eeb0(const void *target);
    void FUN_0049f080(const RHUnk00613e90 &point);
    void FUN_0049f210(const RHUnk00613e90 &point);
    void FUN_0049f380(const RHUnk00613e90 &point);
    virtual void DecreaseAmmoAmount(RHaction action, unsigned short amount, bool notify);
    virtual void SetAmmoAmount(RHaction action, unsigned short value);
    void FUN_0049f640(unsigned action, short value);
    unsigned FUN_0049f6c0(const SBGeoPoint2D &point);
    virtual void GetWounded(unsigned long amount, RHElement *source);
    bool FUN_0049fbc0();
    void FUN_0049fbf0(void *actor, bool consume);
    virtual void AddExperience(RHHumanStatus::RHSkillName skill, unsigned long amount);
    virtual void UpdateShield();
    virtual void WarnForStrike(RHElementActorHuman *actor);
    bool FUN_0049ff70();
    void FUN_0049ffe0(void *first, unsigned char flag, unsigned third, unsigned fourth, unsigned fifth, unsigned sixth, unsigned seventh);
    void FUN_004a0020(RHUnk00585ea0 *action, bool interactive, unsigned distance, unsigned titbit, unsigned flag, unsigned offset, unsigned long flags);
    void FUN_004a0340(RHSequence *sequence, bool interactive, unsigned distance, unsigned titbit, RHElementActorHuman *target, bool flag);
    void FUN_004a05a0();
    char FUN_004a05f0(const RHElement *other);
    void FUN_004a0670();
    void FUN_004a06e0(unsigned char value);
    virtual void ShowDetectionPolygon(SBGeoBoundingBox2D &box, float zoom, unsigned long surface, bool selected);
    bool FUN_004a0a30(RHUnk00613e90 &position);
    virtual bool EnterSwordFight(RHElementActorHuman *actor, bool single, RHUnk0051e1e0 *line);
    void FUN_004a0cc0(RHElementActorPC *other);
    bool FUN_0049d4f0(int value) const;
    bool HasContextualAction(int action) const;

    virtual void HeroSpeaking(unsigned short action, unsigned short flags, unsigned short variant);
    virtual void SendBeforeDoorToFight(RHMalignityPosition position, unsigned short heading,
                                       unsigned short delay, RHElementActorHuman *opponent);
    virtual char IsRobin() const;
    virtual unsigned short CalculateShootingLevel(RHElement *target, const SBGeoPoint2D &point, unsigned short action, bool alternate);
    virtual bool SetQuickActionSequence(RHSequence *first, RHSequence *second, unsigned short action, unsigned long id);
    bool SetQuickActionSequence(int value, unsigned short action, unsigned long id);
    bool SetQuickActionSequence(int value, unsigned short action, unsigned long id, void *target, unsigned short amount);

    RHMessage *m_messages[19];
    char m_4e8; // 0x4e8
    undefined m_4e9[3];
    RHPortraitRootLifetime *m_4ec; // 0x4ec
    SBGeoPoint2D m_4f0; // 0x4f0
    class RHElementBonus *m_lastDroppedBonus;
    bool m_stackDroppedBonus;
    unsigned char m_lastDropHeading;
    undefined m_4fe[2];
    int m_500; // 0x500
    int m_504; // 0x504
    undefined m_508[3];
    bool m_50b[3]; // 0x50b
    unsigned short m_quickActionStates[3];
    RHSequence *m_quickActionFirst[3];
    RHSequence *m_quickActionSecond[3];
    int m_quickActionKinds[3];
    unsigned long m_quickActionIds[3];
    int m_544[3];
    char m_550[6];
    char m_556;
    char m_557;
    char m_558;
    char m_559;
    unsigned short m_55a;
    RHPCSpeechList m_55c;
    char m_574[0x10];
    SBGeoPoint2D m_584;
    char m_58c[0x4];
    RHUnk0045aaf0 m_590;
    RHElementActor *m_5cc;
    char m_5d0[4];
    RHUnk00613e90 m_5d4;
    RHElementActorPC *m_5e0;
    char m_5e4[4];
    void *m_5e8;
    undefined m_5ec[4];
    int m_5f0;
    undefined m_5f4[4];
    RHPCDescription *m_5f8;
    RHCharacterProfile *m_5fc; // +0x5fc
    void *m_600; // +0x600
    undefined m_604[8]; // 0x604
};

#endif
