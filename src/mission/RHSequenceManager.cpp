#include "SBNullstr.h"
#include "RHSequenceManagerListOps.h"
#include "RHSequenceElement.h"
#include "RHSequenceConstructionCalls.h"
#include "RHTitbitsCore.h"
#include <stddef.h>

DECOMP_SIZE_ASSERT(RHSequence, 0x3c)
DECOMP_SIZE_ASSERT(RHSequenceElementList, 0x18)
DECOMP_STATIC_ASSERT(offsetof(RHSequence, m_elements) == 0x08)
DECOMP_STATIC_ASSERT(offsetof(RHSequence, m_2c) == 0x2c)
DECOMP_STATIC_ASSERT(offsetof(RHSequence, m_34) == 0x34)
DECOMP_STATIC_ASSERT(offsetof(RHSequenceElementList, m_cursor) == 0x0c)
DECOMP_STATIC_ASSERT(offsetof(RHSequenceElementList, m_dirty) == 0x10)
DECOMP_STATIC_ASSERT(offsetof(RHSequenceElementList, m_index) == 0x14)
DECOMP_SIZE_ASSERT(RHManagerList<void *>, 0x24)
DECOMP_SIZE_ASSERT(RHManagerSequenceView, 0x2c)
DECOMP_SIZE_ASSERT(RHManagerElementView, 0x3c)
DECOMP_SIZE_ASSERT(RHSequenceManager, 0x1b4)
DECOMP_SIZE_ASSERT(RHManagerOwnedSequenceList, 0x24)
DECOMP_STATIC_ASSERT(offsetof(RHManagerList<void *>, cursor) == 0x0c)
DECOMP_STATIC_ASSERT(offsetof(RHManagerList<void *>, valid) == 0x10)
DECOMP_STATIC_ASSERT(offsetof(RHManagerList<void *>, index) == 0x14)
DECOMP_STATIC_ASSERT(offsetof(RHSequenceManager, m_4) == 0x04)
DECOMP_STATIC_ASSERT(offsetof(RHSequenceManager, m_28) == 0x28)
DECOMP_STATIC_ASSERT(offsetof(RHSequenceManager, m_4c) == 0x4c)
DECOMP_STATIC_ASSERT(offsetof(RHSequenceManager, m_70) == 0x70)
DECOMP_STATIC_ASSERT(offsetof(RHSequenceManager, m_94) == 0x94)
DECOMP_STATIC_ASSERT(offsetof(RHSequenceManager, m_b8) == 0xb8)
DECOMP_STATIC_ASSERT(offsetof(RHSequenceManager, m_dc) == 0xdc)
DECOMP_STATIC_ASSERT(offsetof(RHSequenceManager, m_100) == 0x100)
DECOMP_STATIC_ASSERT(offsetof(RHSequenceManager, m_124) == 0x124)
DECOMP_STATIC_ASSERT(offsetof(RHSequenceManager, m_148) == 0x148)
DECOMP_STATIC_ASSERT(offsetof(RHSequenceManager, m_16c) == 0x16c)
DECOMP_STATIC_ASSERT(offsetof(RHSequenceManager, m_190) == 0x190)
DECOMP_SIZE_ASSERT(RHUnk0044e390List::Iterator, 0x04)
DECOMP_STATIC_ASSERT(offsetof(RHUnk0044e390List, cursor) == 0x0c)
DECOMP_STATIC_ASSERT(offsetof(RHUnk0044e390List, valid) == 0x10)
DECOMP_STATIC_ASSERT(offsetof(RHUnk0044e390List, index) == 0x14)

namespace std
{
template <> void _Construct(unsigned short *, const unsigned short &);
}

// TEMPLATE: GAME 0x005c9010 FOLDED
// ?_Advance@std@@YAXAAViterator@?$list@GV?$allocator@G@std@@@1@HUbidirectional_iterator_tag@1@@Z

// FUNCTION: GAME 0x0044e390
void RHUnk0044e390List::Insert(const unsigned short &value, int wanted)
{
    void (__cdecl *advance)(Iterator &, int, std::bidirectional_iterator_tag) = &std::_Advance;
    if (wanted == Count())
    {
        _Nodeptr position = _Head;
        _Nodeptr previous = position->_Prev;
        _Nodeptr node = (_Nodeptr)operator new(sizeof(_Node));
        node->_Next = position ? position : node;
        node->_Prev = previous ? previous : node;
        position->_Prev = node;
        node->_Prev->_Next = node;
        std::_Construct(&node->_Value, value);
        ++_Size;
        valid = 1;
    }
    else
    {
        int size = Count();
        if (valid)
        {
            if (wanted <= (size + 1) / 2)
            {
                cursor = InlineBegin();
                std::bidirectional_iterator_tag category;
                advance(cursor, wanted, category);
            }
            else
            {
                cursor = InlineEnd();
                std::bidirectional_iterator_tag category;
                advance(cursor, wanted - size, category);
            }
            valid = 0;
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
                        Iterator &current = cursor;
                        current = InlineBegin();
                        std::bidirectional_iterator_tag category;
                        advance(current, wanted, category);
                    }
                    else
                    {
                        std::bidirectional_iterator_tag category;
                        advance(cursor, wanted - previous, category);
                    }
                }
                else if (wanted < (size + previous) / 2)
                {
                    std::bidirectional_iterator_tag category;
                    advance(cursor, wanted - previous, category);
                }
                else
                {
                    cursor = InlineEnd();
                    std::advance(cursor, wanted - size);
                }
                index = wanted;
            }
        }
        _Nodeptr position = cursor._Mynode();
        _Nodeptr previous = position->_Prev;
        _Nodeptr node = (_Nodeptr)operator new(sizeof(_Node));
        node->_Next = position ? position : node;
        node->_Prev = previous ? previous : node;
        position->_Prev = node;
        node->_Prev->_Next = node;
        std::_Construct(&node->_Value, value);
        ++_Size;
        valid = 1;
    }
}

void EmitRHUnk0044e390(RHUnk0044e390List *list, unsigned short value, int wanted)
{
    list->Insert(value, wanted);
}

// FUNCTION: GAME 0x0046eb20
int RHUnk0046eb30::FUN_0046eb20()
{
    return ((RHManagerList<void *> *)this)->Count();
}

// FUNCTION: GAME 0x0046eb70
char *RHUnk0046eb30::FUN_0046eb70()
{
    return (char *)(*(void **)this) + 8;
}

// TEMPLATE: GAME 0x0046eb80 FOLDED
// ?FUN_0046eb80@RHUnk0046eb30@@QAE?AURHScriptIter@@XZ
RHScriptIter RHUnk0046eb30::FUN_0046eb80()
{
    return RHScriptIter((RHScriptNode *)((RHManagerList<void *> *)this)->Head()->next);
}

#include "RHSequenceGenericCalls.h"
#include "RHSequenceDispatch.h"

// Parked: list-constructor inlining and folded helper identities remain to be matched.
// STUB: GAME 0x00589fb0
RHSequenceManager::RHSequenceManager()
{
    g_unk0x6c1040 = (RHUnk6c1040 *)this;
}

// FUNCTION: GAME 0x0058a130
void *RHSequenceManager::FUN_0058a130(unsigned int flags)
{
    this->~RHSequenceManager();
    if (flags & 1)
        operator delete(this);
    return this;
}

// STUB: GAME 0x0058a150
RHSequenceManager::~RHSequenceManager()
{
    m_4.DeleteAll();
    m_4.valid = 1;
}

// FUNCTION: GAME 0x0058a3d0
RHSequence *RHSequenceManager::Launch(const char *, int, RHSequence *sequence)
{
    m_4.push_back(sequence);
    ((RHUnk00582620 *)sequence)->FUN_00582530();
    return sequence;
}

// FUNCTION: GAME 0x0058a940
void *RHSequenceManager::Unk0058a940(void *context, int value, void *element)
{
    RHSequence *sequence = new RHSequence;
    ((RHUnk00584d60 *)element)->m_14 = 1;
    static_cast<RHUnk00584d60 *>(element)->AppendToSequence(sequence);
    Launch(static_cast<const char *>(context), value, sequence);
    return sequence;
}

// Parked: resize count/difference register lifetimes remain non-exact.
// STUB: GAME 0x0058a9c0
bool RHSequenceManager::Serialize(SBFile &file)
{
    // STRING: GAME 0x006b75f0
    RHSerializeName(file, "RHSequenceManager");
    if (!RHOrder::SerializeStaticStuff(file))
    {
        SBAssert(1,
            // STRING: GAME 0x006b75cc
            "P:\\Robin Hood\\RHsequencemanager.cpp", 367, "Serialization failed");
        return false;
    }
    if (!RHSequence::SerializeStaticStuff(file))
    {
        SBAssert(1, "P:\\Robin Hood\\RHsequencemanager.cpp", 368, "Serialization failed");
        return false;
    }
    if (!RHSequenceElement::SerializeStaticStuff(file))
    {
        SBAssert(1, "P:\\Robin Hood\\RHsequencemanager.cpp", 369, "Serialization failed");
        return false;
    }
    unsigned count;
    RHSequenceElement *element;
    if (!file.m_bLoading)
    {
        count = m_4.Count();
        if (file.Access(&count, 4) < 0)
        {
            SBString *error = file.GetError();
            SBAssert(0, "P:\\Robin Hood\\RHsequencemanager.cpp", 374, "Serialize failed reason is %s", error->m_chars ? error->m_chars : "");
            return false;
        }
    }
    else
    {
        RHManagerOwnedSequenceList &sequences = m_4;
        sequences.DeleteAll();
        sequences.valid = 1;
        RHManagerList<RHSequenceElement *> &elements = m_28;
        typedef std::list<RHSequenceElement *>::iterator Iterator;
        typedef Iterator (RHTitbitList::*Clear)(Iterator, Iterator);
        (((RHTitbitList *)&elements)->*(Clear)&RHTitbitList::Clear)(((std::list<RHSequenceElement *> *)&elements)->begin(), ((std::list<RHSequenceElement *> *)&elements)->end());
        elements.valid = 1;
        if (file.Access(&count, 4) < 0)
        {
            SBString *error = file.GetError();
            SBAssert(0, "P:\\Robin Hood\\RHsequencemanager.cpp", 382, "Serialize failed reason is %s", error->m_chars ? error->m_chars : "");
            return false;
        }
        int size = sequences.Count();
        int wanted = count;
        if (wanted <= size)
        {
            typedef std::list<RHSequence *>::iterator SequenceIterator;
            typedef SequenceIterator (RHUnk0046eb30::*Erase)(SequenceIterator);
            for (int remaining = size - wanted; remaining > 0; --remaining)
                (((RHUnk0046eb30 *)&sequences)->*(Erase)&RHUnk0046eb30::erase)(--((std::list<RHSequence *> *)&sequences)->end());
        }
        else
        {
            typedef std::list<RHSequence *>::iterator SequenceIterator;
            typedef SequenceIterator (RHUnkList::*Insert)(SequenceIterator, RHSequence *const &);
            for (int remaining = wanted - size; remaining > 0; --remaining)
                (((RHUnkList *)&sequences)->*(Insert)&RHUnkList::insert)(((std::list<RHSequence *> *)&sequences)->end(), (RHSequence *)0);
        }
        sequences.valid = 1;
    }
    for (unsigned i = 0; i < count; ++i)
    {
        if (!file.m_bLoading)
            m_4[i]->Serialize(file, true);
        else
        {
            RHSequence *sequence = new RHSequence;
            sequence->Serialize(file, true);
            m_4[i] = sequence;
        }
    }
    if (!file.m_bLoading)
    {
        count = m_28.Count();
        if (file.Access(&count, 4) < 0)
        {
            SBString *error = file.GetError();
            SBAssert(0, "P:\\Robin Hood\\RHsequencemanager.cpp", 405, "Serialize failed reason is %s", error->m_chars ? error->m_chars : "");
            return false;
        }
        for (unsigned i = 0; i < count; ++i)
        {
            element = m_28[i];
            SerializeSequenceElementPointer(file, &element);
        }
    }
    else
    {
        RHManagerList<RHSequenceElement *> &elements = m_28;
        elements.clear();
        if (file.Access(&count, 4) < 0)
        {
            SBString *error = file.GetError();
            SBAssert(0, "P:\\Robin Hood\\RHsequencemanager.cpp", 416, "Serialize failed reason is %s", error->m_chars ? error->m_chars : "");
            return false;
        }
        for (unsigned i = 0; i < count; ++i)
        {
            SerializeSequenceElementPointer(file, &element);
            elements.push_back(element);
        }
    }
    return true;
}

// FUNCTION: GAME 0x0058ad80
bool RHSequenceManager::PreSerializePointer(SBFile &file, RHOrder **order)
{
    int id;
    if (!file.m_bLoading)
    {
        if (*order == 0)
        {
            id = -1;
            if (file.Access(&id, 4) < 0)
            {
                SBString *error = file.GetError();
                SBAssert(0,
                    // STRING: GAME 0x006b75a8
                    "P:\\Robin Hood\\RHsequencemanager.cpp", 453, "Serialize failed reason is %s", error->m_chars ? error->m_chars : "");
                return false;
            }
        }
        else if (file.Access(&(*order)->m_34, 4) < 0)
        {
            SBString *error = file.GetError();
            SBAssert(0, "P:\\Robin Hood\\RHsequencemanager.cpp", 458, "Serialize failed reason is %s", error->m_chars ? error->m_chars : "");
            return false;
        }
    }
    else
    {
        if (file.Access(&id, 4) < 0)
        {
            SBString *error = file.GetError();
            SBAssert(0, "P:\\Robin Hood\\RHsequencemanager.cpp", 463, "Serialize failed reason is %s", error->m_chars ? error->m_chars : "");
            return false;
        }
        if (id == -1)
        {
            *order = 0;
            return true;
        }
        m_4c.push_back(order);
        m_70.push_back(id);
    }
    return true;
}

// FUNCTION: GAME 0x0058af00
bool RHSequenceManager::PreSerializePointer(SBFile &file, RHSequenceElement **element, bool launch)
{
    int id;
    if (!file.m_bLoading)
    {
        if (*element == 0)
            id = -1;
        else
            id = *(int *)((char *)*element + 8);
        if (file.Access(&id, 4) < 0)
        {
            SBString *error = file.GetError();
            SBAssert(0, "P:\\Robin Hood\\RHsequencemanager.cpp", 508, "Serialize failed reason is %s", error->m_chars ? error->m_chars : "");
            return false;
        }
    }
    else
    {
        if (file.Access(&id, 4) < 0)
        {
            SBString *error = file.GetError();
            SBAssert(0, "P:\\Robin Hood\\RHsequencemanager.cpp", 512, "Serialize failed reason is %s", error->m_chars ? error->m_chars : "");
            return false;
        }
        if (id == -1)
        {
            *element = 0;
        }
        else
        {
            m_94.push_back(element);
            m_dc.push_back(id);
            if (launch)
                m_b8.push_back(1);
            else
                m_b8.push_back(0);
        }
    }
    return true;
}

// FUNCTION: GAME 0x0058b110
bool RHSequenceManager::PreSerializePointer(SBFile &file, RHSequence **sequence)
{
    int id;
    if (!file.m_bLoading)
    {
        if (*sequence == 0)
            id = -1;
        else
            id = *(int *)((char *)*sequence + 4);
        if (file.Access(&id, 4) < 0)
        {
            SBString *error = file.GetError();
            SBAssert(0, "P:\\Robin Hood\\RHsequencemanager.cpp", 566, "Serialize failed reason is %s", error->m_chars ? error->m_chars : "");
            return false;
        }
    }
    else
    {
        if (file.Access(&id, 4) < 0)
        {
            SBString *error = file.GetError();
            SBAssert(0, "P:\\Robin Hood\\RHsequencemanager.cpp", 570, "Serialize failed reason is %s", error->m_chars ? error->m_chars : "");
            return false;
        }
        if (id == -1)
        {
            *sequence = 0;
            return true;
        }
        m_100.push_back(sequence);
        m_124.push_back(id);
    }
    return true;
}

// Parked: counted begin callee corrected; iterator/frame reconstruction remains non-exact.
// STUB: GAME 0x0058b280
bool RHSequenceManager::SetAllPreSerializedPointers()
{
    unsigned sequences = m_4.Count();
    while (m_4c.Count() > 0)
    {
        RHOrder **destination = m_4c[0];
        int id = m_70[0];
        m_4c.erase(m_4c.begin());
        m_70.erase(m_70.begin());
        bool found = false;
        for (unsigned short i = 0; !found; ++i)
        {
            if (i >= (unsigned short)sequences)
                break;
            RHManagerSequenceView *sequence = (RHManagerSequenceView *)m_4[i];
            unsigned elements = sequence->m_8.Count();
            for (unsigned short j = 0; !found; ++j)
            {
                if (j >= (unsigned short)elements)
                    break;
                RHManagerElementView *element = (RHManagerElementView *)sequence->m_8[j];
                unsigned orders = element->m_18.Count();
                for (unsigned short k = 0; !found; ++k)
                {
                    if (k >= (unsigned short)orders)
                        break;
                    RHOrder *order = element->m_18[k];
                    if (order->m_34 == id)
                    {
                        *destination = order;
                        found = true;
                    }
                }
            }
        }
        if (!found)
            SBAssert(0, "P:\\Robin Hood\\RHsequencemanager.cpp", 662,
                // STRING: GAME 0x006b76ac
                "Unable to set pre-serialized order pointer (%d).", id);
    }
    while (m_94.Count() > 0)
    {
        RHSequenceElement **destination = m_94[0];
        int id = m_dc[0];
        m_b8[0];
        m_94.erase(m_94.begin());
        m_dc.erase(m_dc.begin());
        m_b8.erase(m_b8.begin());
        bool found = false;
        for (unsigned short i = 0; !found; ++i)
        {
            if (i >= (unsigned short)sequences)
                break;
            RHManagerSequenceView *sequence = (RHManagerSequenceView *)m_4[i];
            unsigned elements = sequence->m_8.Count();
            for (unsigned short j = 0; !found; ++j)
            {
                if (j >= (unsigned short)elements)
                    break;
                RHSequenceElement *element = sequence->m_8[j];
                if (*(int *)((char *)element + 8) == id)
                {
                    *destination = element;
                    found = true;
                }
            }
        }
        if (!found)
            SBAssert(0, "P:\\Robin Hood\\RHsequencemanager.cpp", 713,
                // STRING: GAME 0x006b7670
                "Unable to set pre-serialized sequence element pointer (%d).", id);
    }
    while (m_100.Count() > 0)
    {
        RHSequence **destination = m_100[0];
        int id = m_124[0];
        m_100.erase(((std::list<RHSequence **> *)&m_100)->begin());
        m_124.erase(((std::list<int> *)&m_124)->begin());
        bool found = false;
        for (unsigned short i = 0; !found; ++i)
        {
            if (i >= (unsigned short)sequences)
                break;
            RHSequence *sequence = m_4[i];
            if (*(int *)((char *)sequence + 4) == id)
            {
                *destination = sequence;
                found = true;
            }
        }
        if (!found)
            SBAssert(0, "P:\\Robin Hood\\RHsequencemanager.cpp", 748,
                // STRING: GAME 0x006b763c
                "Unable to set pre-serialized sequence pointer (%d).", id);
    }
    for (unsigned short i = 0; i < (unsigned short)m_4.Count(); ++i)
    {
        RHManagerSequenceView *sequence = (RHManagerSequenceView *)m_4[i];
        unsigned short elements = (unsigned short)sequence->m_8.Count();
        if (elements > 0)
        {
            RHSequenceElement *previous = sequence->m_8[0];
            for (unsigned short j = 1; j < elements; ++j)
            {
                RHSequenceElement *element = sequence->m_8[j];
                if (*(RHSequenceElement **)((char *)previous + 0x4c) != element)
                {
                    SBAssert(0, "P:\\Robin Hood\\RHsequencemanager.cpp", 771,
                        // STRING: GAME 0x006b7604
                        "Error when loading: Sequence element linkage incorrect");
                    *(RHSequenceElement **)((char *)previous + 0x4c) = element;
                }
                previous = element;
            }
        }
    }
    m_148.clear();
    m_16c.clear();
    ((std::list<RHSequence *> *)&m_190)->clear();
    m_190.valid = 1;
    return true;
}

// Parked: counted begin callee corrected; index registers and scheduling remain non-exact.
// STUB: GAME 0x0058b7c0
bool RHPathSequenceSerializer::FUN_0058b7c0(SBFile &file, void *&value)
{
    RHSequenceManager *manager = (RHSequenceManager *)this;
    RHSequenceElement **element = (RHSequenceElement **)&value;
    int id;
    if (!file.m_bLoading)
    {
        if (*element == 0)
            id = -1;
        else
            id = *(int *)((char *)*element + 8);
        if (file.Access(&id, 4) < 0)
        {
            SBString *error = file.GetError();
            SBAssert(0, "P:\\Robin Hood\\RHsequencemanager.cpp", 863, "Serialize failed reason is %s", error->m_chars ? error->m_chars : "");
            return false;
        }
    }
    else
    {
        if (file.Access(&id, 4) < 0)
        {
            SBString *error = file.GetError();
            SBAssert(0, "P:\\Robin Hood\\RHsequencemanager.cpp", 867, "Serialize failed reason is %s", error->m_chars ? error->m_chars : "");
            return false;
        }
        if (id == -1)
        {
            *element = 0;
            return true;
        }
        bool found = false;
        unsigned sequences = manager->m_4.Count();
        for (unsigned short i = 0; !found; ++i)
        {
            if (i >= (unsigned short)sequences)
                break;
            RHManagerSequenceView *sequence = (RHManagerSequenceView *)manager->m_4[i];
            unsigned elements = sequence->m_8.Count();
            for (unsigned short j = 0; !found; ++j)
            {
                if (j >= (unsigned short)elements)
                    break;
                RHSequenceElement *current = sequence->m_8.Get(j);
                if (*(int *)((char *)current + 8) == id)
                {
                    *element = current;
                    found = true;
                }
            }
        }
        if (!found)
        {
            *element = 0;
            SBAssert(1, "P:\\Robin Hood\\RHsequencemanager.cpp", 904,
                // STRING: GAME 0x006b76e0
                "GENERALMOBILMACHUNG ! Trying to serialize an unknown sequence element !");
            return false;
        }
    }
    return true;
}

#include "RHSequenceElementCalls.h"

// FUNCTION: GAME 0x0058ba60
void RHSequenceManager::FUN_0058ba60()
{
    while (m_28.Count() > 0)
    {
        RHSequenceElementCalls *element = (RHSequenceElementCalls *)((RHManagerListSeek<RHSequenceElement *, true, false, false> *)&m_28)->TakeFirst();
        element->FUN_00585570();
    }
}

// FUNCTION: GAME 0x0058bb80
void RHSequenceManager::FUN_0058bb80(RHSequenceElement *element)
{
    if (!((RHSequenceElementCalls *)element)->FUN_00585b70())
        m_28.push_back(element);
}

// STUB: GAME 0x0058bbe0
void RHSequenceManager::FUN_0058bbe0(RHElementActor *actor, int value)
{
    RHManagerList<RHSequenceElement *> &elements = m_28;
    unsigned short count = elements.Count();
    for (unsigned short i = 0; i < count; ++i)
    {
        RHSequenceElementCalls *element = (RHSequenceElementCalls *)elements[i];
        if (element->m_48 == actor)
        {
            element->Slot10(value);
            if (element->m_58 == 6)
            {
                ((RHManagerListSeek<RHSequenceElement *, true, true, true> *)&elements)->Remove(i);
                --i;
                --count;
            }
        }
    }
}

// FUNCTION: GAME 0x0058bd70
bool RHSequenceManager::FUN_0058bd70(void *actor, int command)
{
    unsigned count = m_28.Count();
    for (unsigned short i = 0; i < (unsigned short)count; ++i)
    {
        RHSequenceElementCalls *element = (RHSequenceElementCalls *)m_28[i];
        if (element->m_48 == actor && (command == 0 || element->m_10 == command))
            return true;
    }
    return false;
}

// TEMPLATE: GAME 0x0046eb30 FOLDED
// ?erase@?$list@PAVRHSequence@@V?$allocator@PAVRHSequence@@@std@@@std@@QAE?AViterator@12@V312@@Z

// STUB: GAME 0x0058bdd0
RHManagerOwnedSequenceList::~RHManagerOwnedSequenceList()
{
    typedef std::list<RHSequence *> List;
    for (cursor = List::begin(); cursor != List::end(); ++cursor)
        delete *cursor;
    Iterator (List::*eraseNode)(Iterator) = &List::erase;
    Iterator end = List::end();
    for (Iterator position = List::begin(); position != end;)
        (this->*eraseNode)(position++);
}

// FUNCTION: GAME 0x0058bed0
void RHManagerOwnedSequenceList::DeleteAll()
{
    typedef std::list<RHSequence *> List;
    Iterator end;
    for (cursor = List::begin(); end = List::end(), cursor != end; ++cursor)
        delete *cursor;
    List::clear();
}

void RHSequenceManager::Emit(SBFile &file)
{
    RHOrder *order = 0;
    RHSequenceElement *element = 0;
    RHSequence *sequence = 0;
    ((RHUnk0046eb30 *)&m_4)->FUN_0046eb20();
    Serialize(file);
    PreSerializePointer(file, &order);
    PreSerializePointer(file, &element, false);
    PreSerializePointer(file, &sequence);
    SetAllPreSerializedPointers();
    SerializeSequenceElementPointer(file, &element);
}

void EmitRHUnk0046eb30(RHUnk0046eb30 *list)
{
    list->FUN_0046eb20();
    list->FUN_0046eb70();
    list->FUN_0046eb80();
}
