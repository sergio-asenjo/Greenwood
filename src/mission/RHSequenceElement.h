// RHSequenceElement — declarations for RHSequenceElement.cpp (decompiled TU).
//
// BINDING (0x005852c0): RHSequenceElement::SerializeStaticStuff(SBFile&). See
// src/RHSequenceElement.cpp for the evidence chain.
//
// SerializeStaticStuff does not receive a this pointer.

#ifndef RHSEQUENCEELEMENT_H
#define RHSEQUENCEELEMENT_H

#include "RHSequenceOrderList.h"

class SBFile;

class RHElement;
class RHOrder;
class RHSequence;

// VTABLE: GAME 0x00679cd8
class RHSequenceElement
{
public:
    RHSequenceElement();
    RHSequenceElement(unsigned short level, int command, void *actor);
    ~RHSequenceElement();
    virtual void *FUN_00584d40(unsigned int flags);
    virtual RHSequenceElement *CreateCopy();
    virtual bool Serialize(SBFile &file, bool pointers);
    virtual void SetState(int state, int value);
    virtual void Stop(int priority);
    virtual void FUN_00585d00();
    virtual void FUN_00585c80();
    virtual void FUN_00585d40();
    virtual void FUN_00585e30();
    virtual void SetActionRecursive(int value);
    virtual float GetSpeedFactor() const;
    void AppendToSequence(RHSequence *sequence);
    void FUN_00585970(RHOrder *order);
    void InsertOrder(RHOrder *order, unsigned short index);
    RHOrder *FollowingOrder()
    {
        if (static_cast<int>(m_orders.size()) > 1)
        {
            m_orders.GoTo(1);
            return *m_orders.m_cursor;
        }
        return 0;
    }
    void SetFlag(bool value) { m_60 = value; }
    int Unk00587160(int argument);
    static bool SerializeStaticStuff(SBFile &file);
    static void Emit(SBFile &file);

    unsigned char m_04;
    char m_05[3];
    int m_08;
    char m_0c;
    char m_0d[3];
    int m_10;
    unsigned short m_14;
    char m_16[2];
    RHSequenceOrderList m_orders;
    char m_30[0x0c];
    int m_3c;
    int m_40;
    int m_44;
    RHElement *m_48;
    RHSequenceElement *m_4c;
    RHSequenceElement *m_50;
    RHSequence *m_54;
    int m_58;
    int m_5c;
    bool m_60;
    char m_61[3];
};

// Serialises a type-name tag into the stream; target 0x005e1b70. Defined once
// in RHElementObject_stubs.cpp; declared here so the call resolves.
void RHSerializeName(SBFile &file, const char *name);

// The 4-byte global accessed by SerializeStaticStuff (original 0x006b74d8).
// The // GLOBAL: marker sits on its definition in RHSequenceElement.cpp.
extern int g_unk0x6b74d8;

#endif
