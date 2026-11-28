#ifndef RHELEMENTWASP_H
#define RHELEMENTWASP_H

#include "RHElementProjectile.h"

class RHElementWaspNest;

// VTABLE: GAME 0x00678a0c
class RHElementWasp : public RHElementProjectile
{
public:
    RHElementWasp();
    RHElementWasp(const RHElementWaspNest *nest);
    struct VictimCandidature
    {
        VictimCandidature(unsigned distance, void *actor) : m_00(distance), m_04(actor) {}
        unsigned int m_00;
        void *m_04;
    };
    struct VictimCandidatureOrdering
    {
        bool operator()(const VictimCandidature &first, const VictimCandidature &second) const;
    };
    virtual bool Serialize(SBFile &file);
    void ChangeDirection();
    void ChangeVictim();
    void *ChooseVictim() const;
    virtual bool IsFocusable(const SBGeoPoint2D &, RHElementActorPC *, RHfocus) const { return false; }
    virtual char FUN_004b9f40();
    virtual void Kill(RHElement *element);
    void Emit(SBFile &file);

    RHElementWaspNest *m_15c;
    void *m_160;
    int m_164;
    char m_168;
    char m_169[3];
    RHUnk005df510 m_16c;
};

#endif
