#ifndef RHSEQUENCEMOVEMENTCONSTRUCTION_H
#define RHSEQUENCEMOVEMENTCONSTRUCTION_H

#include "RHSequenceGenericCalls.h"

#ifndef SBGEO_POINT2D_VIEW
#include "SBGeoPoint2D.h"
#endif

class RHUnk0051f0f0;
class RHSequence;
class RHSequenceElement;
class SBFile;

// VTABLE: GAME 0x00679d88
class RHSequenceElementMovement : public RHUnk00584d60
{
public:
    RHSequenceElementMovement();
    RHSequenceElementMovement(unsigned short level, int command, void *actor);
    RHSequenceElementMovement(unsigned short level, int command, void *actor, int value94, RHUnk0051f0f0 *line, float value8c, int value88);
    RHSequenceElementMovement(unsigned short level, int command, void *actor, int style, void *target, float distance, unsigned long flags);
    RHSequenceElementMovement(unsigned short level, int command, void *actor, int value94, const SBGeoPoint2D &point, void *value78, unsigned short value74, float value8c, int value88);
    RHSequenceElementMovement(unsigned short level, int command, void *actor, void *value78, const SBGeoPoint2D &point, void *value84, float value8c, int value88);
    RHSequenceElementMovement(unsigned short level, int command, void *actor, const SBGeoPoint2D &point, void *value78, unsigned short value90, int value88);
    RHSequenceElementMovement(unsigned short priority, int command, void *element, int animation, const SBGeoPoint2D &destination, void *target, float speed, unsigned long flags);
    RHSequenceElementMovement(unsigned short level, int command, void *actor, int style, int value);
    ~RHSequenceElementMovement();
    virtual void *FUN_00584d40(unsigned int flags);
    virtual RHSequenceElementMovement *FUN_00589810();
    virtual bool Serialize(SBFile &file, bool pointers);
    virtual void FUN_00589c00(int state, int value);
    virtual void FUN_00589c70(int priority);
    virtual void FUN_00588d60();
    virtual void FUN_00588b60();
    virtual void FUN_00588f00();
    virtual void FUN_005890c0();
    virtual void FUN_00588d40(int value);
    // FUNCTION: GAME 0x005882e0
    virtual float FUN_005882e0() const { return m_98; }
    bool FUN_005897e0();
    void Emit(SBFile &file, bool pointers);
    void FUN_00588940();
    void FUN_00588b20();
    void FUN_005892a0(int replacement, int action, float distance, const SBGeoPoint2D &origin);
    void FUN_00589490(int replacement, int action, float distance, const SBGeoPoint2D &origin);
    void FUN_00589ca0();
    void EmitMovement();
    RHSequenceElement *m_64;
    RHSequence *m_68;
    SBGeoPoint2D m_6c;
    unsigned short m_74;
    char m_76[2];
    void *m_78;
    void *m_7c;
    void *m_80;
    void *m_84;
    int m_88;
    float m_8c;
    unsigned short m_90;
    char m_92[2];
    int m_94;
    float m_98;
};

typedef RHSequenceElementMovement RHUnk00588530;

#endif
