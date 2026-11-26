#include "SBNullstr.h"
#include "RHReconnaissanceReport.h"

// TEMPLATE: GAME 0x0044e8b0 FOLDED
// ?erase@?$list@PAVRHElement@@V?$allocator@PAVRHElement@@@std@@@std@@QAE?AViterator@12@V312@0@Z

// TEMPLATE: GAME 0x00424410 FOLDED
// ?insert@?$list@PAVRHElement@@V?$allocator@PAVRHElement@@@std@@@std@@QAE?AViterator@12@V312@ABQAVRHElement@@@Z

DECOMP_STATIC_ASSERT(sizeof(SBList<RHElement *>) == 0x24)
DECOMP_STATIC_ASSERT(offsetof(RHReconnaissanceReport, m_38) == 0x38)

template<> inline RHElement *&SBList<RHElement *>::Get(int wanted)
{
    GoTo(wanted);
    return *m_current;
}

// FUNCTION: GAME 0x0056df30
bool RHReconnaissanceReport::Serialize(SBFile &file)
{
    // STRING: GAME 0x6b2274
    RHSerializeName(file, "RHReconnaissanceReport");

    if (file.Access(&m_10, 4) < 0)
    {
        SBString *err = file.GetError();
        const char *reason = err->m_chars ? err->m_chars : "";
        // STRING: GAME 0x6b2248
        SBAssert(0, "P:\\Robin Hood\\RHReconnaissanceReport.cpp", 79, "Serialize failed reason is %s", reason);
        return false;
    }
    if (file.Access(m_0, 16) < 0)
    {
        SBString *err = file.GetError();
        const char *reason = err->m_chars ? err->m_chars : "";
        SBAssert(0, "P:\\Robin Hood\\RHReconnaissanceReport.cpp", 80, "Serialize failed reason is %s", reason);
        return false;
    }
    if (!((RHUnkPathGeometry *)g_unk0x6c0a9c)->Unk004fbec0(file, m_8))
        return false;

    unsigned count;
    RHElement *element;
    if (file.m_bLoading)
    {
        SBList<RHElement *> &list = m_14;
        list.RemoveAll();
        if (file.Access(&count, 4) < 0)
        {
            SBString *err = file.GetError();
            const char *reason = err->m_chars ? err->m_chars : "";
            SBAssert(0, "P:\\Robin Hood\\RHReconnaissanceReport.cpp", 90, "Serialize failed reason is %s", reason);
            return false;
        }
        for (unsigned i = 0; i < count; ++i)
        {
            if (!g_pEngine->SerializeElementPointer(file, element))
                return false;
            RHElement *value = element;
            list.InsertLast(value);
        }
    }
    else
    {
        count = m_14.size();
        if (file.Access(&count, 4) < 0)
        {
            SBString *err = file.GetError();
            const char *reason = err->m_chars ? err->m_chars : "";
            SBAssert(0, "P:\\Robin Hood\\RHReconnaissanceReport.cpp", 105, "Serialize failed reason is %s", reason);
            return false;
        }
        for (unsigned i = 0; i < count; ++i)
        {
            element = m_14.Get(i);
            if (!g_pEngine->SerializeElementPointer(file, element))
                return false;
        }
    }
    if (!((RHReconnaissanceEngine *)g_pEngine)->Unk004c3cb0(file, m_38))
        return false;
    if (file.Access(&m_3c, 1) < 0)
    {
        SBString *err = file.GetError();
        const char *reason = err->m_chars ? err->m_chars : "";
        SBAssert(0, "P:\\Robin Hood\\RHReconnaissanceReport.cpp", 117, "Serialize failed reason is %s", reason);
        return false;
    }
    return true;
}

void RHReconnaissanceReport::Emit(SBFile &file)
{
    Serialize(file);
}
