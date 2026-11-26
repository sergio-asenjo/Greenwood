#ifndef RHRECONNAISSANCEREPORT_H
#define RHRECONNAISSANCEREPORT_H
#include "SBList.h"

#include "RHOrder.h"

#include "RHPathGeometryCalls.h"
class RHFastFindGrid;
extern RHFastFindGrid *g_unk0x6c0a9c;

class RHReconnaissanceEngine
{
public:
    bool Unk004c3cb0(SBFile &file, void *&value);
};

class RHReconnaissanceReport
{
public:
    bool Serialize(SBFile &file);
    void Emit(SBFile &file);

    char m_0[8]; // +0x00
    void *m_8; // +0x08
    int m_c; // +0x0c
    int m_10; // +0x10
    SBList<RHElement *> m_14; // +0x14
    void *m_38; // +0x38
    char m_3c; // +0x3c
};

#endif
