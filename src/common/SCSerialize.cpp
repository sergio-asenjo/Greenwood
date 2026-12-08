#include "SBNullstr.h"
#include "SCSerialize.h"
#include "SBFile.h"
#include <new>
#include <string.h>

class SCGlobalStaticStorage
{
public:
    static std::string mstringPathAndFileName;
};

// GLOBAL: GAME 0x006c1978
std::string SCGlobalStaticStorage::mstringPathAndFileName;

// SYNTHETIC: GAME 0x0063c6a0
// $E22

// SYNTHETIC: GAME 0x0063c6d0
// $E23

typedef int SCSerializeSizeAssert[(sizeof(SCSerialize) == 0x10) ? 1 : -1];
typedef int SCSerializeObjectSizeAssert[(sizeof(SCSerializeUnkObject) == 0x6c) ? 1 : -1];
typedef int SCSerializeRecordSizeAssert[(sizeof(SCSerializeRecordValue) == 0x38) ? 1 : -1];
typedef int SCSerializeFunctionSizeAssert[(sizeof(SCSerializeUnk0063af90) == 0x44) ? 1 : -1];
typedef int SCSerializeNamedTypeSizeAssert[(sizeof(SCSerializeNamedType) == 0x34) ? 1 : -1];
typedef int SCSerializeNamedNodeSizeAssert[(sizeof(SCSerializeRecordNode<SCSerializeNamedType>) == 0x3c) ? 1 : -1];
typedef int SCSerializeValueNodeSizeAssert[(sizeof(SCSerializeRecordNode<SCSerializeRecordValue>) == 0x40) ? 1 : -1];
typedef int SCSerializeNamedListSizeAssert[(sizeof(SCSerializeRecordList<SCSerializeNamedType>) == 0x0c) ? 1 : -1];
typedef int SCSerializeValueListSizeAssert[(sizeof(SCSerializeRecordList<SCSerializeRecordValue>) == 0x0c) ? 1 : -1];
typedef int SCSerializePointerListSizeAssert[(sizeof(SCSerializeUnkList) == 0x0c) ? 1 : -1];
typedef int SCSerializeQuadListSizeAssert[(sizeof(SCSerializeUnkList00424340) == 0x0c) ? 1 : -1];
typedef int SCSerializeStringVectorSizeAssert[(sizeof(SCSerializeStringVector) == 0x10) ? 1 : -1];
typedef int SCSerializeVMQuadSizeAssert[(sizeof(VMQuad) == 12) ? 1 : -1];
typedef int SCSerializeVMQuadOperandsOffsetAssert[(offsetof(VMQuad, operands) == 4) ? 1 : -1];


void EmitSCSerialize(SCSerialize *serializer)
{
    serializer->Destroy();
    serializer->OpenSCB(0, false);
    serializer->CloseSCB();
    serializer->ReadSCB();
}

void EmitSCSerializeRecordValue(SCSerializeRecordValue *record)
{
    record->FUN_0063a5c0(0, false);
}

// FUNCTION: GAME 0x00639b40
SCSerialize::SCSerialize() : m_00(0)
{
}

// FUNCTION: GAME 0x00639b70
SCSerialize::~SCSerialize()
{
}

static inline void AppendSCRecordText(std::string &value, const char *text)
{
    value.append(text, std::char_traits<char>::length(text));
}

// STUB: GAME 0x0063a5c0
int SCSerializeRecordValue::FUN_0063a5c0(FILE *file, bool writing)
{
    int result;
    int length;
    char text[256];
    if (writing) {
        result = SCType::Serialize(file, writing);
        length = strlen(m_24.c_str());
        result += fwrite(&length, 1, 4, file);
        result += fwrite(m_24.c_str(), length, 1, file);
        result += fwrite(&m_34, 1, 4, file);
    } else {
        result = SCType::Serialize(file, false);
        result += fread(&length, 1, 4, file);
        result += fread(text, length, 1, file);
        result += fread(&m_34, 1, 4, file);
        text[length] = 0;
        AppendSCRecordText(m_24, text);
    }
    return result;
}

// SYNTHETIC: GAME 0x0063a920
// ??_GSCSerializeUnkObject@@UAEPAXI@Z

// TEMPLATE: GAME 0x00507630 FOLDED
// ?insert@?$vector@URHFramePoolBlock@@V?$allocator@URHFramePoolBlock@@@std@@@std@@QAEXPAURHFramePoolBlock@@IABU3@@Z

// TEMPLATE: GAME 0x00507630 FOLDED
// ?insert@?$vector@UVMQuad@@V?$allocator@UVMQuad@@@std@@@std@@QAEXPAUVMQuad@@IABU3@@Z

class RHUnk00597a70;
void FUN_0059fb00(RHUnk00597a70 **destination, RHUnk00597a70 *const &value);

namespace std {
template<> inline string &string::operator+=(const char *text)
{
    size_type count = strlen(text);
    if (npos - _Len <= count)
        _Xlen();
    size_type length;
    if (0 < count && _Grow(length = _Len + count)) {
        traits_type::copy(_Ptr + _Len, text, count);
        traits_type::assign(_Ptr[_Len = length], char(0));
    }
    return *this;
}
}

template <class Record>
inline void AppendSCRecord(SCSerializeUnkList &list, Record &record)
{
    RHScriptNode *head = list.m_head;
    RHScriptNode *node = ((RHUnk0046eb30 *)&list)->Unk0059f720(head, head->prev);
    head->prev = node;
    node->prev->next = node;
    FUN_0059fb00((RHUnk00597a70 **)&node->data, (RHUnk00597a70 *const &)record);
    ++list.m_count;
}

// STUB: GAME 0x0063a940
int SCSerializeUnkObject::FUN_0063a940(FILE *file, bool writing)
{
    int result;
    if (writing) {
        int length;
        int count;
        length = strlen(m_04.c_str());
        result = fwrite(&length, 1, 4, file);
        result += fwrite(m_04.c_str(), length, 1, file);
        length = strlen(m_14.c_str());
        result += fwrite(&length, 1, 4, file);
        result += fwrite(m_14.c_str(), length, 1, file);
        count = m_28.m_count;
        result += fwrite(&count, 1, 4, file);
        result += fwrite(&m_24, 1, 4, file);
        SCSerializeUnkNode *head = (SCSerializeUnkNode *)m_28.m_head;
        for (SCSerializeUnkNode *node = head->m_next; node != (SCSerializeUnkNode *)m_28.m_head; node = node->m_next)
            ((SCSerializeRecordValue *)node->m_object)->FUN_0063a5c0(file, writing);
        count = m_34.m_count;
        result += fwrite(&count, 1, 4, file);
        head = (SCSerializeUnkNode *)m_34.m_head;
        for (node = head->m_next; node != (SCSerializeUnkNode *)m_34.m_head; node = node->m_next)
            result += ((SCSerializeUnk0063af90 *)node->m_object)->FUN_0063b070(file, writing);
        count = m_40.m_count;
        result += fwrite(&count, 1, 4, file);
        head = (SCSerializeUnkNode *)m_40.m_head;
        for (node = head->m_next; node != (SCSerializeUnkNode *)m_40.m_head; node = node->m_next)
            ((SCQuad *)&node->m_object)->Serialize(file, writing, true);
    } else {
        int index;
        int count;
        int length;
        char text[256];
        result = fread(&length, 1, 4, file);
        result += fread(text, length, 1, file);
        text[length] = 0;
        m_04 += text;
        result += fread(&length, 1, 4, file);
        result += fread(text, length, 1, file);
        text[length] = 0;
        reinterpret_cast<std::string &>(m_14) += text;
        result += fread(&count, 1, 4, file);
        result += fread(&m_24, 1, 4, file);
        union {
            SCSerializeRecordValue *field;
            SCSerializeUnk0063af90 *method;
        } record;
        for (index = 0; index < count; ++index) {
            record.field = new SCSerializeRecordValue;
            record.field->FUN_0063a5c0(file, false);
            AppendSCRecord(m_28, record.field);
        }
        result += fread(&count, 1, 4, file);
        for (index = 0; index < count; ++index) {
            record.method = new SCSerializeUnk0063af90;
            record.method->FUN_0063b070(file, false);
            AppendSCRecord(m_34, record.method);
        }
        result += fread(&count, 1, 4, file);
        std::vector<VMQuad> &quads = m_4c;
        VMQuad value;
        if (quads.size() < (unsigned)count) {
            void (std::vector<VMQuad>::*insert)(VMQuad *, unsigned, const VMQuad &) = &std::vector<VMQuad>::insert;
            (quads.*insert)(quads.end(), count - quads.size(), value);
        } else if ((unsigned)count < quads.size()) {
            VMQuad *(std::vector<VMQuad>::*erase)(VMQuad *, VMQuad *) = &std::vector<VMQuad>::erase;
            (quads.*erase)(quads.begin() + count, quads.end());
        }
        unsigned byteOffset = 0;
        for (index = 0; index < count; ++index, byteOffset += sizeof(VMQuad)) {
            result += fread(reinterpret_cast<unsigned char *>(m_4c.begin()) + byteOffset, sizeof(value.opcode), 1, file);
            result += fread(reinterpret_cast<unsigned char *>(m_4c.begin()) + byteOffset + offsetof(VMQuad, operands),
                sizeof(value.operands), 1, file);
        }
    }
    return result;
}

// SYNTHETIC: GAME 0x0063af70
// SCSerializeUnk0063af90::`scalar deleting destructor'

namespace std {
template<> inline string &string::append(const char *text)
{
    size_type length = traits_type::length(text);
    const size_type count = length;
    if (npos - _Len <= length)
        _Xlen();
    if (0 < length) {
        length += _Len;
        if (length > max_size())
            _Xlen();
        if (_Ptr && _Refcnt(_Ptr) != 0 && _Refcnt(_Ptr) != _FROZEN) {
            if (!length) {
                --_Refcnt(_Ptr);
                _Ptr = 0;
                _Len = 0;
                _Res = 0;
                return *this;
            }
            _Copy(length);
        } else if (!length) {
            if (_Ptr) {
                void (string::*finish)(size_type) = &string::_Eos;
                (this->*finish)(0);
            }
            return *this;
        } else if (_Res < length) {
            _Copy(length);
        }
        traits_type::copy(_Ptr + _Len, text, count);
        _Eos(length);
    }
    return *this;
}
}

// STUB: GAME 0x0063b070
int SCSerializeUnk0063af90::FUN_0063b070(FILE *file, bool writing)
{
    int result;
    if (writing) {
        int length = strlen(m_04.c_str());
        result = fwrite(&length, 1, 4, file);
        result += fwrite(m_04.c_str(), length, 1, file);
        result += fwrite(&m_14, 1, 4, file);
        result += fwrite(&m_18, 1, 4, file);
        result += fwrite(&m_1c, 1, 4, file);
        result += fwrite(&m_20, 1, 4, file);
        result += fwrite(&m_30, 1, 4, file);
        result += fwrite(&m_34, 1, 4, file);
    } else {
        char text[256];
        int length;
        result = fread(&length, 1, 4, file);
        result += fread(text, length, 1, file);
        text[length] = 0;
        m_04.append(text);
        result += fread(&m_14, 1, 4, file);
        result += fread(&m_18, 1, 4, file);
        result += fread(&m_1c, 1, 4, file);
        result += fread(&m_20, 1, 4, file);
        result += fread(&m_30, 1, 4, file);
        result += fread(&m_34, 1, 4, file);
    }
    return result;
}

// FUNCTION: GAME 0x0063b2d0
int SCSerialize::Serialize(bool writing)
{
    int result;
    if (writing) {
        float version = 1.5f;
        int count = m_objects.size();
        result = fwrite(
            // STRING: GAME 0x006be350
            "SBSCRIPT", 8, 1, m_00);
        result += fwrite(&version, 1, 4, m_00);
        result += fwrite(&count, 1, 4, m_00);
        for (std::list<SCSerializeUnkObject *>::iterator it = m_objects.begin(); it != m_objects.end(); ++it)
            (*it)->FUN_0063a940(m_00, writing);
    } else {
        char tag[9];
        float version;
        int count;
        result = fread(tag, 8, 1, m_00);
        result += fread(&version, 1, 4, m_00);
        result += fread(&count, 1, 4, m_00);
        tag[8] = 0;
        if (strcmp(tag, "SBSCRIPT") != 0) {
            SBAssert(1,
                // STRING: GAME 0x006be2bc
                "P:\\Robin Hood\\VirtualMachine\\SCSerialize.cpp", 0x129,
                // STRING: GAME 0x006be320
                "Trying to load a corrupted file script file\n");
            return result;
        }
        if (version != 1.5f) {
            SBAssert(1, "P:\\Robin Hood\\VirtualMachine\\SCSerialize.cpp", 0x12f,
                // STRING: GAME 0x006be2ec
                "File version of .scb not good expecting %f got %f.\n", 1.5, (double)version);
            return result;
        }
        for (int index = 0; index < count; ++index) {
            SCSerializeUnkObject *object = new SCSerializeUnkObject;
            result += object->FUN_0063a940(m_00, false);
            m_objects.push_back(object);
        }
    }
    return result;
}

// FUNCTION: GAME 0x0063b5c0
bool SCSerialize::Destroy()
{
    while (!m_objects.empty()) {
        delete m_objects.back();
        m_objects.pop_back();
    }
    return true;
}

// FUNCTION: GAME 0x0063b610
bool SCSerialize::OpenSCB(const char *name, bool reading)
{
    char path[128];
    strcpy(path, name);
    strcat(path,
        // STRING: GAME 0x006be3d4
        ".scb");
    if (reading)
        m_00 = fopen(path,
            // STRING: GAME 0x006b9db4
            "rb");
    else
        m_00 = fopen(path,
            // STRING: GAME 0x006be3d0
            "w+b");
    if (m_00 == 0) {
        if (reading)
            printf(
                // STRING: GAME 0x006be398
                "SCSerialize::OpenSCB: Could not open input file(.scb)\n");
        else
            printf(
                // STRING: GAME 0x006be35c
                "SCSerialize::OpenSCB: Could not create output file(.scb)\n");
        return false;
    }
    return true;
}

// FUNCTION: GAME 0x0063b6f0
bool SCSerialize::CloseSCB()
{
    if (fclose(m_00) != 0)
        return false;
    return true;
}

// FUNCTION: GAME 0x0063b710
int SCSerialize::ReadSCB()
{
    return Serialize(false);
}

// FUNCTION: GAME 0x0063b780
SCSerializeUnk0063b780::~SCSerializeUnk0063b780()
{
}

void EmitSCSerializeRecords(SCSerializeUnk0063af90 *records, SCSerializeUnk0063b780 *record)
{
    records->FUN_0063b070(0, false);
    records->SCSerializeUnk0063af90::~SCSerializeUnk0063af90();
    record->~SCSerializeUnk0063b780();
}

template <class Value>
inline SCSerializeRecordIterator<Value> SCSerializeRecordIterator<Value>::operator++(int)
{
    SCSerializeRecordIterator previous = *this;
    node = node->next;
    return previous;
}

template <class Value>
inline SCSerializeRecordIterator<Value> SCSerializeRecordList<Value>::Erase(SCSerializeRecordIterator<Value> position)
{
    SCSerializeRecordNode<Value> *node = (position++).node;
    node->previous->next = node->next;
    node->next->previous = node->previous;
    SCSerializeNamedType &value = node->value;
    value.~SCSerializeNamedType();
    operator delete(node);
    --count;
    return position;
}

template <class Value>
SCSerializeRecordNode<Value> *SCSerializeRecordList<Value>::BuyNode(SCSerializeRecordNode<Value> *next, SCSerializeRecordNode<Value> *previous)
{
    SCSerializeRecordNode<Value> *node = (SCSerializeRecordNode<Value> *)operator new(sizeof(SCSerializeRecordNode<Value>));
    node->next = next != 0 ? next : node;
    node->previous = previous != 0 ? previous : node;
    return node;
}

void EmitSCSerializeRecordList(SCSerializeRecordList<SCSerializeNamedType> *records)
{
    records->~SCSerializeRecordList();
}

// TEMPLATE: GAME 0x0063b800
// ?BuyNode@?$SCSerializeRecordList@VSCSerializeNamedType@@@@QAEPAU?$SCSerializeRecordNode@VSCSerializeNamedType@@@@PAU2@0@Z

// TEMPLATE: GAME 0x0063b830
// ?BuyNode@?$SCSerializeRecordList@VSCSerializeRecordValue@@@@QAEPAU?$SCSerializeRecordNode@VSCSerializeRecordValue@@@@PAU2@0@Z

// TEMPLATE: GAME 0x0063b720
// ??1?$SCSerializeRecordList@VSCSerializeNamedType@@@@QAE@XZ

// TEMPLATE: GAME 0x0063b860 FOLDED
// ?Erase@?$SCSerializeRecordList@VSCSerializeNamedType@@@@QAE?AU?$SCSerializeRecordIterator@VSCSerializeNamedType@@@@U2@@Z

// TEMPLATE: GAME 0x0063b860 FOLDED
// ?Erase@?$SCSerializeRecordList@VSCSerializeRecordValue@@@@QAE?AU?$SCSerializeRecordIterator@VSCSerializeRecordValue@@@@U2@@Z

void EmitSCSerializeRecordErase(SCSerializeRecordList<SCSerializeNamedType> *records, SCSerializeRecordIterator<SCSerializeNamedType> position)
{
    SCSerializeRecordIterator<SCSerializeNamedType> (SCSerializeRecordList<SCSerializeNamedType>::*erase)(SCSerializeRecordIterator<SCSerializeNamedType>) = &SCSerializeRecordList<SCSerializeNamedType>::Erase;
    (records->*erase)(position);
}

void EmitSCSerializeRecordNodeAllocation(SCSerializeRecordList<SCSerializeNamedType> *named, SCSerializeRecordList<SCSerializeRecordValue> *value)
{
    SCSerializeRecordNode<SCSerializeNamedType> *(SCSerializeRecordList<SCSerializeNamedType>::*buyNamed)(SCSerializeRecordNode<SCSerializeNamedType> *, SCSerializeRecordNode<SCSerializeNamedType> *) = &SCSerializeRecordList<SCSerializeNamedType>::BuyNode;
    (named->*buyNamed)(0, 0);
    SCSerializeRecordNode<SCSerializeRecordValue> *(SCSerializeRecordList<SCSerializeRecordValue>::*buyValue)(SCSerializeRecordNode<SCSerializeRecordValue> *, SCSerializeRecordNode<SCSerializeRecordValue> *) = &SCSerializeRecordList<SCSerializeRecordValue>::BuyNode;
    (value->*buyValue)(0, 0);
}

void EmitSCSerializeRecordValueErase(SCSerializeRecordList<SCSerializeRecordValue> *value, SCSerializeRecordIterator<SCSerializeRecordValue> position)
{
    SCSerializeRecordIterator<SCSerializeRecordValue> (SCSerializeRecordList<SCSerializeRecordValue>::*erase)(SCSerializeRecordIterator<SCSerializeRecordValue>) = &SCSerializeRecordList<SCSerializeRecordValue>::Erase;
    (value->*erase)(position);
}
