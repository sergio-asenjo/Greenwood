#ifndef RHSEQUENCEELEMENTGENERIC_H
#define RHSEQUENCEELEMENTGENERIC_H

#include "RHSequenceElementCore.h"
#include "RHGenericMap.h"

class RHUnk00613e90;
class SBGeoPoint2D;

// VTABLE: GAME 0x00679d5c
class RHSequenceElementGeneric : public RHSequenceElement
{
public:
    RHSequenceElementGeneric();
    RHSequenceElementGeneric(unsigned short level, int command, void *actor);
    ~RHSequenceElementGeneric();
    virtual void *FUN_00584d40(unsigned int flags);
    virtual RHSequenceElement *CreateCopy();
    virtual bool Serialize(SBFile &file, bool pointers);
    void Unk00586ed0(int property, int value);
    void Unk00586fd0(int property, float value);
    void Unk00587010(int property, const SBGeoPoint2D &value);
    void Unk00586e00(int property, bool value);
    void Unk00586e90(int property, unsigned short value);
    void Emit(SBFile &file, bool pointers);
    void FUN_00586e50(int key, unsigned char value);
    void FUN_00586f10(int key, unsigned long value);
    void FUN_00587060(int key, const RHUnk00613e90 &value);
    float FUN_00587110(int key);
    RHUnk00613e90 FUN_00587290(int key);
    void EmitProperties(int key, const RHGenericValue &value);

    RHGenericMap m_64;
};

#endif
