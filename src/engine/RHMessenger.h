// RHMessenger — declarations for RHMessenger.cpp (decompiled TU).
//
// BINDINGS:
//   0x005472d0 -> RHMessenger::Serialize(SBFile&)
//   0x00547460 -> RHMessenger::SerializeLockUser(SBFile&)   (both __FILE__)
//
// Member layout is derived from the target instructions of
// RHMessenger::Serialize (0x005472d0) and RHMessenger::SerializeLockUser
// (0x00547460): this at +0x17 (byte), +0x1a (byte), +0x23 (byte, the "lock
// user" flag), +0x28 (byte), +0x2a (short), +0xa2 (short) and the nested Reset
// callee's fields at +0x14..+0xaa. Only the bytes the matched functions touch
// are laid out; everything else is opaque padding.

#ifndef RH_MESSENGER_H
#define RH_MESSENGER_H

#include "SB.h"
#include "RHMessage.h"
#ifndef SBGEO_POINT2D_VIEW
#include "SBGeoPoint2D.h"
#endif
#include "SBGeoPolyLine2DList.h"
#include "SBListCursor.h"
#include <vector>

// A 0x10-byte value object constructed on a stack temporary and passed by
// reference to RHMessenger::SerializeLockUser's action callee. Layout derived
// from the target: ctor 0x005490f0 (vtable at +0, clears +0x4/+0x8 via base
// ctor 0x00549070, stores its int argument at +0xc), dtor 0x00549110. Identity
// deliberately unproven: no Windows-side __FILE__/tag/string names the type, so
// it stays named by address (docs/05-naming.md).
// SIZE 0x10
// VTABLE: GAME 0x00679b64
class RHUnk5490f0 : public RHMessage
{
public:
    RHUnk5490f0(int value);
    RHUnk5490f0(int command, int value);
    ~RHUnk5490f0();
    void *FUN_005490d0(unsigned flags);
    int m_unk0c; // 0x0c
};

class SBGeoPoint2D;
class SBGeoVector2D;
class SBDrawViewport;

class RHMessengerTrailStorage : public SBListCursorStorage<std::list<float> >
{
public:
    ~RHMessengerTrailStorage()
    {
        Destroy();
    }
private:
    void Destroy()
    {
        clear();
    }
public:
    void RemoveAll()
    {
        iterator (std::list<float>::*eraseRange)(iterator, iterator) = &std::list<float>::erase;
        (this->*eraseRange)(begin(), end());
        m_dirty = true;
    }
    void InsertLast(const float &value)
    {
        iterator (std::list<float>::*insertValue)(iterator, const float &) = &std::list<float>::insert;
        (this->*insertValue)(end(), value);
        m_dirty = true;
    }
    void RemoveFirst()
    {
        iterator (std::list<float>::*eraseFirst)(iterator) = &std::list<float>::erase;
        (this->*eraseFirst)(begin());
        m_dirty = true;
    }
    const float &Value(int wanted)
    {
        ((RHProfileListCursor *)this)->GoTo(wanted);
        return *m_current;
    }
    float &MutableValue(int wanted)
    {
        Locate(wanted);
        return *m_current;
    }
private:
    void Locate(int wanted)
    {
        bool dirty = m_dirty;
        int count = size();
        if (dirty)
        {
            if (wanted <= (count + 1) / 2)
            {
                m_current = begin();
                std::advance(m_current, wanted);
            }
            else
            {
                m_current = end();
                std::advance(m_current, wanted - count);
            }
            m_dirty = false;
            m_index = wanted;
        }
        else
        {
            int previous = m_index;
            if (wanted != previous)
            {
                if (wanted < previous)
                {
                    if (wanted < (previous + 1) / 2)
                    {
                        m_current = begin();
                        std::advance(m_current, wanted);
                    }
                    else
                    {
                        int distance = wanted - previous;
                        std::advance(m_current, distance);
                    }
                }
                else if (wanted < (previous + count) / 2)
                {
                    int distance = wanted - previous;
                    std::advance(m_current, distance);
                }
                else
                {
                    m_current = end();
                    std::advance(m_current, wanted - count);
                }
                m_index = wanted;
            }
        }
    }
public:
    bool m_searching;
    int m_searchIndex;
    float m_searchValue;
};

// VTABLE: GAME 0x00679b30
class RHMessenger
{
public:
    RHMessenger();
    ~RHMessenger();
    virtual void *FUN_00545ed0(unsigned flags);
    bool Serialize(SBFile &file);
    bool SpriteMaskMode() const { return m_flag17; }
    bool ShowInfo() const { return m_flag1c; }
    bool DisplaySuppressed() const { return m_flag1b; }
    bool Flag20() const { return m_flag20; }
    bool SlowFrame() const { return m_flag18; }
    bool CanAdvanceSequence() const { return m_flag1f; }
    bool CanCapture() const { return m_flag22; }
    bool UserLocked() const { return m_flag23; }
    unsigned short Value26() const { return m_value26; }

    // Target 0x00547460 (__FILE__ rhmessenger.cpp). On the loading path it
    // reads the "lock user" byte into a local, and when the read value differs
    // from the current flag at +0x23 dispatches a lock/unlock (0x1c/0x1d)
    // action; on the saving path it writes the flag at +0x23. Ends in a plain
    // `ret 4` (__thiscall(this, SBFile&)). PROVISIONAL progress confirmed by
    // the Mac map (symbols/mac-functions-by-file.tsv:129, rhmessenger.cpp ->
    // SerializeLockUser) plus the +0x23 lock-user flag its body serialises.
    bool SerializeLockUser(SBFile &file);

    void RHUnk005460c0(RHMessage &message);

    // Target 0x00547560 — __thiscall(this), no extra args (ends in a plain
    // `ret`, not `ret N`). PROVISIONAL identity: it clears a run of byte/word
    // flags across [0x14, 0xaa] and resets two embedded containers; it is
    // called from both the loading and saving paths of Serialize. It is a real
    // RHMessenger method (it touches `this` directly), but no Windows-side
    // __FILE__/tag/string binds a name to it. The Mac oracle's RHMessenger
    // method set (symbols/mac-RH.txt:3066-3085) contains RHMessenger::Reset()
    // as a plausible match, but a cross-binary signature match is not accepted
    // as evidence (docs/05-naming.md).
    void Reset();

    void Emit(SBFile &file);
    void Subscribe(RHReceiverInterface *receiver);
    void Unsubscribe(RHReceiverInterface *receiver);
    void FUN_00547280();
    int CheckThrustHI(const SBGeoPoint2D &a, const SBGeoPoint2D &b, const SBGeoPoint2D &c, const SBGeoPoint2D &d,
        unsigned long e, unsigned long f, unsigned long g, unsigned long h);
    int CheckThrustFG(const SBGeoPoint2D &a, const SBGeoPoint2D &b, const SBGeoPoint2D &c, float x, float y);
    int CheckThrustDE(const SBGeoPoint2D &a, const SBGeoVector2D &b, const SBGeoPoint2D &c, const SBGeoPoint2D &d);
    int CheckThrustAB(const SBGeoPoint2D &a, const SBGeoVector2D &b, const SBGeoPoint2D &c, const SBGeoPoint2D &d);
    int CheckThrustC(unsigned long a, unsigned long b, unsigned long c, unsigned long d);
    void DrawMouseTrailPattern(const SBGeoPoint2D &point, unsigned short strength, SBDrawViewport &viewport);
    int EvaluateMouseWay(const SBGeoPoint2D &point, const SBGeoVector2D &direction);
    void DisplayMouseWay(unsigned short value);
    unsigned short GetCurrentAction() const { return m_action; }

private:
    friend class RHEngine;
    std::vector<RHReceiverInterface *> m_receivers;
    bool m_flag14;
    bool m_flag15;
    bool m_flag16;
    bool m_flag17;
    bool m_flag18;
    bool m_flag19;
    bool m_flag1a;
    bool m_flag1b;
    bool m_flag1c;
    bool m_flag1d;
    bool m_flag1e;
    bool m_flag1f;
    bool m_flag20;
    bool m_flag21;
    bool m_flag22;
    bool m_flag23;
    bool m_flag24;
    unsigned short m_value26;
    bool m_flag28;
    unsigned short m_value2a;
    RHMessengerTrailStorage m_trail;
    unsigned short *m_pattern;
    unsigned short *m_mask;
    unsigned short m_patternHeight;
    SBGeoPolyLine2DList m_way;
    SBGeoPoint2D m_position;
    SBGeoPoint2D m_previous;
    SBGeoPoint2D m_savedPosition;
    int m_stationaryCount;
    bool m_flagA0;
    unsigned short m_action;
    unsigned short m_savedAction;
    unsigned short m_valueA6;
    unsigned short m_valueA8;
    bool m_flagAA;
};

// The fields RHMessenger::Serialize (and SerializeLockUser) touch. Offset
// aliases on a byte array do not disturb the layout: reading/writing through
// them emits byte/word accesses at the exact original offsets while VC6 keeps
// the array alignment at 1.
#define m_unk17  (*(char *)((char *)this + 0x17))
#define m_unk1a  (*(char *)((char *)this + 0x1a))
#define m_unk23  (*(char *)((char *)this + 0x23))
#define m_unk28  (*(char *)((char *)this + 0x28))
#define m_unk2a  (*(short *)((char *)this + 0x2a))
#define m_unka2  (*(short *)((char *)this + 0xa2))

// Serialises a type-name tag into the stream; target 0x005e1b70. Defined once
// in RHElementObject_stubs.cpp; declared here so the call resolves.
void RHSerializeName(SBFile &file, const char *name);

#endif
