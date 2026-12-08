#ifndef RHELEMENTPROJECTILE_H
#define RHELEMENTPROJECTILE_H
#include "RHSectorActorList.h"

#include "SB.h"
#include "RHEngine.h"
#include "RHUnk00613e90.h"
#include <iterator>

#include "RHElementObject.h"

#include "RHUnk005df510.h"
#include "RHScriptListCore.h"
#include "RHSeqList.h"
#include "RHMalignityPosition.h"

class RHProjectileSerializedStep
{
public:
    RHProjectileSerializedStep()
    {
    }
    RHUnk005df510 m_00;
    short m_0c;
    char m_0e;
    char m_0f;
    int m_10;
};

#include "RHTitbitsCore.h"

struct RHProjectileList
{
    explicit RHProjectileList(const unsigned char &allocator)
    {
        *(unsigned char *)&m_00 = allocator;
        RHScriptNode *head = static_cast<RHScriptNode *>(operator new(sizeof(RHScriptNode)));
        head->next = head;
        head->prev = head;
        m_head = head;
        m_count = 0;
        m_valid = true;
    }

    ~RHProjectileList()
    {
        RHScriptNode *end = m_head;
        for (RHScriptNode *node = end->next; node != end;)
        {
            RHScriptNode *removed = node;
            node = node->next;
            reinterpret_cast<RHUnk0046eb30 *>(this)->erase(RHScriptIter(removed));
        }
        operator delete(m_head);
        m_head = 0;
        m_count = 0;
    }

    int m_00;
    RHScriptNode *m_head;
    int m_count;
    RHScriptIter m_cursor;
    char m_valid;
    char m_11[3];
    int m_index;

    void ClearNodes();
    void DeleteSteps();
    void Append(RHProjectileSerializedStep *value);

    RHScriptIter begin() { return ((RHUnk0046eb30 *)this)->begin(); }
    void Advance(int distance)
    {
        std::bidirectional_iterator_tag category;
        FUN_005c9010((RHUnk005c9010Iterator &)m_cursor, distance, category);
    }
    void *&Get(int wanted)
    {
        int size = m_count;
        if (m_valid)
        {
            if (wanted <= (size + 1) / 2)
            {
                m_cursor = ((RHUnk0046eb30 *)this)->FUN_0046eb80();
                Advance(wanted);
            }
            else
            {
                m_cursor = RHScriptIter(m_head);
                Advance(wanted - size);
            }
            m_valid = 0;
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
                        m_cursor = ((RHUnk0046eb30 *)this)->FUN_0046eb80();
                        Advance(wanted);
                    }
                    else
                        Advance(wanted - previous);
                }
                else if (wanted < (size + previous) / 2)
                    Advance(wanted - previous);
                else
                {
                    m_cursor = RHScriptIter(m_head);
                    Advance(wanted - size);
                }
                m_index = wanted;
            }
        }
        return m_cursor.node->data;
    }
    void Resize(int wanted)
    {
        void **value = new void *;
        if (wanted <= m_count)
        {
            int amount = m_count - wanted;
            while (amount > 0)
            {
                ((RHUnk0046eb30 *)this)->erase(RHScriptIter(m_head->prev));
                --amount;
            }
        }
        else
        {
            int amount = wanted - m_count;
            while (amount > 0)
            {
                RHScriptNode *position = m_head;
                RHScriptNode *node = ((RHUnk0046eb30 *)this)->Unk0059f720(position, position->prev);
                position->prev = node;
                node->prev->next = node;
                RHSeqList::CopyData((RHSequenceElement **)&node->data, (RHSequenceElement *const *)value);
                ++m_count;
                --amount;
            }
        }
        delete value;
        m_valid = 1;
    }
};

#include "RHPathGeometryCalls.h"

extern RHEngine *g_pEngine;
void RHSerializeName(SBFile &file, const char *name);

struct RHProjectileVector;

class SBGeoBoundingBox2D;

// VTABLE: GAME 0x00678758
class RHElementProjectile : public RHElementObject
{
public:
    RHElementProjectile(int action, void *victim);
    virtual ~RHElementProjectile();
    void *FUN_004b40f0(unsigned flags);
    virtual char FUN_004b9f40();
    virtual unsigned V68() { return 0; }
    virtual bool Serialize(SBFile &file);
    void *Refresh(unsigned long surface, float value, const SBGeoBoundingBox2D &box, unsigned long flags);
    void Emit(SBFile &file);
    void *FUN_004b7b30();
    void *FUN_004b8000() const;
    void CopyTrajectory(RHElementProjectile *other);
    void AddTrajectoryFallIntoHole(RHUnk0057ee40 *material);
    int DetermineMaterial(RHUnk0057ee40 *&sector, RHUnk005a3450 *obstacle, const SBGeoPoint2D &point);
    int DetermineWaterHole(RHUnk0057ee40 *&sector, RHUnk005a3450 *obstacle, const SBGeoPoint2D &point);
    void ComputeTrajectoryJump(const RHProjectileVector &from, const RHProjectileVector &to);
    RHProjectileVector ComputeInitialThrowVelocity(const RHProjectileVector &direction, float distance, float gravity,
                                                   unsigned short frames, const void *actor);
    unsigned ComputeNumberOfFramesLeft() const;
    RHElementActorHuman *GetHitShieldHolder();
    bool WillHit(RHElement *target);
    virtual bool IsFocusable(const SBGeoPoint2D &point, RHElementActorPC *pc, RHfocus focus) const;
    virtual int FUN_004b8da0() const;
    virtual bool HitHuman(RHElementActorHuman *actor);
    virtual bool HitTarget(void *target);
    virtual void FUN_004b8230();
    virtual void HitShield(void *actor);
    virtual void ComputeTrajectory(const RHUnk00613e90 &from, const RHUnk00613e90 &velocity);
    virtual char IsFalling();
    void PlayImpactSound(const void *position, bool special) const;

    RHUnk005df510 m_100; // [0x100]
    RHUnk005df510 m_10c; // [0x10c]
    union
    {
        struct
        {
            char m_118[8];
            void *m_120;
            char m_124[4];
        };
        RHMalignityPosition impactPosition;
    };
    short m_128; // [0x128]
    char m_12a[2];
    void *m_12c; // [0x12c]
    short m_130; // [0x130]
    char m_132; // [0x132]
    char m_133; // [0x133]
    char m_134;
    char m_135; // [0x135]
    char m_136[2];
    RHProjectileList m_138; // [0x138,0x150)
    char m_150[12];
};

#endif
