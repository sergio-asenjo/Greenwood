#ifndef RHELEMENTACTORNPC_H
#define RHELEMENTACTORNPC_H

#include "RHActorCommand.h"
#include "RHElementActorHumanCore.h"
#include "RHArtificialIntelligenceCore.h"
#include "RHMalignityPosition.h"
#include "RHviewParameters.h"
#include <list>

class SBFile;
class SBGeoPoint2D;
class SBGeoBoundingBox2D;
class RHSequenceElement;
class RHElementActorHuman;
class RHActorTranslationSequenceCalls;
class RHUnk00613e90;
class RHShadowPolygon;
class RHElementObject;
class RHStimulus;
class RHArtificialIntelligence;
class RHPath;
template <class T> struct RHArtificialIntelligenceValueList;

// SIZE 0x10
struct RHAnimalNoisePosition
{
    float m_x; // 0x00
    float m_y; // 0x04
    int m_8; // 0x08
    unsigned short m_c; // 0x0c
};

class RHDetectable
{
public:
    RHDetectable()
    {
        m_04 = 7;
        m_0a = 0;
        m_08 = 0;
        m_09 = 0;
        m_0c = 0;
        m_visibility = 0.0f;
    }
    ~RHDetectable() {}
    bool Serialize(SBFile &file);
    void *m_00;
    int m_04;
    char m_08;
    char m_09;
    char m_0a;
    char m_0b;
    char m_0c;
    char m_0d[3];
    float m_visibility;
};

struct RHNPCDetectableList : public std::list<RHDetectable>
{
    RHNPCDetectableList();
    ~RHNPCDetectableList();
    void ClearNodes();
    void Seek(int wanted);
    RHDetectable &At(int wanted)
    {
        reinterpret_cast<RHProfileListCursor *>(this)->GoTo(wanted);
        return *m_cursor;
    }
    void RemoveAt(int wanted)
    {
        reinterpret_cast<RHProfileListCursor *>(this)->GoTo(wanted);
        erase(m_cursor);
        m_dirty = true;
    }
    iterator m_cursor;
    bool m_dirty;
    char m_11[3];
    int m_index;
    bool m_searching;
    char m_19[3];
    int m_found;
    RHDetectable m_value;
};

// SIZE 0x1c
struct RHnoise
{
    float m_x;
    float m_y;
    int m_08;
    unsigned short m_0c;
    unsigned short m_0e;
    int m_10;
    unsigned short m_14;
    unsigned short m_16;
    unsigned short m_18;
    unsigned short m_1a;
};

// VTABLE: GAME 0x00677bf8 RHElementActorHuman
// VTABLE: GAME 0x00677bf4 SBSimpleVirtualMachine
// VTABLE: GAME 0x00677bf0 RHScript
// VTABLE: GAME 0x00677bac RHArtificialIntelligence
class RHElementActorNPC : public RHElementActorHuman, public virtual RHArtificialIntelligence
{
public:
    RHElementActorNPC(unsigned long type, RHHumanStatus *status);
    virtual ~RHElementActorNPC();
    virtual void InitializeFromProtoStream(SBFile &) {}
    virtual void InitializeFromMissionStream(SBFile &);
    virtual bool Serialize(SBFile &file);
    virtual int DeterminePriority(RHSequenceElement *element);
    virtual void NonScriptLockAI(unsigned char flags);
    virtual short GetLifePoints() const;
    virtual void StoreLifePoints(short value);
    virtual void DecreaseAmmoAmount(RHaction action, unsigned short amount, bool notify);
    virtual void IncreaseAmmoAmount(RHaction action, unsigned short amount);
    virtual unsigned short GetAmmoAmount(RHaction action) const;
    virtual void SetAmmoAmount(RHaction action, unsigned short amount);
    void Emit(SBFile &file);
    void Translate(RHSequenceElement *element, RHcommand command);
    void GetTransitionFlags(RHSequenceElement *element, unsigned long &first, unsigned long &second, unsigned long &third);
    static void FUN_00486940(unsigned long first, unsigned long second, unsigned long third);
    void FUN_00486f30(unsigned char status);
    void FUN_00486f70();
    void RefreshView();
    void FUN_00487aa0(void *target);
    void FUN_00487ad0(const RHMalignityPosition &position);
    void FUN_00487b70();
    virtual void ShowDetectionPolygon(SBGeoBoundingBox2D &box, float zoom, unsigned long surface, bool selected);
    virtual void *Refresh(unsigned long surface, float scale, const SBGeoBoundingBox2D &view, unsigned long flags);
    virtual void RevealBlip();
    void RefreshDetection();
    bool FUN_004887a0(int kind);
    void CleanUpDetectables(int kind);
    void FUN_00488a40(unsigned char index, unsigned short timer);
    bool HandleDetection(RHDetectable &value, bool visible, RHArtificialIntelligenceValueList<RHStimulus> &stimuli);
    void HandlePredetection(RHDetectable &value, unsigned short amount, RHArtificialIntelligenceValueList<RHStimulus> &stimuli);
    const RHElement *AIOpponent(const int *const &baseOffsets) const;
    RHArtificialIntelligence &Intelligence();
    RHPath &ActorPath();
    void Unk0048b4e0(int mode);
    void ClearCompletedSequence();
    void FUN_0048d020();
    void FUN_0048d050();
    void FUN_0048e420(void *actor);
    __forceinline int *AIBaseOffsets() const
    {
        return *reinterpret_cast<int *const *>(reinterpret_cast<const char *>(this) + 0x49c);
    }
    __forceinline const int *const &AIBaseOffsetsRef() const
    {
        return *reinterpret_cast<const int *const *>(reinterpret_cast<const char *>(this) + 0x49c);
    }
    __forceinline RHArtificialIntelligence *Intelligence(int offset)
    {
        return reinterpret_cast<RHArtificialIntelligence *>(
            const_cast<char *>(reinterpret_cast<const char *>(&AIBaseOffsetsRef())) + offset);
    }
    __forceinline int CurrentAIState() const
    {
        return *reinterpret_cast<const int *>(
            reinterpret_cast<const char *>(&AIBaseOffsetsRef()) + AIBaseOffsetsRef()[1] + 0x14);
    }
    bool IsDetecting180Degrees(RHElementActorHuman *actor);
    float ComputeVisibility(RHElementActorHuman *actor);
    float ComputeVisibility(RHElementObject *object);
    float ComputeVisibility(RHDetectable &value, unsigned short frame);
    float ComputeViewRadius(const RHUnk00613e90 &eye, RHUnk005a3450 *obstacle);
    bool IsDetecting(RHElementActorHuman *actor);
    float FUN_00489d00(const RHUnk00613e90 &offset);
    bool IsDetecting(RHUnk00613e90 &point, bool checkRange);
    bool FUN_0048a130(void *actor);
    void FUN_0048c700(void *actor, unsigned mode);
    unsigned char FUN_0048c8e0(void *actor, unsigned mode);
    void FUN_0048a650(unsigned char &red, unsigned char &green, unsigned char &blue);
    unsigned short FUN_0048a830();
    virtual bool IsFocusable(const SBGeoPoint2D &point, RHElementActorPC *pc, RHfocus focus) const;
    virtual bool FUN_004b26a0(const SBGeoPoint2D *point, unsigned short flags, RHElementActorPC *actor);
    virtual RHUnk0045aaf0 *MouseFocus(RHElementActorPC *target);
    virtual char FUN_004b9f40();
    virtual void Kill(RHElement *source);
    virtual void SendCondolationCard(RHSequenceElement *element);
    void FUN_0048c4d0();
    static void FUN_0048c620(void *actor);
    static void FUN_0048c6a0(void *actor, unsigned mode);
    static void Noise(int type, RHAnimalNoisePosition &position, float radius, void *source);
    unsigned short FUN_0048cec0(const RHnoise *noise);
    virtual bool MakePostureTransition(unsigned long flags, RHSequenceElement *element);
    virtual void SetConcussionOfTheBrain(unsigned short amount, RHElement *source, bool force);
    virtual void ExecuteImmediately(RHSequenceElement *element);
    virtual void SayOuch();
    virtual void *GetUsList() { return 0; }
    virtual void SetTiredness(unsigned char) {}
    virtual void SetBloodAlcohol(unsigned char) {}
    virtual unsigned char GetBloodAlcohol();
    virtual int GetSpeechID() { return 0; }
    virtual void SoundIsFinished(unsigned short remark);
    virtual void SayRemark(int remark, unsigned short flags);
    virtual int Execute(RHOrder *order);
    int FUN_0048efa0() const;
    static void SetUniversalFrameCounter(unsigned long &counter);
    enum
    {
        OffsetAI = 0x49c,
        OffsetRaw4a0 = 0x4a0,
        OffsetWord4c8 = 0x4c8,
        OffsetWord4ca = 0x4ca,
        OffsetWord4d0 = 0x4d0,
        OffsetPoint4d4 = 0x4d4,
        OffsetRaw4dc = 0x4dc,
        OffsetPointer4e4 = 0x4e4,
        OffsetWord4ec = 0x4ec,
        OffsetByte4ee = 0x4ee,
        OffsetInt4f0 = 0x4f0,
        OffsetByte4f4 = 0x4f4,
        OffsetWord4f6 = 0x4f6,
        OffsetWord4f8 = 0x4f8,
        OffsetWord4fa = 0x4fa,
        OffsetInt4fc = 0x4fc,
        OffsetPointer500 = 0x500,
        OffsetDetectableLists = 0x504,
        DetectableListStride = 0x34,
        OffsetDetectableWords = 0x63c,
        OffsetWord648 = 0x648,
        OffsetInt64c = 0x64c,
        OffsetByte652 = 0x652,
        OffsetRaw654 = 0x654,
        OffsetPointer6bc = 0x6bc,
        OffsetByte6e4 = 0x6e4,
        OffsetByte6e5 = 0x6e5,
        ObjectSize = 0x704
    };
    char m_4a0[0x28];
    short m_lifePoints;
    unsigned short m_arrowCount;
    RHShadowPolygon *m_4cc;
    unsigned short m_lastViewHeading;
    char m_4d2[2];
    SBGeoVector2D m_4d4;
    RHMalignityPosition m_4dc;
    unsigned short m_4ec;
    bool m_4ee;
    char m_4ef;
    int m_4f0;
    unsigned char m_4f4;
    char m_4f5;
    unsigned short m_4f6;
    unsigned short m_4f8;
    char m_4fa[0xa];
    RHNPCDetectableList m_detectables[6];
    unsigned short m_detectableStrength[6];
    unsigned short m_peakStrength;
    char m_64a[2];
    int m_priorityKind;
    unsigned short m_peakVisibility;
    char m_652[2];
    RHviewParameters m_654;
    char m_6e4;
    bool m_6e5;
    char m_6e6[2];
};

#endif
