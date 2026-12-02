#ifndef RHSCRIPTPOSITIONLIST_H
#define RHSCRIPTPOSITIONLIST_H

struct RHScriptNode;
struct RHUnk00571160Position;

class RHScriptPositionList
{
public:
    RHScriptNode *Unk004242b0(RHScriptNode *next, RHScriptNode *previous);
    static void Unk00588190(RHUnk00571160Position *destination, const RHUnk00571160Position *source);
};

#endif
