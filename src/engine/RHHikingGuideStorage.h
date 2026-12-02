#ifndef RHHIKINGGUIDESTORAGE_H
#define RHHIKINGGUIDESTORAGE_H

#include <vector>
#include "Decomp.h"
#include "RHWaypoint.h"
#include "RHPathArray.h"
#include "SBArray.h"

class SBFile;

class RHUnk0051d2c0Storage : public RHPathArray
{
public:
    ~RHUnk0051d2c0Storage() { clear(); }
    RHWaypoint **m_cursor;
    bool m_dirty;
    bool m_searching;
    int m_index;
    RHWaypoint *m_value;
};

class RHUnk0051d2c0 : public RHUnk0051d2c0Storage
{
public:
    RHUnk0051d2c0() { m_dirty = true; }
    // FUNCTION: GAME 0x0051d2c0
    ~RHUnk0051d2c0() { FUN_0051d370(); }
    void FUN_0051d370();
};

// FUNCTION: GAME 0x0051d370
inline void RHUnk0051d2c0::FUN_0051d370()
{
    int count = size();
    for (int index = 0; index < count; ++index)
    {
        RHWaypoint *entry = (*this)[index];
        if (entry)
            delete entry;
    }
    clear();
}

class RHHikingGroupArrayStorage : public SBArray<RHUnk0051d2c0 *>
{
public:
    RHUnk0051d2c0 **const volatile &First() const { return _First; }
};

template<> __forceinline unsigned SBArray<RHUnk0051d2c0 *>::CapacityForInsert(unsigned count) const
{
    typedef std::vector<RHUnk0051d2c0 *> Values;
    unsigned (Values::*length)() const = &Values::size;
    unsigned growth = size();
    return (this->*length)() + (count < growth ? growth : count);
}

class RHHikingGroupArray : public RHHikingGroupArrayStorage
{
public:
    // STUB: GAME 0x0051d170
    ~RHHikingGroupArray()
    {
        typedef std::vector<RHUnk0051d2c0 *> Values;
        unsigned (Values::*size)() const = &Values::size;
        int count = (this->*size)();
        for (int index = 0; index < count; ++index)
            if ((*this)[index])
                delete (*this)[index];
        clear();
    }
    void Destroy()
    {
        int count = size();
        for (int index = 0; index < count; ++index)
        {
            if ((*this)[index])
                delete (*this)[index];
        }
        clear();
        m_changed = true;
    }
};

// VTABLE: GAME 0x006790b8
class RHHikingGuide
{
public:
    RHHikingGuide();
    virtual ~RHHikingGuide();
    int LoadNewPathFromFile(SBFile &file);
    void FUN_0051cd10(SBFile &file);
    bool FUN_0051d020(SBFile &file);
    void BeamDoorWaypointsIntoHouses();
    unsigned short GetHikingPathIndex(RHUnk0051d2c0 *path);
    RHHikingGroupArray m_04;
};

extern RHHikingGuide *g_unk0x6c0b9c;

#endif
