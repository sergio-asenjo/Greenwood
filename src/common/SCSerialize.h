#ifndef SCSERIALIZE_H
#define SCSERIALIZE_H

#include <stdio.h>
#include "SB.h"
#include "RHCivilianProfile.h"
#include "RHArtificialIntelligence.h"
#include "RHTitbitsCore.h"
#include <list>
#include "SCType.h"
#include "SCQuad.h"
#include <vector>

class SCSerializeNamedType : public SCType
{
public:
    __forceinline explicit SCSerializeNamedType(const std::allocator<char> &allocator = std::allocator<char>())
        : SCType(allocator), m_24(allocator) {}
    ~SCSerializeNamedType();
    std::string m_24;
};

class SCSerializeRecordValue : public SCSerializeNamedType
{
public:
    ~SCSerializeRecordValue();
    int FUN_0063a5c0(FILE *file, bool writing);
    unsigned m_34;
};

template <class Value>
struct SCSerializeRecordNode
{
    SCSerializeRecordNode *next;
    SCSerializeRecordNode *previous;
    Value value;
};

template <class Value>
struct SCSerializeRecordIterator
{
    SCSerializeRecordNode<Value> *node;
    SCSerializeRecordIterator(SCSerializeRecordNode<Value> *value) : node(value) {}
    SCSerializeRecordIterator operator++(int);
};

template <class Value>
class SCSerializeRecordList
{
public:
    __forceinline SCSerializeRecordList()
    {
        std::allocator<char> value;
        *(char *)&allocator = *(const char *)&value;
        typedef SCSerializeRecordNode<Value> Node;
        Node *(SCSerializeRecordList::*buy)(Node *, Node *) = &SCSerializeRecordList::BuyNode;
        head = (this->*buy)(0, 0);
        count = 0;
    }
    inline ~SCSerializeRecordList();
    SCSerializeRecordNode<Value> *BuyNode(SCSerializeRecordNode<Value> *next, SCSerializeRecordNode<Value> *previous);
    inline SCSerializeRecordIterator<Value> Erase(SCSerializeRecordIterator<Value> position);
    unsigned allocator;
    SCSerializeRecordNode<Value> *head;
    unsigned count;
};

template <class Value>
inline SCSerializeRecordList<Value>::~SCSerializeRecordList()
{
    SCSerializeRecordNode<Value> *stop = head;
    SCSerializeRecordNode<Value> *current = stop->next;
    while (current != stop)
    {
        SCSerializeRecordNode<Value> *removed = current;
        current = current->next;
        Erase(SCSerializeRecordIterator<Value>(removed));
    }
    std::allocator<SCSerializeRecordNode<Value> > allocator;
    allocator.deallocate(head, 1);
    head = 0;
    count = 0;
}

class SCSerializeUnk0063b780
{
public:
    ~SCSerializeUnk0063b780();
    unsigned char m_00[8];
    std::list<unsigned> m_08;
    std::string m_14;
    unsigned char m_24[0x10];
};

// VTABLE: GAME 0x0067bbd0
class SCSerializeUnk0063af90
{
public:
    SCSerializeUnk0063af90() {}
    virtual ~SCSerializeUnk0063af90();
    int FUN_0063b070(FILE *file, bool writing);
    std::string m_04;
    int m_14;
    int m_18;
    int m_1c;
    int m_20;
    SCSerializeRecordList<SCSerializeNamedType> m_24;
    int m_30;
    int m_34;
    SCSerializeRecordList<SCSerializeRecordValue> m_38;
};


// SIZE 0x0c
class SCSerializeUnkList
{
public:
    explicit SCSerializeUnkList(const std::allocator<char> &allocator = std::allocator<char>())
    {
        m_allocator = *(const char *)&allocator;
        m_head = ((RHUnk0046eb30 *)this)->Unk0059f720(0, 0);
        m_count = 0;
    }
    inline ~SCSerializeUnkList();
    char m_allocator; // 0x00
    RHScriptNode *m_head; // 0x04
    int m_count; // 0x08
};

// SIZE 0x0c
class SCSerializeUnkList00424340
{
public:
    explicit SCSerializeUnkList00424340(const std::allocator<char> &allocator = std::allocator<char>())
    {
        m_allocator = *(const char *)&allocator;
        m_head = ((RHArtificialIntelligenceStimulusList *)this)->Unk00424340(0, 0);
        m_count = 0;
    }
    inline ~SCSerializeUnkList00424340();
    char m_allocator; // 0x00
    RHArtificialIntelligenceStimulusNode *m_head; // 0x04
    int m_count; // 0x08
};

class SCSerializeStringVector : public std::vector<std::string>
{
public:
    explicit SCSerializeStringVector(const std::allocator<std::string> &allocator);
    ~SCSerializeStringVector() {}
};

// SIZE 0x6c
// VTABLE: GAME 0x0067bbcc
class SCSerializeUnkObject
{
public:
    SCSerializeUnkObject() : m_5c(std::allocator<std::string>()) {}
    virtual ~SCSerializeUnkObject(); // vtable+0x00
    int FUN_0063a940(FILE *, bool);
    std::string m_04; // 0x04
    RHProfileText m_14; // 0x14
    int m_24; // 0x24
    SCSerializeUnkList m_28; // 0x28
    SCSerializeUnkList m_34; // 0x34
    SCSerializeUnkList00424340 m_40; // 0x40
    std::vector<VMQuad> m_4c; // 0x4c
    SCSerializeStringVector m_5c; // 0x5c
};

// SIZE 0x0c
struct SCSerializeUnkNode
{
    SCSerializeUnkNode *m_next; // 0x00
    SCSerializeUnkNode *m_previous; // 0x04
    SCSerializeUnkObject *m_object; // 0x08
};

inline SCSerializeUnkList::~SCSerializeUnkList()
{
    RHTitbitNode *last;
    ((RHTitbitList *)this)->Clear(&last,
        (RHTitbitNode *)((SCSerializeUnkNode *)m_head)->m_next,
        (RHTitbitNode *)m_head);
    operator delete(m_head);
    m_head = 0;
    m_count = 0;
}

inline SCSerializeUnkList00424340::~SCSerializeUnkList00424340()
{
    RHTitbitNode *last;
    ((RHTitbitList *)this)->Clear(&last,
        (RHTitbitNode *)m_head->m_next, (RHTitbitNode *)m_head);
    operator delete(m_head);
    m_head = 0;
    m_count = 0;
}

// SIZE 0x10
class SCSerialize
{
public:
    SCSerialize();
    ~SCSerialize();
    FILE *m_00; // 0x00
    std::list<SCSerializeUnkObject *> m_objects; // 0x04

    bool Destroy();
    bool OpenSCB(const char *, bool);
    bool CloseSCB();
    int ReadSCB();
    int Serialize(bool);
};

#endif
