#ifndef RHPATCHCLASS_H
#define RHPATCHCLASS_H

#include <list>
#include "RHMotionAreaList.h"
#include "SBList.h"
#ifndef SBGEO_POINT2D_VIEW
#include "SBGeoPoint2D.h"
#endif
#include "SBResourceManager.h"

class SBFile;
class RHElementActor;
class RHElementFX;
class RHFastFindGrid;
class RHUnk0051aa00;
class RHUnk0057d3f0;
class RHMask;
class RHUnk005a3450;

#define RH_PATCH_LIST_CTOR(Type) \
template<> __forceinline std::list<Type *>::list(const std::allocator<Type *> &alloc) : allocator(alloc) \
{ \
    _Nodeptr (_Myt::*buy)(_Nodeptr, _Nodeptr) = &_Myt::_Buynode; \
    _Head = (this->*buy)(0, 0); \
    _Size = 0; \
} \
template<> __forceinline SBList<Type *>::SBList() : std::list<Type *>(), m_dirty(true) {}
RH_PATCH_LIST_CTOR(RHMask)
RH_PATCH_LIST_CTOR(RHUnk005a3450)
RH_PATCH_LIST_CTOR(RHUnk0057d3f0)
#undef RH_PATCH_LIST_CTOR

class RHPatchActorList
{
public:
    RHPatchActorList();
    ~RHPatchActorList()
    {
        typedef std::list<RHElementActor *> Actors;
        void (Actors::*clear)() = &Actors::clear;
        (list.*clear)();
    }
    std::list<RHElementActor *> list;
    std::list<RHElementActor *>::iterator current;
    char valid;
    char padding11[3];
    int index;
    char searchValid;
    char padding19[3];
    int searchIndex;
    RHElementActor *searchValue;

    int Find(RHElementActor *actor)
    {
        int count = list.size();
        searchValue = actor;
        searchValid = 1;
        void *head = *(void **)((char *)&list + 4);
        void *first = *(void *volatile *)head;
        *(void **)&current = first;
        int wanted = 0;
        for (; wanted < count; ++wanted, current++)
            if (*current == searchValue)
                break;
        if (wanted < count)
        {
            searchIndex = wanted;
            valid = 0;
            index = wanted;
        }
        else
        {
            valid = 1;
            searchIndex = -1;
        }
        return searchIndex;
    }
};

class RHUnk0054f870
{
public:
    bool Unk0054f870(SBFile &file);
};

class RHPatchGateVector : public std::vector<RHUnk0051aa00 *>
{
public:
    RHPatchGateVector(const std::allocator<RHUnk0051aa00 *> &allocator);
};

class RHPatchGateArray
{
public:
    RHPatchGateArray(const std::allocator<RHUnk0051aa00 *> &allocator)
        : m_values(allocator), m_changed(true) {}
    ~RHPatchGateArray() { m_values.erase(m_values.begin(), m_values.end()); }

    RHPatchGateVector m_values;
    RHUnk0051aa00 **m_search;
    bool m_changed;
    bool m_searching;
    int m_index;
    RHUnk0051aa00 *m_value;
};

class RHPatch
{
public:
    RHPatch();
    ~RHPatch();
    int FUN_0054eea0(SBFile &file, RHFastFindGrid *grid);
    bool Serialize(SBFile &file) { return ((RHUnk0054f870 *)this)->Unk0054f870(file); }
    void Enter(RHElementActor *actor);
    void Leave(RHElementActor *actor);
    void FUN_0054fc40(bool open);
    void FUN_0054fe10();
    void FUN_0054fe50(bool open, bool mode);
    void FUN_00550070(bool mode);
    void FUN_00550150();
    void FUN_00550220();
    void Emit(SBFile &file, RHElementActor *actor);

    char m_0;
    char m_1;
    char m_2;
    char m_3;
    char m_4;
    char m_5;
    char m_6;
    char m_7;
    char m_8;
    char m_9;
    char m_a;
    char m_b;
    char m_c;
    char m_d;
    char paddinge[2];
    unsigned long m_10;
    unsigned short m_14;
    unsigned short m_16;
    RHElementFX *m_18;
    SBList<RHMask *> m_1c;
    SBList<RHMask *> m_40;
    SBList<RHUnk005a3450 *> m_64;
    SBList<RHUnk005a3450 *> m_88;
    SBList<RHUnk0057d3f0 *> m_ac;
    SBList<RHUnk0057d3f0 *> m_d0;
    RHMotionAreaList<void *> m_f4;
    RHMotionAreaList<void *> m_118;
    unsigned short m_13c;
    unsigned short m_13e;
    SBGeoPoint2D m_140;
    RHUnk0057d3f0 *m_148;
    RHUnk0057d3f0 *m_14c;
    RHUnk0057d3f0 *m_150;
    RHUnk0057d3f0 *m_154;
    RHPatchGateArray m_158;
    RHPatchActorList m_178;
    char m_19c;
};

#endif
