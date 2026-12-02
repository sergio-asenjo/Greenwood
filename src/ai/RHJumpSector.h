#ifndef RHJUMPSECTOR_H
#define RHJUMPSECTOR_H

#include "RHFastFindPointerArray.h"
#include "RHSectorCore.h"
#include "RHUnk0051f0f0.h"
#include "SBList.h"

class SBFile;
class SBGeoPoint2D;
class RHElementActor;
class RHUnk0051e1e0;
class RHUnk0051e5e0;
typedef std::list<RHUnk0051e5e0 *> RHJumpSectorNodes;
class RHJumpSectorListRoot : public RHJumpSectorNodes
{
public:
    explicit RHJumpSectorListRoot(const std::allocator<RHUnk0051e5e0 *> &allocator = std::allocator<RHUnk0051e5e0 *>());
};
template<> struct SBListBase<RHUnk0051e5e0 *> { typedef RHJumpSectorListRoot Type; };

// VTABLE: GAME 0x006790c8
class RHUnk0051e5e0 : public RHSector
{
public:
    RHUnk0051e5e0();
    ~RHUnk0051e5e0();
    int Unk0051e700(SBFile &file);
    RHUnk0051e1e0 *FUN_0051e790(RHElementActor *actor, const SBGeoPoint2D &first,
        const SBGeoPoint2D &second, bool mode);
    bool FUN_0051e7b0(unsigned int index, RHElementActor *actor, bool mode);
    void Unk0051e800();
    float FUN_0051e890(RHUnk0051e1e0 *line);
    RHUnk0051e1e0 *FUN_0051e8e0(RHElementActor *actor, const SBGeoPoint2D &first,
        const SBGeoPoint2D &second, bool mode);
    SBArray<RHUnk0051e1e0 *> m_lines;
    SBArray<float> m_distances;
    RHSector *m_98;
    char m_9c[4];
};

class RHUnk0051e1e0 : public RHUnk0051f0f0
{
public:
    void *FUN_0051e200(unsigned flags);
    RHUnk0051e1e0();
    ~RHUnk0051e1e0();
    int Unk0051e230(SBFile &file, const SBList<RHUnk0051e5e0 *> &sectors);
    unsigned short GetLayer() const { return m_layer; }
    RHSector *Owner() const { return reinterpret_cast<RHSector *>(m_1c); }
    void SetOwner(RHSector *owner) { m_1c = reinterpret_cast<unsigned>(owner); }
    RHUnk0051e1e0 *m_other;
    void *m_gate;
    RHUnk0051e5e0 *m_sector;
    unsigned short m_layer;
    char m_2e[2];
    float m_30;
    float m_34;
    char m_38;
    bool m_mode;
    char m_3a[2];
};

#endif
