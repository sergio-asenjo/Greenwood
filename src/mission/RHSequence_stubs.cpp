// Stub definitions for the external symbols RHSequence.cpp calls.
//
// These are NOT decompiled implementations; they only give the linker a local
// target so the calls in RHSequence::Serialize are direct `call rel32`
// (matching the original shape) instead of unresolved externals. They live in a
// separate translation unit so VC6 cannot inline them into the matched function
// (Hard rule 5: the element ctor/dtor must not be visible at the `new` site).
//
// SBFile::Access / SBFile::GetError / SBAssert are defined once in
// RHSword_stubs.cpp; RHSerializeName once in RHElementObject_stubs.cpp;
// operator new once (LIBRARY seed) in crt_stubs.cpp. This TU only defines the
// new targets.

#include "SBNullstr.h"
#include "RHSequence.h"

struct RHSequenceListNode
{
    RHSequenceListNode *next;
    RHSequenceListNode *previous;
    RHSequence *value;
};

// TEMPLATE: GAME 0x00424410 FOLDED
// ?insert@RHUnkListSeq@@QAE?AVRHSeqIter@@V2@ABQAVRHSequence@@@Z
RHSeqIter RHUnkListSeq::insert(RHSeqIter pos, RHSequence *const &value)
{
    RHSequenceListNode *next = (RHSequenceListNode *)pos.m_p;
    RHSequenceListNode *previous = next->previous;
    RHSequenceListNode *node = (RHSequenceListNode *)operator new(sizeof(RHSequenceListNode));
    node->next = next ? next : node;
    node->previous = previous ? previous : node;
    next->previous = node;
    node->previous->next = node;
    new (&node->value) RHSequence *(value);
    ++m_8;
    return RHSeqIter(node);
}
