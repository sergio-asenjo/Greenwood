#ifndef RHSPRITECORE_H
#define RHSPRITECORE_H
#include "RHSectorActorList.h"

#include "RHPositionInterface.h"
#include "Decomp.h"
#include <list>
#include <string>
#include <vector>
#include "RHScriptListCore.h"
#include "RHSpriteListStorage.h"
#include "RHCivilianProfile.h"
#include "VMStringStorage.h"

struct RHUnk005c9010Iterator;
struct RHUnkSpriteRow;
class RHUnk005069a0;
void FUN_005c9010(RHUnk005c9010Iterator &, int, std::bidirectional_iterator_tag);

// SIZE 0x18
class RHSpriteList : public RHUnk00564020
{
public:
    RHSpriteList(const std::allocator<int> &allocator = std::allocator<int>()) : RHUnk00564020(allocator) {}
    RHSpriteListIterator erase(RHSpriteListIterator);
    RHSpriteListIterator erase(RHSpriteListIterator first, RHSpriteListIterator last);
    RHSpriteListIterator begin();
    __forceinline void FUN_005c8e40(int index) { ((RHSectorActorList *)this)->Unk005c8e40(index); }
    void Find(const int &value, int &found, RHSpriteListNode *sentinel, int size)
    {
        int i;
        current = RHSpriteListIterator(sentinel->next);
        for (i = 0; i < size; ++i, ++current)
        {
            if (*current == value)
                break;
        }
        if (i < size)
        {
            found = i;
            dirty = false;
            index = i;
            return;
        }
        dirty = true;
        found = -1;
    }
    int Value(int wanted)
    {
        FUN_005c8e40(wanted);
        return current.node->value;
    }
    void Clear()
    {
        RHSpriteListNode *last = head;
        RHSpriteListNode *node = last->next;
        while (node != last)
        {
            RHSpriteListNode *removed = node;
            node = node->next;
            erase(RHSpriteListIterator(removed));
        }
        dirty = true;
    }
    RHSpriteListIterator insert(RHSpriteListIterator position, const int &value)
    {
        RHSpriteListNode *next = position.node;
        RHSpriteListNode *previous = next->previous;
        RHSpriteListNode *node = (RHSpriteListNode *)operator new(sizeof(RHSpriteListNode));
        node->next = next ? next : node;
        node->previous = previous ? previous : node;
        next->previous = node;
        node->previous->next = node;
        int *destination = &node->value;
        if (destination)
            *destination = value;
        ++count;
        dirty = true;
        return RHSpriteListIterator(node);
    }
    void Append(const int &value)
    {
        insert(RHSpriteListIterator(head), value);
    }
    void GoTo(int wanted)
    {
        int size = count;
        std::bidirectional_iterator_tag category;
        if (dirty)
        {
            if (wanted <= (size + 1) / 2)
            {
                current = RHSpriteListIterator(head->next);
                FUN_005c9010((RHUnk005c9010Iterator &)current, wanted, category);
            }
            else
            {
                current = RHSpriteListIterator(head);
                FUN_005c9010((RHUnk005c9010Iterator &)current, wanted - size, category);
            }
            dirty = false;
            index = wanted;
        }
        else
        {
            int previous = index;
            if (wanted != previous)
            {
                if (wanted < previous)
                {
                    if (wanted < (previous + 1) / 2)
                    {
                        current = begin();
                        FUN_005c9010((RHUnk005c9010Iterator &)current, wanted, category);
                    }
                    else
                        FUN_005c9010((RHUnk005c9010Iterator &)current, wanted - previous, category);
                }
                else if (wanted < (previous + size) / 2)
                    FUN_005c9010((RHUnk005c9010Iterator &)current, wanted - previous, category);
                else
                {
                    current = RHSpriteListIterator(head);
                    FUN_005c9010((RHUnk005c9010Iterator &)current, wanted - size, category);
                }
                index = wanted;
            }
        }
    }
    void Seek(int wanted)
    {
        int size = count;
        std::bidirectional_iterator_tag category;
        if (dirty)
        {
            if (wanted <= (size + 1) / 2)
            {
                RHSpriteListIterator &position = current;
                position = Begin();
                FUN_005c9010((RHUnk005c9010Iterator &)position, wanted, category);
            }
            else
            {
                current = RHSpriteListIterator(head);
                FUN_005c9010((RHUnk005c9010Iterator &)current, wanted - size, category);
            }
            dirty = false;
            index = wanted;
        }
        else
        {
            int previous = index;
            if (wanted != previous)
            {
                if (wanted < previous)
                {
                    if (wanted < (previous + 1) / 2)
                    {
                        RHSpriteListIterator &position = current;
                        const RHSpriteListIterator first = Begin();
                        position = first;
                        FUN_005c9010((RHUnk005c9010Iterator &)position, wanted, category);
                    }
                    else
                        FUN_005c9010((RHUnk005c9010Iterator &)current, wanted - previous, category);
                }
                else if (wanted < (previous + size) / 2)
                    FUN_005c9010((RHUnk005c9010Iterator &)current, wanted - previous, category);
                else
                {
                    current = RHSpriteListIterator(head);
                    FUN_005c9010((RHUnk005c9010Iterator &)current, wanted - size, category);
                }
                index = wanted;
            }
        }
    }
};

#if !defined(RHSCRIPT_H) && !defined(RHELEMENTACTORANIMAL_H)
class RHUnk005b5e00
{
public:
    void *Unk();
    void *FUN_005b5de0();
    SBGeoPoint2D *Unk005bdd30(short index);
    SBGeoPoint2D *FUN_004e0490(int index, short base);
};
#endif

struct RHSpriteFrameTable
{
    char m_00[4];
    unsigned short *m_04; // +0x04, pointer to WORD entries
    unsigned short Frame(int animation) const
    {
        unsigned short *entries = *(unsigned short *const volatile *)&m_04;
        return entries[animation];
    }
};

#include "RHSpriteLastFrameCalls.h"
#include "RHspriteRenderingInfoCore.h"
#include "RHspriteRenderingInfoCore.h"

class RHOrder;

class RHSpriteText : public std::string
{
public:
    typedef std::basic_string<char, std::char_traits<char>, std::allocator<char> > Base;
    RHSpriteText(const std::allocator<char> &allocator = std::allocator<char>())
        : Base(allocator) {}
    void Assign(const std::string &value)
    {
        typedef std::string &(std::string::*AssignText)(const std::string &, unsigned, unsigned);
        AssignText assign = &std::string::assign;
        (this->*assign)(value, 0, std::string::npos);
    }
};

// VTABLE: GAME 0x00679e3c
// SIZE 0x22c
class RHSprite : public RHPositionInterface
{
public:
    RHSprite(unsigned long owner);
    virtual ~RHSprite();
    bool FUN_005b5ed0(SBFile &file);
    void FUN_005bd8b0();
    unsigned short m_144;
    unsigned short m_146;
    unsigned short m_148;
    unsigned short m_14a;
    int m_14c;
    int m_150;
    std::vector<RHUnkSpriteRow> *m_154;
    std::vector<RHUnkSpriteRow> *m_158;
    std::vector<unsigned short> *m_15c;
    std::vector<unsigned short> *m_160;
    RHSpriteText m_164;
    std::string m_174;
    unsigned short m_184;
    unsigned short m_186;
    unsigned short m_188;
    unsigned short m_18a;
    unsigned short m_18c;
    unsigned short m_18e;
    unsigned short m_190;
    char m_192;
    char m_193;
    char m_194;
    bool m_195;
    bool m_196;
    short m_198;
    unsigned short m_19a;
    unsigned short m_19c;
    unsigned short m_19e;
    SBGeoBoundingBox2D m_1a0;
    unsigned short *m_1b4;
    int m_1b8;
    unsigned short m_1bc;
    unsigned short m_1be;
    bool m_1c0;
    char m_1c1[3];
    int m_1c4;
    RHElement *m_1c8;
    char m_1cc;
    char m_1cd[3];
    void *m_1d0;
    void *m_1d4;
    void *m_1d8;
    int m_1dc;
    RHSpriteList m_1e0;
    bool m_1f8;
    int m_1fc;
    int m_200;
    RHSpriteList m_204;
    char m_21c[12];
    unsigned char m_228;
    bool FUN_005bd3a0(RHSprite &other);
    bool FUN_005bd450();
    void FUN_005b5e20();
    int FUN_0049b2c0();
    void FUN_005b5e60();
    void FUN_005b5ea0(SBFile &, int);
    void Unk005bc920(SBFile &, int);
    void LoadFrameInfo(int kind, const std::string &name, const std::string &profile, bool alternate);
    int PerformAction(RHOrder *, int, int, bool);
    bool IsActionDone(RHOrder *, int);
    int PerformFlight(RHOrder *, int, int, int, bool);
    void LoadPositionInfoFromFile(SBFile &, int);
    int PerformMotion(RHOrder *, RHOrder *, int, int, float, int, bool);
    void FUN_005b7720(int);
    bool FUN_005b7300(int, int);
    bool FUN_005b73f0(unsigned short count);
    bool FUN_005b76e0(unsigned animation, unsigned short direction);
    bool FUN_005b7820(int);
    bool FUN_005b7e40(float, int);
    int FUN_005b7fd0(float, int);
    unsigned short FUN_005b8420();
    unsigned short FUN_005b84b0(int);
    unsigned short FUN_005bb5f0();
    unsigned short FUN_005bd600(int animation);
    unsigned short FUN_005bdbf0(unsigned short, unsigned short);
    unsigned FUN_005bdbc0(unsigned short, unsigned short);
    short FUN_005bdc20(unsigned short, unsigned short);
    unsigned short FUN_005bdc50(unsigned short, unsigned short);
    const SBGeoPoint2D *FUN_005bdc80(unsigned short, unsigned short);
    unsigned short FUN_005bdcd0(unsigned short);
    float FUN_005bdcb0();
    int FUN_005bd940();
    SBGeoBoundingBox2D GetGlobalBoundingBox();
    unsigned short FUN_005bdcf0(unsigned short);
    unsigned short FUN_005bdb40(unsigned short, unsigned short);
    unsigned short FUN_005bdb80(unsigned short, unsigned short);
    RHUnk005069a0 *FUN_005bdf30();
    unsigned short FUN_005bdd50();
    unsigned short FUN_005bdd70();
    const SBGeoPoint2D *FUN_005bdd90();
    unsigned short FUN_005bddb0(unsigned index);
    unsigned short FUN_005bddf0();
    unsigned short FUN_005bde70();
    void ReadyForTakeOff(int animation, const RHUnk00571160Position &destination,
                         const SBGeoVector2D *displacement, const SBGeoBoundingBox2D &bounds, int style);
    unsigned char FUN_005b9b60(const SBGeoBoundingBox2D &, float);
    void FUN_005b9ce0();
    bool FUN_005b9e30(void *, void *, bool);
    bool FUN_005ba130(const SBGeoBoundingBox2D &, float, SBGeoBoundingBox2D &, SBGeoBoundingBox2D &);
    bool FUN_005ba6c0(const SBGeoBoundingBox2D &, float, SBGeoBoundingBox2D &, SBGeoBoundingBox2D &, SBGeoVector2D &);
    bool FUN_005bad10(unsigned long, unsigned short, unsigned short, unsigned short, const void *);
    bool FUN_005bb180(unsigned short, unsigned long, unsigned short, unsigned short, unsigned short, void *);
    void FUN_005bb640(const class SBDrawViewport &, const SBGeoVector2D &);
    void FUN_005bb850(unsigned long, unsigned short, unsigned long, SBGeoVector2D &, unsigned long);
    bool CreateTargetSprite(const struct RHspriteRenderingInfo &info);
    void DrawMaskOverSpriteHidden(class RHMask &, class SBDrawViewport &, const SBGeoPoint2D &);
    void DrawMaskOverSprite(class RHMask &, class SBDrawViewport &, const SBGeoPoint2D &, unsigned short);
    void Emit(SBFile &);
};

void RHSerializeName(SBFile &, const char *);

#endif
