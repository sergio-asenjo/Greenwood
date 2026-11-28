// RHElementArrow — declarations for RHElementArrow.cpp (decompiled TU).
//
// BINDING (0x004a6e10): RHElementArrow::Serialize(SBFile&). See
// src/RHElementArrow.cpp for the evidence chain.
//
// Member layout is derived from the target instructions of
// RHElementArrow::Serialize (0x004a6e10): the base RHElementProjectile occupies
// [0x00, 0x15c) (vptr + its own fields), and RHElementArrow's own fields start
// at +0x15c. Only the bytes the matched function touches are laid out; every
// other byte is opaque padding. The base is declared here with the size that
// places the first own member at +0x15c; the base's Serialize definition is
// shared with src/RHElementPurse_stubs.cpp (and RHElementWaspNest.h uses the
// same opaque size) and is not redefined here.

#ifndef RHELEMENTARROW_H
#define RHELEMENTARROW_H

#include "SB.h"
#include "RHBow.h"
#include "RHElementProjectile.h"

// VTABLE: GAME 0x00678288
class RHElementArrow : public RHElementProjectile
{
public:
    RHElementArrow();
    RHElementArrow(void *victim, RHBow *bow);
    bool Create(bool flag);
    virtual bool Serialize(SBFile &file);
    virtual char IsFalling();
    void GetOrientations(unsigned char &heading, short &pitch);
    bool HitHuman(class RHElementActorHuman *target);
    virtual void HitShield(void *target);
    virtual bool HitTarget(void *target);
    void *InteractionTarget() const { return *(void *const *)((const char *)this + 0x12c); }
    void FUN_004a6b80(void *target, bool flag);
    void *Refresh(unsigned long surface, float value, const SBGeoBoundingBox2D &box, unsigned long flags);
    virtual int FUN_004b8da0() const;

    void Emit(SBFile &file);
    bool UsesPreviewTrajectory() const { return m_160 != 0; }
    void SetPreviewTrajectory(bool enabled) { m_160 = enabled; }

private:
    RHBow *m_bow; // [0x15c]
    char m_160;   // [0x160]
    char m_161;   // [0x161]
    unsigned char m_162; // [0x162]
    char m_163;   // [0x163]
    short m_164;  // [0x164]
    bool m_166;   // [0x166]
};

// Target 0x005e1b70 (RHSerializeName): serialises a type-name tag into the
// stream. Declared identically in include/RHElementObject.h,
// include/RHElementPurse.h and include/RHElementActorSoldier.h; no TU includes
// more than one of those headers.
void RHSerializeName(SBFile &file, const char *name);

#endif
