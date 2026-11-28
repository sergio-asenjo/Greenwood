#ifndef RHELEMENTNET_H
#define RHELEMENTNET_H

#include "SB.h"
#include "RHEngine.h"
#include "RHElementProjectile.h"
#include "RHFastFindGeometry.h"
#include "RHRepulsivePoint.h"
#include <memory>

struct RHNetListStorage
{
    RHNetListStorage(const std::allocator<void *> &allocator = std::allocator<void *>())
        : m_00(allocator), m_04(BuyHead()), m_08(0), m_10(true)
    {
    }
    ~RHNetListStorage()
    {
        FUN_0044e8b0(RHScriptIter(m_04->next), end());
        operator delete(m_04);
        m_04 = 0;
        m_08 = 0;
    }
    static RHScriptNode *BuyHead()
    {
        RHScriptNode *head = (RHScriptNode *)operator new(sizeof(RHScriptNode));
        head->next = head;
        head->prev = head;
        return head;
    }

    std::allocator<void *> m_00;
    RHScriptNode *m_04;
    int m_08;
    RHScriptNode *m_0c;
    bool m_10;
    int m_14;
    bool m_searching;
    int m_found;
    RHElementActorHuman *m_searchValue;

    RHScriptIter end() { return RHScriptIter(m_04); }
    RHScriptIter FUN_0044e8b0(RHScriptIter first, RHScriptIter last);
    RHScriptIter FUN_00424410(RHScriptIter position, void *const &value);
};

class __declspec(novtable) RHElementNet : public RHElementProjectile
{
public:
    RHElementNet(void *victim);
    ~RHElementNet();
    void *FUN_004b0860(unsigned flags);
    virtual void FUN_004b8230();
    virtual char FUN_004b9f40();
    void ApplyEffect();
    void FUN_004b1270();
    virtual void GetRepulsiveObjects(RHRepulsivePointList &points, RHRepulsiveLineList &lines, RHElementActor *actor);
    void FUN_004b1730();
    bool IsObstructed() const { return m_1c4 != 0; }
    bool FUN_004b19d0();
    bool FUN_004b14a0(void *point, void *pc, int focus) const;
    virtual bool Serialize(SBFile &file);
    virtual bool FUN_004b26a0(const SBGeoPoint2D *first, unsigned short flags, RHElementActorPC *actor);
    void Emit(SBFile &file);

    RHUnk00520ae0 m_15c;
    RHNetListStorage m_19c;
    int m_1c0;
    char m_1c4;
    char m_1c5;
};

#endif
