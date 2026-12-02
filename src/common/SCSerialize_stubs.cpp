#include "SBNullstr.h"
#include "SCSerialize.h"

// TEMPLATE: GAME 0x0057c9c0 FOLDED
// ??Eiterator@?$list@PAVSCFunctionArg@@V?$allocator@PAVSCFunctionArg@@@std@@@std@@QAE?AV012@H@Z

// TEMPLATE: GAME 0x0059fba0 FOLDED
// ??0?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@ABV?$allocator@D@1@@Z

// TEMPLATE: GAME 0x0059fba0 FOLDED
// ??0?$vector@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V?$allocator@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@2@@std@@QAE@ABV?$allocator@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@1@@Z

// TEMPLATE: GAME 0x0059fba0 FOLDED
// ??0SCSerializeStringVector@@QAE@ABV?$allocator@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@std@@@Z
SCSerializeStringVector::SCSerializeStringVector(const std::allocator<std::string> &allocator)
    : std::vector<std::string>(allocator)
{
}

// STUB: GAME 0x0063a790
SCSerializeUnkObject::~SCSerializeUnkObject()
{
    while (m_34.m_count != 0) {
        delete (SCSerializeUnk0063af90 *)((SCSerializeUnkNode *)m_34.m_head)->m_previous->m_object;
        ((RHUnk0046eb30 *)&m_34)->erase(RHScriptIter((RHScriptNode *)((SCSerializeUnkNode *)m_34.m_head)->m_previous));
    }
}

// FUNCTION: GAME 0x0063af90
SCSerializeUnk0063af90::~SCSerializeUnk0063af90()
{
}

SCSerializeRecordValue::~SCSerializeRecordValue() {}

// FUNCTION: GAME 0x0063b8a0
SCSerializeNamedType::~SCSerializeNamedType() {}
