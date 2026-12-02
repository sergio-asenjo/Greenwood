#ifndef RHPATCH_H
#define RHPATCH_H

#include "RHSector.h"
#include "RHEngine.h"
#include "RHPatchClass.h"

class RHProfileFile
{
public:
    int FUN_005f5370(int offset, int origin);
};

class RHSequenceElement;
class RHSeqList
{
public:
    static void CopyData(RHSequenceElement **destination, RHSequenceElement *const *source);
};

#include "RHScriptListCore.h"

struct RHTitbitNode;
#include "RHTitbitsCore.h"

class RHPatchDoorCalls
{
public:
    void FUN_0051b660();
};

extern RHEngine *g_pEngine;

#endif
