#include "SBNullstr.h"
#include "RHConsole.h"
#include <string.h>
#include <ctype.h>
#include <new>
#include <stdio.h>
#include <math.h>
#include <windows.h>
#include <iterator>
#include "RHElementActorPC.h"
#include "SBGeoPoint2D.h"
#include "RHUnk0060f8a0.h"
#include <stddef.h>
#include <stdlib.h>
#include "RHFrameDictionary.h"
#include "RHMenuScreenView.h"
#include "ToolboxColor.h"
#include "RHElementCore.h"
#include "RHElementActor.h"
#include "RHEngine.h"
#include "RHFrameHolder.h"
#include "RHConsoleBlockMap.h"
#include "RHElementActorNPC.h"
#include "SBHardware.h"

struct RHConsoleHelpCommand
{
    unsigned count;
    char **words;
    char *description;
    void (RHConsole::*callback)(unsigned, char **);
};

typedef int RHConsole_size_assert[(sizeof(RHConsole) == 0x688) ? 1 : -1];
DECOMP_SIZE_ASSERT(std::string, 0x10)
DECOMP_SIZE_ASSERT(RHUnk0060f8a0, 0x28)
DECOMP_STATIC_ASSERT(offsetof(RHUnk0060f8a0, m_04) == 0x04)
DECOMP_STATIC_ASSERT(offsetof(RHUnk0060f8a0, m_14) == 0x14)
DECOMP_STATIC_ASSERT(offsetof(RHUnk0060f8a0, m_18) == 0x18)
DECOMP_STATIC_ASSERT(offsetof(RHUnk0060f8a0, m_1a) == 0x1a)
DECOMP_STATIC_ASSERT(offsetof(RHUnk0060f8a0, m_20) == 0x20)
DECOMP_STATIC_ASSERT(offsetof(RHUnk0060f8a0, m_24) == 0x24)
DECOMP_STATIC_ASSERT(offsetof(RHConsole, m_position) == 0x88)
DECOMP_STATIC_ASSERT(offsetof(RHConsole, m_history) == 0x8b)
DECOMP_STATIC_ASSERT(offsetof(RHConsole, m_historyIndex) == 0x5b4)
DECOMP_SIZE_ASSERT(RHConsoleHelpArray, 0x20)
DECOMP_SIZE_ASSERT(RHConsoleHelpCommand, 0x10)
DECOMP_STATIC_ASSERT(offsetof(RHConsoleHelpArray, dirty) == 0x14)
DECOMP_STATIC_ASSERT(offsetof(RHConsole, m_5b8) == 0x5b8)
DECOMP_STATIC_ASSERT(offsetof(RHConsole, m_5d8) == 0x5d8)
DECOMP_SIZE_ASSERT(SBList<RHElementActorPC *>, 0x24)
DECOMP_STATIC_ASSERT(offsetof(SBList<RHElementActorPC *>, m_dirty) == 0x10)
DECOMP_STATIC_ASSERT(offsetof(SBList<RHElementActorPC *>, m_current) == 0x0c)
DECOMP_STATIC_ASSERT(offsetof(SBList<RHElementActorPC *>, m_index) == 0x14)
DECOMP_STATIC_ASSERT(offsetof(RHConsole, m_completion) == 0x5f8)
DECOMP_STATIC_ASSERT(offsetof(RHConsole, m_completionDirty) == 0x67c)
DECOMP_STATIC_ASSERT(offsetof(RHConsole, m_completionIndex) == 0x680)
DECOMP_STATIC_ASSERT(offsetof(RHConsole, m_close) == 0x684)
DECOMP_STATIC_ASSERT(offsetof(RHEngine, m_4a52) == 0x4a52)
DECOMP_STATIC_ASSERT(offsetof(RHEngine, m_4b2c) == 0x4b2c)
DECOMP_STATIC_ASSERT(offsetof(RHEngine, m_4be4) == 0x4be4)
DECOMP_STATIC_ASSERT(offsetof(RHEngine, m_frameHolder) == 0x42f0)
DECOMP_STATIC_ASSERT(offsetof(RHEngine, m_shadowColor) == 0x4aa6)
DECOMP_SIZE_ASSERT(RHUnk005069a0, 0x14)
DECOMP_STATIC_ASSERT(offsetof(RHUnk005069a0, m_00) == 0)
DECOMP_STATIC_ASSERT(offsetof(RHUnk005069a0, m_04) == 4)
DECOMP_STATIC_ASSERT(offsetof(RHUnk005069a0, m_0c) == 0x0c)
DECOMP_STATIC_ASSERT(offsetof(RHElement, m_04) == 4)
DECOMP_STATIC_ASSERT(offsetof(RHElement, m_50) == 0x50)

class RHMessenger;
#include "RHCampaignValueCalls.h"
extern RHEngine *g_pEngine;
extern RHUnk00452030 *g_unk0x6c07fc;
RHMessenger *RHUnk00546050();

#include "RHCampaignCore.h"

#include "RHElementActorSoldierCore.h"
#include "RHSequenceManager.h"

class RHScriptBatchCalls
{
public:
    void Unk004e3220(int);
    void Unk004520e0(int, int);
};

#include "RHSequenceGenericCalls.h"

#include "RHSequenceTimedCalls.h"

DECOMP_SIZE_ASSERT(RHUnk005861c0, 0x7c)

#include "RHScriptCore.h"
#include "RHGame.h"

struct RHConsoleProfile
{
    char m_00[0x14];
    std::string m_name;
    char m_24[0x11];
    char m_35;
};

#include "RHSectorActorList.h"

typedef RHScriptNode RHConsoleListNode;

struct RHUnk005c9010Iterator;
void FUN_005c9010(RHUnk005c9010Iterator &, int, std::bidirectional_iterator_tag);

struct RHConsoleListIterator : std::iterator<std::bidirectional_iterator_tag, RHElementActorPC *>
{
    RHConsoleListNode *node;
    RHConsoleListIterator(RHConsoleListNode *value = 0) : node(value) {}
    RHConsoleListIterator &operator=(const RHConsoleListIterator &other)
    {
        node = other.node;
        return *this;
    }
    RHConsoleListIterator &operator=(const RHScriptIter &other)
    {
        node = other.node;
        return *this;
    }
    RHConsoleListIterator &assign(RHConsoleListNode *value)
    {
        *(RHConsoleListNode *volatile *)&node = value;
        return *this;
    }
    RHConsoleListIterator &operator++() { node = node->next; return *this; }
    RHConsoleListIterator &operator--() { node = node->prev; return *this; }
    RHElementActorPC *&operator*() { return node->pc; }
};

struct RHConsolePCList
{
    unsigned m_allocator;
    RHConsoleListNode *m_head;
    unsigned m_count;
    RHConsoleListIterator m_cursor;
    char m_dirty;
    char m_11[3];
    int m_index;
    RHElementActorPC *get(int index)
    {
        ((RHSectorActorList *)this)->Unk005c8e40(index);
        return *m_cursor;
    }
    RHConsoleListIterator begin()
    {
        RHConsoleListNode *sentinel = m_head;
        RHConsoleListNode *first = *(RHConsoleListNode *volatile *)&sentinel->next;
        return RHConsoleListIterator(first);
    }
    RHConsoleListIterator end()
    {
        RHConsoleListNode *sentinel = *(RHConsoleListNode *volatile *)&m_head;
        return RHConsoleListIterator(sentinel);
    }
    RHElementActorPC *getInline(int wanted)
    {
        int size = m_count;
        if (m_dirty)
        {
            if (wanted <= (size + 1) / 2)
            {
                m_cursor = begin();
                std::bidirectional_iterator_tag category;
                FUN_005c9010((RHUnk005c9010Iterator &)m_cursor, wanted, category);
            }
            else
            {
                m_cursor = end();
                std::bidirectional_iterator_tag category;
                FUN_005c9010((RHUnk005c9010Iterator &)m_cursor, wanted - size, category);
            }
            m_dirty = 0;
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
                        std::bidirectional_iterator_tag category;
                        FUN_005c9010((RHUnk005c9010Iterator &)m_cursor.assign(
                            *(RHConsoleListNode *volatile *)&m_head->next), wanted, category);
                    }
                    else
                    {
                        int distance = wanted - previous;
                        std::bidirectional_iterator_tag category;
                        FUN_005c9010((RHUnk005c9010Iterator &)m_cursor, distance, category);
                    }
                }
                else if (wanted < (size + previous) / 2)
                    std::advance(m_cursor, wanted - previous);
                else
                {
                    m_cursor = end();
                    std::advance(m_cursor, wanted - size);
                }
                m_index = wanted;
            }
        }
        return *m_cursor;
    }
    RHElementActorPC *getFirst()
    {
        int size = m_count;
        if (m_dirty)
        {
            if (0 <= (size + 1) / 2)
            {
                RHConsoleListNode *head = m_head;
                std::bidirectional_iterator_tag category;
                FUN_005c9010((RHUnk005c9010Iterator &)(m_cursor = RHConsoleListIterator(head->next)), 0, category);
            }
            else
            {
                m_cursor = end();
                std::bidirectional_iterator_tag category;
                FUN_005c9010((RHUnk005c9010Iterator &)m_cursor, -size, category);
            }
            m_dirty = 0;
            m_index = 0;
        }
        else
        {
            int previous = m_index;
            if (previous != 0)
            {
                if (0 < previous)
                {
                    if (0 < (previous + 1) / 2)
                    {
                        RHConsoleListIterator &cursor = m_cursor;
                        cursor = ((RHUnk0046eb30 *)this)->FUN_0046eb80();
                        std::bidirectional_iterator_tag category;
                        FUN_005c9010((RHUnk005c9010Iterator &)m_cursor, 0, category);
                    }
                    else
                    {
                        std::bidirectional_iterator_tag category;
                        FUN_005c9010((RHUnk005c9010Iterator &)m_cursor, -previous, category);
                    }
                }
                else if (0 < (previous + size) / 2)
                {
                    std::bidirectional_iterator_tag category;
                    FUN_005c9010((RHUnk005c9010Iterator &)m_cursor, -previous, category);
                }
                else
                {
                    m_cursor = end();
                    std::bidirectional_iterator_tag category;
                    FUN_005c9010((RHUnk005c9010Iterator &)m_cursor, -size, category);
                }
                m_index = 0;
            }
        }
        return *m_cursor;
    }
};

class RHUnk6c1040;
extern RHUnk6c1040 *g_unk0x6c1040;

class RHUnk00450b60
{
public:
    void Unk(int, int);
};

class RHGameActorView
{
public:
    bool FUN_004936e0();
};

class RHUnk0048a970;
extern RHUnk0048a970 *g_unk0x6c0b3c;
RHElementActorPC *FUN_005e19e0(char *);

class RHActorPCTemplateCalls
{
public:
    void FUN_00493660(int);
};

#include "RHEngineReinforcementCalls.h"

template<class T>
T &RHConsoleField(void *object, unsigned offset)
{
    return *(T *)((char *)object + offset);
}

class RHConsoleActor
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(int);
    virtual void v16(); virtual void v17(int); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51();
    virtual void v52(); virtual void v53(int, bool, bool); virtual void v54();
    virtual void v55(int, bool, bool);
    virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63();
    virtual void v64(); virtual void v65(); virtual void v66(); virtual void v67();
    virtual void v68(); virtual void v69(); virtual void v70(); virtual void v71();
    virtual void v72(); virtual void v73(); virtual void v74(); virtual void v75();
    virtual int v76();
};


struct RHConsoleActorArray
{
    unsigned m_00;
    RHConsoleActor **m_first;
    RHConsoleActor **m_last;
    unsigned size() const { return m_first == 0 ? 0 : m_last - m_first; }
};

struct RHConsoleActorSearch : RHConsoleActorArray
{
    unsigned m_0c;
    RHConsoleActor **m_cursor;
    char m_14;
    char m_15;
    short m_16;
    int m_index;
    RHConsoleActor *m_value;

    int find(RHConsoleActor *value)
    {
        m_14 = 0;
        m_value = value;
        int count = size();
        m_cursor = m_first;
        m_15 = 1;
        int index = 0;
        for (; index < count; ++index, ++m_cursor)
            if (*m_cursor == value)
                break;
        return m_index = index < count ? index : -1;
    }
};

struct RHConsoleActorActive
{
    char m_00[0x12];
    bool m_active;
    char m_13[0x49c - 0x13];
    int *m_vbtable;
};

inline RHConsoleActor *RHConsoleHumanBase(RHConsoleActor *actor)
{
    return (RHConsoleActor *)((char *)actor + 0x49c + RHConsoleField<int>(RHConsoleField<void *>(actor, 0x49c), 4));
}

struct RHConsoleHumanFlags
{
    char m_00[0x174];
    char m_flags;
    void clear(unsigned char mask) { m_flags &= ~mask; }
};

extern double g_unk0x00677670;
extern float g_unk0x00677684;
extern float g_unk0x00677680;


// GLOBAL: GAME 0x006c080c
RHConsoleActor *g_consoleHonolulu;

// GLOBAL: GAME 0x006c0714
char g_consoleInvisible;
// GLOBAL: GAME 0x006c077c
char g_consoleAttributes;
// GLOBAL: GAME 0x006c07dc
char g_consoleBabylon;
// GLOBAL: GAME 0x006c07dd
char g_consoleFrozen;
// GLOBAL: GAME 0x006c0808
RHConsole *g_unk0x6c0808;

// FUNCTION: GAME 0x0045bbe0
RHConsole *RHConsole::GetInstance()
{
    if (!g_unk0x6c0808)
        g_unk0x6c0808 = new RHConsole;
    return g_unk0x6c0808;
}

// FUNCTION: GAME 0x0045bc50
void RHConsole::FUN_0045bc50(char *destination, const char *source)
{
    for (int index = strlen(source); index >= 0; --index)
        destination[index] = source[index];
}

// FUNCTION: GAME 0x0045bc80
bool RHConsole::HandleCharacter(unsigned short character)
{
    if (character >= 0x20 && (character <= 0x80 || character >= 0x100))
    {
        if (character > 0x100)
        {
            switch (character)
            {
            case 0x101:
                if (m_historyIndex > 0)
                    --m_historyIndex;
                else
                    m_historyIndex = 9;
                strcpy(m_04, m_history[m_historyIndex]);
                m_position = strlen(m_04);
                m_completionDirty = true;
                break;
            case 0x102:
                if (m_historyIndex < 9)
                    ++m_historyIndex;
                else
                    m_historyIndex = 0;
                strcpy(m_04, m_history[m_historyIndex]);
                m_position = strlen(m_04);
                m_completionDirty = true;
                break;
            case 0x103:
                if (m_position > 0)
                    --m_position;
                break;
            case 0x104:
                if (m_04[m_position])
                    ++m_position;
                break;
            case 0x105:
                if (m_04[m_position])
                {
                    strcpy(m_04 + m_position, m_04 + m_position + 1);
                    m_completionDirty = true;
                }
                break;
            }
        }
        else
        {
            FUN_0045bc50(m_04 + m_position + 1, m_04 + m_position);
            m_04[m_position] = toupper(character);
            ++m_position;
            m_completionDirty = true;
        }
    }
    else
    {
        switch (character)
        {
        case 8:
            if (m_position > 0)
            {
                --m_position;
                strcpy(m_04 + m_position, m_04 + m_position + 1);
            }
            m_completionDirty = true;
            break;
        case 9:
            if (m_completionDirty)
            {
                m_completionIndex = 0;
                m_completionDirty = false;
                strcpy(m_completion, m_04);
            }
            CheckForCompletion(m_04, m_completion, m_position);
            break;
        case 13:
            m_completionDirty = true;
            if (strcmp(m_04, "") == 0)
            {
                m_engine->m_draw->FUN_005ef380(0);
                return false;
            }
            strcpy(m_history[m_historyIndex], m_04);
            if (++m_historyIndex == 10)
                m_historyIndex = 0;
            ExecuteCommand();
            if (m_engine->m_4a52 == 1 || m_engine->m_4a53 == 1 ||
                m_engine->m_4a54 == 1 || m_close == 1)
            {
                m_close = 0;
                m_engine->m_draw->FUN_005ef380(0);
                return false;
            }
            break;
        default:
            return true;
        }
    }
    FUN_005ed740(m_engine->m_draw, m_position, m_04);
    return true;
}

// FUNCTION: GAME 0x0045c360
char **RHConsole::FUN_0045c360(signed char *line, unsigned &count)
{
    unsigned spaces = 0;
    if (*line)
    {
        signed char *cursor = line;
        do
        {
            if (*cursor == ' ')
            {
                ++spaces;
                *cursor = 0;
            }
            else
                *cursor = toupper(*cursor);
            ++cursor;
        } while (*cursor);
    }
    unsigned remaining = spaces + 1;
    count = remaining;
    char **arguments = (char **)operator new(remaining * sizeof(char *));
    arguments[0] = (char *)line;
    unsigned index = 0;
    if (--remaining)
    {
        char **output = arguments + 1;
        do
        {
            if (!line[index])
            {
                *output++ = (char *)line + index + 1;
                --remaining;
            }
            ++index;
        } while (remaining);
    }
    return arguments;
}

// FUNCTION: GAME 0x0045cc20
void RHConsole::FUN_0045cc20(unsigned, char **)
{
    g_consoleInvisible ^= 1;
    if (g_consoleInvisible)
    {
        // STRING: GAME 0x006acff8
        FUN_005ede40(m_engine->m_draw, "Invisibility On.");
    }
    else
    {
        // STRING: GAME 0x006acfe4
        FUN_005ede40(m_engine->m_draw, "Invisibility Off.");
    }
}

// FUNCTION: GAME 0x0045cc60
void RHConsole::FUN_0045cc60(unsigned, char **)
{
    m_engine->m_4b32 = !m_engine->m_4b32;
    if (m_engine->m_4b32)
    {
        // STRING: GAME 0x006ad028
        FUN_005ede40(m_engine->m_draw, "Elevation display enabled.");
    }
    else
    {
        // STRING: GAME 0x006ad00c
        FUN_005ede40(m_engine->m_draw, "Elevation display disabled.");
    }
}

#include "RHCampaignPointerArray.h"
#include "RHCampaignProfiles.h"
DECOMP_SIZE_ASSERT(RHProfileManager, 0x70)
DECOMP_STATIC_ASSERT(offsetof(RHProfileManager, m_characters) == 0x10)

class RHUnk00597a70;
void FUN_0059fb00(RHUnk00597a70 **destination, RHUnk00597a70 *const &value);

// STUB: GAME 0x0045b400
RHConsole::~RHConsole()
{
    unsigned count = m_5b8.size();
    for (unsigned i = 0; i < count; ++i)
    {
        RHConsoleHelpCommand *command = m_5b8[i];
        delete[] command->description;
        for (unsigned j = 0; j < command->count; ++j)
            delete[] command->words[j];
        delete[] command->words;
        delete command;
    }
    m_5b8.clear();
    m_5b8.dirty = true;
    count = m_5d8.size();
    for (unsigned k = 0; k < count; ++k)
    {
        RHConsoleHelpCommand *command = m_5d8[k];
        delete[] command->description;
        for (unsigned j = 0; j < command->count; ++j)
            delete[] command->words[j];
        delete[] command->words;
        delete command;
    }
    m_5d8.clear();
    m_5d8.dirty = true;
    g_unk0x6c0808 = 0;
}

inline void RHConsoleHelpArray::insert(RHConsoleHelpCommand *const &value)
{
    RHScriptFXArray *array = (RHScriptFXArray *)this;
    RHConsoleHelpCommand **position = _Last;
    if ((unsigned)(_End - _Last) < 1)
    {
        unsigned growth = size() > 1 ? size() : 1;
        int capacity = size() + growth;
        RHConsoleHelpCommand **storage = std::_Allocate(capacity, (RHConsoleHelpCommand **)0);
        RHConsoleHelpCommand **destination = storage;
        for (RHConsoleHelpCommand **source = _First; source != position; ++source, ++destination)
            FUN_0059fb00((RHUnk00597a70 **)destination, *(RHUnk00597a70 *const *)source);
        array->Unk004fe450((void **)destination, 1, reinterpret_cast<void *const &>(value));
        ++destination;
        array->Unk004fe420((void **)position, (void **)_Last, (void **)destination);
        array->Unk005008e0((void **)_First, (void **)_Last);
        allocator.deallocate(_First, this->capacity());
        _End = storage + capacity;
        _Last = storage + size() + 1;
        _First = storage;
    }
    else if ((unsigned)(_Last - position) < 1)
    {
        array->Unk004fe420((void **)position, (void **)_Last, (void **)(position + 1));
        array->Unk004fe450((void **)_Last, 1 - (_Last - position), reinterpret_cast<void *const &>(value));
        RHConsoleHelpCommand **fillEnd = _Last;
        for (RHConsoleHelpCommand **destination = position; destination != fillEnd; ++destination)
            *destination = value;
        ++_Last;
    }
    else
    {
        array->Unk004fe420((void **)(_Last - 1), (void **)_Last, (void **)_Last);
        RHConsoleHelpCommand **source = _Last - 1;
        RHConsoleHelpCommand **destination = _Last;
        while (position != source)
            *--destination = *--source;
        for (destination = position; destination != position + 1; ++destination)
            *destination = value;
        ++_Last;
    }
    dirty = true;
}

// FUNCTION: GAME 0x0045b620
void RHConsole::FUN_0045b620(const char *text, void (RHConsole::*callback)(unsigned, char **), const char *description)
{
    RHConsoleHelpCommand *command = new RHConsoleHelpCommand;
    char *line = new char[strlen(text) + 1];
    strcpy(line, text);
    unsigned count;
    char **words = FUN_0045c360((signed char *)line, count);
    command->count = count;
    command->words = new char *[count];
    for (unsigned index = 0; index < count; ++index)
    {
        command->words[index] = new char[strlen(words[index]) + 1];
        strcpy(command->words[index], words[index]);
    }
    command->callback = callback;
    command->description = new char[strlen(description) + 1];
    strcpy(command->description, description);
    m_5b8.insert(command);
    delete[] line;
}

// FUNCTION: GAME 0x0045b900
void RHConsole::FUN_0045b900(const char *text, void (RHConsole::*callback)(unsigned, char **), const char *description)
{
    RHConsoleHelpCommand *command = new RHConsoleHelpCommand;
    char *line = new char[strlen(text) + 1];
    strcpy(line, text);
    unsigned count;
    char **words = FUN_0045c360((signed char *)line, count);
    command->count = count;
    command->words = new char *[count];
    for (unsigned index = 0; index < count; ++index)
    {
        command->words[index] = new char[strlen(words[index]) + 1];
        strcpy(command->words[index], words[index]);
    }
    command->callback = callback;
    command->description = new char[strlen(description) + 1];
    strcpy(command->description, description);
    m_5d8.insert(command);
    delete[] line;
}

// FUNCTION: GAME 0x0045bff0
void RHConsole::FUN_0045bff0()
{
    RHConsoleHelpArray *commands = FUN_00460600();
    typedef bool (__cdecl *Message)(SBDrawManager *, const char *);
    Message output = (Message)&FUN_005ede40;
    // STRING: GAME 0x006ac910
    output(m_engine->m_draw, "Robin Hood Console Help File.");
    // STRING: GAME 0x006ac8ec
    output(m_engine->m_draw, "Available command in this release:");
    unsigned count = commands->size();
    for (unsigned index = 0; index < count; ++index)
    {
        RHConsoleHelpCommand *command = (*commands)[index];
        char text[256];
        int length = 0;
        unsigned words = command->count;
        for (unsigned word = 0; word < words; ++word)
        {
            strcpy(text + length, command->words[word]);
            length += strlen(command->words[word]);
            // STRING: GAME 0x006ac8e8
            strcpy(text + length, " ");
            ++length;
        }
        if (length + strlen(command->description) < 256)
            strcpy(text + length, command->description);
        else
            strncpy(text + length, command->description, 255 - length);
        output(m_engine->m_draw, text);
    }
    output(m_engine->m_draw, "");
}

#include "MD5.h"
#include "RHGameInputTranslator.h"

namespace Toolbox
{
    MD5 *MD5_string(MD5 *result, unsigned char *name);
}

// FUNCTION: GAME 0x0045c1a0
bool RHConsole::ExecuteCommand()
{
    RHConsoleHelpArray *commands = FUN_00460600();
    signed char *line = (signed char *)m_04;
    unsigned argumentCount;
    char **arguments = FUN_0045c360(line, argumentCount);
    if (m_5b6)
    {
        MD5 temporary(MD5::UninitializedStorage);
        MD5 digest = *Toolbox::MD5_string(&temporary, (unsigned char *)line);
        // STRING: GAME 0x006ac948
        if (strcmp(digest.hex_digest(), "8f986776f01f52c1225231ae93ab634f") == 0)
        {
            m_5b6 = 0;
            RHGameInputTranslator::mpInstance->DeityCall();
            typedef bool (__cdecl *Message)(SBDrawManager *, const char *);
            // STRING: GAME 0x006ac930
            ((Message)&FUN_005ede40)(m_engine->m_draw, "Praised be His Name.");
        }
    }
    RHConsoleHelpCommand **first = commands->begin();
    unsigned count = commands->size();
    for (unsigned index = 0; index < count; ++index)
    {
        bool matches = true;
        for (unsigned word = 0; word < argumentCount; ++word)
        {
            if (word < first[index]->count && strcmp(arguments[word], first[index]->words[word]) != 0)
            {
                matches = false;
                break;
            }
        }
        if (matches)
        {
            (this->*first[index]->callback)(argumentCount, arguments);
            break;
        }
    }
    *(unsigned short *)((char *)this + 0x88) = 0;
    *line = 0;
    delete[] arguments;
    return true;
}

// FUNCTION: GAME 0x0045c3d0
void RHConsole::CheckForCompletion(char *destination, char *source, unsigned short &position)
{
    short start = position - 1;
    RHConsoleHelpArray *commands = FUN_00460600();
    if (m_5b6)
        return;
    for (; start >= 0 && source[start] != ' '; --start)
    {
    }
    if (start < 0)
        start = 0;
    else
        ++start;
    char prefix[132];
    prefix[0] = 0;
    strncpy(prefix, source + start, position - start);
    prefix[position - start] = 0;
    unsigned current = *(unsigned *)((char *)this + 0x680);
    unsigned count = commands->size();
    for (unsigned checked = 0; checked < count; ++checked)
    {
        ++current;
        if (current >= count)
            current = 0;
        char *word = (*commands)[current]->words[0];
        if (strncmp(prefix, word, strlen(prefix)) == 0)
        {
            if (strlen(word) > strlen(prefix))
                FUN_0045bc50(destination + position + strlen(word) - strlen(prefix), source + position);
            strncpy(destination + start, word, strlen(word) + 1);
            position = start + strlen(word);
            *(unsigned *)((char *)this + 0x680) = current;
            return;
        }
    }
}

// FUNCTION: GAME 0x0045caf0
std::string RHUnk0060f8a0::FUN_0045caf0() const
{
    return m_04;
}

void EmitRHConsoleHardwareName(const RHUnk0060f8a0 *hardware)
{
    hardware->FUN_0045caf0();
}

// STUB: GAME 0x0045c5b0
void RHConsole::DisplayConfig()
{
    RHUnk0060f8a0 hardware;
    SBDrawManager *draw = g_unk0x6c11d0;
    // STRING: GAME 0x006acfd0
    FUN_005ede40(m_engine->m_draw, "=> CPU Information");
    FUN_005ede40(m_engine->m_draw, "");
    // STRING: GAME 0x006acfac
    FUN_005ede40(m_engine->m_draw, "Vendor String................. %s", hardware.FUN_0045caf0().c_str());

    switch (hardware.m_14)
    {
    case 13:
        // STRING: GAME 0x006acf84
        FUN_005ede40(m_engine->m_draw, "Processor..................... 6x86 ");
        break;
    case 15:
        // STRING: GAME 0x006acf5c
        FUN_005ede40(m_engine->m_draw, "Processor..................... 6x86MX ");
        break;
    case 8:
        // STRING: GAME 0x006acf38
        FUN_005ede40(m_engine->m_draw, "Processor..................... K5 ");
        break;
    case 9:
        // STRING: GAME 0x006acf14
        FUN_005ede40(m_engine->m_draw, "Processor..................... K6 ");
        break;
    case 10:
        // STRING: GAME 0x006aceec
        FUN_005ede40(m_engine->m_draw, "Processor..................... K6-II ");
        break;
    case 11:
        // STRING: GAME 0x006acec4
        FUN_005ede40(m_engine->m_draw, "Processor..................... K6-III ");
        break;
    case 12:
        // STRING: GAME 0x006ace9c
        FUN_005ede40(m_engine->m_draw, "Processor..................... Athlon ");
        break;
    case 1:
        // STRING: GAME 0x006ace74
        FUN_005ede40(m_engine->m_draw, "Processor..................... Pentium ");
        break;
    case 2:
        // STRING: GAME 0x006ace48
        FUN_005ede40(m_engine->m_draw, "Processor..................... Pentium MMX ");
        break;
    case 3:
        // STRING: GAME 0x006ace1c
        FUN_005ede40(m_engine->m_draw, "Processor..................... Pentium Pro ");
        break;
    case 4:
        // STRING: GAME 0x006acdf0
        FUN_005ede40(m_engine->m_draw, "Processor..................... Pentium II ");
        break;
    case 5:
        // STRING: GAME 0x006acdc4
        FUN_005ede40(m_engine->m_draw, "Processor..................... Pentium III ");
        break;
    default:
        // STRING: GAME 0x006acd9c
        FUN_005ede40(m_engine->m_draw, "Processor..................... Unknown");
        break;
    }

    unsigned short speed = hardware.m_18;
    if (speed)
    {
        if (speed % 10 == 9)
            ++speed;
        if (speed % 10 == 1)
            --speed;
        // STRING: GAME 0x006acd74
        FUN_005ede40(m_engine->m_draw, "Processor Speed............... %d Mhz", speed);
    }
    else
        // STRING: GAME 0x006acd4c
        FUN_005ede40(m_engine->m_draw, "Processor Speed............... Unknown");

    if (hardware.m_1a[5])
        // STRING: GAME 0x006acd1c
        FUN_005ede40(m_engine->m_draw, "Architecture.................. Multiprocessor");
    else
        // STRING: GAME 0x006accec
        FUN_005ede40(m_engine->m_draw, "Architecture.................. Monoprocessor");
    if (hardware.m_1a[4])
        // STRING: GAME 0x006accc4
        FUN_005ede40(m_engine->m_draw, "FPU........................... Detected");
    else
        // STRING: GAME 0x006acc98
        FUN_005ede40(m_engine->m_draw, "FPU........................... Not Detected");
    if (hardware.m_1a[0])
        // STRING: GAME 0x006acc70
        FUN_005ede40(m_engine->m_draw, "Multi Media eXtension......... Detected");
    else
        // STRING: GAME 0x006acc44
        FUN_005ede40(m_engine->m_draw, "Multi Media eXtension......... Not Detected");
    if (hardware.m_1a[1])
        // STRING: GAME 0x006acc1c
        FUN_005ede40(m_engine->m_draw, "3DNow!! Extension............. Detected");
    else
        // STRING: GAME 0x006acbf0
        FUN_005ede40(m_engine->m_draw, "3DNow!! Extension............. Not Detected");
    if (hardware.m_1a[2])
        // STRING: GAME 0x006acbc8
        FUN_005ede40(m_engine->m_draw, "Extended 3DNow!! Extension.... Detected");
    else
        // STRING: GAME 0x006acb9c
        FUN_005ede40(m_engine->m_draw, "Extended 3DNow!! Extension.... Not Detected");
    if (hardware.m_1a[3])
        // STRING: GAME 0x006acb74
        FUN_005ede40(m_engine->m_draw, "Streaming SIMD Extension...... Detected");
    else
        // STRING: GAME 0x006acb48
        FUN_005ede40(m_engine->m_draw, "Streaming SIMD Extension...... Not Detected");

    short instructionCache = (short)hardware.m_22;
    if (instructionCache >= 0)
        // STRING: GAME 0x006acb24
        FUN_005ede40(m_engine->m_draw, "Level 1 Instruction Cache..... %d", instructionCache);
    else
        // STRING: GAME 0x006acafc
        FUN_005ede40(m_engine->m_draw, "Level 1 Instruction Cache..... Unknown");
    short dataCache = (short)hardware.m_20;
    if (dataCache >= 0)
        // STRING: GAME 0x006acad8
        FUN_005ede40(m_engine->m_draw, "Level 1 Data Cache............ %d", dataCache);
    else
        // STRING: GAME 0x006acab0
        FUN_005ede40(m_engine->m_draw, "Level 1 Data Cache............ Unknown");
    short level2Cache = (short)hardware.m_24;
    if (level2Cache >= 0)
        // STRING: GAME 0x006aca8c
        FUN_005ede40(m_engine->m_draw, "Level 2 Cache................. %d", level2Cache);
    else
        // STRING: GAME 0x006aca64
        FUN_005ede40(m_engine->m_draw, "Level 2 Cache................. Unknown");

    FUN_005ede40(m_engine->m_draw, "");
    // STRING: GAME 0x006aca4c
    FUN_005ede40(m_engine->m_draw, "=> Memory Information");
    FUN_005ede40(m_engine->m_draw, "");
    // STRING: GAME 0x006aca24
    FUN_005ede40(m_engine->m_draw, "Total Physical Memory........ %d MBytes", (unsigned short)SBHardware::GetAmountOfPhysicalMemory());
    // STRING: GAME 0x006ac9fc
    FUN_005ede40(m_engine->m_draw, "Free Physical Memory......... %d MBytes", (unsigned short)SBHardware::GetAmountOfFreePhysicalMemory());
    // STRING: GAME 0x006ac9d4
    FUN_005ede40(m_engine->m_draw, "Total Page Memory............ %d MBytes", (unsigned short)SBHardware::GetAmountOfPageMemory());
    // STRING: GAME 0x006ac9ac
    FUN_005ede40(m_engine->m_draw, "Free Page Memory............. %d MBytes", (unsigned short)SBHardware::GetAmountOfFreePageMemory());
    FUN_005ede40(m_engine->m_draw, "");
    // STRING: GAME 0x006ac994
    FUN_005ede40(m_engine->m_draw, "=> Display Information");
    FUN_005ede40(m_engine->m_draw, "");
    // STRING: GAME 0x006ac96c
    FUN_005ede40(m_engine->m_draw, "Current display bit depth ... %d bits", draw->UnkField10c());
}

// FUNCTION: GAME 0x0045ccb0
void RHConsole::FUN_0045ccb0(unsigned, char **)
{
    FUN_0045bff0();
}

// FUNCTION: GAME 0x0045ccc0
void RHConsole::FUN_0045ccc0(const std::string &name)
{
    for (unsigned index = 0;
         index < (unsigned char)RHConsoleField<RHConsoleActorArray>(g_pEngine, 0x4938).size();
         ++index)
    {
        RHConsoleActor *actor = RHConsoleField<RHConsoleActorArray>(g_pEngine, 0x4938).m_first[(unsigned char)index];
        RHConsoleProfile *profile = RHConsoleField<RHConsoleProfile *>(actor, 0x5fc);
        if (profile->m_name.compare(name) == 0)
        {
            if (!profile->m_35 || !((RHCampaign *)g_unk0x6c07fc)->IsInGang((const RHCharacterProfile *)profile))
                RHScript::AddPCToGang(actor);
            break;
        }
    }
}

#include "RHCampaignCommandLine.h"
#include "RHCivilianProfile.h"

inline bool RHConsoleMissionMatches(RHProfileText &name, const RHProfileText &value)
{
    return name.FUN_00460900(0, name.m_size, value.c_str(), value.m_size) == 0;
}

// STUB: GAME 0x0045cda0
void RHConsole::FUN_0045cda0(unsigned, char **)
{
    RHCampaign *campaign = (RHCampaign *)g_unk0x6c07fc;
    RHMission *mission = campaign->m_178;
    if (RHConsoleField<int>(mission->m_profile, 0x3c) == 8)
        return;
    // STRING: GAME 0x006ad08c
    FUN_005edae0(m_engine->m_draw, "Mission won !");
    RHConsoleField<bool>(this, 0x684) = true;
    ((RHUnk00450b60 *)campaign)->Unk(1,
        RHConsoleField<int>(m_engine, 0x4a68) - RHConsoleField<int>(m_engine, 0x4a60)
        + RHConsoleField<int>(m_engine, 0x4a64));
    if (RHConsoleField<RHCampaignCommandLine>(mission->m_profile, 0x14).FUN_0045a010(
        // STRING: GAME 0x006ad080
        RHProfileText("S01_Not_VL", strlen("S01_Not_VL"))) == 0)
    {
        FUN_0045ccc0(std::string("Stutely"));
        FUN_0045ccc0(std::string("Paysan A"));
        FUN_0045ccc0(std::string("Paysan B"));
        FUN_0045ccc0(std::string("Paysan C"));
    }
    else if (RHConsoleField<RHCampaignCommandLine>(mission->m_profile, 0x14).FUN_0045a010(
        // STRING: GAME 0x006ad074
        RHProfileText("S02_Lei_MP", strlen("S02_Lei_MP"))) == 0)
        FUN_0045ccc0(std::string("Will Ecarlate"));
    else if (RHConsoleMissionMatches(RHConsoleField<RHProfileText>(mission->m_profile, 0x14),
        // STRING: GAME 0x006ad068
        RHProfileText("S03_FoB_MP", strlen("S03_FoB_MP"))))
        FUN_0045ccc0(std::string("Petit Jean"));
    else if (RHConsoleMissionMatches(RHConsoleField<RHProfileText>(mission->m_profile, 0x14),
        // STRING: GAME 0x006ad05c
        RHProfileText("S04_Der_EC", strlen("S04_Der_EC"))))
        FUN_0045ccc0(std::string("Frere Tuck"));
    else if (RHConsoleMissionMatches(RHConsoleField<RHProfileText>(mission->m_profile, 0x14),
        // STRING: GAME 0x006ad050
        RHProfileText("S05_Yrk_EC", strlen("S05_Yrk_EC"))))
        FUN_0045ccc0(std::string("Lady Marianne"));
    else if (RHConsoleMissionMatches(RHConsoleField<RHProfileText>(mission->m_profile, 0x14),
        // STRING: GAME 0x006ad044
        RHProfileText("H07_Not_MK", strlen("H07_Not_MK"))))
    {
        FUN_0045ccc0(std::string("Paysan A"));
        FUN_0045ccc0(std::string("Paysan B"));
        FUN_0045ccc0(std::string("Paysan C"));
    }
    RHCampaignPointerArray<void *> *actors = (RHCampaignPointerArray<void *> *)((char *)m_engine + 0x48d8);
    int amount = 0;
    unsigned count = actors->size();
    if (count)
    {
        void **actor = actors->m_first;
        do
        {
            void *value = *actor;
            if (RHConsoleField<bool>(value, 0x12) &&
                (RHConsoleField<unsigned>(value, 4) & 0xf) == 3 &&
                RHConsoleField<int>(value, 0xb0) == 0x12)
                amount += RHConsoleField<unsigned short>(value, 0xae);
            ++actor;
        } while (--count);
    }
    ((RHUnk00450b60 *)campaign)->Unk(3, amount);
    ((RHGame *)g_unk0x6c0b3c)->UpdateInformationBars();
    ((RHScriptBatchCalls *)m_engine)->Unk004e3220(1);
}

// FUNCTION: GAME 0x0045d580
void RHConsole::FUN_0045d580(unsigned, char **)
{
    void *mission = RHConsoleField<void *>(g_unk0x6c07fc, 0x178);
    RHConsoleField<char>(RHConsoleField<void *>(mission, 0), 0x60) = 9;
    // STRING: GAME 0x006ad09c
    FUN_005edae0(m_engine->m_draw, "Campaign won !");
    RHScriptBatchCalls *engine = (RHScriptBatchCalls *)m_engine;
    RHConsoleField<char>(this, 0x684) = 1;
    engine->Unk004e3220(1);
}

// FUNCTION: GAME 0x0045d5c0
void RHConsole::FUN_0045d5c0(unsigned, char **)
{
    // STRING: GAME 0x006ad0ac
    FUN_005edae0(m_engine->m_draw, "Mission lost !");
    m_engine->m_4a53 = 1;
}

// FUNCTION: GAME 0x0045d5f0
void RHConsole::FUN_0045d5f0(unsigned, char **)
{
    if (!m_engine->m_4a55)
    {
        // STRING: GAME 0x006ad0d0
        FUN_005edae0(m_engine->m_draw, "Seek points displayed");
        m_engine->m_4a55 = 1;
    }
    else
    {
        // STRING: GAME 0x006ad0bc
        FUN_005edae0(m_engine->m_draw, "Seek points hidden");
        m_engine->m_4a55 = 0;
    }
}

// FUNCTION: GAME 0x0045d650
void RHConsole::FUN_0045d650(unsigned, char **)
{
    unsigned soldierCount = 0;
    unsigned index = 0;
    SBGeoPoint2D point;
    SBDrawManager *draw = g_unk0x6c11d0;
    typedef void (__cdecl *Message)(SBDrawManager *, const char *);
    Message output = (Message)(void (__cdecl *)(SBDrawManager *, const char *, int))&FUN_005edae0;
    // STRING: GAME 0x006ad0fc
    output(draw, "Nuking ...");
    for (; index < RHConsoleField<RHConsoleActorArray>(m_engine, 0x48d8).size(); ++index)
    {
        RHConsoleActor *actor = RHConsoleField<RHConsoleActorArray>(m_engine, 0x48d8).m_first[index];
        unsigned flags = RHConsoleField<volatile unsigned>(actor, 4);
        flags &= 0x1f;
        if ((unsigned char)flags == 0x14)
        {
            RHUnk005861c0 *element = new RHUnk005861c0(1, 0x26, actor, 1000, 1000);
            SBGeoPoint2D *position = (SBGeoPoint2D *)((char *)RHConsoleField<void *>(actor, 0x50) + 0x24);
            typedef SBGeoPoint2D &(SBGeoPoint2D::*Assign)(const SBGeoPoint2D &);
            Assign assign = &SBGeoPoint2D::operator=;
            (point.*assign)(*position);
            ++soldierCount;
            reinterpret_cast<RHSequenceManager *>((char *)m_engine + 0x43f8)->Unk0058a940("", 0, element);
        }
    }
    // STRING: GAME 0x006ad0e8
    FUN_005edae0(draw, "Nuked %i soldiers", (unsigned short)soldierCount);
}

// FUNCTION: GAME 0x0045d780
void RHConsole::FUN_0045d780(unsigned, char **)
{
    SBDrawManager *draw = g_unk0x6c11d0;
    m_engine->m_4b3b = !m_engine->m_4b3b;
    if (m_engine->m_4b3b)
    {
        // STRING: GAME 0x006ad128
        FUN_005edae0(draw, "Free shadow polygon enabled");
    }
    else
    {
        // STRING: GAME 0x006ad108
        FUN_005edae0(draw, "Free shadow polygon disabled");
    }
}

// FUNCTION: GAME 0x0045d7d0
void RHConsole::FUN_0045d7d0(unsigned, char **)
{
    // STRING: GAME 0x006ad144
    FUN_005edae0(g_unk0x6c11d0, "Wake up !");
    for (unsigned index = 0;
         index < RHConsoleField<RHConsoleActorArray>(m_engine, 0x48d8).size();
         ++index)
    {
        RHConsoleActor *actor = RHConsoleField<RHConsoleActorArray>(m_engine, 0x48d8).m_first[index];
        if ((RHConsoleField<volatile unsigned>(actor, 4) & 0xf) == 4 && RHConsoleField<char>(actor, 0x1ce))
            actor->v55(31, false, false);
    }
}

// FUNCTION: GAME 0x0045d840
void RHConsole::FUN_0045d840(unsigned, char **)
{
    RHEngine *engine = g_pEngine;
    for (unsigned index = 0;
         index < (unsigned short)RHConsoleField<RHConsoleActorArray>(engine, 0x4cc8).size();
         ++index)
        RHConsoleField<char>(RHConsoleField<RHConsoleActorArray>(engine, 0x4cc8).m_first[(unsigned short)index], 0x496) = 1;
    // STRING: GAME 0x006ad150
    FUN_005edae0(m_engine->m_draw, "Friends invulnerable");
}

// FUNCTION: GAME 0x0045d8b0
void RHConsole::FUN_0045d8b0(unsigned, char **)
{
    RHEngine *engine = g_pEngine;
    for (unsigned index = 0;
         index < (unsigned short)RHConsoleField<RHConsoleActorArray>(engine, 0x4ce8).size();
         ++index)
        RHConsoleField<char>(RHConsoleField<RHConsoleActorArray>(engine, 0x4ce8).m_first[(unsigned short)index], 0x496) = 1;
    // STRING: GAME 0x006ad168
    FUN_005edae0(m_engine->m_draw, "Foes invulnerable");
}

// FUNCTION: GAME 0x0045d920
void RHConsole::FUN_0045d920(unsigned, char **)
{
    typedef void (__cdecl *Message)(SBDrawManager *, const char *);
    Message output = reinterpret_cast<Message>(&FUN_005edae0);
    if (RHConsoleField<RHConsoleActor *>(m_engine, 0xd4) &&
        (RHConsoleField<unsigned>(RHConsoleField<RHConsoleActor *>(m_engine, 0xd4), 4) & 0xf) == 4)
    {
        RHConsoleActor *actor = RHConsoleField<RHConsoleActor *>(m_engine, 0xd4);
        // STRING: GAME 0x006ad298
        output(m_engine->m_draw, "Honolulu");
        if (actor && RHConsoleField<char>(actor, 0x12))
        {
            g_consoleHonolulu = RHConsoleField<RHConsoleActor *>(m_engine, 0xd4);
            RHConsoleField<char>(g_consoleHonolulu, 0x12) = 0;
            RHConsoleHumanBase(g_consoleHonolulu)->v15(4);
            m_engine->SelectViewElement(0, false);
            // STRING: GAME 0x006ad280
            output(m_engine->m_draw, "Bye, I'm on holiday.");
        }
        else if (g_consoleHonolulu && !RHConsoleField<char>(g_consoleHonolulu, 0x12))
        {
            RHConsoleField<char>(g_consoleHonolulu, 0x12) = 1;
            ((RHConsoleHumanFlags *)RHConsoleHumanBase(g_consoleHonolulu))->clear(4);
            // STRING: GAME 0x006ad274
            output(m_engine->m_draw, "I'm back!");
        }
        else
        {
            // STRING: GAME 0x006ad228
            output(m_engine->m_draw, "Cheat couldn't be performed. There are two possibilities to do this cheat:");
            // STRING: GAME 0x006ad1dc
            output(m_engine->m_draw, "(1) Enable a view cone, then use this cheat to send this guy to Honolulu");
            // STRING: GAME 0x006ad17c
            output(m_engine->m_draw, "(2) If (1) already done: Disable view cone, use this cheat to get last guy back from Honolulu.");
        }
    }
}

// FUNCTION: GAME 0x0045da50
void RHConsole::FUN_0045da50(unsigned, char **)
{
    // STRING: GAME 0x006ad2f0
    FUN_005edae0(m_engine->m_draw, "Last man standing");
    if (RHConsoleField<RHConsoleActor *>(m_engine, 0xd4))
    {
        unsigned short count = RHConsoleField<RHConsoleActorArray>(g_pEngine, 0x4958).size();
        for (unsigned short index = 0; index < count; ++index)
        {
            RHConsoleActor *actor = RHConsoleField<RHConsoleActorArray>(g_pEngine, 0x4958).m_first[index];
            if (actor != RHConsoleField<RHConsoleActor *>(m_engine, 0xd4))
            {
                RHConsoleActorActive *view = (RHConsoleActorActive *)actor;
                view->m_active = false;
                ((RHConsoleActor *)((char *)&view->m_vbtable + view->m_vbtable[1]))->v15(4);
            }
        }
        // STRING: GAME 0x006ad2e0
        FUN_005edae0(m_engine->m_draw, "Lonely hero...");
    }
    else
    {
        // STRING: GAME 0x006ad2a4
        FUN_005edae0(m_engine->m_draw, "Please enable view cone of a NPC before using this command.");
    }
}

// FUNCTION: GAME 0x0045db20
void RHConsole::FUN_0045db20(unsigned, char **)
{
    // STRING: GAME 0x006ad340
    FUN_005edae0(m_engine->m_draw, "Dies irae");
    if (m_engine->FUN_004db7a0())
    {
        // STRING: GAME 0x006ad318
        FUN_005ede40(m_engine->m_draw, "Mine is the vengeance, says the Lord !");
    }
    else
    {
        // STRING: GAME 0x006ad304
        FUN_005ede40(m_engine->m_draw, "The Lord pardons...");
    }
}

// FUNCTION: GAME 0x0045db80
void RHConsole::FUN_0045db80(unsigned, char **)
{
    typedef void (__cdecl *Message)(SBDrawManager *, const char *);
    Message output = reinterpret_cast<Message>(&FUN_005edae0);
    // STRING: GAME 0x006ad438
    output(m_engine->m_draw, "noise");
    RHEngine *engine = m_engine;
    engine->m_4b34 ^= 1;
    if (engine->m_4b34)
    {
        // STRING: GAME 0x006ad420
        output(m_engine->m_draw, "Noise display enabled.");
        // STRING: GAME 0x006ad408
        output(m_engine->m_draw, "  White circles: Noises");
        // STRING: GAME 0x006ad3c0
        output(m_engine->m_draw, "  Black circles: Deafness because of covering noises, explosions etc...");
        // STRING: GAME 0x006ad364
        output(m_engine->m_draw, "  A NPC can hear a nois when he resp. his black circle is entirely within a white circle.");
    }
    else
    {
        // STRING: GAME 0x006ad34c
        output(m_engine->m_draw, "Noise display disabled.");
    }
}

// FUNCTION: GAME 0x0045dc20
void RHConsole::FUN_0045dc20(unsigned, char **)
{
    // STRING: GAME 0x006ad480
    FUN_005edae0(m_engine->m_draw, "Zone");
    RHEngine *engine = m_engine;
    engine->m_4be4 ^= 1;
    if (engine->m_4be4)
    {
        // STRING: GAME 0x006ad460
        FUN_005edae0(m_engine->m_draw, "Script zone display enabled.");
    }
    else
    {
        // STRING: GAME 0x006ad440
        FUN_005edae0(m_engine->m_draw, "Script zone display disabled.");
    }
}

// FUNCTION: GAME 0x0045dc80
void RHConsole::FUN_0045dc80(unsigned, char **)
{
    // STRING: GAME 0x006ad4ac
    FUN_005edae0(m_engine->m_draw, "freeze");
    g_consoleFrozen ^= 1;
    if (g_consoleFrozen)
    {
        // STRING: GAME 0x006ad49c
        FUN_005edae0(m_engine->m_draw, "Enemies frozen.");
    }
    else
    {
        // STRING: GAME 0x006ad488
        FUN_005edae0(m_engine->m_draw, "Enemies defrosted.");
    }
}

// FUNCTION: GAME 0x0045dce0
void RHConsole::FUN_0045dce0(unsigned, char **)
{
    // STRING: GAME 0x006ad4e4
    FUN_005edae0(m_engine->m_draw, "Pamela Anderson");
    g_unk0x006c07de ^= 1;
    if (g_unk0x006c07de)
    {
        // STRING: GAME 0x006ad4cc
        FUN_005edae0(m_engine->m_draw, "Soldiers are stupid !");
    }
    else
    {
        // STRING: GAME 0x006ad4b4
        FUN_005edae0(m_engine->m_draw, "Soldiers are smart !");
    }
}

// FUNCTION: GAME 0x0045dd40
void RHConsole::FUN_0045dd40(unsigned, char **)
{
    for (unsigned index = 0;
         index < RHConsoleField<RHConsoleActorArray>(m_engine, 0x48d8).size();
         ++index)
    {
        RHConsoleActor *actor = RHConsoleField<RHConsoleActorArray>(m_engine, 0x48d8).m_first[index];
        if ((RHConsoleField<volatile unsigned>(actor, 4) & 0x1f) == 0x14)
            ((RHElementActorSoldier *)actor)->SetAttentiveMode(true, false);
    }
}

// Parked: actor/flag registers and final message receiver differ.
// STUB: GAME 0x0045dd90
void RHConsole::FUN_0045dd90(unsigned, char **)
{
    for (unsigned index = 0;
         index < RHConsoleField<RHConsoleActorArray>(m_engine, 0x48d8).size();
         ++index)
    {
        RHConsoleActor *actor = RHConsoleField<RHConsoleActorArray>(m_engine, 0x48d8).m_first[index];
        if ((RHConsoleField<volatile unsigned>(actor, 4) & 0xf) == 0xc)
        {
            RHUnk005861c0 *element = new RHUnk005861c0(1, 0x26, actor, (void *)0, (unsigned short)100, (unsigned short)0);
            RHSequenceManager::Instance()->Unk0058a940("", 0, element);
        }
    }
    // STRING: GAME 0x006ad4f4
    FUN_005ede40(m_engine->m_draw, "Sweet dreams !");
}

// FUNCTION: GAME 0x0045de60
void RHConsole::FUN_0045de60(unsigned, char **)
{
    RHConsoleBlockMap before;
    RHConsoleBlockMap after;
    char buffer[128];
    m_engine->m_frameHolder->FUN_00506070(&before);
    int merges = m_engine->m_frameHolder->m_pool.FUN_00506620();
    m_engine->m_frameHolder->FUN_00506070(&after);
    // STRING: GAME 0x006ad510
    FUN_005ede40(m_engine->m_draw, "Free Blocks map after optimisation (%d merge)", merges);
    int size = (int)pow(g_unk0x00677670, 5.0);
    typedef bool (__cdecl *Message)(SBDrawManager *, const char *);
    Message output = (Message)&FUN_005ede40;
    for (int index = 0; index < 17; ++index)
    {
        // STRING: GAME 0x006ad504
        sprintf(buffer, "%05d: %d", size, after.m_counts[index] - before.m_counts[index]);
        output(m_engine->m_draw, buffer);
        size += size;
    }
}

// STUB: GAME 0x0045df30
void RHConsole::FUN_0045df30(unsigned count, char **arguments)
{
    if (count > 1)
    {
        // STRING: GAME 0x006ad75c
        if (strcmp(arguments[1], "FRAMECACHE") == 0)
        {
            RHConsoleBlockMap info;
            // STRING: GAME 0x006ad718
            FUN_005ede40(m_engine->m_draw, "===================================================================");
            // STRING: GAME 0x006ad6f8
            FUN_005ede40(m_engine->m_draw, "Current status of frame cache.");
            FUN_005ede40(m_engine->m_draw, "");
            m_engine->m_frameHolder->FUN_00506070(&info);
            RHFrameMemoryPool &pool = m_engine->m_frameHolder->m_pool;
            // STRING: GAME 0x006ad6c4
            FUN_005ede40(m_engine->m_draw, "Physically allocated ram %d, Logically allocated %d",
                pool.FUN_005065b0(), pool.FUN_005065d0());
            RHFrameHolder *holder = m_engine->m_frameHolder;
            // STRING: GAME 0x006ad694
            FUN_005ede40(m_engine->m_draw, "Cache hit %d, Cache Miss %d, Hit Ratio %f %%",
                holder->m_bc * 100, holder->m_b8, (double)holder->m_bc / (int)(holder->m_bc + holder->m_b8));
            FUN_005ede40(m_engine->m_draw, "");
            // STRING: GAME 0x006ad678
            FUN_005ede40(m_engine->m_draw, "Number of paged frame %d", info.Counter(1));
            // STRING: GAME 0x006ad650
            FUN_005ede40(m_engine->m_draw, "Amount of memory used by paged frame %d", info.Counter(3));
            FUN_005ede40(m_engine->m_draw, "");
            // STRING: GAME 0x006ad630
            FUN_005ede40(m_engine->m_draw, "Number of unpageable frame %d", info.Counter(0));
            // STRING: GAME 0x006ad610
            FUN_005ede40(m_engine->m_draw, "Number of non paged frame %d", info.Counter(2));
            // STRING: GAME 0x006ad5e4
            FUN_005ede40(m_engine->m_draw, "Amount of memory used by non paged frame %d", info.Counter(4));
            FUN_005ede40(m_engine->m_draw, "");
        }
        // STRING: GAME 0x006ad5d8
        if (strcmp(arguments[1], "HARDWARE") == 0)
            DisplayConfig();
        // STRING: GAME 0x006ac1e4
        if (strcmp(arguments[1], "SHADOW") == 0)
        {
            // STRING: GAME 0x006ad5b8
            FUN_005ede40(m_engine->m_draw, "Used color for shadow ... %x", m_engine->m_shadowColor);
            for (unsigned short i = 0; i < (int)m_engine->m_npcs.size(); ++i)
            {
                if (m_engine->m_npcs[i]->RHElement::m_08)
                {
                    if (m_engine->m_npcs[i]->RHElement::m_8e)
                    {
                        // STRING: GAME 0x006ad57c
                        FUN_005ede40(m_engine->m_draw, "Shadow enabled on NPC ..... <COLOR=FF4488>yes<COLOR=FFFFFF>");
                    }
                    else
                    {
                        // STRING: GAME 0x006ad540
                        FUN_005ede40(m_engine->m_draw, "Shadow enabled on NPC ..... <COLOR=FF0000>no<COLOR=FFFFFF>");
                    }
                    break;
                }
            }
            m_engine->m_frameHolder->DumpOneDictionary();
        }
    }
}

// FUNCTION: GAME 0x0045e240
void RHConsole::FUN_0045e240(unsigned, char **)
{
    m_engine->m_4b38 = !m_engine->m_4b38;
    if (m_engine->m_4b38)
    {
        // STRING: GAME 0x006ad77c
        FUN_005ede40(m_engine->m_draw, "Railroads displayed.");
    }
    else
    {
        // STRING: GAME 0x006ad768
        FUN_005ede40(m_engine->m_draw, "Railroads hidden.");
    }
}

// FUNCTION: GAME 0x0045e290
void RHConsole::FUN_0045e290(unsigned, char **)
{
    m_engine->m_4b36 = !m_engine->m_4b36;
    if (m_engine->m_4b36)
    {
        // STRING: GAME 0x006ad7ac
        FUN_005ede40(m_engine->m_draw, "3D-obstacles displayed.");
    }
    else
    {
        // STRING: GAME 0x006ad794
        FUN_005ede40(m_engine->m_draw, "3D-obstacles hidden.");
    }
}

// FUNCTION: GAME 0x0045e2e0
void RHConsole::FUN_0045e2e0(unsigned, char **)
{
    unsigned count = (unsigned short)RHConsoleField<RHConsoleActorArray>(g_pEngine, 0x4958).size();
    for (unsigned index = 0; index < count; ++index)
    {
        RHConsoleActor **actors = RHConsoleField<RHConsoleActorArray>(g_pEngine, 0x4958).m_first;
        RHConsoleActor *actor = actors[(unsigned short)index];
        if ((RHConsoleField<volatile unsigned>(actor, 4) & 0x1f) == 0x14 && actor->v76() == 1)
        {
            actor->v55(100, false, false);
            actor->v17(3);
            RHUnk00584d60 *element = new RHUnk00584d60(1, 0xa1, actor);
            RHSequenceManager::Instance()->Unk0058a940("", 0, element);
        }
    }
    // STRING: GAME 0x006ad7c4
    FUN_005ede40(m_engine->m_draw, "NPCs knocked out !");
}

// FUNCTION: GAME 0x0045e400
void RHConsole::FUN_0045e400(unsigned, char **)
{
    m_engine->m_4b37 = !m_engine->m_4b37;
    if (m_engine->m_4b37)
    {
        // STRING: GAME 0x006ad7f4
        FUN_005ede40(m_engine->m_draw, "Projection areas displayed.");
    }
    else
    {
        // STRING: GAME 0x006ad7d8
        FUN_005ede40(m_engine->m_draw, "Projection areas hidden.");
    }
}

// FUNCTION: GAME 0x0045e450
void RHConsole::FUN_0045e450(unsigned, char **)
{
    RHEngine *engine = m_engine;
    char enabled = engine->m_4b2e;
    engine->m_4b30 = 0;
    engine->m_4b2e = !enabled;
    if (m_engine->m_4b2e)
    {
        // STRING: GAME 0x006ad820
        FUN_005ede40(m_engine->m_draw, "The seven bridges of Koenigsberg.");
    }
    else
    {
        // STRING: GAME 0x006ad810
        FUN_005ede40(m_engine->m_draw, "Graph hidden.");
    }
}

// FUNCTION: GAME 0x0045e4b0
void RHConsole::FUN_0045e4b0(unsigned, char **)
{
    m_engine->m_4b2d = !m_engine->m_4b2d;
    m_engine->m_4b2c = !m_engine->m_4b2c;
    if (m_engine->m_4b2d)
    {
        // STRING: GAME 0x006ad860
        FUN_005ede40(m_engine->m_draw, "Motion obstacles displayed.");
    }
    else
    {
        // STRING: GAME 0x006ad844
        FUN_005ede40(m_engine->m_draw, "Motion obstacles hidden.");
    }
}

// FUNCTION: GAME 0x0045e510
void RHConsole::CheatAssertFalse(unsigned, char **)
{
    // STRING: GAME 0x006ad87c
    FUN_005ede40(m_engine->m_draw, "assert( false );");
    __asm int 3
}

// FUNCTION: GAME 0x0045e527
void RHConsole::FUN_0045e527(unsigned, char **)
{
}

// FUNCTION: GAME 0x0045e530
void RHConsole::FUN_0045e530(unsigned count, char **arguments)
{
    // STRING: GAME 0x006ad8c0
    if (count > 1 && strcmp(arguments[1], "BROTHER") == 0)
    {
        m_engine->m_4b33 = !m_engine->m_4b33;
        if (m_engine->m_4b33)
        {
            // STRING: GAME 0x006ad8a8
            FUN_005ede40(m_engine->m_draw, "Actor infos displayed !");
        }
        else
        {
            // STRING: GAME 0x006ad890
            FUN_005ede40(m_engine->m_draw, "Actors infos hidden !");
        }
    }
}

// FUNCTION: GAME 0x0045e5d0
void RHConsole::CheatCompanyNrDisplay(unsigned, char **)
{
    RHEngine *engine = m_engine;
    engine->m_4b3a ^= 1;
    if (engine->m_4b3a == 1)
    {
        // STRING: GAME 0x006ad8e0
        FUN_005ede40(m_engine->m_draw, "Company number displayed");
    }
    else
    {
        // STRING: GAME 0x006ad8c8
        FUN_005ede40(m_engine->m_draw, "Company number hidden");
    }
}

// FUNCTION: GAME 0x0045e620
void RHConsole::FUN_0045e620(unsigned, char **)
{
    g_consoleAttributes ^= 1;
    if (g_consoleAttributes == 1)
    {
        // STRING: GAME 0x006ad910
        FUN_005ede40(m_engine->m_draw, "Attributes displayed");
    }
    else
    {
        // STRING: GAME 0x006ad8fc
        FUN_005ede40(m_engine->m_draw, "Attributes hidden");
    }
}

// FUNCTION: GAME 0x0045e670
void RHConsole::FUN_0045e670(unsigned, char **)
{
    RHConsoleField<char>(RHUnk00546050(), 0x1d) = 1;
    // STRING: GAME 0x006ad928
    FUN_005ede40(m_engine->m_draw, "FPS displayed.");
}

// FUNCTION: GAME 0x0045e6a0
void RHConsole::FUN_0045e6a0(unsigned, char **)
{
    g_consoleBabylon ^= 1;
    if (g_consoleBabylon == 1)
    {
        // STRING: GAME 0x006ad940
        FUN_005ede40(m_engine->m_draw, "Patati Patata Bla Bla Laber Rhabarber Patatitata...");
    }
    else
    {
        // STRING: GAME 0x006ad938
        FUN_005ede40(m_engine->m_draw, "Shht !");
    }
}

// FUNCTION: GAME 0x0045e6f0
void RHConsole::FUN_0045e6f0(unsigned, char **)
{
    // STRING: GAME 0x006ac37c
    FUN_005edae0(m_engine->m_draw, "MORPHEUS");
    RHConsoleActor *actor = RHConsoleField<RHConsoleActor *>(m_engine, 0xd4);
    if (actor && (RHConsoleField<volatile unsigned>(actor, 4) & 0xf) == 4)
    {
        actor->v55(100, false, false);
        actor->v17(3);
        RHUnk00584d60 *element = new RHUnk00584d60(1, 0xa1, actor);
        RHSequenceManager::Instance()->Unk0058a940("", 0, element);
        m_engine->SelectViewElement(0, false);
        // STRING: GAME 0x006ad974
        FUN_005edae0(m_engine->m_draw, "Sleep well...");
    }
    else
        FUN_005edae0(m_engine->m_draw, "Please enable view cone of a NPC before using this command.");
}

// FUNCTION: GAME 0x0045e7e0
void RHConsole::FUN_0045e7e0(unsigned, char **)
{
    // STRING: GAME 0x006ac534
    FUN_005edae0(m_engine->m_draw, "HADES");
    RHConsoleActor *actor = RHConsoleField<RHConsoleActor *>(m_engine, 0xd4);
    if (actor && (RHConsoleField<volatile unsigned>(actor, 4) & 0xf) == 4)
    {
        actor->v53(0, false, true);
        actor->v17(12);
        RHUnk00584d60 *element = new RHUnk00584d60(1, 0xa1, actor);
        RHSequenceManager::Instance()->Unk0058a940("", 0, element);
        m_engine->SelectViewElement(0, false);
        // STRING: GAME 0x006ad984
        FUN_005edae0(m_engine->m_draw, "Sleep well... forever!");
    }
    else
        FUN_005edae0(m_engine->m_draw, "Please enable view cone of a NPC before using this command.");
}

// FUNCTION: GAME 0x0045e8d0
void RHConsole::FUN_0045e8d0(unsigned, char **)
{
    // STRING: GAME 0x006ada08
    FUN_005edae0(m_engine->m_draw, "Coma !");
    unsigned count = RHConsoleField<volatile unsigned>(m_engine, 0x4a00);
    if (count >= 1)
    {
        if (g_unk0x6c07fc->Get(0) >= 1)
        {
            RHElementActorPC *actor = RHConsoleField<RHConsolePCList>(m_engine, 0x49f8).getFirst();
            RHUnk005861c0 *element = new RHUnk005861c0(1, 0x26, actor, 10000, 0);
            RHSequenceManager::Instance()->Unk0058a940("", 0, element);
        }
        else
        {
            // STRING: GAME 0x006ad9c4
            FUN_005edae0(m_engine->m_draw, "There not enough amulets left to put the selected PC in the coma.");
        }
    }
    else
    {
        // STRING: GAME 0x006ad99c
        FUN_005edae0(m_engine->m_draw, "Please, select the PC to make sleep.");
    }
}

// FUNCTION: GAME 0x0045eaa0
void RHConsole::FUN_0045eaa0(unsigned count, char **arguments)
{
    typedef void (__cdecl *Message)(SBDrawManager *, const char *);
    Message output = reinterpret_cast<Message>(&FUN_005edae0);
    unsigned amount = 100;
    char buffer[1024];
    // STRING: GAME 0x006ada38
    output(m_engine->m_draw, "Amulets [amount]");
    if (count >= 2)
        sscanf(arguments[1], "%u", &amount);
    // STRING: GAME 0x006ada10
    sprintf(buffer, "%u amulets added to the campaign.", amount);
    output(m_engine->m_draw, buffer);
    ((RHScriptBatchCalls *)g_unk0x6c07fc)->Unk004520e0(0, amount);
}

// FUNCTION: GAME 0x0045eb40
void RHConsole::FUN_0045eb40(unsigned, char **)
{
    ((RHEngine *)m_engine)->FUN_004e2390(0);
}

// FUNCTION: GAME 0x0045eb50
void RHConsole::FUN_0045eb50(unsigned, char **)
{
    typedef void (__cdecl *Message)(SBDrawManager *, const char *);
    Message output = reinterpret_cast<Message>(&FUN_005edae0);
    char buffer[1024];
    // STRING: GAME 0x006ada94
    output(m_engine->m_draw, "San Petrus");
    unsigned count = RHConsoleField<volatile unsigned>(m_engine, 0x4a00);
    if (count == 0)
    {
        // STRING: GAME 0x006ada70
        output(m_engine->m_draw, "You must select at least one PC.");
    }
    else
    {
        for (unsigned index = 0; index < RHConsoleField<RHConsolePCList>(m_engine, 0x49f8).m_count; ++index)
        {
            RHElementActorPC *actor = RHConsoleField<RHConsolePCList>(m_engine, 0x49f8).get((unsigned short)index);
            RHUnk005861c0 *element = new RHUnk005861c0(1, 0x26, actor, 10000, 0);
            RHSequenceManager::Instance()->Unk0058a940("", 0, element);
            // STRING: GAME 0x006ada4c
            sprintf(buffer, "%s has been recalled by San Petrus.", RHConsoleField<RHConsoleProfile *>(actor, 0x5fc)->m_name.c_str());
            output(m_engine->m_draw, buffer);
        }
    }
}

// FUNCTION: GAME 0x0045ec90
void RHConsole::FUN_0045ec90(unsigned, char **)
{
    // STRING: GAME 0x006adae0
    FUN_005edae0(m_engine->m_draw, "Wasps");
    RHEngine *engine = m_engine;
    if (RHConsoleField<RHConsolePCList>(engine, 0x49f8).m_count == 0)
    {
        // STRING: GAME 0x006adaa0
        FUN_005edae0(engine->m_draw, "You must selected at meast one PC which must go to paradise.");
    }
    else
    {
        typedef void (RHElementActorPC::*SetAmount)(unsigned, unsigned short);
        SetAmount setAmount = (SetAmount)&RHElementActorPC::FUN_0049f640;
        for (unsigned index = 0; index < RHConsoleField<RHConsolePCList>(engine, 0x49f8).m_count; ++index, engine = m_engine)
            (RHConsoleField<RHConsolePCList>(engine, 0x49f8).getInline((unsigned short)index)->*setAmount)(0x13, 0xffff);
    }
}

// FUNCTION: GAME 0x0045ee70
void RHConsole::FUN_0045ee70(unsigned, char **)
{
    // STRING: GAME 0x006adb0c
    FUN_005edae0(m_engine->m_draw, "Arrows");
    RHEngine *engine = m_engine;
    if (RHConsoleField<RHConsolePCList>(engine, 0x49f8).m_count == 0)
    {
        // STRING: GAME 0x006adae8
        FUN_005edae0(engine->m_draw, "You must selected at meast one PC.");
    }
    else
    {
        typedef void (RHElementActorPC::*SetAmount)(unsigned, unsigned short);
        SetAmount setAmount = (SetAmount)&RHElementActorPC::FUN_0049f640;
        for (unsigned index = 0; index < RHConsoleField<RHConsolePCList>(engine, 0x49f8).m_count; ++index, engine = m_engine)
            (RHConsoleField<RHConsolePCList>(engine, 0x49f8).getInline((unsigned short)index)->*setAmount)(1, 0xffff);
    }
}

// FUNCTION: GAME 0x0045f050
void RHConsole::FUN_0045f050(unsigned, char **)
{
    // STRING: GAME 0x006adb14
    FUN_005edae0(m_engine->m_draw, "Ammunition !");
    for (unsigned index = 0; index < FUN_0057aa20(); ++index)
    {
        RHElementActorPC *actor = (RHElementActorPC *)RHConsoleField<RHConsoleActorArray>(g_pEngine, 0x4938).m_first[(unsigned char)index];
        for (unsigned action = 0; action < 3; ++action)
            actor->FUN_0049f640(actor->FUN_0049d5c0(action), 999);
    }
}

// FUNCTION: GAME 0x0045f0c0
void RHConsole::FUN_0045f0c0(unsigned count, char **arguments)
{
    typedef void (__cdecl *Message)(SBDrawManager *, const char *);
    Message output = reinterpret_cast<Message>(&FUN_005edae0);
    unsigned amount = 0;
    // STRING: GAME 0x006adbb8
    output(m_engine->m_draw, "Money !");
    if (count >= 2)
    {
        char *argument = arguments[1];
        // STRING: GAME 0x006adbb0
        if (strcmp(argument, "HUNDRED") == 0)
            amount = 100;
        // STRING: GAME 0x006adba4
        else if (strcmp(argument, "THOUSAND") == 0)
            amount = 1000;
        // STRING: GAME 0x006adb98
        else if (strcmp(argument, "TENTHOUSAND") == 0)
            amount = 10000;
        // STRING: GAME 0x006adb88
        else if (strcmp(argument, "HUNDREDTHOUSAND") == 0)
            amount = 100000;
        else
            sscanf(argument, "%u", &amount);
    }
    else
    {
        // STRING: GAME 0x006adb6c
        output(m_engine->m_draw, "Try also the following :");
        // STRING: GAME 0x006adb60
        output(m_engine->m_draw, "CASH CENT");
        // STRING: GAME 0x006adb50
        output(m_engine->m_draw, "CASH THOUSAND");
        // STRING: GAME 0x006adb3c
        output(m_engine->m_draw, "CASH TENTHOUSAND");
        // STRING: GAME 0x006adb24
        output(m_engine->m_draw, "CASH HUNDREDTHOUSAND");
        amount = 1000;
    }
    ((RHUnk00450b60 *)g_unk0x6c07fc)->Unk(1, amount);
}

// FUNCTION: GAME 0x0045f2a0
void RHConsole::FUN_0045f2a0(unsigned count, char **arguments)
{
    // STRING: GAME 0x006adbc0
    FUN_005edae0(m_engine->m_draw, "Blazons !");
    unsigned amount;
    if (count >= 2)
    {
        // STRING: GAME 0x006ada34
        sscanf(arguments[1], "%u", &amount);
    }
    else
        amount = 1;
    ((RHUnk00450b60 *)g_unk0x6c07fc)->Unk(3, amount);
    ((RHGame *)g_unk0x6c0b3c)->UpdateInformationBars();
}

// FUNCTION: GAME 0x0045f310
void RHConsole::FUN_0045f310(unsigned, char **)
{
    m_engine->m_showSightRadius = !m_engine->m_showSightRadius;
}

template<> void SBList<RHElementActorPC *>::GoTo(int wanted)
{
    int count = size();
    if (m_dirty)
    {
        if (wanted <= (count + 1) / 2)
        {
            m_current = begin();
            std::advance(m_current, wanted);
        }
        else
        {
            m_current = end();
            std::advance(m_current, wanted - count);
        }
        m_dirty = false;
        m_index = wanted;
    }
    else if (wanted != m_index)
    {
        int previous = m_index;
        if (wanted < previous && wanted < (previous + 1) / 2)
        {
            m_current = begin();
            std::advance(m_current, wanted);
        }
        else if (wanted > previous && wanted >= (previous + count) / 2)
        {
            m_current = end();
            std::advance(m_current, wanted - count);
        }
        else
            std::advance(m_current, wanted - previous);
        m_index = wanted;
    }
}

// STUB: GAME 0x0045f330
void RHConsole::FUN_0045f330(unsigned count, char **arguments)
{
    // STRING: GAME 0x006adbcc
    FUN_005edae0(m_engine->m_draw, "PCs knocked out !");
    if (count >= 2)
    {
        SBList<RHElementActorPC *> actors;
        ConvertStringToPCs(actors, RHCampaignCharacterName(arguments[1]));
        unsigned size = actors.size();
        for (unsigned i = 0; i < size; ++i)
        {
            actors.GoTo(i);
            RHScript::InflictPain(*actors.m_current, 100, true);
        }
    }
}

// FUNCTION: GAME 0x0045f4e0
void RHConsole::FUN_0045f4e0(unsigned, char **)
{
    // STRING: GAME 0x006adbe0
    FUN_005ede40(m_engine->m_draw, "Checking Memory result is %d", 1);
}

// FUNCTION: GAME 0x0045f500
void RHConsole::FUN_0045f500(unsigned, char **)
{
    RHConsoleActorArray &actors = RHConsoleField<RHConsoleActorArray>(m_engine, 0x4938);
    for (int index = 0; (unsigned short)index < (int)actors.size(); ++index)
    {
        RHGameActorView *actor = (RHGameActorView *)actors.m_first[(unsigned short)index];
        // STRING: GAME 0x006adc68
        FUN_005ede40(m_engine->m_draw, "Actor ptr ....................... <COLOR=FF0000>%x", actor);
        if (actor->FUN_004936e0())
        {
            // STRING: GAME 0x006adc34
            FUN_005ede40(m_engine->m_draw, "Interface Displayed ............. <COLOR=FF0000>YES");
        }
        else
        {
            // STRING: GAME 0x006adc00
            FUN_005ede40(m_engine->m_draw, "Interface Displayed ............. <COLOR=FF0000>NO");
        }
    }
}

// FUNCTION: GAME 0x0045f590
void RHConsole::FUN_0045f590(unsigned count, char **arguments)
{
    if (count >= 3)
    {
        RHElementActorPC *actor = FUN_0045f670(arguments[1]);
        if (actor)
        {
            // STRING: GAME 0x006add34
            if (strcmp("HIDEINTERFACE", arguments[2]) == 0)
            {
                ((RHEngineReinforcementCalls *)actor)->FUN_004936a0(1);
                // STRING: GAME 0x006adcf4
                FUN_005ede40(m_engine->m_draw, "Hiding interface for ActorPC(<COLOR=FF0000>%x<COLOR=FFFFFF>)");
            }
            // STRING: GAME 0x006adce0
            if (strcmp("DISPLAYINTERFACE", arguments[2]) == 0)
            {
                ((RHActorPCTemplateCalls *)actor)->FUN_00493660(1);
                // STRING: GAME 0x006adc9c
                FUN_005ede40(m_engine->m_draw, "Displaying interface for ActorPC(<COLOR=FF0000>%x<COLOR=FFFFFF>)");
            }
        }
    }
}

// FUNCTION: GAME 0x0045f670
RHElementActorPC *RHConsole::FUN_0045f670(char *name)
{
    RHElementActorPC *actor = FUN_005e19e0(name);
    return RHConsoleField<RHConsoleActorSearch>(m_engine, 0x4938).find((RHConsoleActor *)actor) == -1 ? 0 : actor;
}

static inline RHProfileManager *ConsoleProfiles()
{
    if (!g_unk0x6c0e84)
        g_unk0x6c0e84 = new RHProfileManager;
    return g_unk0x6c0e84;
}

static inline RHCharacterProfile *ConsoleProfile(const std::string &name)
{
    return ConsoleProfiles()->FUN_0056d5d0(name);
}

static inline bool AppendConsolePC(RHConsole &console, SBList<RHElementActorPC *> &actors,
    const RHCharacterProfile *profile)
{
    if (profile)
    {
        RHElementActorPC *actor = console.m_engine->GetPC(profile);
        if (actor)
        {
            actors.InsertLast(actor);
            return true;
        }
    }
    return false;
}

// STUB: GAME 0x0045f6f0
void RHConsole::ConvertStringToPCs(SBList<RHElementActorPC *> &actors, const std::string &names)
{
    unsigned count = strlen(names.c_str());
    for (unsigned i = 0; i < count; ++i)
    {
        RHCharacterProfile *profile;
        switch (toupper(names[i]))
        {
        case 'R':
            if (!AppendConsolePC(*this, actors, ConsoleProfiles()->m_characters.begin()[0]))
                AppendConsolePC(*this, actors, ConsoleProfiles()->m_characters.begin()[1]);
            break;
        case 'J':
            profile = ConsoleProfile("Petit Jean");
            AppendConsolePC(*this, actors, profile);
            break;
        case 'T':
            profile = ConsoleProfile("Frere Tuck");
            AppendConsolePC(*this, actors, profile);
            break;
        case 'S':
            profile = ConsoleProfile("Stutely");
            AppendConsolePC(*this, actors, profile);
            break;
        case 'W':
            profile = ConsoleProfile("Will Ecarlate");
            AppendConsolePC(*this, actors, profile);
            break;
        case 'M':
            // STRING: GAME 0x006add80
            profile = ConsoleProfile("Marianne");
            AppendConsolePC(*this, actors, profile);
            break;
        case 'A':
            profile = ConsoleProfile("Paysan A");
            AppendConsolePC(*this, actors, profile);
            break;
        case 'B':
            profile = ConsoleProfile("Paysan B");
            AppendConsolePC(*this, actors, profile);
            break;
        case 'C':
            profile = ConsoleProfile("Paysan C");
            AppendConsolePC(*this, actors, profile);
            break;
        default:
            // STRING: GAME 0x006add44
            FUN_005ede40(m_engine->m_draw, "Unknown character (use one or more of these : RJTSWMABS) !");
            break;
        }
    }
}

// FUNCTION: GAME 0x004600b0
void RHConsole::FUN_004600b0(unsigned, char **)
{
    // STRING: GAME 0x006add8c
    FUN_005ede40(m_engine->m_draw, "New member !");
    ((RHCampaign *)g_unk0x6c07fc)->FUN_004524b0(0xffff);
}

// FUNCTION: GAME 0x004600e0
void RHConsole::FUN_004600e0(unsigned, char **)
{
    // STRING: GAME 0x006add9c
    FUN_005ede40(m_engine->m_draw, "Unblip !");
    for (unsigned index = 0;
         index < RHConsoleField<RHConsoleActorArray>(m_engine, 0x48d8).size();
         ++index)
    {
        RHConsoleActor *actor = RHConsoleField<RHConsoleActorArray>(m_engine, 0x48d8).m_first[index];
        if (actor && (RHConsoleField<volatile unsigned>(actor, 4) & 0xf) == 4 && RHConsoleField<char>(actor, 8))
            actor->v13();
    }
}

// FUNCTION: GAME 0x00460140
void RHConsole::FUN_00460140(unsigned count, char **arguments)
{
    typedef bool (__cdecl *Message)(SBDrawManager *, const char *);
    Message output = (Message)&FUN_005ede40;
    if (count == 2)
    {
        // STRING: GAME 0x006ade90
        output(m_engine->m_draw, "Displayes all texts of the current level. Possible options are:");
        // STRING: GAME 0x006ade7c
        output(m_engine->m_draw, " DG for dialogues");
        // STRING: GAME 0x006ade68
        output(m_engine->m_draw, " DB for debriefings");
        // STRING: GAME 0x006ade54
        output(m_engine->m_draw, " PT for popup texts");
        // STRING: GAME 0x006ade38
        output(m_engine->m_draw, " SB for short berinfings");
    }
    else
    {
        char *option = arguments[2];
        // STRING: GAME 0x006ade34
        if (strcmp(option, "DG") == 0)
        {
            // STRING: GAME 0x006ade18
            output(m_engine->m_draw, "Displaying all dialogues...");
            RHConsoleField<char>(m_engine, 0x4be5) = 1;
        }
        // STRING: GAME 0x006ade14
        else if (strcmp(option, "DB") == 0)
        {
            // STRING: GAME 0x006addf4
            output(m_engine->m_draw, "Displaying all debriefings...");
            RHConsoleField<char>(m_engine, 0x4be6) = 1;
        }
        // STRING: GAME 0x006addf0
        else if (strcmp(option, "PT") == 0)
        {
            // STRING: GAME 0x006addd0
            output(m_engine->m_draw, "Displaying all popup texts...");
            RHConsoleField<char>(m_engine, 0x4be7) = 1;
        }
        // STRING: GAME 0x006addcc
        else if (strcmp(option, "SB") == 0)
        {
            // STRING: GAME 0x006adda8
            output(m_engine->m_draw, "Displaying all short briefings...");
            RHConsoleField<char>(m_engine, 0x4be8) = 1;
        }
    }
}

// FUNCTION: GAME 0x00460350
void RHConsole::FUN_00460350(unsigned, char **)
{
    m_engine->m_4b3d = !m_engine->m_4b3d;
}

// FUNCTION: GAME 0x00460370
void RHConsole::FUN_00460370(unsigned count, char **)
{
    // STRING: GAME 0x006adef0
    FUN_005ede40(m_engine->m_draw, "Valid");
    if (count > 2)
    {
        // STRING: GAME 0x006aded0
        FUN_005ede40(m_engine->m_draw, "Calling the memory police...");
    }
}

// FUNCTION: GAME 0x004603b0
void RHConsole::FUN_004603b0(unsigned, char **)
{
    // STRING: GAME 0x006adef8
    FUN_005ede40(m_engine->m_draw, "Reporting...\n");
    ((RHCampaign *)g_unk0x6c07fc)->FUN_00456e60();
}

// FUNCTION: GAME 0x004603e0
void RHConsole::FUN_004603e0(unsigned, char **)
{
    // STRING: GAME 0x006adf08
    FUN_005ede40(m_engine->m_draw, "Light zones\n");
    m_engine->m_4b3e = !m_engine->m_4b3e;
}

// FUNCTION: GAME 0x00460410
void RHConsole::FUN_00460410(unsigned, char **)
{
    if (m_engine->m_4bdc)
    {
        // STRING: GAME 0x006adf28
        FUN_005ede40(m_engine->m_draw, "PCs can't see\n");
    }
    else
    {
        // STRING: GAME 0x006adf18
        FUN_005ede40(m_engine->m_draw, "PCs can see\n");
    }
    m_engine->m_4bdc = !m_engine->m_4bdc;
}

#include "RHSaveGame.h"

// FUNCTION: GAME 0x00460460
void RHConsole::FUN_00460460(unsigned count, char **arguments)
{
    typedef bool (__cdecl *Message)(SBDrawManager *, const char *);
    Message output = (Message)&FUN_005ede40;
    if (count == 2)
    {
        RHUnk005f4fc0 file;
        if (file.FUN_005f5090(std::string(arguments[1]), 1) == 0)
        {
            RHSaveGame::Header header;
            RHSaveGame::SerializeHeader(file, header);
            ((RHCampaign *)g_unk0x6c07fc)->Serialize(file);
            file.FUN_005f5290();
            // STRING: GAME 0x006adf70
            output(m_engine->m_draw, "Campaign values loaded !");
        }
        else
        {
            // STRING: GAME 0x006adf64
            output(m_engine->m_draw, "Kaputt !");
        }
    }
    else
    {
        // STRING: GAME 0x006adf38
        output(m_engine->m_draw, "Verboten : Please enter a valid filename !");
    }
}

// FUNCTION: GAME 0x00460600
RHConsoleHelpArray *RHConsole::FUN_00460600()
{
    return m_5b6 ? &m_5d8 : &m_5b8;
}

// FUNCTION: GAME 0x00460620
void RHConsole::FUN_00460620(unsigned count, char **arguments)
{
    if (count != 6)
    {
        // STRING: GAME 0x006adfd8
        FUN_005ede40(m_engine->m_draw, "USAGE: CHROMA <start hue> <end hue> <rotation> <saturation> <value>");
        return;
    }
    unsigned patched = 0;
    float start = atof(arguments[1]);
    float end = atof(arguments[2]);
    float rotation = atof(arguments[3]);
    float saturation = atof(arguments[4]) * 0.01;
    float value = atof(arguments[5]) * 0.01;
    RHSectorActorList &selected = RHConsoleField<RHSectorActorList>(m_engine, 0x49f8);
    selected.Unk005c8e40(0);
    RHUnk005069a0 *frame = (*selected.m_cur)->FUN_004a1af0();
    if (frame)
    {
        unsigned short *pixels = (unsigned short *)frame->m_04;
        struct ColorKey { unsigned short value; };
        typedef char ColorKeySizeAssert[sizeof(ColorKey) == 2 ? 1 : -1];
        ColorKey transparent;
        transparent.value = frame->m_0c;
        unsigned colors = frame->m_00;
        for (unsigned index = 0; index < colors * 4; ++index, ++pixels)
        {
            unsigned short color = *pixels;
            if (color != *(volatile unsigned short *)&transparent.value && color != 0x7c0)
            {
                float h, s, v;
                float r = (color >> 11) * g_unk0x00677684;
                float g = ((color >> 5) & 63) * g_unk0x00677680;
                float b = (color & 31) * g_unk0x00677684;
                RHMenuScreenView::RGB_To_HSV(r, g, b, h, s, v);
                if (h >= start && h <= end)
                {
                    float adjustedHue = h + rotation;
                    float adjustedSaturation = s * saturation;
                    float adjustedValue = v * value;
                    if (adjustedHue >= 360.0f)
                        adjustedHue -= 360.0f;
                    if (adjustedSaturation > 1.0f)
                        adjustedSaturation = 1.0f;
                    if (adjustedValue > 1.0f)
                        adjustedValue = 1.0f;
                    Toolbox::HSV_To_RGB(h, s, v, r, g, b);
                    Toolbox::HSV_To_RGB(adjustedHue, adjustedSaturation, adjustedValue, r, g, b);
                    unsigned short result = (unsigned short)(int)(g * 64.0f) & 63;
                    result |= (int)(r * 32.0f) << 6;
                    result <<= 5;
                    result |= (int)(b * 32.0f) & 31;
                    *pixels = result;
                    ++patched;
                }
            }
        }
        // STRING: GAME 0x006adfb0
        FUN_005ede40(m_engine->m_draw, "Patching finished : %d pixels patched", patched);
    }
    else
    {
        // STRING: GAME 0x006adf8c
        FUN_005ede40(m_engine->m_draw, "Current sprite is not dico based");
    }
}

void EmitRHConsole(RHConsole *console, signed char *line, unsigned &count, char **arguments)
{
    RHConsole::FUN_0045bc50((char *)line, (char *)line);
    console->CheckForCompletion((char *)line, (char *)line, *(unsigned short *)line);
    console->ExecuteCommand();
    console->FUN_0045b620((char *)line, &RHConsole::FUN_00460460, (char *)line);
    console->FUN_0045b900((char *)line, &RHConsole::FUN_00460460, (char *)line);
    console->FUN_00460460(count, arguments);
    console->FUN_0045cda0(count, arguments);
    console->FUN_0045e527(count, arguments);
    console->FUN_0045c360(line, count);
    console->FUN_0045cc20(count, arguments);
    console->FUN_0045cc60(count, arguments);
    console->FUN_0045ccc0(*(std::string *)line);
    console->FUN_0045d580(count, arguments);
    console->FUN_0045d5c0(count, arguments);
    console->FUN_0045d5f0(count, arguments);
    console->FUN_0045d650(count, arguments);
    console->FUN_0045d780(count, arguments);
    console->FUN_0045d7d0(count, arguments);
    console->FUN_0045d840(count, arguments);
    console->FUN_0045d8b0(count, arguments);
    console->FUN_0045d920(count, arguments);
    console->FUN_0045da50(count, arguments);
    console->FUN_0045db20(count, arguments);
    console->FUN_0045db80(count, arguments);
    console->FUN_0045dc20(count, arguments);
    console->FUN_0045dc80(count, arguments);
    console->FUN_0045dce0(count, arguments);
    console->FUN_0045dd40(count, arguments);
    console->FUN_0045dd90(count, arguments);
    console->FUN_0045de60(count, arguments);
    console->FUN_0045e240(count, arguments);
    console->FUN_0045e290(count, arguments);
    console->FUN_0045e2e0(count, arguments);
    console->FUN_0045e400(count, arguments);
    console->FUN_0045e450(count, arguments);
    console->FUN_0045e4b0(count, arguments);
    console->FUN_0045e530(count, arguments);
    console->FUN_0045e620(count, arguments);
    console->FUN_0045e670(count, arguments);
    console->FUN_0045e6a0(count, arguments);
    console->FUN_0045e6f0(count, arguments);
    console->FUN_0045e7e0(count, arguments);
    console->FUN_0045e8d0(count, arguments);
    console->FUN_0045eaa0(count, arguments);
    console->FUN_0045eb40(count, arguments);
    console->FUN_0045eb50(count, arguments);
    console->FUN_0045ec90(count, arguments);
    console->FUN_0045ee70(count, arguments);
    console->FUN_0045f050(count, arguments);
    console->FUN_0045f0c0(count, arguments);
    console->FUN_0045f2a0(count, arguments);
    console->FUN_0045f310(count, arguments);
    console->FUN_0045f4e0(count, arguments);
    console->FUN_0045f500(count, arguments);
    console->FUN_0045f590(count, arguments);
    console->FUN_0045f670((char *)line);
    console->FUN_004600b0(count, arguments);
    console->FUN_004600e0(count, arguments);
    console->FUN_00460140(count, arguments);
    console->FUN_00460350(count, arguments);
    console->FUN_00460370(count, arguments);
    console->FUN_004603b0(count, arguments);
    console->FUN_004603e0(count, arguments);
    console->FUN_00460410(count, arguments);
    console->FUN_00460600();
    console->FUN_00460620(count, arguments);
}
