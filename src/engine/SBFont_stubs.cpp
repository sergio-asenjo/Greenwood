#include "SBNullstr.h"
#include "SBFont.h"
#include "rh_005f7ff0.h"
#include "rh_005f9760.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>

void SBSimpleUnk005f9510(void *, const char *, ...);
std::string FUN_005f7c30();
int FUN_00579a20();

extern char g_unk0x006c13c0[16];

// GLOBAL: GAME 0x006b9f64
char g_unk0x006b9f64[16] = { 0 };

// GLOBAL: GAME 0x006c13c8
RHUnk005f9760 g_unk0x006c13c8;

// GLOBAL: GAME 0x006c1410
void (__cdecl *g_unk0x006c1410)(const char *, int, const char *) = 0;

// GLOBAL: GAME 0x006c1414
int g_unk0x006c1414 = 0;

// STUB: GAME 0x005f8030
// ?SBAssert@@YAXHPBDH0ZZ
void SBAssert(int flags, const char *file, int line, const char *message, ...)
{
    char text[0x400];
    va_list arguments;
    va_start(arguments, message);
    vsprintf(text, message, arguments);

    sprintf(g_unk0x006b9f64, "%d", line);

    if ((unsigned char)flags != 0)
    {
        SBSimpleUnk005f9510(g_unk0x006c13c0,
            // STRING: GAME 0x006ba0a0
            "====================================================================");
        // STRING: GAME 0x006ba078
        SBSimpleUnk005f9510(g_unk0x006c13c0, "Fatal Exception in File %s, Line %li:", file, line);
        SBSimpleUnk005f9510(g_unk0x006c13c0, text);
    }

    typedef int (__cdecl *GetOption)(const char *);
    GetOption getOption = (GetOption)FUN_00579a20;
    int breakEnabled = getOption(
        // STRING: GAME 0x006ba06c
        "enable_int3");
    if (breakEnabled != 0)
    {
        g_unk0x006c1400.FUN_005f7f10();
        __asm int 3
        goto reportFatal;
    }
    g_unk0x006c1400.FUN_005f7f10();

    if ((unsigned char)flags != 0)
    {
        for (int i = 0; i < 1000; ++i)
        {
            std::string directory = FUN_005f7c30();
            // STRING: GAME 0x006ba058
            sprintf(text, "%s\\crash%03li.dat", directory.c_str(), (long)i);
            FILE *existing = fopen(text, "rb");
            if (!existing)
                break;
            fclose(existing);
        }
        // STRING: GAME 0x006ba038
        SBSimpleUnk005f9510(g_unk0x006c13c0, "Writing error information to %s", text);
        g_unk0x006c13c8.FUN_005f9780(text);
    }

reportFatal:
    if ((unsigned char)flags != 0)
    {
        if (g_unk0x006c1414 == 0)
        {
            g_unk0x006c1400.FUN_005f7f10();
            g_unk0x006c1414 = 1;
            g_unk0x006c1410(file, line, message);
        }
        exit(-1);
    }
}

// FUNCTION: GAME 0x00620c70
SBFontNode0061fcb0 *SBFontTree0061fcb0::FUN_00620c70(SBFontNode0061fcb0 *parent, int color)
{
    SBFontNode0061fcb0 *node = (SBFontNode0061fcb0 *)operator new(sizeof(SBFontNode0061fcb0));
    node->m_04 = parent;
    node->m_10 = color;
    return node;
}
// FUNCTION: GAME 0x00620c90
SBFontUnk00620c90 *SBFontUnk00620c90::FUN_00620c90(int value)
{
    *(int *)this = value;
    return this;
}

void EmitSBFontUnk00620c90(SBFontUnk00620c90 *a)
{
    a->FUN_00620c90(0);
}

// FUNCTION: GAME 0x00620d60
SBFontNode0061fcb0 *SBFontTree0061fcb0::FUN_00620d60(SBFontNode0061fcb0 *source, SBFontNode0061fcb0 *parent)
{
    SBFontLock lock;
    SBFontNode0061fcb0 *result = source;
    for (; source != g_unk0x006c191c; source = source->m_00) {
        int color = source->m_10;
        SBFontNode0061fcb0 *node = (SBFontNode0061fcb0 *)operator new(sizeof(SBFontNode0061fcb0));
        node->m_04 = parent;
        node->m_10 = color;
        if (result == source) result = node;
        node->m_08 = FUN_00620d60(source->m_08, node);
        std::_Construct(&node->m_0c, source->m_0c);
        parent->m_00 = node;
        parent = node;
    }
    parent->m_00 = g_unk0x006c191c;
    return result;
}

// FUNCTION: GAME 0x006211e0
SBFontNode0061fcb0 *SBFontTree0061fcb0::Maximum(SBFontNode0061fcb0 *node)
{
    SBFontLock lock;
    while (node->m_08 != g_unk0x006c191c)
        node = node->m_08;
    return node;
}
