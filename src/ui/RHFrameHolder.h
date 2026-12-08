#ifndef RHFRAMEHOLDER_H
#define RHFRAMEHOLDER_H

#include "SB.h"
#include "Decomp.h"
#include <map>
#include <string>
#include <vector>

template <>
std::map<unsigned short, unsigned short>::_Pairib
std::map<unsigned short, unsigned short>::insert(const value_type &value);

#include "SBGeoPoint2D.h"
#include "SBGeoVector2D.h"

class RHMobileVectorArray;
class SBResourceManager;

#include "RHFrameHolderRowMap.h"

#include "RHUnk005f4fc0.h"

class RHEngine;

extern RHEngine *g_pEngine;
bool FUN_005f6400(const std::string &);

// SIZE 0x14
struct RHFrameHolderRecord
{
    unsigned short m_width; // 0x00
    unsigned short m_height; // 0x02
    unsigned long m_size; // 0x04
    unsigned long m_data; // 0x08
    unsigned long m_bankSource; // 0x0c
    bool m_10; // 0x10
    unsigned short m_12; // 0x12
};

// SIZE 0x10
class RHUnk00506e00 : public std::vector<RHFrameHolderRecord>
{
    friend class RHFrameHolder;
    friend class RHSpriteFrameCalls;
public:
    unsigned int FUN_00506e00() const;
    RHFrameHolderRecord *FUN_00507320(RHFrameHolderRecord *, RHFrameHolderRecord *);
    void FUN_00507020(RHFrameHolderRecord *, unsigned int, const RHFrameHolderRecord &);
    RHFrameHolderRecord *Copy(const RHFrameHolderRecord *first, const RHFrameHolderRecord *last, RHFrameHolderRecord *output)
    {
        for (; first != last; ++output, ++first)
            allocator.construct(output, *first);
        return output;
    }
    void Fill(RHFrameHolderRecord *first, unsigned int count, const RHFrameHolderRecord &value)
    {
        for (; count > 0; --count, ++first)
            allocator.construct(first, value);
    }
    void Destroy(RHFrameHolderRecord *first, RHFrameHolderRecord *last)
    {
        for (; first != last; ++first)
            allocator.destroy(first);
    }
    unsigned int Size() const { return _First == 0 ? 0 : _Last - _First; }
};

#include "RHFrameDictionary.h"
#include <vector>

// SIZE 0x10
class RHUnk005051a0Array : public std::vector<RHUnk005068e0>
{
    friend class RHFrameHolder;
public:
    void FUN_00506e30();
    static unsigned int Size(const std::vector<RHUnk005068e0> &array)
    {
        return array.*(&RHUnk005051a0Array::_First) == 0 ? 0 :
            array.*(&RHUnk005051a0Array::_Last) - array.*(&RHUnk005051a0Array::_First);
    }
};

// SIZE 0x10
class RHFrameHolderFrameArray : public RHUnk00506e00
{
public:
    RHFrameHolderRecord &operator[](unsigned long index) { return _First[index]; }
    void Resize(unsigned int count)
    {
        if (Size() < count)
        {
            RHFrameHolderRecord *position = _Last;
            FUN_00507020(position, count - FUN_00506e00(), RHFrameHolderRecord());
        }
        else if (count < FUN_00506e00())
            FUN_00507320(begin() + count, end());
    }
};

#include "RHFrameMemoryPool.h"
#include "RHFrameHolderStringMap.h"

#include "RHUnk00641782.h"

// SIZE 0x10
class RHUnk00507500
{
public:
    RHUnk00507500(const std::less<unsigned short> &compare = std::less<unsigned short>(), const std::allocator<unsigned short> &allocator = std::allocator<unsigned short>())
        : m_allocator(allocator), m_comparator(compare), m_multi(false) { FUN_00509030(); }
    ~RHUnk00507500();
    struct Node;
    struct ConstIterator
    {
        ConstIterator() {}
        ConstIterator(Node *node) : m_node(node) {}
        Node *m_node; // 0x00
    };
    struct Iterator : public ConstIterator
    {
        Iterator() {}
        Iterator(Node *node) : ConstIterator(node) {}
        void FUN_00509a80();
        Iterator operator++(int) { Iterator previous = *this; FUN_00509a80(); return previous; }
    };
    Node *&Root() { return Parent(m_head); }
    Node *&Leftmost() { return Left(m_head); }
    Node *&Rightmost() { return Right(m_head); }
    Iterator begin();
    Iterator end() { return Iterator(m_head); }
    Iterator FUN_00507500(Iterator, Iterator);
    Iterator FUN_00508a80(Iterator);
    static Node *&Parent(Node *node);
    static Node *&Right(Node *node);
    static Node *&Left(Node *node);
    static undefined4 &Color(Node *node);
    void Lrotate(Node *);
    void Rrotate(Node *);
    void FUN_00508fa0(Node *);
    void FUN_00509030();
    std::allocator<unsigned short> m_allocator; // 0x00
    std::less<unsigned short> m_comparator; // 0x01
    Node *m_head; // 0x04
    undefined m_multi; // 0x08
    unsigned int m_size; // 0x0c
};

class RHUnk005074d0
{
public:
    RHUnk005074d0(const std::less<unsigned short> &compare = std::less<unsigned short>(),
        const std::allocator<unsigned short> &allocator = std::allocator<unsigned short>())
        : m_tree(compare, allocator) {}
    struct Value
    {
        Value(const unsigned short &key, const unsigned short &value) : m_key(key), m_value(value) {}
        unsigned short m_key;
        unsigned short m_value;
    };
    typedef RHUnk00507500::Node Node;
    struct Iterator
    {
        Iterator() {}
        Iterator(Node *node) : m_node(node) {}
        Value &operator*() const;
        void FUN_005099c0();
        Node *m_node;
    };
    typedef std::pair<Iterator, bool> Pair;
    typedef Pair TreePair;
    unsigned short &operator[](const unsigned short &key)
    {
        Iterator position = FUN_005074d0(Value(key, 0)).first;
        return (*position).m_value;
    }
    Pair FUN_005074d0(const Value &);
private:
    TreePair FUN_00508950(const Value &);
    Iterator FUN_005094a0(Node *, Node *, const Value &);
    RHUnk00507500 m_tree;
};

struct RHUnk00507500::Node
{
    Node *m_left;
    Node *m_parent;
    Node *m_right;
    RHUnk005074d0::Value m_pair;
    undefined4 m_color;
};

inline RHUnk00507500::Node *&RHUnk00507500::Parent(Node *node) { return node->m_parent; }
inline RHUnk00507500::Node *&RHUnk00507500::Right(Node *node) { return node->m_right; }
inline RHUnk00507500::Node *&RHUnk00507500::Left(Node *node) { return node->m_left; }
inline undefined4 &RHUnk00507500::Color(Node *node) { return node->m_color; }
inline RHUnk005074d0::Value &RHUnk005074d0::Iterator::operator*() const { return m_node->m_pair; }

#include "SBDrawManagerCore.h"
#include "SBDrawViewport.h"

class SBDrawViewport;
struct RHConsoleBlockMap;

// VTABLE: GAME 0x00678b5c
// SIZE 0xec
class RHFrameHolder
{
public:
    RHFrameHolder();
    virtual ~RHFrameHolder(); // vtable+0x00
    bool InitializeSpriteBank();
    bool FUN_00506b10(SBFile *file);
    unsigned long AddRowFromResource(SBResourceManager *, unsigned long, unsigned short &, RHMobileVectorArray &);
    unsigned long FUN_00505980(unsigned long, unsigned long &, unsigned short &, unsigned short &, long &, long &);
    unsigned short FUN_005051a0(unsigned short, SBFile &);
    void FUN_00504c50(unsigned long, unsigned short, unsigned short, unsigned short, unsigned short);
    void FUN_00504bd0(unsigned long, unsigned short, unsigned short, unsigned short, unsigned short);
    void FUN_00504b10(unsigned long, unsigned long, unsigned short);
    void ApplyFogEffect(unsigned short *, unsigned long, unsigned short, unsigned short);
    unsigned long FUN_00504cd0(SBDrawViewport &, unsigned long, int);
    unsigned long FUN_00504eb0(SBDrawViewport &, unsigned long, int);
    unsigned long FUN_00504f70(SBDrawViewport &, unsigned long, unsigned long, int);
    void FUN_005050a0(unsigned short *, unsigned long *, unsigned short, unsigned short, unsigned short, unsigned short, int);
    bool FUN_00504660(unsigned long);
    unsigned long FUN_00504600(unsigned long);
    bool FUN_005058a0(unsigned long);
    unsigned short FUN_00504680(unsigned long);
    unsigned short FUN_005046a0(unsigned long);
    unsigned short FUN_005046c0(unsigned long);
    void FUN_00506120();
    bool FUN_00506070(RHConsoleBlockMap *information);
    bool FUN_00506160(SBFile &file);
    void DumpOneDictionary();
    RHUnk005068e0 *FUN_00505170(unsigned long);
    void Emit(SBResourceManager *, RHMobileVectorArray &);
    SBDrawManager *&Draw() { return m_drawManager; }
    unsigned short BlitOpacity() const { return m_48; }
    void SetBlitOpacity(unsigned short opacity) { m_48 = opacity; }
    void SetValue4a(unsigned short value) { m_4a = value; }

    SBDrawManager *m_drawManager;
    RHFrameHolderFrameArray m_frames; // 0x08
    std::vector<RHUnk005068e0> m_dictionaries; // 0x18
    std::vector<RHUnk005068e0> m_nightDictionaries;
    std::vector<RHUnk005068e0> m_fogDictionaries;
    unsigned short m_48;
    unsigned short m_4a;
    RHFrameHolderRowMap m_rows; // [0x4c]: tree head +0x50
    RHUnk005f4fc0 m_bank; // [0x5c, 0xb4)
    unsigned long m_b4; // [0xb4]: index header
    unsigned long m_b8;
    unsigned long m_bc;
    RHFrameMemoryPool m_pool;
    RHFrameHolderStringMap m_names;
    bool m_e8; // [0xe8]: bank-open fallback
};

#endif
