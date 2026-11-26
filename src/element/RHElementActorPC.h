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
class RHPortraitRootLifetime;
struct RHBonusGlobalView;
class RHUnk005a3450;
typedef RHUnk005a3450 RHBonusProjection;

#include "RHMessage.h"
#include "RHActorSequenceStorage.h"
#include "SBGeoPoint2D.h"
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
    unsigned allocator;
    RHPCSpeechNode *head;
    int count;
    RHPCSpeechNode *current;
    bool dirty;
    int position;
};

// SIZE 0x60c
class RHElementActorPC : public RHElementActorHuman
{
public:
    virtual ~RHElementActorPC();
    void GetTransitionFlags(RHSequenceElement *element, unsigned long &first, unsigned long &second, unsigned long &third);
    void FUN_0049c270();
    bool FUN_0049c4b0(unsigned short action);
    unsigned short FUN_0048f910();
    char FUN_0048f920();
    bool FUN_0048f930();
    static bool FUN_0048f980();
    char FUN_0048f9a0();
    virtual unsigned short GetFightingAbility();
    unsigned short FUN_0048f9c0();
    unsigned short FUN_0048f9d0();
    virtual bool Vf8();
    unsigned FUN_0048f9f0();
    unsigned FUN_0048fa00();
    void AbortQuickAction(unsigned short action);
    std::wstring GetTooltipTextForAction(int action);
    int FUN_00493ae0(bool allow, void *unused);
    bool FUN_004936f0();
    bool FUN_004937e0(const SBGeoPoint2D &point, RHElementActorHuman *target, int focus);
    int FUN_00494850(void *element);
    float FUN_0049d520();
    void FUN_00495f90(void *element);
    bool FUN_00496270(unsigned flags, RHActorTranslationSequenceCalls *sequence);
    void FUN_0049b930(int amount, int unused, bool mode);
    void FUN_0049b9c0(int amount, void *source, bool force);
    bool FUN_00490450(void *owner, void *target);
    void FUN_004909a0(RHSequence *sequence);
    void *FUN_00490e10(RHElementActorHuman *target);
    void FUN_004913f0(const SBGeoBoundingBox2D &view, float scale);
    void FUN_00493c10(void *element);
    bool FUN_0049bdf0(RHSequenceElement *element);
    void FUN_0049d400(RHSequenceElement *element);
    void FUN_0049d450(RHSequenceElement *element);
    void FUN_0049c660(unsigned short value);
    virtual short GetLifePoints() const;
    unsigned short FUN_0049ff60();
    static RHElementActorPC *CreatePCFromMissionStream(SBFile &file);
    void ApplyProjection(RHBonusProjection *projection);
    void InitializeAction(int action);
    bool FUN_004a16c0(int action, RHUnk00613e90 &position, const void *target);
    bool FUN_004a18c0(void *target);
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
    void FUN_0049dbc0();
    char FUN_0049e720();
    void FUN_0049e760(int value);
    void FUN_0049e7b0(int value);
    void FUN_0049e800(int value);
    void FUN_0049e850(int first, int second);
    void FUN_0049e8a0(int first, int second);
    void FUN_0049e8f0(int value);
    bool FUN_0049eab0(SBGeoPoint2D &result);
    void FUN_0049ec50(unsigned action, unsigned short amount);
    virtual unsigned short FUN_0049ec20(unsigned action);
    void FUN_0049ece0(const void *target);
    void FUN_0049eeb0(const void *target);
    void FUN_0049f080(const RHUnk00613e90 &point);
    void FUN_0049f210(const RHUnk00613e90 &point);
    void FUN_0049f380(const RHUnk00613e90 &point);
    void FUN_0049f520(unsigned action, unsigned short amount, char notify);
    void FUN_0049f5c0(unsigned action, unsigned short value);
    void FUN_0049f640(unsigned action, short value);
    unsigned FUN_0049f6c0(const SBGeoPoint2D &point);
    void FUN_0049fa20(unsigned index, void *value);
    bool FUN_0049fbc0();
    void FUN_0049fbf0(void *actor, bool consume);
    void FUN_0049fc80(int index, unsigned amount);
    void FUN_0049fcd0();
    void FUN_0049fe20();
    void FUN_0049ff70();
    void FUN_0049ffe0(void *first, unsigned char flag, unsigned third, unsigned fourth, unsigned fifth, unsigned sixth, unsigned seventh);
    void FUN_004a0020(RHUnk00585ea0 *action, bool interactive, unsigned distance, unsigned titbit, unsigned flag, unsigned offset, unsigned long flags);
    void FUN_004a0340(RHSequence *sequence, bool interactive, unsigned distance, unsigned titbit, RHElementActorHuman *target, bool flag);
    void FUN_004a05a0();
    char FUN_004a05f0(const RHElementActorPC *other);
    void FUN_004a0670();
    void FUN_004a06e0(unsigned char value);
    void FUN_004a07f0(const SBGeoBoundingBox2D &box, float zoom, unsigned long flags, int unused);
    bool FUN_004a0a30(RHUnk00613e90 &position);
    void FUN_004a0c90(int first, int second, bool third);
    void FUN_004a0cc0(RHElementActorPC *other);
    void FUN_004a0d10(float x, float y, void *area, unsigned short layer, unsigned short before, unsigned short after, void *target);
    bool FUN_0049d4f0(int value) const;
    bool HasContextualAction(int action) const;

    virtual void FUN_0049bfd0(unsigned short action, unsigned short flags, unsigned short variant);
    virtual void V138() = 0;
    virtual void V13c() = 0;
    virtual void V140() = 0;
    virtual void V144() = 0;
    virtual void V148() = 0;
    virtual void V14c() = 0;
    virtual void V150() = 0;
    virtual void V154() = 0;
    virtual void V158() = 0;
    virtual void V15c() = 0;
    virtual void V160() = 0;
    virtual void V164() = 0;
    virtual void V168() = 0;
    virtual unsigned short CalculateShootingLevel(RHElement *target, const SBGeoPoint2D &point, unsigned short action, bool alternate);
    virtual bool SetQuickActionSequence(RHSequence *first, RHSequence *second, unsigned short action, unsigned long id);
    bool SetQuickActionSequence(int value, unsigned short action, unsigned long id);
    bool SetQuickActionSequence(int value, unsigned short action, unsigned long id, void *target, unsigned short amount);

    RHMessage *m_messages[19];
    char m_4e8; // 0x4e8
    undefined m_4e9[3];
    RHPortraitRootLifetime *m_4ec; // 0x4ec
    SBGeoPoint2D m_4f0; // 0x4f0
    undefined m_4f8[0x8];
    int m_500; // 0x500
    int m_504; // 0x504
    undefined m_508[3];
    bool m_50b[3]; // 0x50b
    unsigned short m_quickActionStates[3];
    RHSequence *m_quickActionFirst[3];
    RHSequence *m_quickActionSecond[3];
    int m_quickActionKinds[3];
    unsigned long m_quickActionIds[3];
    char m_544[0x18];
    RHPCSpeechList m_55c;
    char m_574[0x10];
    SBGeoPoint2D m_584;
    char m_58c[0x4];
    RHUnk0045aaf0 m_590;
    RHElementActor *m_5cc;
    char m_5d0[0x18];
    void *m_5e8;
    undefined m_5ec[4];
    int m_5f0;
    undefined m_5f4[4];
    RHPCDescription *m_5f8;
    void *m_5fc; // +0x5fc
    void *m_600; // +0x600
    undefined m_604[8]; // 0x604
};

#endif
