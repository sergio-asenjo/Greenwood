#ifndef RH_ACTOR_TRANSLATION_SEQUENCE_CALLS_H
#define RH_ACTOR_TRANSLATION_SEQUENCE_CALLS_H

#include "SBList.h"
#include "RHSequenceGenericCalls.h"

class RHOrder;

class RHActorTranslationSequenceCalls : public RHUnk00584d60
{
public:
    virtual void V04() = 0;
    virtual void V08() = 0;
    virtual void V0c(int value, bool mode) = 0;
    virtual void V10() = 0;
    virtual void V14() = 0;
    virtual void V18() = 0;
    virtual void V1c() = 0;
    virtual void V20() = 0;
    virtual void V24(int value) = 0;
};

#endif
