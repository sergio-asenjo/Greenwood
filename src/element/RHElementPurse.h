#ifndef RHELEMENTPURSE_H
#define RHELEMENTPURSE_H

#include "SB.h"
#include "RHElementProjectile.h"
#include <list>

class RHElementCoin;

// VTABLE: GAME 0x00678800
class RHElementPurse : public RHElementProjectile
{
public:
    RHElementPurse(void *victim);
    virtual int FUN_004b8da0() const;
    virtual unsigned V68();
    virtual void FUN_004b8230();
    virtual char FUN_004b9f40();
    unsigned short FUN_004b98a0();
    void AddChild(RHElementCoin *coin);
    void FUN_004b9990();
    virtual bool Serialize(SBFile &file);

    void Emit(SBFile &file);

private:
    std::list<RHElementCoin *> m_coins; // [0x15c]
    short m_unk168; // [0x168]
};

#endif
