#include "SBDrawManagerOwner.h"
#include "SBResourceUnkKeyTree.h"
#include <string>
#include <list>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include "SBDrawViewport.h"

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void *);
extern "C" __declspec(dllimport) int __stdcall SetWindowTextA(void *, const char *);
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
extern "C" __declspec(dllimport) void *__stdcall GetStockObject(int);
extern "C" __declspec(dllimport) void *__stdcall SelectObject(void *, void *);
extern "C" __declspec(dllimport) unsigned __stdcall SetTextAlign(void *, unsigned);
extern "C" __declspec(dllimport) int __stdcall SetBkMode(void *, int);
extern "C" __declspec(dllimport) unsigned long __stdcall SetBkColor(void *, unsigned long);
extern "C" __declspec(dllimport) unsigned long __stdcall SetTextColor(void *, unsigned long);
extern "C" __declspec(dllimport) int __stdcall TextOutA(void *, int, int, const char *, int);
extern "C" __declspec(dllimport) int __stdcall GetTextExtentPoint32A(void *, const char *, int, long *);
extern "C" __declspec(dllimport) int __stdcall GetClientRect(void *, long *);
extern "C" __declspec(dllimport) int __stdcall ClientToScreen(void *, long *);
extern "C" __declspec(dllimport) int __stdcall UnregisterClassA(const char *, void *);
extern "C" __declspec(dllimport) int __stdcall SetWindowPos(void *, void *, int, int, int, int, unsigned);
extern "C" long __stdcall DirectDrawCreate(void *, void **, void *);
extern "C" long __stdcall DirectDrawEnumerateExA(int (__stdcall *)(void *, char *, char *, void *, void *), void *, unsigned long);
extern "C" __declspec(dllimport) unsigned short __stdcall RegisterClassExA(const void *);
extern "C" __declspec(dllimport) void *__stdcall CreateWindowExA(unsigned long, const char *, const char *, unsigned long, int, int, int, int, void *, void *, void *, void *);
extern "C" __declspec(dllimport) void *__stdcall LoadCursorA(void *, const char *);
extern "C" __declspec(dllimport) int __stdcall ShowWindow(void *, int);
extern "C" __declspec(dllimport) int __stdcall UpdateWindow(void *);
extern "C" __declspec(dllimport) int __stdcall GetSystemMetrics(int);

void SBAssert(int, const char *, int, const char *, ...);
std::string FUN_005f81d0(long);
void SBSimpleUnk005f9510(void *, const char *, ...);
extern char g_unk0x006c13c0[16];
struct _GUID;
extern _GUID g_unk0x0067a788;

#include "SBGeoPoint2D.h"


struct SBDrawUnk005e56c0Iterator
{
    SBDrawUnk005f0090Node *m_node;
    SBDrawUnk005e56c0Iterator(SBDrawUnk005f0090Node *node) : m_node(node) {}
};

inline SBDrawUnk005e56c0Iterator SBDrawFind(SBDrawUnk005f0090 &tree, const unsigned long &key)
{
    SBDrawUnk005e56c0Iterator found(tree.FUN_005f0090(key));
    SBDrawUnk005f0090Node *head = tree.m_head;
    return (found.m_node != head && key >= found.m_node->m_key
        ? found : SBDrawUnk005e56c0Iterator(head));
}

static __forceinline const char *SBDrawStringData(const std::string &value)
{
    const char *buffer = *(const char *const *)((const char *)&value + 4);
    return buffer ? buffer : "";
}

inline SBDrawUnk005efc10Iterator SBDrawFindSurface(SBDrawUnk005efc10 &tree, const unsigned long &key)
{
    SBDrawUnk005efc10Iterator found(tree.FUN_005efc10(key).m_node);
    SBDrawUnk005f0090Node *head = tree.m_head;
    return (found.m_node != head && key >= found.m_node->m_key
        ? found : SBDrawUnk005efc10Iterator(head));
}

// FUNCTION: GAME 0x005e3b10
int __stdcall FUN_005e3b10(void *, char *description, char *, void *context, void *)
{
    ((SBDrawDriverList *)context)->Add(std::string(description));
    return 1;
}

struct SBDrawTreeNode;
extern SBDrawTreeNode *g_unk0x006c11dc;
extern unsigned g_unk0x006c11d8;
extern unsigned __int64 g_unk0x006c11b8;
extern unsigned __int64 g_unk0x006c11c8;

inline SBDrawUnk005efc10::~SBDrawUnk005efc10()
{
    SBDrawUnk005efc10Iterator first(Leftmost());
    SBDrawUnk005efc10Iterator last(m_head);
    FUN_005efa90(first, last);
    operator delete(m_head);
    m_head = 0;
    m_size = 0;
    {
        std::_Lockit lock;
        if (--g_unk0x006c11d8 == 0) {
            operator delete(g_unk0x006c11dc);
            g_unk0x006c11dc = 0;
        }
    }
}

// GLOBAL: GAME 0x006c11d8
unsigned g_unk0x006c11d8;

// FUNCTION: GAME 0x005e3ed0
void SBDrawUnk005efc10::FUN_005e3ed0()
{
    SBDrawUnk005efc10Iterator first(Leftmost());
    SBDrawUnk005efc10Iterator last(m_head);
    FUN_005efa90(first, last);
    operator delete(m_head);
    m_head = 0;
    m_size = 0;
    {
        std::_Lockit lock;
        if (--g_unk0x006c11d8 == 0) {
            operator delete(g_unk0x006c11dc);
            g_unk0x006c11dc = 0;
        }
    }
}

// FUNCTION: GAME 0x005e3f40
bool SBDrawManager::FUN_005e3f40(const std::string &title)
{
    return SetWindowTextA(*(void **)((char *)this + 0x100), SBDrawStringData(title)) != 0;
}

// FUNCTION: GAME 0x005e3f70
bool SBDrawManager::FUN_005e3f70()
{
    SBDrawUnk005efc10 &tree = *(SBDrawUnk005efc10 *)((char *)this + 0x54);
    for (;;) {
        SBDrawFindSurface(tree, 0);
        SBDrawUnk005e5ec0Surface *object = *(SBDrawUnk005e5ec0Surface **)((char *)this + 0x88);
        if (!object) return false;
        unsigned long result = ((long (__stdcall *)(SBDrawUnk005e5ec0Surface *))object->m_vtable[25])(object);
        switch (result) {
        case 0:
            return true;
        case 0x8876024bul:
            object = *(SBDrawUnk005e5ec0Surface **)((char *)this + 0x84);
            result = ((long (__stdcall *)(SBDrawUnk005e5ec0Surface *, void *, unsigned long))object->m_vtable[20])(
                object, *(void **)((char *)this + 0x100), 0x413);
            if (result != 0)
                SBAssert(0, "P:\\Robin Hood\\SBLibNG\\SBDrawManager.cpp", 0x103,
                    // STRING: GAME 0x006b9320
                    "Unable to switch back to exclusive mode DxERR=%s", SBDrawStringData(FUN_005f81d0(result)));
            object = *(SBDrawUnk005e5ec0Surface **)((char *)this + 0x88);
            result = ((long (__stdcall *)(SBDrawUnk005e5ec0Surface *, unsigned long, unsigned long,
                unsigned long, unsigned long, unsigned long))object->m_vtable[21])(
                object, *(unsigned short *)((char *)this + 0x10e), *(unsigned short *)((char *)this + 0x110), 16, 0, 0);
            if (result != 0)
                SBAssert(1, "P:\\Robin Hood\\SBLibNG\\SBDrawManager.cpp", 0x109,
                    // STRING: GAME 0x006b92dc
                    "Unable to set the display resolution DxERR=%s resolution( %d, %d )",
                    SBDrawStringData(FUN_005f81d0(result)), *(unsigned short *)((char *)this + 0x10e),
                    *(unsigned short *)((char *)this + 0x110));
            break;
        default:
            SBAssert(0, "P:\\Robin Hood\\SBLibNG\\SBDrawManager.cpp", 0x110,
                // STRING: GAME 0x006b92ac
                "Unable to restore the primary surface DxERR=%s", SBDrawStringData(FUN_005f81d0(result)));
            return false;
        }
    }
}

void FUN_005f02f0(SBDrawUnk005efc10Iterator, SBDrawUnk005efc10Iterator, int &);
void FUN_005f0440(SBDrawUnk005efc10Iterator, SBDrawUnk005efc10Iterator, int &, std::bidirectional_iterator_tag);

// STUB: GAME 0x005e4810
bool SBDrawManager::FUN_005e4810(unsigned short width, unsigned short height, unsigned short depth)
{
    typedef unsigned long (__stdcall *Release)(SBDrawUnk005e5ec0Surface *);
    typedef long (__stdcall *SetMode)(SBDrawUnk005e5ec0Surface *, unsigned long, unsigned long, unsigned long, unsigned long, unsigned long);
    typedef long (__stdcall *Create)(SBDrawUnk005e5ec0Surface *, unsigned long *, void **, void *);
    typedef long (__stdcall *Blit)(SBDrawUnk005e5ec0Surface *, void *, void *, void *, unsigned long, unsigned long *);
    typedef long (__stdcall *GetAttached)(SBDrawUnk005e5ec0Surface *, unsigned long *, void **);
    typedef long (__stdcall *Restore)(SBDrawUnk005e5ec0Surface *);
    if (m_width == (unsigned short)width && m_height == (unsigned short)height)
        return false;
    m_width = (unsigned short)width;
    m_height = (unsigned short)height;
    if (m_fullscreen == 1) {
        SBDrawUnk005e5ec0Surface *primary = (SBDrawUnk005e5ec0Surface *)SBDrawFindSurface(m_surfaces, 0).m_node->m_object;
        ((Release)primary->m_vtable[2])(primary);
        SBDrawUnk005e4f70Surface first;
        SBDrawUnk005e4f70Surface second;
        first.m_width = (unsigned short)width;
        first.m_height = (unsigned short)height;
        first.m_locked = false;
        first.m_section = operator new(0x18);
        InitializeCriticalSection(first.m_section);
        second.m_width = (unsigned short)width;
        second.m_height = (unsigned short)height;
        second.m_locked = false;
        second.m_section = operator new(0x18);
        InitializeCriticalSection(second.m_section);
        ((SetMode)m_88->m_vtable[21])(m_88, (unsigned short)width, (unsigned short)height, (unsigned short)depth, 0, 0);
        {
            unsigned long surface = 0;
            std::pair<SBDrawUnk005efc10Iterator, SBDrawUnk005efc10Iterator> range(
                m_surfaces.FUN_005efc10(surface), m_surfaces.FUN_005f0070(surface));
            int count = 0;
            FUN_005f02f0(range.first, range.second, count);
            m_surfaces.FUN_005efa90(range.first, range.second);
        }
        unsigned long description[31];
        unsigned long effect[25];
        if (!(m_74 & 1)) {
            memset(description, 0, sizeof(description));
            description[0] = 0x7c;
            description[1] = 1;
            description[26] = 0x200;
            ((Create)m_88->m_vtable[6])(m_88, description, &first.m_object, 0);
            m_surfaces.FUN_005ef440(SBDrawUnk005e4f70Pair(0, first));
            ((SBDrawManager *)this)->FUN_005e5160(1);
            EnterCriticalSection(this);
            FUN_005e4f70(1, (unsigned short)width, (unsigned short)height, 1);
            LeaveCriticalSection(this);
        } else {
            {
                unsigned long surface = 1;
                std::pair<SBDrawUnk005efc10Iterator, SBDrawUnk005efc10Iterator> range(
                    m_surfaces.FUN_005efc10(surface), m_surfaces.FUN_005f0070(surface));
                int count = 0;
                FUN_005f0440(range.first, range.second, count, std::bidirectional_iterator_tag());
                m_surfaces.FUN_005efa90(range.first, range.second);
            }
            memset(description, 0, sizeof(description));
            description[0] = 0x7c;
            description[1] = 0x21;
            description[26] = 0x218;
            description[5] = 1;
            effect[0] = 0x64;
            effect[20] = 0;
            ((Create)m_88->m_vtable[6])(m_88, description, &first.m_object, 0);
            primary = (SBDrawUnk005e5ec0Surface *)first.m_object;
            ((Blit)primary->m_vtable[5])(primary, 0, 0, 0, 0x1000400, effect);
            m_surfaces.FUN_005ef440(SBDrawUnk005e4f70Pair(0, first));
            primary = (SBDrawUnk005e5ec0Surface *)first.m_object;
            description[26] = 4;
            long result = ((GetAttached)primary->m_vtable[12])(primary, description + 26, &second.m_object);
            if (result != 0)
                SBAssert(0, "P:\\Robin Hood\\SBLibNG\\SBDrawManager.cpp", 0x255,
                    // STRING: GAME 0x006b9378
                    "Unable to get the back surface: %s\n", SBDrawStringData(FUN_005f81d0(result)));
            primary = (SBDrawUnk005e5ec0Surface *)second.m_object;
            ((Blit)primary->m_vtable[5])(primary, 0, 0, 0, 0x1000400, effect);
            m_surfaces.FUN_005ef440(SBDrawUnk005e4f70Pair(1, second));
        }
    } else {
        SetWindowPos(m_window, 0, (int)0x80000000, (int)0x80000000,
            (unsigned short)width + 8, (unsigned short)height + 27, 2);
        ((SBDrawManager *)this)->FUN_005e5160(1);
        if (!(m_74 & 1)) {
            EnterCriticalSection(this);
            FUN_005e4f70(1, (unsigned short)width, (unsigned short)height, 1);
        } else {
            EnterCriticalSection(this);
            FUN_005e4f70(1, (unsigned short)width, (unsigned short)height, 2);
        }
        LeaveCriticalSection(this);
    }
    ((Restore)m_88->m_vtable[25])(m_88);
    return true;
}

// FUNCTION: GAME 0x005e4ed0
unsigned long SBDrawManager::Unk005e4ed0(unsigned short width, unsigned short height, unsigned long format, bool system)
{
    EnterCriticalSection(this);
    unsigned long surface = m_50;
    if (FUN_005e4f70(surface, width, height, format) == true)
    {
        ++m_50;
        if (system)
            m_released.push_back(surface);
        LeaveCriticalSection(this);
        return surface;
    }
    LeaveCriticalSection(this);
    return (unsigned long)-1;
}

// Parked: insert-result temporary adds eight bytes to the target frame.
// STUB: GAME 0x005e4f70
bool SBDrawManager::FUN_005e4f70(unsigned long surface, unsigned short width, unsigned short height, unsigned long flags)
{
    unsigned long description[31];
    memset(description, 0, sizeof(description));
    description[3] = width;
    description[0] = 0x7c;
    description[1] = 7;
    description[2] = height;
    if (flags == 0) flags = 1;
    if (flags & 8) description[26] = 0x20004040;
    if (flags & 2) description[26] = 0x4040;
    if (flags & 1) description[26] = 0x840;
    SBDrawUnk005e4f70Surface info;
    info.m_width = width;
    info.m_height = height;
    info.m_locked = false;
    info.m_section = operator new(0x18);
    InitializeCriticalSection(info.m_section);
    info.m_color = m_depth == 16 ? 0x7c0 : 0x3e0;
    SBDrawUnk005e5ec0Surface *object = m_88;
    long result = ((long (__stdcall *)(SBDrawUnk005e5ec0Surface *, void *, void **, void *))object->m_vtable[6])(
        object, description, &info.m_object, 0);
    if (result != 0) {
        if (result == (long)0x8876017c) return FUN_005e4f70(surface, width, height, 1);
        SBAssert(0, "P:\\Robin Hood\\SBLibNG\\SBDrawManager.cpp", 0x362,
            // STRING: GAME 0x006b9418
            "Unable to create a directX surface %s", SBDrawStringData(FUN_005f81d0(result)));
        return false;
    }
    object = (SBDrawUnk005e5ec0Surface *)info.m_object;
    ((long (__stdcall *)(SBDrawUnk005e5ec0Surface *, unsigned long, unsigned long *))object->m_vtable[29])(
        object, 8, &info.m_color);
    m_surfaces.FUN_005ef440(SBDrawUnk005e4f70Pair(surface, info));
    return true;
}

// FUNCTION: GAME 0x005e5160
bool SBDrawManager::FUN_005e5160(unsigned long surface)
{
    EnterCriticalSection(this);
    if (surface == 0 || (surface == 1 && m_fullscreen != 0))
        SBAssert(1, "P:\\Robin Hood\\SBLibNG\\SBDrawManager.cpp", 0x38d,
            // STRING: GAME 0x006b9474
            "You tried to delete the main surface and this is WRONG !");
    SBDrawUnk005efc10 &tree = m_surfaces;
    bool result = false;
    SBDrawUnk005efc10Iterator found;
    found = SBDrawFindSurface(tree, surface);
    if (found.m_node != m_surfaces.m_head) {
        SBDrawUnk005e4f70Surface &info = *(SBDrawUnk005e4f70Surface *)((char *)found.m_node + 0x10);
        SBDrawUnk005e5ec0Surface *object = (SBDrawUnk005e5ec0Surface *)info.m_object;
        ((unsigned long (__stdcall *)(SBDrawUnk005e5ec0Surface *))object->m_vtable[2])(object);
        DeleteCriticalSection(info.m_section);
        operator delete(info.m_section);
        tree.FUN_005ef570(found);
        result = true;
    } else
        SBAssert(0, "P:\\Robin Hood\\SBLibNG\\SBDrawManager.cpp", 0x3b2,
            // STRING: GAME 0x006b9440
            "The surface you try to delete does not exist (%d)!", surface);
    LeaveCriticalSection(this);
    return result;
}

struct SBDrawPresentSurface
{
    struct Table
    {
        void *m_slots0To4[5];
        long (__stdcall *Blt)(SBDrawPresentSurface *, long *, SBDrawPresentSurface *, long *, unsigned long, void *);
        void *m_slots6To10[5];
        long (__stdcall *Flip)(SBDrawPresentSurface *, SBDrawPresentSurface *, unsigned long);
        void *m_slots12To26[15];
        long (__stdcall *Restore)(SBDrawPresentSurface *);
    } *m_vtable;
};

static __forceinline SBDrawPresentSurface *SBDrawSurfaceObject(SBDrawUnk005f0090Node *node)
{
    return (SBDrawPresentSurface *)node->m_object;
}

static __forceinline void SBDrawRestorePrimary(SBDrawUnk005f0090Node *primary)
{
    SBDrawPresentSurface *surface = SBDrawSurfaceObject(primary);
    surface->m_vtable->Restore(surface);
}

static __forceinline long SBDrawPresentBlit(SBDrawUnk005f0090Node *to, long *rectangle, SBDrawUnk005f0090Node *from)
{
    SBDrawPresentSurface *destination = SBDrawSurfaceObject(to);
    return destination->m_vtable->Blt(destination, rectangle, SBDrawSurfaceObject(from), 0, 0x1000000, 0);
}

static __forceinline long SBDrawFlipPrimary(SBDrawUnk005f0090Node *primary)
{
    SBDrawPresentSurface *surface = SBDrawSurfaceObject(primary);
    return surface->m_vtable->Flip(surface, 0, 1);
}

// STUB: GAME 0x005e5260
bool SBDrawManager::FUN_005e5260()
{
    long result;
    if (m_fullscreen == 1) {
        typedef SBDrawUnk005efc10Iterator (SBDrawUnk005efc10::*Find)(const unsigned long &);
        SBDrawUnk005efc10 &surfaces = m_surfaces;
        Find find = &SBDrawUnk005efc10::FUN_005efbc0;
        SBDrawUnk005efc10Iterator primary = (surfaces.*find)(0);
        SBDrawUnk005efc10Iterator back = (surfaces.*find)(1);
        if (primary.m_node == m_surfaces.m_head)
            SBAssert(1, "P:\\Robin Hood\\SBLibNG\\SBDrawManager.cpp", 0x425,
                // STRING: GAME 0x006b94fc
                "Unable to use the frame buffer");
        if (m_113 == 1) {
            SBDrawUnk005efc10Iterator console = (surfaces.*find)(m_consoleSurface);
            if (m_7c & 1) {
                result = SBDrawPresentBlit(back.m_node, 0, console.m_node);
                if (result != 0) {
                    SBAssert(0, "P:\\Robin Hood\\SBLibNG\\SBDrawManager.cpp", 0x432,
                        // STRING: GAME 0x006b94dc
                        "Flip Error (console screen): %s", SBDrawStringData(FUN_005f81d0(result)));
                    SBDrawRestorePrimary(primary.m_node);
                }
                result = SBDrawFlipPrimary(primary.m_node);
                if (result != 0) {
                    SBAssert(0, "P:\\Robin Hood\\SBLibNG\\SBDrawManager.cpp", 0x439,
                        // STRING: GAME 0x006b94cc
                        "Flip Error : %s", SBDrawStringData(FUN_005f81d0(result)));
                    SBDrawRestorePrimary(primary.m_node);
                }
            } else {
                result = SBDrawPresentBlit(primary.m_node, 0, console.m_node);
                if (result != 0) {
                    SBAssert(0, "P:\\Robin Hood\\SBLibNG\\SBDrawManager.cpp", 0x442,
                        "Flip Error (console screen): %s", SBDrawStringData(FUN_005f81d0(result)));
                    SBDrawRestorePrimary(primary.m_node);
                }
            }
        } else if (m_7c & 1) {
            result = SBDrawFlipPrimary(primary.m_node);
            if (result != 0) {
                SBAssert(0, "P:\\Robin Hood\\SBLibNG\\SBDrawManager.cpp", 0x44f,
                    "Flip Error : %s", SBDrawStringData(FUN_005f81d0(result)));
                SBDrawRestorePrimary(primary.m_node);
            }
        } else {
            SBDrawPresentBlit(primary.m_node, 0, back.m_node);
        }
    } else {
        SBDrawUnk005f0090 &surfaces = (SBDrawUnk005f0090 &)m_surfaces;
        SBDrawUnk005e56c0Iterator primary = SBDrawFind(surfaces, 0);
        long rectangle[4];
        GetClientRect(m_window, rectangle);
        ClientToScreen(m_window, rectangle);
        ClientToScreen(m_window, rectangle + 2);
        if (m_113 == 1) {
            SBDrawUnk005e56c0Iterator console = SBDrawFind(surfaces, m_consoleSurface);
            result = SBDrawPresentBlit(primary.m_node, rectangle, console.m_node);
        } else {
            SBDrawUnk005e56c0Iterator back = SBDrawFind(surfaces, 1);
            result = SBDrawPresentBlit(primary.m_node, rectangle, back.m_node);
        }
        if (result != 0) {
            SBAssert(0, "P:\\Robin Hood\\SBLibNG\\SBDrawManager.cpp", 0x46e,
                // STRING: GAME 0x006b94b0
                "Simulated Flip Error : %s", SBDrawStringData(FUN_005f81d0(result)));
            SBDrawRestorePrimary(primary.m_node);
        }
    }
    return true;
}

// FUNCTION: GAME 0x005e56c0
unsigned short SBDrawManager::FUN_005e56c0(unsigned long surface)
{
    if (surface == 0) surface = 1;
    SBDrawUnk005f0090 &tree = *(SBDrawUnk005f0090 *)((char *)this + 0x54);
    SBDrawUnk005f0090Node *found = SBDrawFind(tree, surface).m_node;
    if (found == m_surfaces.m_head) {
        SBAssert(0, "P:\\Robin Hood\\SBLibNG\\SBDrawManager.cpp", 0x490,
            // STRING: GAME 0x006b951c
            "Trying to access an inexisting surface");
        return 0;
    }
    return found->m_width;
}

// FUNCTION: GAME 0x005e5750
unsigned short SBDrawManager::FUN_005e5750(unsigned long surface)
{
    if (surface == 0) surface = 1;
    SBDrawUnk005f0090 &tree = *(SBDrawUnk005f0090 *)((char *)this + 0x54);
    SBDrawUnk005f0090Node *found = SBDrawFind(tree, surface).m_node;
    if (found == m_surfaces.m_head) {
        SBAssert(0, "P:\\Robin Hood\\SBLibNG\\SBDrawManager.cpp", 0x4b3,
            "Trying to access an inexisting surface");
        return 0;
    }
    return found->m_height;
}

// FUNCTION: GAME 0x005e5890
bool SBDrawManager::FUN_005e5890(unsigned long surface, void **dc, unsigned long flags)
{
    if (surface == 0 && !(flags & 8)) surface = 1;
    SBDrawUnk005efc10 &tree = *(SBDrawUnk005efc10 *)((char *)this + 0x54);
    SBDrawUnk005f0090Node *found = SBDrawFindSurface(tree, surface).m_node;
    if (found == *(SBDrawUnk005f0090Node **)((char *)this + 0x58)) {
        SBAssert(0, "P:\\Robin Hood\\SBLibNG\\SBDrawManager.cpp", 0x505,
            // STRING: GAME 0x006b9568
            "Trying to get a DC on an inexisting surface");
        return false;
    }
    EnterCriticalSection(*(void **)((char *)found + 0x24));
    SBDrawUnk005e5ec0Surface *object = *(SBDrawUnk005e5ec0Surface **)((char *)found + 0x10);
    long result = ((long (__stdcall *)(SBDrawUnk005e5ec0Surface *, void **))object->m_vtable[17])(object, dc);
    if (result != 0) {
        SBAssert(0, "P:\\Robin Hood\\SBLibNG\\SBDrawManager.cpp", 0x50e,
            // STRING: GAME 0x006b9544
            "Unable to get a surface DC DxErr=%s", SBDrawStringData(FUN_005f81d0(result)));
        return false;
    }
    return true;
}

// FUNCTION: GAME 0x005e5a00
bool SBDrawManager::FUN_005e5a00(unsigned long surface, SBDrawViewport &view, unsigned long flags)
{
    bool locked = true;
    if (surface == 0 && ((!*((char *)this + 0x112) && !(flags & 16))
        || (!*((char *)this + 0x112) && !(flags & 8)))) surface = locked;
    unsigned long description[31];
    memset(description, 0, sizeof(description));
    description[0] = 0x7c;
    SBDrawUnk005f0090Node *found = m_surfaces.FUN_005efbc0(surface).m_node;
    if (found == *(SBDrawUnk005f0090Node **)((char *)this + 0x58)) {
        SBAssert(0, "P:\\Robin Hood\\SBLibNG\\SBDrawManager.cpp", 0x53b,
            // STRING: GAME 0x006b95b8
             "Trying to get a viewport on an inexisting surface");
        locked = false;
        goto finishedLock;
    }
    {
        EnterCriticalSection(*(void **)((char *)found + 0x24));
        SBDrawUnk005e5ec0Surface *object = *(SBDrawUnk005e5ec0Surface **)((char *)found + 0x10);
        long result = ((long (__stdcall *)(SBDrawUnk005e5ec0Surface *, void *, void *, unsigned long, void *))object->m_vtable[25])(
            object, 0, description, locked, 0);
        if (result != 0) {
            if (result == (long)0x887601c2) {
                object = *(SBDrawUnk005e5ec0Surface **)((char *)found + 0x10);
                ((long (__stdcall *)(SBDrawUnk005e5ec0Surface *))object->m_vtable[27])(object);
                LeaveCriticalSection(*(void **)((char *)found + 0x24));
                locked = false;
                goto finishedLock;
            }
            LeaveCriticalSection(*(void **)((char *)found + 0x24));
            SBAssert(0, "P:\\Robin Hood\\SBLibNG\\SBDrawManager.cpp", 0x54e,
                // STRING: GAME 0x006b9594
                "Unable to lock a surface DxErr=%s", SBDrawStringData(FUN_005f81d0(result)));
            locked = false;
            goto finishedLock;
        }
        *((bool *)found + 0x20) = locked;
        view.m_pixels = (unsigned short *)description[9];
        view.m_width = (unsigned short)description[3];
        *(unsigned short *)((char *)&view + 6) = (unsigned short)description[2];
        *((bool *)&view + 0x14) = locked;
        view.m_pitch = description[4];
        *(unsigned long *)&view = surface;
        view.m_depth = m_depth;
        *(unsigned short *)((char *)&view + 0xe) = *(unsigned short *)((char *)found + 0x18);
    }
finishedLock:
    return locked;
}

// FUNCTION: GAME 0x005e5bd0
bool SBDrawManager::FUN_005e5bd0(unsigned long surface, void *dc)
{
    if (surface == 0) surface = 1;
    SBDrawUnk005f0090 &tree = *(SBDrawUnk005f0090 *)((char *)this + 0x54);
    SBDrawUnk005f0090Node *found = SBDrawFind(tree, surface).m_node;
    if (found == *(SBDrawUnk005f0090Node **)((char *)this + 0x58)) {
        SBAssert(0, "P:\\Robin Hood\\SBLibNG\\SBDrawManager.cpp", 0x59e,
            // STRING: GAME 0x006b962c
            "Trying to release the DC of an inexistant surface");
        return false;
    }
    SBDrawUnk005e5ec0Surface *object = *(SBDrawUnk005e5ec0Surface **)((char *)found + 0x10);
    long result = ((long (__stdcall *)(SBDrawUnk005e5ec0Surface *, void *))object->m_vtable[26])(object, dc);
    if (result != 0) {
        SBAssert(0, "P:\\Robin Hood\\SBLibNG\\SBDrawManager.cpp", 0x5a6,
            // STRING: GAME 0x006b95ec
            "Unable to release the gdi compatible DC of a surface DxErr=%s", FUN_005f81d0(result));
        return false;
    }
    return true;
}

// FUNCTION: GAME 0x005e5d30
bool SBDrawManager::FUN_005e5d30(unsigned long surface)
{
    if (surface == 0) surface = 1;
    SBDrawUnk005efc10 &tree = *(SBDrawUnk005efc10 *)((char *)this + 0x54);
    SBDrawUnk005f0090Node *found = SBDrawFindSurface(tree, surface).m_node;
    if (found == *(SBDrawUnk005f0090Node **)((char *)this + 0x58)) {
        SBAssert(0, "P:\\Robin Hood\\SBLibNG\\SBDrawManager.cpp", 0x5ca,
            // STRING: GAME 0x006b9688
            "Trying to release an inexisting surface");
        return false;
    }
    SBDrawUnk005e5ec0Surface *object = *(SBDrawUnk005e5ec0Surface **)((char *)found + 0x10);
    long result = ((long (__stdcall *)(SBDrawUnk005e5ec0Surface *, void *))object->m_vtable[32])(object, 0);
    if (result != 0) {
        SBAssert(0, "P:\\Robin Hood\\SBLibNG\\SBDrawManager.cpp", 0x5d3,
            // STRING: GAME 0x006b9660
            "Unable to unlock surface %d DxErr=%s", surface, SBDrawStringData(FUN_005f81d0(result)));
        return false;
    }
    *((volatile char *)found + 0x20) = 0;
    LeaveCriticalSection(*(void **)((char *)found + 0x24));
    return true;
}

// FUNCTION: GAME 0x005e5ea0
bool SBDrawManager::FUN_005e5ea0(SBDrawViewport &view)
{
    *(char *)((char *)&view + 0x14) = 0;
    return FUN_005e5d30(*(unsigned long *)&view);
}

// FUNCTION: GAME 0x005e5ec0
bool SBDrawManager::FUN_005e5ec0(unsigned long surface, unsigned long key)
{
    if (surface == 0) surface = 1;
    SBDrawUnk005f0090 &tree = *(SBDrawUnk005f0090 *)((char *)this + 0x54);
    SBDrawUnk005f0090Node *found = SBDrawFind(tree, surface).m_node;
    if (found == m_surfaces.m_head) {
        SBAssert(0, "P:\\Robin Hood\\SBLibNG\\SBDrawManager.cpp", 0x609,
            // STRING: GAME 0x006b96b0
            "Setting the color key of an unexisting surface");
        return false;
    }
    unsigned long *color = (unsigned long *)((char *)found + 0x18);
    *color = key & 0xffff;
    SBDrawUnk005e5ec0Surface *object = *(SBDrawUnk005e5ec0Surface **)((char *)found + 0x10);
    ((int (__stdcall *)(SBDrawUnk005e5ec0Surface *, unsigned long, unsigned long *))object->m_vtable[29])(
        object, 8, color);
    return true;
}

// FUNCTION: GAME 0x005e5f60
unsigned short SBDrawManager::FUN_005e5f60(unsigned long surface)
{
    if (surface == 0) return m_depth == 16 ? 0x7c0 : 0x3e0;
    SBDrawUnk005f0090 &tree = *(SBDrawUnk005f0090 *)((char *)this + 0x54);
    SBDrawUnk005f0090Node *found = SBDrawFind(tree, surface).m_node;
    if (found == m_surfaces.m_head) {
        SBAssert(0, "P:\\Robin Hood\\SBLibNG\\SBDrawManager.cpp", 0x634,
            // STRING: GAME 0x006b96e0
            "Getting the color key of an unexisting surface");
        return 0;
    }
    return *(unsigned short *)((char *)found + 0x18);
}

#define SBGEO_POINT2D_VIEW
#include "SBGeoBoundingBox2DCore.h"

// FUNCTION: GAME 0x005e61e0
bool SBDrawManager::FUN_005e61e0(unsigned long surface, const SBGeoBoundingBox2D *box, unsigned short color, unsigned long flags)
{
    if (surface == 0 && !*((unsigned char *)this + 0x112) && !(flags & 8))
        surface = 1;
    typedef SBDrawUnk005efc10Iterator (SBDrawUnk005efc10::*Find)(const unsigned long &);
    SBDrawUnk005efc10Iterator found = ((*(SBDrawUnk005efc10 *)((char *)this + 0x54)).*static_cast<Find>(&SBDrawUnk005efc10::FUN_005efbc0))(surface);
    if (found.m_node == *(SBDrawUnk005f0090Node **)((char *)this + 0x58))
    {
        SBAssert(0, "P:\\Robin Hood\\SBLibNG\\SBDrawManager.cpp", 0x6d3,
            // STRING: GAME 0x006b9734
            "Invalid surface for the fill");
        return false;
    }
    long rectangle[4];
    long client[4];
    long *destination;
    if (box)
    {
        const float *coordinates = (const float *)box;
        rectangle[0] = (long)coordinates[0];
        rectangle[2] = (long)coordinates[2];
        rectangle[1] = (long)coordinates[1];
        rectangle[3] = (long)coordinates[3];
        if (rectangle[0] == rectangle[2] || rectangle[1] == rectangle[3])
            return false;
        destination = rectangle;
    }
    else
        destination = 0;
    if (!*((unsigned char *)this + 0x80) && *((unsigned char *)this + 0x112) == 1)
    {
        GetClientRect(*(void **)((char *)this + 0x100), client);
        ClientToScreen(*(void **)((char *)this + 0x100), client);
        ClientToScreen(*(void **)((char *)this + 0x100), client + 2);
        if (box)
        {
            if (surface == 0)
            {
                rectangle[0] += client[0];
                rectangle[2] += client[0];
                rectangle[1] += client[1];
                rectangle[3] += client[1];
            }
        }
        else if (surface == 0)
        {
            rectangle[0] = client[0];
            rectangle[2] = client[2];
            rectangle[1] = client[1];
            rectangle[3] = client[3];
            destination = rectangle;
        }
    }
    unsigned long effect[25];
    effect[0] = 100;
    effect[20] = color & 0xffff;
    SBDrawUnk005e5ec0Surface *object = *(SBDrawUnk005e5ec0Surface **)((char *)found.m_node + 0x10);
    long result = ((long (__stdcall *)(SBDrawUnk005e5ec0Surface *, long *, void *, void *, unsigned long, void *))object->m_vtable[5])(
        object, destination, 0, 0, 0x1000400, effect);
    if (result != 0)
    {
        SBAssert(0, "P:\\Robin Hood\\SBLibNG\\SBDrawManager.cpp", 0x70d,
            // STRING: GAME 0x006b9710
            "Error during the fill DxErr = %s", SBDrawStringData(FUN_005f81d0(result)));
        return false;
    }
    return true;
}

// FUNCTION: GAME 0x005e6440
bool SBDrawManager::FUN_005e6440(unsigned long source, const SBGeoBoundingBox2D *sourceBox,
    unsigned long destination, const SBGeoBoundingBox2D *destinationBox, unsigned long flags)
{
    unsigned char options = flags;
    unsigned long blitFlags = 0x200;
    if (options & 1)
        blitFlags = 0x8200;
    if (source == 0 && !*((unsigned char *)this + 0x112) && !(options & 0x10))
        source = 1;
    if (destination == 0 && !*((unsigned char *)this + 0x112) && !(options & 8))
        destination = 1;
    typedef SBDrawUnk005efc10Iterator (SBDrawUnk005efc10::*Find)(const unsigned long &);
    SBDrawUnk005efc10 &tree = *(SBDrawUnk005efc10 *)((char *)this + 0x54);
    SBDrawUnk005f0090Node *sourceNode = (tree.*static_cast<Find>(&SBDrawUnk005efc10::FUN_005efbc0))(source).m_node;
    SBDrawUnk005f0090Node *destinationNode = (tree.*static_cast<Find>(&SBDrawUnk005efc10::FUN_005efbc0))(destination).m_node;
    if (sourceNode == *(SBDrawUnk005f0090Node **)((char *)this + 0x58))
    {
        SBAssert(0, "P:\\Robin Hood\\SBLibNG\\SBDrawManager.cpp", 0x767,
            // STRING: GAME 0x006b97a4
            "Invalid surface for the blit (Source)");
        return false;
    }
    if (destinationNode == *(SBDrawUnk005f0090Node **)((char *)this + 0x58))
    {
        SBAssert(0, "P:\\Robin Hood\\SBLibNG\\SBDrawManager.cpp", 0x76d,
            // STRING: GAME 0x006b9778
            "Invalid surface for the blit (Destination)");
        return false;
    }
    struct Rectangle { long left; long top; long right; long bottom; };
    Rectangle sourceRectangle;
    Rectangle destinationRectangle;
    Rectangle client;
    Rectangle *target;
    if (destinationBox)
    {
        destinationRectangle.left = (long)((const float *)destinationBox)[0];
        destinationRectangle.right = (long)((const float *)destinationBox)[2];
        destinationRectangle.top = (long)((const float *)destinationBox)[1];
        destinationRectangle.bottom = (long)((const float *)destinationBox)[3];
        if (destinationRectangle.left == destinationRectangle.right || destinationRectangle.top == destinationRectangle.bottom)
            return false;
        target = &destinationRectangle;
    }
    else if (blitFlags & 0x8000)
    {
        destinationRectangle.left = 0;
        destinationRectangle.right = destinationNode->m_width;
        destinationRectangle.top = 0;
        destinationRectangle.bottom = destinationNode->m_height;
        target = &destinationRectangle;
    }
    else
        target = 0;
    Rectangle *sourceTarget;
    if (sourceBox)
    {
        sourceRectangle.left = (long)((const float *)sourceBox)[0];
        sourceRectangle.right = (long)((const float *)sourceBox)[2];
        sourceRectangle.top = (long)((const float *)sourceBox)[1];
        sourceRectangle.bottom = (long)((const float *)sourceBox)[3];
        if (sourceRectangle.left == sourceRectangle.right || sourceRectangle.top == sourceRectangle.bottom)
            return false;
        sourceTarget = &sourceRectangle;
    }
    else if (blitFlags & 0x8000)
    {
        sourceRectangle.left = 0;
        sourceRectangle.right = sourceNode->m_width;
        sourceRectangle.top = 0;
        sourceRectangle.bottom = sourceNode->m_height;
        sourceTarget = &sourceRectangle;
    }
    else
        sourceTarget = 0;
    if (!*((unsigned char *)this + 0x80))
    {
        GetClientRect(*(void **)((char *)this + 0x100), (long *)&client);
        ClientToScreen(*(void **)((char *)this + 0x100), &client.left);
        ClientToScreen(*(void **)((char *)this + 0x100), &client.right);
        if (sourceBox)
        {
            if (source == 0 && (*((unsigned char *)this + 0x112) == 1 || (flags & 0x10)))
            {
                sourceRectangle.left += client.left;
                sourceRectangle.right += client.left;
                sourceRectangle.top += client.top;
                sourceRectangle.bottom += client.top;
            }
        }
        else if (source == 0 && (*((unsigned char *)this + 0x112) == 1 || (flags & 0x10)))
        {
            sourceRectangle.left = client.left;
            sourceRectangle.right = client.right;
            sourceRectangle.top = client.top;
            sourceRectangle.bottom = client.bottom;
            sourceTarget = &sourceRectangle;
        }
        if (destinationBox)
        {
            if (destination == 0 && (*((unsigned char *)this + 0x112) == 1 || (flags & 8)))
            {
                destinationRectangle.left += client.left;
                destinationRectangle.right += client.left;
                destinationRectangle.top += client.top;
                destinationRectangle.bottom += client.top;
            }
        }
        else if (destination == 0 && (*((unsigned char *)this + 0x112) == 1 || (flags & 8)))
        {
            destinationRectangle.top = client.top;
            destinationRectangle.left = client.left;
            destinationRectangle.right = client.right;
            destinationRectangle.bottom = client.bottom;
            target = &destinationRectangle;
        }
    }
    EnterCriticalSection(*(void **)((char *)destinationNode + 0x24));
    SBDrawUnk005e5ec0Surface *object = *(SBDrawUnk005e5ec0Surface **)((char *)destinationNode + 0x10);
    long result = ((long (__stdcall *)(SBDrawUnk005e5ec0Surface *, Rectangle *, void *, const void *, unsigned long, void *))object->m_vtable[5])(
        object, target, *(void **)((char *)sourceNode + 0x10), sourceTarget, blitFlags, 0);
    LeaveCriticalSection(*(void **)((char *)destinationNode + 0x24));
    if (result != 0)
    {
        if (result == (long)0x887601c2)
        {
            object = *(SBDrawUnk005e5ec0Surface **)((char *)destinationNode + 0x10);
            ((long (__stdcall *)(SBDrawUnk005e5ec0Surface *))object->m_vtable[27])(object);
            return false;
        }
        SBAssert(0, "P:\\Robin Hood\\SBLibNG\\SBDrawManager.cpp", 0x7f5,
            // STRING: GAME 0x006b9754
            "Error during the blit DxErr = %s", SBDrawStringData(FUN_005f81d0(result)));
        return false;
    }
    return true;
}

#define SBDRAW_ALPHA_CALL(Method) \
    ((SBDrawUnk005e8450 *)this)->Method(sourcePixels, destinationPixels, alphaPixels, \
        width, height, sourceStride, destinationStride, alphaStride)
#define SBDRAW_ALPHA_KEY_CALL(Method) \
    ((SBDrawUnk005e8450 *)this)->Method(sourcePixels, destinationPixels, alphaPixels, \
        width, height, sourceStride, destinationStride, alphaStride, key)
#define SBDRAW_ALPHA_STRETCH_CALL(Method) \
    ((SBDrawUnk005e8450 *)this)->Method(sourcePixels, destinationPixels, alphaPixels, \
        width, height, sourceView.m_pitch, destinationView.m_pitch, stretchX, stretchY)
#define SBDRAW_ALPHA_KEY_STRETCH_CALL(Method) \
    ((SBDrawUnk005e8450 *)this)->Method(sourcePixels, destinationPixels, alphaPixels, key, \
        width, height, sourceView.m_pitch, destinationView.m_pitch, stretchX, stretchY)
#define SBDRAW_ALPHA_DIAGNOSTIC(Line, Message) \
    SBAssert(1, "P:\\Robin Hood\\SBLibNG\\SBDrawManager.cpp", Line, Message)

// FUNCTION: GAME 0x005e6900
bool SBDrawManager::BlitAlpha(unsigned long source, SBGeoBoundingBox2D *sourceBox,
    unsigned long destination, SBGeoBoundingBox2D *destinationBox,
    unsigned long alpha, unsigned long flags)
{
    SBDrawViewport sourceView;
    SBDrawViewport alphaView;
    SBDrawViewport destinationView;
    unsigned long options;
    float stretchX = 1.0f;
    float stretchY = 1.0f;
    options = m_70 | flags;
    if (!(options & 0x4700))
        options |= 0x400;
    if (source == 0 && !(options & 0x10))
        source = 1;
    if (destination == 0 && !(options & 8))
        destination = 1;
    if (!FUN_005e5a00(source, sourceView, 0)) {
        SBAssert(0, "P:\\Robin Hood\\SBLibNG\\SBDrawManager.cpp", 0xdd4,
            "Cannot get source surface viewport");
        return false;
    }
    if (alpha != source) {
        if (!FUN_005e5a00(alpha, alphaView, 0)) {
            FUN_005e5d30(source);
            SBAssert(0, "P:\\Robin Hood\\SBLibNG\\SBDrawManager.cpp", 0xde2,
                // STRING: GAME 0x006b9890
                "Cannot get alpha surface viewport");
            return false;
        }
    } else {
        alphaView = sourceView;
    }
    if (destination != source) {
        if (!FUN_005e5a00(destination, destinationView, 0)) {
            FUN_005e5d30(source);
            FUN_005e5d30(alpha);
            SBAssert(0, "P:\\Robin Hood\\SBLibNG\\SBDrawManager.cpp", 0xdf6,
                "Cannot get destination surface viewport");
            return false;
        }
    } else {
        destinationView = sourceView;
    }
    unsigned long width;
    unsigned long height;
    int destinationX;
    int destinationY;
    if (destinationBox) {
        width = (unsigned long)destinationBox->Width();
        height = (unsigned long)destinationBox->Height();
        destinationX = (int)destinationBox->m_p0.m_x;
        destinationY = (int)destinationBox->m_p0.m_y;
    } else {
        width = destinationView.m_width;
        height = destinationView.m_height;
        destinationX = 0;
        destinationY = 0;
    }
    if (width != 0 && height != 0) {
        unsigned short key;
        if (options & 1)
            key = sourceView.m_colorKey;
        long client[4];
        if (!m_fullscreen && (options & 0x10)) {
            GetClientRect(m_window, client);
            ClientToScreen(m_window, client);
            ClientToScreen(m_window, client + 2);
            if (source == 0) {
                destinationX += client[0];
                destinationY += client[0];
            }
        }
        int sourceX;
        int sourceY;
        if (sourceBox) {
            if (width != (unsigned long)sourceBox->Width() ||
                height != (unsigned long)sourceBox->Height()) {
                options |= 0x8000;
                stretchX = width / sourceBox->Width();
                stretchY = height / sourceBox->Height();
            }
            sourceX = (int)sourceBox->m_p0.m_x;
            sourceY = (int)sourceBox->m_p0.m_y;
        } else {
            if (width != sourceView.m_width || height != sourceView.m_height) {
                options |= 0x8000;
                stretchX = (float)width / sourceView.m_width;
                stretchY = (float)height / sourceView.m_height;
            }
            sourceX = 0;
            sourceY = 0;
        }
        unsigned short *sourcePixels = sourceView.m_pixels + sourceX + (sourceView.m_pitch >> 1) * sourceY;
        unsigned short *alphaPixels = alphaView.m_pixels + sourceX + (alphaView.m_pitch >> 1) * sourceY;
        unsigned short *destinationPixels = destinationView.m_pixels + destinationX + (destinationView.m_pitch >> 1) * destinationY;
        unsigned long sourceStride;
        unsigned long destinationStride;
        unsigned long alphaStride;
        if (!(options & 0x8000)) {
            sourceStride = sourceView.m_pitch - width * 2;
            alphaStride = alphaView.m_pitch - width * 2;
            destinationStride = destinationView.m_pitch - width * 2;
        }
        if (stretchX < 1.0f) {
            stretchX = 0.5f;
            stretchY = 0.5f;
        }
        options &= ~0x18ul;
        switch (options) {
        case 0x10100:
            // STRING: GAME 0x006b9a88
            SBDRAW_ALPHA_DIAGNOSTIC(0xec0, "Calling BlitRedAlpha15");
            SBDRAW_ALPHA_CALL(FUN_005e7710); break;
        case 0x10101: SBDRAW_ALPHA_KEY_CALL(FUN_005e7880); break;
        case 0x10200:
            // STRING: GAME 0x006b9a74
            SBDRAW_ALPHA_DIAGNOSTIC(0xecf, "BlitGreenAlpha15");
            SBDRAW_ALPHA_CALL(FUN_005e78c0); break;
        case 0x10201: SBDRAW_ALPHA_KEY_CALL(FUN_005e7a30); break;
        case 0x10400:
            // STRING: GAME 0x006b9a64
            SBDRAW_ALPHA_DIAGNOSTIC(0xede, "BlitBlueAlpha15");
            SBDRAW_ALPHA_CALL(FUN_005e7bc0); break;
        case 0x10401: SBDRAW_ALPHA_KEY_CALL(FUN_005e7d30); break;
        case 0x11101:
            // STRING: GAME 0x006b9a24
            SBDRAW_ALPHA_DIAGNOSTIC(0xeca, "BlitRedAlphaInvTransparent15"); break;
        case 0x11201:
            // STRING: GAME 0x006b9a44
            SBDRAW_ALPHA_DIAGNOSTIC(0xed9, "BlitGreenAlphaInvTransparent15"); break;
        case 0x11401: SBDRAW_ALPHA_KEY_CALL(FUN_005e7d70); break;
        case 0x12401: SBDRAW_ALPHA_KEY_CALL(FUN_005e7da0); break;
        case 0x18100: SBDRAW_ALPHA_STRETCH_CALL(FUN_005ea670); break;
        case 0x18101: SBDRAW_ALPHA_KEY_STRETCH_CALL(FUN_005ea5a0); break;
        case 0x18201: SBDRAW_ALPHA_KEY_STRETCH_CALL(FUN_005e9dc0); break;
        case 0x18400:
            // STRING: GAME 0x006b9a08
            SBDRAW_ALPHA_DIAGNOSTIC(0xf31, "BlitBlueAlphaStretching15");
            SBDRAW_ALPHA_STRETCH_CALL(FUN_005e99f0); break;
        case 0x18401: SBDRAW_ALPHA_KEY_STRETCH_CALL(FUN_005e9790); break;
        case 0x19101:
            // STRING: GAME 0x006b99e0
            SBDRAW_ALPHA_DIAGNOSTIC(0xf1d, "BlitRedAlphaInvTransparentStretching15"); break;
        case 0x19200:
            // STRING: GAME 0x006b9998
            SBDRAW_ALPHA_DIAGNOSTIC(0xf22, "BlitGreenAlphaStretching15");
            SBDRAW_ALPHA_STRETCH_CALL(FUN_005ea1d0); break;
        case 0x19201:
            // STRING: GAME 0x006b99b4
            SBDRAW_ALPHA_DIAGNOSTIC(0xf2c, "BlitGreenAlphaInvTransparentStretching15"); break;
        case 0x19401: SBDRAW_ALPHA_KEY_STRETCH_CALL(FUN_005e9860); break;
        case 0x1a401: SBDRAW_ALPHA_KEY_STRETCH_CALL(FUN_005e9920); break;
        case 0x20100: SBDRAW_ALPHA_CALL(FUN_005e7de0); break;
        case 0x20101: SBDRAW_ALPHA_KEY_CALL(FUN_005e7f60); break;
        case 0x20200: SBDRAW_ALPHA_CALL(FUN_005e7fa0); break;
        case 0x20201: SBDRAW_ALPHA_KEY_CALL(FUN_005e8110); break;
        case 0x20400:
            // STRING: GAME 0x006b9988
            SBDRAW_ALPHA_DIAGNOSTIC(0xf07, "BlitBlueAlpha16");
            SBDRAW_ALPHA_CALL(FUN_005e82a0); break;
        case 0x20401: SBDRAW_ALPHA_KEY_CALL(FUN_005e8410); break;
        case 0x21101:
            // STRING: GAME 0x006b9948
            SBDRAW_ALPHA_DIAGNOSTIC(0xef4, "BlitRedAlphaInvTransparent16"); break;
        case 0x21201:
            // STRING: GAME 0x006b9968
            SBDRAW_ALPHA_DIAGNOSTIC(0xf02, "BlitGreenAlphaInvTransparent16"); break;
        case 0x21401: SBDRAW_ALPHA_KEY_CALL(FUN_005e8450); break;
        case 0x22401: SBDRAW_ALPHA_KEY_CALL(FUN_005e84a0); break;
        case 0x28100: SBDRAW_ALPHA_STRETCH_CALL(FUN_005e93c0); break;
        case 0x28101: SBDRAW_ALPHA_KEY_STRETCH_CALL(FUN_005e92f0); break;
        case 0x28200: SBDRAW_ALPHA_STRETCH_CALL(FUN_005e8f20); break;
        case 0x28201: SBDRAW_ALPHA_KEY_STRETCH_CALL(FUN_005e8b10); break;
        case 0x28400:
            // STRING: GAME 0x006b992c
            SBDRAW_ALPHA_DIAGNOSTIC(0xf56, "BlitBlueAlphaStretching16");
            SBDRAW_ALPHA_STRETCH_CALL(FUN_005e8740); break;
        case 0x28401: SBDRAW_ALPHA_KEY_STRETCH_CALL(FUN_005e84e0); break;
        case 0x29101:
            // STRING: GAME 0x006b98d8
            SBDRAW_ALPHA_DIAGNOSTIC(0xf43, "BlitRedAlphaInvTransparentStretching16"); break;
        case 0x29201:
            // STRING: GAME 0x006b9900
            SBDRAW_ALPHA_DIAGNOSTIC(0xf51, "BlitGreenAlphaInvTransparentStretching16"); break;
        case 0x29401: SBDRAW_ALPHA_KEY_STRETCH_CALL(FUN_005e85b0); break;
        case 0x2a401: SBDRAW_ALPHA_KEY_STRETCH_CALL(FUN_005e8670); break;
        default:
            SBAssert(0, "P:\\Robin Hood\\SBLibNG\\SBDrawManager.cpp", 0xf7c,
                // STRING: GAME 0x006b9848
                "Incompatible flag in the blit");
        }
        FUN_005e5ea0(sourceView);
        if (destination != source)
            FUN_005e5ea0(destinationView);
        if (alpha != source)
            FUN_005e5ea0(alphaView);
        return true;
    }
    if (destination != source && !FUN_005e5ea0(destinationView))
        SBAssert(0, "P:\\Robin Hood\\SBLibNG\\SBDrawManager.cpp", 0xe20,
            "Cannot release destination surface viewport");
    if (alpha != source && !FUN_005e5ea0(alphaView))
        SBAssert(0, "P:\\Robin Hood\\SBLibNG\\SBDrawManager.cpp", 0xe28,
            // STRING: GAME 0x006b97f4
            "Cannot release alpha surface viewport");
    if (!FUN_005e5ea0(sourceView))
        SBAssert(0, "P:\\Robin Hood\\SBLibNG\\SBDrawManager.cpp", 0xe2e,
            "Cannot release source surface viewport");
    return false;
}

#undef SBDRAW_ALPHA_DIAGNOSTIC
#undef SBDRAW_ALPHA_KEY_STRETCH_CALL
#undef SBDRAW_ALPHA_STRETCH_CALL
#undef SBDRAW_ALPHA_KEY_CALL
#undef SBDRAW_ALPHA_CALL

void EmitSBDrawManagerBlit(SBDrawManager *draw, unsigned long source, unsigned long destination)
{
    draw->FUN_005e6440(source, 0, destination, 0, 0);
    draw->BlitColoredAlphaKeying(source, 0, destination, 0, 0, 0, 0, 0);
    draw->BlitAlphaConstant(source, 0, destination, 0, 0, 0);
    draw->BlitAlpha(source, 0, destination, 0, source, 0);
}

#include "SBGeoVector2D.h"

inline SBResourceUnkKeyIterator SBDrawFindExternalEnd(SBDrawUnk005f0090 &tree, const unsigned long &key)
{
    SBResourceUnkKeyIterator found((SBResourceUnkKeyNode *)tree.FUN_005f0090(key));
    SBResourceUnkTreeEnd &view = (SBResourceUnkTreeEnd &)tree;
    return (found.m_node != view.FUN_00617690().m_node && key >= found.m_node->m_key
        ? found : view.FUN_00617690());
}

// FUNCTION: GAME 0x005e57e0
void SBDrawManager::FUN_005e57e0(unsigned surface, SBGeoVector2D &size)
{
    if (surface == 0) surface = 1;
    SBDrawUnk005f0090 &tree = *(SBDrawUnk005f0090 *)((char *)this + 0x54);
    const unsigned long &key = *(const unsigned long *)&surface;
    SBDrawUnk005f0090Node *node = (SBDrawUnk005f0090Node *)SBDrawFindExternalEnd(tree, key).m_node;
    if (node == *(SBDrawUnk005f0090Node **)((char *)this + 0x58)) {
        SBAssert(0, "P:\\Robin Hood\\SBLibNG\\SBDrawManager.cpp", 0x4e1,
            "Trying to access an inexisting surface");
        return;
    }
    float height = node->m_height;
    size.m_x = node->m_width;
    size.m_y = height;
}

#define SBDRAW_BLEND_PIXEL_FUNCTION(Name, RedShift, GreenShift, GreenMask, SourceGreenMask) \
static __forceinline unsigned short Name(unsigned short source, unsigned short destination, unsigned short weight) \
{ \
    unsigned short sourceRed = (source >> RedShift) & 0xf8; \
    unsigned short sourceGreen = (source >> GreenShift) & SourceGreenMask; \
    unsigned short sourceBlue = (source & 0x1f) << 3; \
    int red = sourceRed * weight >> 8; \
    int green = sourceGreen * weight >> 8; \
    int blue = sourceBlue * weight >> 8; \
    unsigned short inverse = 256 - weight; \
    unsigned short destinationRed = (destination >> RedShift) & 0xf8; \
    unsigned short destinationGreen = (destination >> GreenShift) & GreenMask; \
    unsigned short destinationBlue = (destination & 0x1f) << 3; \
    unsigned char finalRed = (destinationRed * inverse >> 8) + red; \
    unsigned char finalGreen = (destinationGreen * inverse >> 8) + green; \
    unsigned short finalBlue = (destinationBlue * inverse >> 8) + blue; \
    return (((finalRed & 0xf8) << 5) + (finalGreen & GreenMask)) * (1 << GreenShift) + (finalBlue >> 3); \
}

SBDRAW_BLEND_PIXEL_FUNCTION(SBDrawBlendPixel15, 7, 2, 0xf8, 0xf8)
SBDRAW_BLEND_PIXEL_FUNCTION(SBDrawBlendPixel16, 8, 3, 0xfc, 0xfc)
SBDRAW_BLEND_PIXEL_FUNCTION(SBDrawBlendPixel16Green, 8, 3, 0xfc, 0xf8)

#undef SBDRAW_BLEND_PIXEL_FUNCTION

// Parked: scalar component live ranges add a frame slot and reorder pixel reads.
// STUB: GAME 0x005e7710
bool SBDrawUnk005e8450::FUN_005e7710(unsigned short *source, unsigned short *destination, unsigned short *alpha,
    unsigned width, unsigned height, unsigned sourceStride, unsigned destinationStride, unsigned alphaStride)
{
    for (unsigned rows = height; rows > 0; --rows) {
        for (unsigned columns = width; columns > 0; --columns) {
            unsigned short foreground = *source;
            unsigned short weight = (*alpha >> 7) & 0xf8;
            *destination = SBDrawBlendPixel15(foreground, *destination, weight);
            ++destination;
            ++alpha;
            ++source;
        }
        source = (unsigned short *)((char *)source + sourceStride);
        alpha = (unsigned short *)((char *)alpha + alphaStride);
        destination = (unsigned short *)((char *)destination + destinationStride);
    }
    return true;
}

// FUNCTION: GAME 0x005e7880
bool SBDrawUnk005e8450::FUN_005e7880(void *arg1, void *arg2, void *arg3,
    int arg4, int arg5, int arg6, int arg7, int arg8, unsigned short arg9)
{
    FUN_00623850(arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8);
    return true;
}

// Parked: component live ranges add a frame slot and reorder source/alpha/destination reads.
// STUB: GAME 0x005e78c0
bool SBDrawUnk005e8450::FUN_005e78c0(unsigned short *source, unsigned short *destination, unsigned short *alpha,
    unsigned width, unsigned height, unsigned sourceStride, unsigned destinationStride, unsigned alphaStride)
{
    for (unsigned rows = height; rows > 0; --rows)
    {
        for (unsigned columns = width; columns > 0; --columns)
        {
            *destination = SBDrawBlendPixel15(*source, *destination, (*alpha >> 2) & 0xf8);
            ++destination;
            ++alpha;
            ++source;
        }
        source = (unsigned short *)((char *)source + sourceStride);
        alpha = (unsigned short *)((char *)alpha + alphaStride);
        destination = (unsigned short *)((char *)destination + destinationStride);
    }
    return true;
}

// Parked: component live ranges and loop-parameter reload scheduling differ.
// STUB: GAME 0x005e7a30
bool SBDrawUnk005e8450::FUN_005e7a30(unsigned short *source, unsigned short *destination, unsigned short *alpha,
    unsigned width, unsigned height, unsigned sourceStride, unsigned destinationStride, unsigned alphaStride, unsigned short key)
{
    for (unsigned rows = height; rows > 0; --rows)
    {
        for (unsigned columns = width; columns > 0; --columns)
        {
            if (*source != key)
            {
                unsigned short weight = (*alpha >> 1) & 0x1f0;
                if (weight > 255)
                    weight = 255;
                *destination = SBDrawBlendPixel15(*source, *destination, weight);
            }
            ++destination;
            ++alpha;
            ++source;
        }
        source = (unsigned short *)((char *)source + sourceStride);
        alpha = (unsigned short *)((char *)alpha + alphaStride);
        destination = (unsigned short *)((char *)destination + destinationStride);
    }
    return true;
}

// Parked: component live ranges and loop-parameter reload scheduling differ.
// STUB: GAME 0x005e7bc0
bool SBDrawUnk005e8450::FUN_005e7bc0(unsigned short *source, unsigned short *destination, unsigned short *alpha,
    unsigned width, unsigned height, unsigned sourceStride, unsigned destinationStride, unsigned alphaStride)
{
    for (unsigned rows = height; rows > 0; --rows)
    {
        for (unsigned columns = width; columns > 0; --columns)
        {
            *destination = SBDrawBlendPixel15(*source, *destination, (*(unsigned char *)alpha & 0x1f) << 3);
            ++destination;
            ++alpha;
            ++source;
        }
        source = (unsigned short *)((char *)source + sourceStride);
        alpha = (unsigned short *)((char *)alpha + alphaStride);
        destination = (unsigned short *)((char *)destination + destinationStride);
    }
    return true;
}

// FUNCTION: GAME 0x005e7d30
bool SBDrawUnk005e8450::FUN_005e7d30(void *arg1, void *arg2, void *arg3,
    int arg4, int arg5, int arg6, int arg7, int arg8, unsigned short arg9)
{
    FUN_00623f10(arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8);
    return true;
}

// FUNCTION: GAME 0x005e7d70
bool SBDrawUnk005e8450::FUN_005e7d70(void *arg1, void *arg2, void *arg3,
    int arg4, int arg5, int arg6, int arg7, int arg8, unsigned short arg9)
{
    FUN_006242c4(arg1, arg2, arg4, arg5, arg6, arg7);
    return true;
}

// FUNCTION: GAME 0x005e7da0
bool SBDrawUnk005e8450::FUN_005e7da0(void *arg1, void *arg2, void *arg3,
    int arg4, int arg5, int arg6, int arg7, int arg8, unsigned short arg9)
{
    FUN_00623c1c(arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8);
    return true;
}

// Parked: component live ranges and loop-parameter reload scheduling differ.
// STUB: GAME 0x005e7de0
bool SBDrawUnk005e8450::FUN_005e7de0(unsigned short *source, unsigned short *destination, unsigned short *alpha,
    unsigned width, unsigned height, unsigned sourceStride, unsigned destinationStride, unsigned alphaStride)
{
    for (unsigned rows = height; rows > 0; --rows)
    {
        for (unsigned columns = width; columns > 0; --columns)
        {
            *destination = SBDrawBlendPixel16(*source, *destination, ((unsigned char *)alpha)[1] & 0xf8);
            ++destination;
            ++alpha;
            ++source;
        }
        source = (unsigned short *)((char *)source + sourceStride);
        alpha = (unsigned short *)((char *)alpha + alphaStride);
        destination = (unsigned short *)((char *)destination + destinationStride);
    }
    return true;
}

// FUNCTION: GAME 0x005e7f60
bool SBDrawUnk005e8450::FUN_005e7f60(void *arg1, void *arg2, void *arg3,
    int arg4, int arg5, int arg6, int arg7, int arg8, unsigned short arg9)
{
    FUN_00622800(arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8);
    return true;
}

// Parked: component live ranges add a frame slot and reorder source/alpha/destination reads.
// STUB: GAME 0x005e7fa0
bool SBDrawUnk005e8450::FUN_005e7fa0(unsigned short *source, unsigned short *destination, unsigned short *alpha,
    unsigned width, unsigned height, unsigned sourceStride, unsigned destinationStride, unsigned alphaStride)
{
    for (unsigned rows = height; rows > 0; --rows)
    {
        for (unsigned columns = width; columns > 0; --columns)
        {
            *destination = SBDrawBlendPixel16Green(*source, *destination, (*alpha >> 3) & 0xfc);
            ++destination;
            ++alpha;
            ++source;
        }
        source = (unsigned short *)((char *)source + sourceStride);
        alpha = (unsigned short *)((char *)alpha + alphaStride);
        destination = (unsigned short *)((char *)destination + destinationStride);
    }
    return true;
}

// Parked: scalar component live ranges and keyed-loop scheduling differ.
// STUB: GAME 0x005e8110
bool SBDrawUnk005e8450::FUN_005e8110(unsigned short *source, unsigned short *destination, unsigned short *alpha,
    unsigned width, unsigned height, unsigned sourceStride, unsigned destinationStride, unsigned alphaStride, unsigned short key)
{
    for (unsigned rows = height; rows > 0; --rows) {
        for (unsigned columns = width; columns > 0; --columns) {
            unsigned short foreground = *source;
            if (foreground != key) {
                unsigned short weight = (*alpha >> 3) & 0xfc;
                if (weight > 255)
                    weight = 255;
                *destination = SBDrawBlendPixel16(foreground, *destination, weight);
            }
            ++destination;
            ++alpha;
            ++source;
        }
        source = (unsigned short *)((char *)source + sourceStride);
        alpha = (unsigned short *)((char *)alpha + alphaStride);
        destination = (unsigned short *)((char *)destination + destinationStride);
    }
    return true;
}

// Parked: component live ranges and loop-parameter reload scheduling differ.
// STUB: GAME 0x005e82a0
bool SBDrawUnk005e8450::FUN_005e82a0(unsigned short *source, unsigned short *destination, unsigned short *alpha,
    unsigned width, unsigned height, unsigned sourceStride, unsigned destinationStride, unsigned alphaStride)
{
    for (unsigned rows = height; rows > 0; --rows)
    {
        for (unsigned columns = width; columns > 0; --columns)
        {
            *destination = SBDrawBlendPixel16(*source, *destination, (*(unsigned char *)alpha & 0x1f) << 3);
            ++destination;
            ++alpha;
            ++source;
        }
        source = (unsigned short *)((char *)source + sourceStride);
        alpha = (unsigned short *)((char *)alpha + alphaStride);
        destination = (unsigned short *)((char *)destination + destinationStride);
    }
    return true;
}

// FUNCTION: GAME 0x005e8410
bool SBDrawUnk005e8450::FUN_005e8410(void *arg1, void *arg2, void *arg3,
    int arg4, int arg5, int arg6, int arg7, int arg8, unsigned short arg9)
{
    FUN_00622eb4(arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8);
    return true;
}

// FUNCTION: GAME 0x005e8450
bool SBDrawUnk005e8450::FUN_005e8450(void *source, void *destination, void *alpha,
    int width, int height, int sourceStride, int destinationStride, int arg8, unsigned short arg9)
{
    if (alpha != source)
        SBAssert(1,
            // STRING: GAME 0x006b9264
            "P:\\Robin Hood\\SBLibNG\\SBDrawManager.cpp", 0x141c,
            // STRING: GAME 0x006b9aa0
            "This method does not support different alpha & source pointer");
    FUN_00623268(source, destination, width, height, sourceStride, destinationStride);
    return true;
}

// FUNCTION: GAME 0x005e84a0
bool SBDrawUnk005e8450::FUN_005e84a0(void *arg1, void *arg2, void *arg3,
    int arg4, int arg5, int arg6, int arg7, int arg8, unsigned short arg9)
{
    FUN_00622bc0(arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8);
    return true;
}

// FUNCTION: GAME 0x005e84e0
bool SBDrawUnk005e8450::FUN_005e84e0(void *source, void *destination, void *alpha,
    unsigned short arg4, int width, int height, int sourceStride, int destinationStride,
    float stretchX, float stretchY)
{
    if (stretchX == 2.0f && stretchY == 2.0f) {
        FUN_00622fd4(source, destination, alpha, width, height,
            sourceStride, destinationStride, sourceStride);
        return true;
    }
    if (stretchX == 0.5f && stretchY == 0.5f) {
        FUN_00623128(source, destination, alpha, width, height,
            sourceStride, destinationStride, sourceStride);
        return true;
    }
    SBAssert(0, "P:\\Robin Hood\\SBLibNG\\SBDrawManager.cpp", 0x14ca,
        // STRING: GAME 0x006b9ae0
        "This method is not supported for stretching factors different of 2 or 0.5 !");
    return true;
}

// FUNCTION: GAME 0x005e85b0
bool SBDrawUnk005e8450::FUN_005e85b0(void *source, void *destination, void *alpha,
    unsigned short arg4, int width, int height, int sourceStride, int destinationStride,
    float stretchX, float stretchY)
{
    if (stretchX == 2.0f && stretchY == 2.0f) {
        FUN_00623360(source, destination, width, height, sourceStride, destinationStride);
        return true;
    }
    if (stretchX == 0.5f && stretchY == 0.5f) {
        FUN_0062348c(source, destination, width, height, sourceStride, destinationStride);
        return true;
    }
    SBAssert(0, "P:\\Robin Hood\\SBLibNG\\SBDrawManager.cpp", 0x1578,
        "This method is not supported for stretching factors different of 2 or 0.5 !");
    return true;
}

// FUNCTION: GAME 0x005e8670
bool SBDrawUnk005e8450::FUN_005e8670(void *source, void *destination, void *alpha,
    unsigned short arg4, int width, int height, int sourceStride, int destinationStride,
    float stretchX, float stretchY)
{
    if (stretchX == 2.0f && stretchY == 2.0f) {
        FUN_00622ca0(source, destination, alpha, width, height,
            sourceStride, destinationStride, sourceStride);
        return true;
    }
    if (stretchX == 0.5f && stretchY == 0.5f) {
        FUN_00622db4(source, destination, alpha, width, height,
            sourceStride, destinationStride, sourceStride);
        return true;
    }
    SBAssert(0, "P:\\Robin Hood\\SBLibNG\\SBDrawManager.cpp", 0x1628,
        "This method is not supported for stretching factors different of 2 or 0.5 !");
    return true;
}

extern "C" double __cdecl floor(double);

// FUNCTION: GAME 0x005e8740
bool SBDrawUnk005e8450::FUN_005e8740(unsigned short *source, unsigned short *destination,
    unsigned short *alpha, unsigned width, unsigned height, unsigned sourceStride,
    unsigned destinationStride, float stretchX, float stretchY)
{
    unsigned short *previous = 0;
    float vertical = 0.0f;
    unsigned short originalWidth = width;
    height = (unsigned short)floor(height / stretchY);
    width = (unsigned short)floor(width / stretchX);
    unsigned short pixel;
    for (unsigned short row = 0; row < height; ++row) {
        unsigned short *destinationRow = destination;
        unsigned short *sourceRow = source;
        unsigned short *alphaRow = alpha;
        float horizontal = 0.0f;
        if (previous != destination) {
            for (unsigned short column = 0; column < width; ++column) {
                if (previous != destination) {
                    unsigned short foreground = *source;
                    unsigned short opacity = (*alpha & 0x1f) << 3;
                    unsigned short background = *destination;
                    unsigned short inverse = 0x100 - opacity;
                    unsigned short sourceRed = (foreground >> 8) & 0xf8;
                    unsigned short destinationRed = (background >> 8) & 0xf8;
                    unsigned short sourceGreen = (foreground >> 3) & 0xfc;
                    unsigned short destinationGreen = (background >> 3) & 0xfc;
                    unsigned short sourceBlue = (foreground & 0x1f) << 3;
                    unsigned short destinationBlue = (background & 0x1f) << 3;
                    sourceRed = sourceRed * opacity >> 8;
                    destinationRed = destinationRed * inverse >> 8;
                    sourceGreen = sourceGreen * opacity >> 8;
                    destinationGreen = destinationGreen * inverse >> 8;
                    sourceBlue = sourceBlue * opacity >> 8;
                    destinationBlue = destinationBlue * inverse >> 8;
                    pixel = (((((sourceRed & 0xf8) + (destinationRed & 0xf8)) << 5)
                        + (sourceGreen & 0xfc) + (destinationGreen & 0xfc)) << 3)
                        + (unsigned short)(sourceBlue >> 3) + (unsigned short)(destinationBlue >> 3);
                    *destination = pixel;
                }
                previous = destination;
                horizontal += stretchX;
                ++source;
                ++alpha;
                if (horizontal >= 1.0f) {
                    ++destination;
                    double repetitions = horizontal - 1.0f;
                    unsigned short repeat = 0;
                    if (floor(repetitions) > 0.0) {
                        do {
                            *destination++ = pixel;
                            ++repeat;
                        } while (repeat < floor(repetitions));
                    }
                    horizontal -= floor(horizontal);
                }
            }
        }
        destination = destinationRow;
        previous = destinationRow;
        source = sourceRow + (sourceStride >> 1);
        alpha = alphaRow + (sourceStride >> 1);
        vertical += stretchY;
        if (vertical >= 1.0f) {
            destination += destinationStride >> 1;
            double repetitions = vertical - 1.0f;
            unsigned short repeat = 0;
            if (floor(repetitions) > 0.0) {
                do {
                    memcpy(destination, destinationRow, originalWidth << 1);
                    destination += destinationStride >> 1;
                    ++repeat;
                } while (repeat < floor(repetitions));
            }
            vertical -= floor(vertical);
        }
    }
    return true;
}

#define SBDRAW_SCALED_BLEND_PIXEL(RedShift, GreenShift, SourceGreenMask, DestinationGreenMask) \
    unsigned short sourceRed = (foreground >> RedShift) & 0xf8; \
    unsigned short destinationRed = (background >> RedShift) & 0xf8; \
    unsigned short sourceGreen = (foreground >> GreenShift) & SourceGreenMask; \
    unsigned short destinationGreen = (background >> GreenShift) & DestinationGreenMask; \
    unsigned short sourceBlue = (foreground & 0x1f) << 3; \
    unsigned short destinationBlue = (background & 0x1f) << 3; \
    sourceRed = sourceRed * opacity >> 8; \
    destinationRed = destinationRed * inverse >> 8; \
    sourceGreen = sourceGreen * opacity >> 8; \
    destinationGreen = destinationGreen * inverse >> 8; \
    sourceBlue = sourceBlue * opacity >> 8; \
    destinationBlue = destinationBlue * inverse >> 8; \
    pixel = (((((sourceRed & 0xf8) + (destinationRed & 0xf8)) << 5) \
        + (sourceGreen & SourceGreenMask) + (destinationGreen & DestinationGreenMask)) << GreenShift) \
        + (unsigned short)(sourceBlue >> 3) + (unsigned short)(destinationBlue >> 3);

#define SBDRAW_SCALED_ALPHA_BODY(RedShift, GreenShift, SourceGreenMask, DestinationGreenMask, Opacity) \
    unsigned short *previous = 0; \
    float vertical = 0.0f; \
    unsigned short originalWidth = width; \
    height = (unsigned short)floor(height / stretchY); \
    width = (unsigned short)floor(width / stretchX); \
    unsigned short pixel; \
    for (unsigned short row = 0; row < height; ++row) { \
        unsigned short *destinationRow = destination; \
        unsigned short *sourceRow = source; \
        unsigned short *alphaRow = alpha; \
        float horizontal = 0.0f; \
        if (previous != destination) { \
            for (unsigned short column = 0; column < width; ++column) { \
                if (previous != destination) { \
                    unsigned short foreground = *source; \
                    unsigned short opacity = Opacity; \
                    unsigned short background = *destination; \
                    unsigned short inverse = 0x100 - opacity; \
                    SBDRAW_SCALED_BLEND_PIXEL(RedShift, GreenShift, SourceGreenMask, DestinationGreenMask) \
                    *destination = pixel; \
                } \
                previous = destination; \
                horizontal += stretchX; \
                ++source; \
                ++alpha; \
                if (horizontal >= 1.0f) { \
                    ++destination; \
                    double repetitions = horizontal - 1.0f; \
                    unsigned short repeat = 0; \
                    if (floor(repetitions) > 0.0) { \
                        do { \
                            *destination++ = pixel; \
                            ++repeat; \
                        } while (repeat < floor(repetitions)); \
                    } \
                    horizontal -= floor(horizontal); \
                } \
            } \
        } \
        destination = destinationRow; \
        previous = destinationRow; \
        source = sourceRow + (sourceStride >> 1); \
        alpha = alphaRow + (sourceStride >> 1); \
        vertical += stretchY; \
        if (vertical >= 1.0f) { \
            destination += destinationStride >> 1; \
            double repetitions = vertical - 1.0f; \
            unsigned short repeat = 0; \
            if (floor(repetitions) > 0.0) { \
                do { \
                    memcpy(destination, destinationRow, originalWidth << 1); \
                    destination += destinationStride >> 1; \
                    ++repeat; \
                } while (repeat < floor(repetitions)); \
            } \
            vertical -= floor(vertical); \
        } \
    } \
    return true;

#define SBDRAW_SCALED_KEYED_ALPHA_BODY(RedShift, GreenShift, SourceGreenMask, DestinationGreenMask, Opacity) \
    unsigned short *previous = 0; \
    float vertical = 0.0f; \
    unsigned short originalWidth = width; \
    height = (unsigned short)floor(height / stretchY); \
    width = (unsigned short)floor(width / stretchX); \
    unsigned short pixel; \
    for (unsigned short row = 0; row < height; ++row) { \
        unsigned short *destinationRow = destination; \
        unsigned short *sourceRow = source; \
        unsigned short *alphaRow = alpha; \
        float horizontal = 0.0f; \
        if (previous != destination) { \
            for (unsigned short column = 0; column < width; ++column) { \
                if (previous != destination) { \
                    unsigned short foreground = *source; \
                    if (foreground != (unsigned short)key) { \
                        unsigned short opacity = Opacity; \
                        if (opacity > 255) opacity = 255; \
                        unsigned short inverse = 0x100 - opacity; \
                        unsigned short background = *destination; \
                        SBDRAW_SCALED_BLEND_PIXEL(RedShift, GreenShift, SourceGreenMask, DestinationGreenMask) \
                        *destination = pixel; \
                    } else \
                        pixel = key; \
                } \
                previous = destination; \
                horizontal += stretchX; \
                ++source; \
                ++alpha; \
                if (horizontal >= 1.0f) { \
                    ++destination; \
                    if (pixel != (unsigned short)key) { \
                        unsigned short repeat = 0; \
                        double repetitions = horizontal - 1.0f; \
                        if (floor(repetitions) > 0.0) { \
                            do { \
                                *destination++ = pixel; \
                                ++repeat; \
                            } while (repeat < floor(repetitions)); \
                        } \
                    } else \
                        destination += (unsigned short)floor(horizontal - 1.0f); \
                    horizontal -= floor(horizontal); \
                } \
            } \
        } \
        destination = destinationRow; \
        previous = destinationRow; \
        source = sourceRow + (sourceStride >> 1); \
        alpha = alphaRow + (sourceStride >> 1); \
        vertical += stretchY; \
        if (vertical >= 1.0f) { \
            destination += destinationStride >> 1; \
            double repetitions = vertical - 1.0f; \
            unsigned short repeat = 0; \
            if (floor(repetitions) > 0.0) { \
                do { \
                    memcpy(destination, destinationRow, originalWidth << 1); \
                    destination += destinationStride >> 1; \
                    ++repeat; \
                } while (repeat < floor(repetitions)); \
            } \
            vertical -= floor(vertical); \
        } \
    } \
    return true;

// FUNCTION: GAME 0x005e8b10
bool SBDrawUnk005e8450::FUN_005e8b10(unsigned short *source, unsigned short *destination,
    unsigned short *alpha, unsigned short key, unsigned width, unsigned height, unsigned sourceStride,
    unsigned destinationStride, float stretchX, float stretchY)
{
    SBDRAW_SCALED_KEYED_ALPHA_BODY(8, 3, 0xfc, 0xfc, (*alpha & 0x7c0) >> 2)
}

// FUNCTION: GAME 0x005e8f20
bool SBDrawUnk005e8450::FUN_005e8f20(unsigned short *source, unsigned short *destination,
    unsigned short *alpha, unsigned width, unsigned height, unsigned sourceStride,
    unsigned destinationStride, float stretchX, float stretchY)
{
    SBDRAW_SCALED_ALPHA_BODY(8, 3, 0xfc, 0xfc, (*alpha & 0x7c0) >> 3)
}

// FUNCTION: GAME 0x005e92f0
bool SBDrawUnk005e8450::FUN_005e92f0(void *source, void *destination, void *alpha,
    unsigned short arg4, int width, int height, int sourceStride, int destinationStride,
    float stretchX, float stretchY)
{
    if (stretchX == 2.0f && stretchY == 2.0f) {
        FUN_00622924(source, destination, alpha, width, height,
            sourceStride, destinationStride, sourceStride);
        return true;
    }
    if (stretchX == 0.5f && stretchY == 0.5f) {
        FUN_00622a7c(source, destination, alpha, width, height,
            sourceStride, destinationStride, sourceStride);
        return true;
    }
    SBAssert(0, "P:\\Robin Hood\\SBLibNG\\SBDrawManager.cpp", 0x1872,
        "This method is not supported for stretching factors different of 2 or 0.5 !");
    return true;
}

// FUNCTION: GAME 0x005e93c0
bool SBDrawUnk005e8450::FUN_005e93c0(unsigned short *source, unsigned short *destination,
    unsigned short *alpha, unsigned width, unsigned height, unsigned sourceStride,
    unsigned destinationStride, float stretchX, float stretchY)
{
    SBDRAW_SCALED_ALPHA_BODY(8, 3, 0xfc, 0xfc, (*alpha >> 8) & 0xf8)
}

// FUNCTION: GAME 0x005e9790
bool SBDrawUnk005e8450::FUN_005e9790(void *source, void *destination, void *alpha,
    unsigned short arg4, int width, int height, int sourceStride, int destinationStride,
    float stretchX, float stretchY)
{
    if (stretchX == 2.0f && stretchY == 2.0f) {
        FUN_00624030(source, destination, alpha, width, height,
            sourceStride, destinationStride, sourceStride);
        return true;
    }
    if (stretchX == 0.5f && stretchY == 0.5f) {
        FUN_00624184(source, destination, alpha, width, height,
            sourceStride, destinationStride, sourceStride);
        return true;
    }
    SBAssert(0, "P:\\Robin Hood\\SBLibNG\\SBDrawManager.cpp", 0x19a7,
        "This method is not supported for stretching factors different of 2 or 0.5 !");
    return true;
}

// FUNCTION: GAME 0x005e9860
bool SBDrawUnk005e8450::FUN_005e9860(void *source, void *destination, void *alpha,
    unsigned short arg4, int width, int height, int sourceStride, int destinationStride,
    float stretchX, float stretchY)
{
    if (stretchX == 2.0f && stretchY == 2.0f) {
        FUN_006243c0(source, destination, width, height, sourceStride, destinationStride);
        return true;
    }
    if (stretchX == 0.5f && stretchY == 0.5f) {
        FUN_006244ec(source, destination, width, height, sourceStride, destinationStride);
        return true;
    }
    SBAssert(0, "P:\\Robin Hood\\SBLibNG\\SBDrawManager.cpp", 0x1a58,
        "This method is not supported for stretching factors different of 2 or 0.5 !");
    return true;
}

// FUNCTION: GAME 0x005e9920
bool SBDrawUnk005e8450::FUN_005e9920(void *source, void *destination, void *alpha,
    unsigned short arg4, int width, int height, int sourceStride, int destinationStride,
    float stretchX, float stretchY)
{
    if (stretchX == 2.0f && stretchY == 2.0f) {
        FUN_00623cfc(source, destination, alpha, width, height,
            sourceStride, destinationStride, sourceStride);
        return true;
    }
    if (stretchX == 0.5f && stretchY == 0.5f) {
        FUN_00623e10(source, destination, alpha, width, height,
            sourceStride, destinationStride, sourceStride);
        return true;
    }
    SBAssert(0, "P:\\Robin Hood\\SBLibNG\\SBDrawManager.cpp", 0x1b03,
        "This method is not supported for stretching factors different of 2 or 0.5 !");
    return true;
}

// FUNCTION: GAME 0x005e99f0
bool SBDrawUnk005e8450::FUN_005e99f0(unsigned short *source, unsigned short *destination,
    unsigned short *alpha, unsigned width, unsigned height, unsigned sourceStride,
    unsigned destinationStride, float stretchX, float stretchY)
{
    SBDRAW_SCALED_ALPHA_BODY(7, 2, 0xfc, 0xf8, (*alpha & 0x1f) << 3)
}

// FUNCTION: GAME 0x005e9dc0
bool SBDrawUnk005e8450::FUN_005e9dc0(unsigned short *source, unsigned short *destination,
    unsigned short *alpha, unsigned short key, unsigned width, unsigned height, unsigned sourceStride,
    unsigned destinationStride, float stretchX, float stretchY)
{
    SBDRAW_SCALED_KEYED_ALPHA_BODY(7, 2, 0xf8, 0xf8, (*alpha & 0x7c0) >> 2)
}

// FUNCTION: GAME 0x005ea1d0
bool SBDrawUnk005e8450::FUN_005ea1d0(unsigned short *source, unsigned short *destination,
    unsigned short *alpha, unsigned width, unsigned height, unsigned sourceStride,
    unsigned destinationStride, float stretchX, float stretchY)
{
    SBDRAW_SCALED_ALPHA_BODY(7, 2, 0xfc, 0xf8, (*alpha & 0x7c0) >> 3)
}

// FUNCTION: GAME 0x005ea5a0
bool SBDrawUnk005e8450::FUN_005ea5a0(void *source, void *destination, void *alpha,
    unsigned short arg4, int width, int height, int sourceStride, int destinationStride,
    float stretchX, float stretchY)
{
    if (stretchX == 2.0f && stretchY == 2.0f) {
        FUN_00623978(source, destination, alpha, width, height,
            sourceStride, destinationStride, sourceStride);
        return true;
    }
    if (stretchX == 0.5f && stretchY == 0.5f) {
        FUN_00623ad4(source, destination, alpha, width, height,
            sourceStride, destinationStride, sourceStride);
        return true;
    }
    SBAssert(0, "P:\\Robin Hood\\SBLibNG\\SBDrawManager.cpp", 0x1d4d,
        "This method is not supported for stretching factors different of 2 or 0.5 !");
    return true;
}

// FUNCTION: GAME 0x005ea670
bool SBDrawUnk005e8450::FUN_005ea670(unsigned short *source, unsigned short *destination,
    unsigned short *alpha, unsigned width, unsigned height, unsigned sourceStride,
    unsigned destinationStride, float stretchX, float stretchY)
{
    SBDRAW_SCALED_ALPHA_BODY(7, 2, 0xf8, 0xf8, (*alpha >> 8) & 0xf8)
}

#undef SBDRAW_SCALED_KEYED_ALPHA_BODY
#undef SBDRAW_SCALED_ALPHA_BODY
#undef SBDRAW_SCALED_BLEND_PIXEL

#define SBDRAW_CONSTANT_BLEND_LOOP(RedShift, GreenShift, RedMask, GreenMask, Transparent, Blue) \
    for (unsigned long rows = height; rows > 0; --rows) { \
        for (unsigned long columns = width; columns > 0; --columns) { \
            unsigned short foreground = *sourcePixels; \
            if (!(Transparent) || foreground != key) { \
                unsigned short background = *destinationPixels; \
                if (foreground != background) { \
                    unsigned short sourceRed = (foreground >> RedShift) & 0xf8; \
                    unsigned short sourceGreen = (foreground >> GreenShift) & GreenMask; \
                    unsigned short sourceBlue = (foreground & 0x1f) << 3; \
                    unsigned short destinationRed = (background >> RedShift) & 0xf8; \
                    unsigned short destinationGreen = (background >> GreenShift) & GreenMask; \
                    unsigned short destinationBlue = (background & 0x1f) << 3; \
                    sourceRed = sourceRed * opacity >> 8; \
                    sourceGreen = sourceGreen * opacity >> 8; \
                    sourceBlue = sourceBlue * opacity >> 8; \
                    destinationRed = destinationRed * inverse >> 8; \
                    destinationGreen = destinationGreen * inverse >> 8; \
                    destinationBlue = destinationBlue * inverse >> 8; \
                    unsigned short red = sourceRed + destinationRed; \
                    unsigned short green = sourceGreen + destinationGreen; \
                    unsigned short blue = sourceBlue + destinationBlue; \
                    *destinationPixels = ((((red & RedMask) << 5) | (green & GreenMask)) << GreenShift) | (Blue); \
                } \
            } \
            ++destinationPixels; \
            ++sourcePixels; \
        } \
        sourcePixels = (unsigned short *)((char *)sourcePixels + sourceStride); \
        destinationPixels = (unsigned short *)((char *)destinationPixels + destinationStride); \
    }

// Parked: surface lookup, component live ranges and scaled argument lowering differ.
// STUB: GAME 0x005eaa40
bool SBDrawManager::BlitAlphaConstant(unsigned long source, SBGeoBoundingBox2D *sourceBox,
    unsigned long destination, SBGeoBoundingBox2D *destinationBox,
    unsigned short opacity, unsigned long flags)
{
    SBDrawViewport sourceView;
    SBDrawViewport destinationView;
    opacity = (opacity << 8) / 100;
    bool stretch = false;
    unsigned char options;
    if (source == 0 && !*((unsigned char *)this + 0x112)) {
        options = *(volatile unsigned char *)&flags;
        if (!(options & 0x10))
            source = 1;
    } else {
        options = *(volatile unsigned char *)&flags;
    }
    if (destination == 0 && !*((unsigned char *)this + 0x112) && !(options & 8))
        destination = 1;
    if (!FUN_005e5a00(source, sourceView, 0)) {
        SBAssert(0, "P:\\Robin Hood\\SBLibNG\\SBDrawManager.cpp", 0x1ec8,
            // STRING: GAME 0x006b9bf0
            "Cannot get source surface viewport id = %d", source);
        return false;
    }
    if (destination != source) {
        if (!FUN_005e5a00(destination, destinationView, 0)) {
            FUN_005e5ea0(sourceView);
            SBAssert(0, "P:\\Robin Hood\\SBLibNG\\SBDrawManager.cpp", 0x1ed1,
                // STRING: GAME 0x006b9bc0
                "Cannot get destination surface viewport id = %d", destination);
            return false;
        }
    } else {
        destinationView = sourceView;
    }
    SBDrawUnk005f0090 &tree = *(SBDrawUnk005f0090 *)((char *)this + 0x54);
    unsigned short key = ((SBDrawUnk005e4f70Surface *)((char *)SBDrawFind(tree, source).m_node + 0x10))->m_color;
    bool transparent = (options & 1) != 0;
    unsigned long width;
    unsigned long height;
    int destinationX;
    int destinationY;
    if (destinationBox) {
        width = (unsigned long)(destinationBox->m_p1.m_x - destinationBox->m_p0.m_x);
        height = (unsigned long)(destinationBox->m_p1.m_y - destinationBox->m_p0.m_y);
        destinationX = (int)destinationBox->m_p0.m_x;
        destinationY = (int)destinationBox->m_p0.m_y;
    } else {
        width = destinationView.m_width;
        height = destinationView.m_height;
        destinationX = 0;
        destinationY = 0;
    }
    long client[4];
    if ((!*((unsigned char *)this + 0x80) && *((unsigned char *)this + 0x112) == 1) || (flags & 0x10)) {
        GetClientRect(*(void **)((char *)this + 0x100), client);
        ClientToScreen(*(void **)((char *)this + 0x100), client);
        ClientToScreen(*(void **)((char *)this + 0x100), client + 2);
        if (source == 0) {
            destinationX += client[0];
            destinationY += client[0];
        }
    }
    int sourceX;
    int sourceY;
    float stretchX;
    float stretchY;
    if (sourceBox) {
        if (width != (unsigned long)(sourceBox->m_p1.m_x - sourceBox->m_p0.m_x) ||
            height != (unsigned long)(sourceBox->m_p1.m_y - sourceBox->m_p0.m_y)) {
            stretch = true;
            stretchX = (destinationBox->m_p1.m_x - destinationBox->m_p0.m_x) / (sourceBox->m_p1.m_x - sourceBox->m_p0.m_x);
            stretchY = (destinationBox->m_p1.m_y - destinationBox->m_p0.m_y) / (sourceBox->m_p1.m_y - sourceBox->m_p0.m_y);
        }
        sourceX = (int)sourceBox->m_p0.m_x;
        sourceY = (int)sourceBox->m_p0.m_y;
    } else {
        if (width != sourceView.m_width || height != sourceView.m_height) {
            SBAssert(0, "P:\\Robin Hood\\SBLibNG\\SBDrawManager.cpp", 0x1f0e,
                "Source surface has a different size from the destination one");
            FUN_005e5ea0(sourceView);
            if (destination != source)
                FUN_005e5ea0(destinationView);
            return false;
        }
        sourceX = 0;
        sourceY = 0;
    }
    unsigned long sourceStride = sourceView.m_pitch;
    unsigned long destinationStride = destinationView.m_pitch;
    unsigned short *sourcePixels = sourceView.m_pixels + sourceX + (sourceStride >> 1) * sourceY;
    unsigned short *destinationPixels = destinationView.m_pixels + destinationX + (destinationStride >> 1) * destinationY;
    sourceStride -= width * 2;
    destinationStride -= width * 2;
    unsigned short inverse = 256 - opacity;
    if (stretch == true) {
        if (destinationView.m_depth == 15)
            ((SBDrawUnk005e8450 *)this)->FUN_005eb450(sourcePixels, destinationPixels, opacity, width, height,
                sourceView.m_pitch, destinationView.m_pitch, stretchX, stretchY);
        else
            ((SBDrawUnk005e8450 *)this)->FUN_005eb800(sourcePixels, destinationPixels, opacity, width, height,
                sourceView.m_pitch, destinationView.m_pitch, stretchX, stretchY);
        FUN_005e5ea0(sourceView);
        FUN_005e5ea0(destinationView);
        return true;
    }
    if (flags != 0x800) {
        if (destinationView.m_depth == 15) {
            if (!transparent) {
                SBDRAW_CONSTANT_BLEND_LOOP(7, 2, 0xf8, 0xf8, false, ((unsigned char)blue >> 3) & 0x1f)
            } else {
                SBDRAW_CONSTANT_BLEND_LOOP(7, 2, 0xf8, 0xf8, true, ((unsigned char)blue >> 3) & 0x1f)
            }
        } else {
            if (!transparent) {
                SBDRAW_CONSTANT_BLEND_LOOP(8, 3, 0xfff8, 0xfc, false, ((unsigned char)blue >> 3) & 0x1f)
            } else {
                SBDRAW_CONSTANT_BLEND_LOOP(8, 3, 0xfff8, 0xfc, true, blue >> 3)
            }
        }
    }
    if (!FUN_005e5ea0(sourceView)) {
        SBAssert(0, "P:\\Robin Hood\\SBLibNG\\SBDrawManager.cpp", 0x2018,
            "Release of the source surface failed");
        return false;
    }
    if (destination != source && !FUN_005e5ea0(destinationView)) {
        SBAssert(0, "P:\\Robin Hood\\SBLibNG\\SBDrawManager.cpp", 0x2020,
            "Release of the destination surface failed");
        return false;
    }
    return true;
}

#undef SBDRAW_CONSTANT_BLEND_LOOP

static __forceinline unsigned short SBDrawScaledColor15(unsigned short color, unsigned short opacity)
{
    unsigned short red = (color >> 7) & 0xf8;
    unsigned short green = (color >> 2) & 0xf8;
    unsigned short blue = (color & 0x1f) << 3;
    red = red * opacity >> 8;
    green = green * opacity >> 8;
    blue = blue * opacity >> 8;
    return ((((red & 0xf8) << 5) | (green & 0xf8)) << 2) | ((blue >> 3) & 0x1f);
}

static __forceinline unsigned short SBDrawScaledColor16(unsigned short color, unsigned short opacity)
{
    unsigned short red = (color >> 8) & 0xf8;
    unsigned short green = (color >> 3) & 0xfc;
    unsigned short blue = (color & 0x1f) << 3;
    red = red * opacity >> 8;
    green = green * opacity >> 8;
    blue = blue * opacity >> 8;
    return ((((red & 0xfff8) << 5) | (green & 0xfc)) << 3) | ((blue >> 3) & 0x1f);
}

#define SBDRAW_SCALED_CONSTANT_BODY(Depth, Key) \
    unsigned short *previous = 0; \
    float vertical = 0.0f; \
    unsigned short originalWidth = width; \
    height = (unsigned short)floor(height / stretchY); \
    width = (unsigned short)floor(width / stretchX); \
    unsigned short inverse = 0x100 - opacity; \
    unsigned short foreground; \
    unsigned short pixel; \
    for (unsigned short row = 0; row < height; ++row) { \
        unsigned short *destinationRow = destination; \
        unsigned short *sourceRow = source; \
        float horizontal = 0.0f; \
        if (previous != destination) { \
            for (unsigned short column = 0; column < width; ++column) { \
                if (previous != destination && (foreground = *source) != Key) { \
                    pixel = SBDrawScaledColor##Depth(foreground, opacity) \
                        + SBDrawScaledColor##Depth(*destination, inverse); \
                    *destination = pixel; \
                } else \
                    pixel = Key; \
                previous = destination; \
                horizontal += stretchX; \
                if (horizontal >= 1.0f) { \
                    ++destination; \
                    double repetitions = horizontal - 1.0f; \
                    unsigned short repeat = 0; \
                    if (floor(repetitions) > 0.0) { \
                        do { \
                            if (foreground != Key) *destination = pixel; \
                            ++destination; \
                            ++repeat; \
                        } while (repeat < floor(repetitions)); \
                    } \
                    horizontal -= floor(horizontal); \
                } \
                ++source; \
            } \
        } \
        previous = destinationRow; \
        destination = destinationRow; \
        source = sourceRow + (sourceStride >> 1); \
        vertical += stretchY; \
        if (vertical >= 1.0f) { \
            destination += destinationStride >> 1; \
            double repetitions = vertical - 1.0f; \
            unsigned short repeat = 0; \
            if (floor(repetitions) > 0.0) { \
                do { \
                    memcpy(destination, destinationRow, originalWidth << 1); \
                    destination += destinationStride >> 1; \
                    ++repeat; \
                } while (repeat < floor(repetitions)); \
            } \
            vertical -= floor(vertical); \
        } \
    } \
    return true;

// FUNCTION: GAME 0x005eb450
bool SBDrawUnk005e8450::FUN_005eb450(unsigned short *source, unsigned short *destination,
    unsigned short opacity, unsigned width, unsigned height, unsigned sourceStride,
    unsigned destinationStride, float stretchX, float stretchY)
{
    SBDRAW_SCALED_CONSTANT_BODY(15, 0x3e0)
}

// FUNCTION: GAME 0x005eb800
bool SBDrawUnk005e8450::FUN_005eb800(unsigned short *source, unsigned short *destination,
    unsigned short opacity, unsigned width, unsigned height, unsigned sourceStride,
    unsigned destinationStride, float stretchX, float stretchY)
{
    SBDRAW_SCALED_CONSTANT_BODY(16, 0x7c0)
}

#undef SBDRAW_SCALED_CONSTANT_BODY

// FUNCTION: GAME 0x005ebbb0
bool SBDrawManager::BlitColoredAlphaKeying(unsigned long source, SBGeoBoundingBox2D *sourceBox,
    unsigned long destination, SBGeoBoundingBox2D *destinationBox,
    unsigned short key, unsigned short opacity, unsigned short color, unsigned long flags)
{
    SBDrawViewport sourceView;
    SBDrawViewport destinationView;
    opacity = ((100 - opacity) << 8) / 100;
    if (source == 0 && !*((unsigned char *)this + 0x112) && !(flags & 0x10))
        source = 1;
    if (destination == 0 && !*((unsigned char *)this + 0x112) && !(flags & 8))
        destination = 1;
    if (!FUN_005e5a00(source, sourceView, 0)) {
        SBAssert(0, "P:\\Robin Hood\\SBLibNG\\SBDrawManager.cpp", 0x21ba,
            "Cannot get source surface viewport");
        return false;
    }
    if (destination != source) {
        if (!FUN_005e5a00(destination, destinationView, 0)) {
            SBAssert(0, "P:\\Robin Hood\\SBLibNG\\SBDrawManager.cpp", 0x21c2,
                "Cannot get destination surface viewport");
            FUN_005e5ea0(sourceView);
            return false;
        }
    } else {
        destinationView = sourceView;
    }
    unsigned long width;
    unsigned long height;
    int destinationX;
    int destinationY;
    if (destinationBox) {
        width = (unsigned long)(destinationBox->m_p1.m_x - destinationBox->m_p0.m_x);
        height = (unsigned long)(destinationBox->m_p1.m_y - destinationBox->m_p0.m_y);
        destinationX = (int)destinationBox->m_p0.m_x;
        destinationY = (int)destinationBox->m_p0.m_y;
    } else {
        width = destinationView.m_width;
        height = destinationView.m_height;
        destinationX = 0;
        destinationY = 0;
    }
    long client[4];
    if (!*((unsigned char *)this + 0x80) && (*((unsigned char *)this + 0x112) == 1 || (flags & 0x10))) {
        GetClientRect(*(void **)((char *)this + 0x100), client);
        ClientToScreen(*(void **)((char *)this + 0x100), client);
        ClientToScreen(*(void **)((char *)this + 0x100), client + 2);
        if (source == 0) {
            destinationX += client[0];
            destinationY += client[0];
        }
    }
    int sourceX;
    int sourceY;
    if (sourceBox) {
        if (width != (unsigned long)(sourceBox->m_p1.m_x - sourceBox->m_p0.m_x) ||
            height != (unsigned long)(sourceBox->m_p1.m_y - sourceBox->m_p0.m_y))
            SBAssert(0, "P:\\Robin Hood\\SBLibNG\\SBDrawManager.cpp", 0x21ee,
                // STRING: GAME 0x006b9b2c
                "Source surface has a different size from the destination one");
        sourceX = (int)sourceBox->m_p0.m_x;
        sourceY = (int)sourceBox->m_p0.m_y;
    } else {
        if (width != sourceView.m_width || height != sourceView.m_height)
            SBAssert(0, "P:\\Robin Hood\\SBLibNG\\SBDrawManager.cpp", 0x21f9,
                "Source surface has a different size from the destination one");
        sourceX = 0;
        sourceY = 0;
    }
    unsigned short *sourcePixels = sourceView.m_pixels + sourceX + (sourceView.m_pitch >> 1) * sourceY;
    unsigned short *destinationPixels = destinationView.m_pixels + destinationX + (destinationView.m_pitch >> 1) * destinationY;
    unsigned long sourceStride = sourceView.m_pitch - width * 2;
    unsigned long destinationStride = destinationView.m_pitch - width * 2;
    unsigned short inverse = 256 - opacity;
    int tintRed;
    int tintGreen;
    int tintBlue;
    if (destinationView.m_depth == 15) {
        tintRed = (color >> 7) & 0xf8;
        tintGreen = (color >> 2) & 0xf8;
        tintBlue = (color & 0x1f) << 3;
        tintRed = (tintRed * inverse >> 8) & 0xf8;
        tintGreen = (tintGreen * inverse >> 8) & 0xf8;
        tintBlue = (tintBlue * inverse >> 8) & 0xf8;
    } else {
        tintRed = (color >> 8) & 0xf8;
        tintGreen = (color >> 3) & 0xfc;
        tintBlue = (color & 0x1f) << 3;
        tintRed = (tintRed * inverse >> 8) & 0xf8;
        tintGreen = (tintGreen * inverse >> 8) & 0xfc;
        tintBlue = (tintBlue * inverse >> 8) & 0xf8;
    }
    if (flags != 0x800) {
        if (destinationView.m_depth == 15) {
            for (unsigned long rows = height; rows > 0; --rows) {
                for (unsigned long columns = width; columns > 0; --columns) {
                    unsigned short pixel = *sourcePixels;
                    if (pixel == key) {
                        unsigned short background = *destinationPixels;
                        unsigned short red = (background >> 7) & 0xf8;
                        unsigned short green = (background >> 2) & 0xf8;
                        unsigned short blue = (background & 0x1f) << 3;
                        red = (red * opacity >> 8) + tintRed;
                        green = (green * opacity >> 8) + tintGreen;
                        blue = (blue * opacity >> 8) + tintBlue;
                        *destinationPixels = (((red & 0xf8) << 5) + (green & 0xf8)) * 4 + (blue >> 3);
                    } else if (pixel != 0x7c0) {
                        *destinationPixels = pixel;
                    }
                    ++destinationPixels;
                    ++sourcePixels;
                }
                sourcePixels = (unsigned short *)((char *)sourcePixels + sourceStride);
                destinationPixels = (unsigned short *)((char *)destinationPixels + destinationStride);
            }
        } else {
            for (unsigned long rows = height; rows > 0; --rows) {
                for (unsigned long columns = width; columns > 0; --columns) {
                    unsigned short pixel = *sourcePixels;
                    if (pixel == key) {
                        unsigned short background = *destinationPixels;
                        unsigned short red = (background >> 8) & 0xf8;
                        unsigned short green = (background >> 3) & 0xfc;
                        unsigned short blue = (background & 0x1f) << 3;
                        red = (red * opacity >> 8) + tintRed;
                        green = (green * opacity >> 8) + tintGreen;
                        blue = (blue * opacity >> 8) + tintBlue;
                        *destinationPixels = (((red & 0xf8) << 5) + (green & 0xfc)) * 8 + (blue >> 3);
                    } else if (pixel != 0x7c0) {
                        *destinationPixels = pixel;
                    }
                    ++destinationPixels;
                    ++sourcePixels;
                }
                sourcePixels = (unsigned short *)((char *)sourcePixels + sourceStride);
                destinationPixels = (unsigned short *)((char *)destinationPixels + destinationStride);
            }
        }
    }
    if (!FUN_005e5ea0(sourceView)) {
        SBAssert(0, "P:\\Robin Hood\\SBLibNG\\SBDrawManager.cpp", 0x2282,
            "Release of the source surface failed");
    } else {
        if (destination == source || FUN_005e5ea0(destinationView))
            return true;
        SBAssert(0, "P:\\Robin Hood\\SBLibNG\\SBDrawManager.cpp", 0x228a,
            "Release of the destination surface failed");
    }
    return false;
}

// FUNCTION: GAME 0x005ec230
bool SBDrawUnk005e8450::FUN_005ec230(void *source, void *destination,
    int width, int height, int sourceStride, int destinationStride,
    float stretchX, float stretchY, unsigned short arg9, unsigned short arg10)
{
    if (stretchX == 2.0f && stretchY == 2.0f) {
        FUN_00622380(source, destination, width, height, sourceStride,
            destinationStride, arg10 & 0xffff, arg9 & 0xffff);
        return true;
    }
    if (stretchX == 0.5f && stretchY == 0.5f) {
        FUN_00622478(source, destination, width, height, sourceStride,
            destinationStride, arg10 & 0xffff, arg9 & 0xffff);
        return true;
    }
    SBAssert(0, "P:\\Robin Hood\\SBLibNG\\SBDrawManager.cpp", 0x24ba,
        "This method is not supported for stretching factors different of 2 or 0.5 !");
    return true;
}

// FUNCTION: GAME 0x005ec320
bool SBDrawUnk005e8450::FUN_005ec320(void *source, void *destination,
    int width, int height, int sourceStride, int destinationStride,
    float stretchX, float stretchY, unsigned short arg9, unsigned short arg10)
{
    if (stretchX == 2.0f && stretchY == 2.0f) {
        FUN_006220ec(source, destination, width, height, sourceStride,
            destinationStride, arg10 & 0xffff, arg9 & 0xffff);
        return true;
    }
    if (stretchX == 0.5f && stretchY == 0.5f) {
        FUN_006221e4(source, destination, width, height, sourceStride,
            destinationStride, arg10 & 0xffff, arg9 & 0xffff);
        return true;
    }
    SBAssert(0, "P:\\Robin Hood\\SBLibNG\\SBDrawManager.cpp", 0x2566,
        "This method is not supported for stretching factors different of 2 or 0.5 !");
    return true;
}

// FUNCTION: GAME 0x005ec410
bool SBDrawUnk005e8450::FUN_005ec410(void *source, void *destination,
    int width, int height, int sourceStride, int destinationStride,
    float stretchX, float stretchY, unsigned short arg9, unsigned short arg10)
{
    if (stretchX == 2.0f && stretchY == 2.0f) {
        FUN_00623668(source, destination, width, height, sourceStride,
            destinationStride, arg10 & 0xffff, arg9 & 0xffff);
        return true;
    }
    if (stretchX == 0.5f && stretchY == 0.5f) {
        FUN_0062376c(source, destination, width, height, sourceStride,
            destinationStride, arg10 & 0xffff, arg9 & 0xffff);
        return true;
    }
    SBAssert(0, "P:\\Robin Hood\\SBLibNG\\SBDrawManager.cpp", 0x2612,
        "This method is not supported for stretching factors different of 2 or 0.5 !");
    return true;
}

// FUNCTION: GAME 0x005ec500
bool SBDrawUnk005e8450::FUN_005ec500(void *source, void *destination,
    int width, int height, int sourceStride, int destinationStride,
    float stretchX, float stretchY, unsigned short arg9, unsigned short arg10)
{
    if (stretchX == 2.0f && stretchY == 2.0f) {
        FUN_0062261c(source, destination, width, height, sourceStride,
            destinationStride, arg10 & 0xffff, arg9 & 0xffff);
        return true;
    }
    if (stretchX == 0.5f && stretchY == 0.5f) {
        FUN_00622720(source, destination, width, height, sourceStride,
            destinationStride, arg10 & 0xffff, arg9 & 0xffff);
        return true;
    }
    SBAssert(0, "P:\\Robin Hood\\SBLibNG\\SBDrawManager.cpp", 0x26be,
        "This method is not supported for stretching factors different of 2 or 0.5 !");
    return true;
}

// FUNCTION: GAME 0x005ec5f0
bool SBDrawManager::BlitAlphaKeying(unsigned long source, SBGeoBoundingBox2D *sourceBox,
    unsigned long destination, SBGeoBoundingBox2D *destinationBox,
    unsigned short key, unsigned short opacity, unsigned long flags)
{
    SBDrawViewport sourceView;
    SBDrawViewport destinationView;
    int weight = ((100 - opacity) << 8) / 100;
    bool stretch = false;
    if (source == 0 && !*((unsigned char *)this + 0x112) && !(flags & 0x10))
        source = 1;
    if (destination == 0 && !*((unsigned char *)this + 0x112) && !(flags & 8))
        destination = 1;
    if (!FUN_005e5a00(source, sourceView, 0)) {
        SBAssert(0, "P:\\Robin Hood\\SBLibNG\\SBDrawManager.cpp", 0x278f,
            "Cannot get source surface viewport");
        return false;
    }
    if (destination != source) {
        if (!FUN_005e5a00(destination, destinationView, 0)) {
            FUN_005e5d30(source);
            SBAssert(0, "P:\\Robin Hood\\SBLibNG\\SBDrawManager.cpp", 0x2798,
                // STRING: GAME 0x006b9868
                "Cannot get destination surface viewport");
            return false;
        }
    } else {
        destinationView = sourceView;
    }
    unsigned long width;
    unsigned long height;
    int destinationX;
    int destinationY;
    if (destinationBox) {
        width = (unsigned long)(destinationBox->m_p1.m_x - destinationBox->m_p0.m_x);
        height = (unsigned long)(destinationBox->m_p1.m_y - destinationBox->m_p0.m_y);
        destinationX = (int)destinationBox->m_p0.m_x;
        destinationY = (int)destinationBox->m_p0.m_y;
    } else {
        width = destinationView.m_width;
        height = destinationView.m_height;
        destinationX = 0;
        destinationY = 0;
    }
    if (width == 0 || height == 0) {
        if (destination != source && !FUN_005e5ea0(destinationView))
            SBAssert(0, "P:\\Robin Hood\\SBLibNG\\SBDrawManager.cpp", 0x27b8,
                // STRING: GAME 0x006b981c
                "Cannot release destination surface viewport");
        if (!FUN_005e5ea0(sourceView))
            SBAssert(0, "P:\\Robin Hood\\SBLibNG\\SBDrawManager.cpp", 0x27be,
                // STRING: GAME 0x006b97cc
                "Cannot release source surface viewport");
        return false;
    }
    long client[4];
    if (!*((unsigned char *)this + 0x80) && (*((unsigned char *)this + 0x112) == 1 || (flags & 0x10))) {
        GetClientRect(*(void **)((char *)this + 0x100), client);
        ClientToScreen(*(void **)((char *)this + 0x100), client);
        ClientToScreen(*(void **)((char *)this + 0x100), client + 2);
        if (source == 0) {
            destinationX += client[0];
            destinationY += client[0];
        }
    }
    int sourceX;
    int sourceY;
    float stretchX;
    float stretchY;
    if (sourceBox) {
        float sourceWidth = sourceBox->m_p1.m_x - sourceBox->m_p0.m_x;
        if (width != (unsigned long)sourceWidth || height != (unsigned long)(sourceBox->m_p1.m_y - sourceBox->m_p0.m_y)) {
            stretch = true;
            stretchX = width / sourceWidth;
            stretchY = height / (sourceBox->m_p1.m_y - sourceBox->m_p0.m_y);
        }
        sourceX = (int)sourceBox->m_p0.m_x;
        sourceY = (int)sourceBox->m_p0.m_y;
    } else {
        if (width != sourceView.m_width || height != sourceView.m_height) {
            stretch = true;
            stretchX = (float)width / sourceView.m_width;
            stretchY = (float)height / sourceView.m_height;
        }
        sourceX = 0;
        sourceY = 0;
    }
    unsigned short *sourcePixels = sourceView.m_pixels + sourceX + (sourceView.m_pitch >> 1) * sourceY;
    unsigned short *destinationPixels = destinationView.m_pixels + destinationX + (destinationView.m_pitch >> 1) * destinationY;
    unsigned long sourceStride;
    unsigned long destinationStride;
    if (stretch == false) {
        sourceStride = sourceView.m_pitch - width * 2;
        destinationStride = destinationView.m_pitch - width * 2;
    } else if (stretch == true) {
        if (stretchX < 1.0f) {
            stretchX = 0.5f;
            stretchY = 0.5f;
        }
        if (destinationView.m_depth == 15) {
            if (flags & 1)
                ((SBDrawUnk005e8450 *)this)->FUN_005ec410(sourcePixels, destinationPixels, width, height,
                    sourceView.m_pitch, destinationView.m_pitch, stretchX, stretchY, key, weight);
            else
                ((SBDrawUnk005e8450 *)this)->FUN_005ec230(sourcePixels, destinationPixels, width, height,
                    sourceView.m_pitch, destinationView.m_pitch, stretchX, stretchY, key, weight);
        } else {
            if (flags & 1)
                ((SBDrawUnk005e8450 *)this)->FUN_005ec500(sourcePixels, destinationPixels, width, height,
                    sourceView.m_pitch, destinationView.m_pitch, stretchX, stretchY, key, weight);
            else
                ((SBDrawUnk005e8450 *)this)->FUN_005ec320(sourcePixels, destinationPixels, width, height,
                    sourceView.m_pitch, destinationView.m_pitch, stretchX, stretchY, key, weight);
        }
        FUN_005e5ea0(sourceView);
        FUN_005e5ea0(destinationView);
        return true;
    }
    if (flags != 0x800) {
        if (destinationView.m_depth == 15) {
            if (flags & 1)
                FUN_00623598(sourcePixels, destinationPixels, width, height, sourceStride, destinationStride, (unsigned short)weight, key);
            else
                FUN_006222bc(sourcePixels, destinationPixels, width, height, sourceStride, destinationStride, (unsigned short)weight, key);
        } else {
            if (flags & 1)
                FUN_00622550(sourcePixels, destinationPixels, width, height, sourceStride, destinationStride, (unsigned short)weight, key);
            else
                FUN_00622028(sourcePixels, destinationPixels, width, height, sourceStride, destinationStride, (unsigned short)weight, key);
        }
    }
    if (!FUN_005e5ea0(sourceView)) {
        SBAssert(0, "P:\\Robin Hood\\SBLibNG\\SBDrawManager.cpp", 0x285f,
            // STRING: GAME 0x006b9b98
            "Release of the source surface failed");
        return false;
    }
    if (destination != source && !FUN_005e5ea0(destinationView)) {
        SBAssert(0, "P:\\Robin Hood\\SBLibNG\\SBDrawManager.cpp", 0x2867,
            // STRING: GAME 0x006b9b6c
            "Release of the destination surface failed");
        return false;
    }
    return true;
}

// FUNCTION: GAME 0x005ecbd0
bool SBDrawManager::FUN_005ecbd0(unsigned long surface, const SBGeoPoint2D &first,
    const SBGeoPoint2D &second, unsigned short color)
{
    SBDrawViewport viewport;
    if (!FUN_005e5a00(surface, viewport, 0))
        return false;
    unsigned short x1 = (unsigned short)first.m_x;
    unsigned short y1 = (unsigned short)first.m_y;
    unsigned short x2 = (unsigned short)second.m_x;
    unsigned short y2 = (unsigned short)second.m_y;
    unsigned short *pixels = viewport.m_pixels;
    unsigned long pitch = viewport.m_pitch >> 1;
    short width = abs(x2 - x1);
    short height = abs(y2 - y1);
    if (width >= height) {
        if (x1 > x2) {
            std::swap(x1, x2);
            std::swap(y1, y2);
        }
        short delta = y2 - y1;
        ++width;
        ++delta;
        int step = (delta << 16) / width;
        unsigned long position = y1 << 16;
        for (unsigned short x = x1; x <= x2; ++x) {
            unsigned short *pixel = pixels + (position >> 16) * pitch + x;
            *pixel = color;
            position += step;
        }
    } else {
        if (y1 > y2) {
            std::swap(x1, x2);
            std::swap(y1, y2);
        }
        short delta = x2 - x1;
        ++height;
        int step = (delta << 16) / height;
        unsigned long position = x1 << 16;
        for (unsigned short y = y1; y <= y2; ++y) {
            unsigned short *pixel = pixels + (position >> 16) + y * pitch;
            *pixel = color;
            position += step;
        }
    }
    FUN_005e5ea0(viewport);
    return true;
}

// FUNCTION: GAME 0x005ed270
bool SBDrawManager::FUN_005ed270(const RHMobileUnk00607da0 &bounds)
{
    if (!*(bool *)((char *)this + 0x114))
    {
        Sleep(1000);
        *(unsigned long *)((char *)this + 0x78) = Unk005e4ed0(
            *(unsigned short *)((char *)this + 0x10e), *(unsigned short *)((char *)this + 0x110), 0, false);
        ((RHMobileUnk00607da0 *)((char *)this + 0x118))->FUN_00607da0(bounds);
        *(void **)((char *)this + 0x104) = GetStockObject(10);
        *(void **)((char *)this + 0x108) = GetStockObject(12);
        *(short *)((char *)this + 0x12c) = 12;
        *(bool *)((char *)this + 0x114) = true;
        return true;
    }
    return false;
}

#include "RHUnk00608f10.h"

// FUNCTION: GAME 0x005ecdc0
bool SBDrawManager::FUN_005ecdc0(unsigned long surface, SBGeoBoundingBox2D &box,
    unsigned short color, unsigned long flags)
{
    long client[4];
    bool drawLeft, drawTop, drawRight, drawBottom;
    SBGeoVector2D offset;
    SBDrawViewport viewport;
    SBGeoBoundingBox2D screen;
    if (surface == 0 && !*((unsigned char *)this + 0x112) && !(flags & 8))
        surface = 1;
    ((RHMobileUnk00607da0 *)&screen)->FUN_00607da0(
        (const RHMobileUnk00607da0 &)SBGeoBoundingBox2D(0.0f, 0.0f, (float)m_width, (float)m_height));
    if (surface == 0 && !*((unsigned char *)this + 0x80) && !*((unsigned char *)this + 0x112) && !(flags & 8))
    {
        GetClientRect(*(void **)((char *)this + 0x100), client);
        ClientToScreen(*(void **)((char *)this + 0x100), client);
        ClientToScreen(*(void **)((char *)this + 0x100), client + 2);
        float y = (float)client[1];
        offset.m_x = (float)client[0];
        offset.m_y = y;
        box.Translate(offset);
        screen.Translate(offset);
    }
    if (!(unsigned char)((RHUnk00608f10 *)&screen)->FUN_00608f10((void *)&box))
        return false;
    if (!FUN_005e5a00(surface, viewport, 0))
    {
        SBAssert(0, "P:\\Robin Hood\\SBLibNG\\SBDrawManager.cpp", 0x2bf2,
            "Cannot get source surface viewport");
        return false;
    }
    unsigned short *pixels = viewport.m_pixels;
    unsigned long pitch = viewport.m_pitch >> 1;
    unsigned short left = (unsigned short)((double)box.m_p0.m_x > (double)screen.m_p0.m_x ? box.m_p0.m_x : screen.m_p0.m_x);
    unsigned short right = (unsigned short)((double)box.m_p1.m_x < (double)screen.m_p1.m_x ? box.m_p1.m_x : screen.m_p1.m_x);
    unsigned short top = (unsigned short)((double)box.m_p0.m_y > (double)screen.m_p0.m_y ? box.m_p0.m_y : screen.m_p0.m_y);
    unsigned short bottom = (unsigned short)((double)box.m_p1.m_y < (double)screen.m_p1.m_y ? box.m_p1.m_y : screen.m_p1.m_y);
    drawTop = top == box.Value4();
    drawBottom = bottom == box.ValueC();
    drawLeft = left == box.Value0();
    drawRight = right == box.Value8();
    unsigned long firstRow = (unsigned long)(box.Value4() * pitch);
    unsigned long lastRow = (unsigned long)(box.ValueC() * pitch);
    for (unsigned short x = left; x < right; ++x)
    {
        unsigned short *first = pixels + firstRow + x;
        unsigned short *last = pixels + lastRow + x;
        if (drawTop)
            *first = color;
        if (drawBottom)
            *last = color;
    }
    long firstColumn = (long)box.Value0();
    long lastColumn = (long)box.Value8();
    for (unsigned short y = top; y < bottom; ++y)
    {
        unsigned short *first = pixels + y * pitch + firstColumn;
        unsigned short *last = pixels + y * pitch + lastColumn;
        if (drawLeft)
            *first = color;
        if (drawRight)
            *last = color;
    }
    FUN_005e5ea0(viewport);
    return true;
}

// FUNCTION: GAME 0x005ed2f0
bool FUN_005ed2f0(SBDrawManager *draw, unsigned short x, unsigned short y, const char *format, ...)
{
    if (*(int *)((char *)draw + 0x48) == 0)
    {
        char buffer[132];
        va_list arguments;
        va_start(arguments, format);
        vsprintf(buffer, format, arguments);
        unsigned long key = 1;
        SBDrawUnk005efc10Iterator found;
        found = SBDrawFindSurface(*(SBDrawUnk005efc10 *)((char *)draw + 0x54), key);
        if (found == (*(SBDrawUnk005efc10 *)((char *)draw + 0x54)).End())
            SBAssert(0, "P:\\Robin Hood\\SBLibNG\\SBDrawManager.cpp", 0x2c82,
                // STRING: GAME 0x006b9c5c
                "Trying to output text without any surfaces");
        void *context;
        SBDrawUnk005e5ec0Surface *surface = *(SBDrawUnk005e5ec0Surface **)((char *)found.m_node + 0x10);
        long result = ((long (__stdcall *)(SBDrawUnk005e5ec0Surface *, void **))surface->m_vtable[17])(surface, &context);
        if (result != 0)
        {
            SBSimpleUnk005f9510(g_unk0x006c13c0, "%d", result);
            SBAssert(0, "P:\\Robin Hood\\SBLibNG\\SBDrawManager.cpp", 0x2c89,
                // STRING: GAME 0x006b9c1c
                "Unable to retrieve a drawing context from a surface DxERR=%s", SBDrawStringData(FUN_005f81d0(result)));
        }
        if (SelectObject(context, *(void **)((char *)draw + 0x104)))
        {
            SetTextAlign(context, 0);
            SetBkMode(context, 1);
            SetTextColor(context, 0xffffff);
            TextOutA(context, x, y, buffer, strlen(buffer));
            surface = *(SBDrawUnk005e5ec0Surface **)((char *)found.m_node + 0x10);
            ((long (__stdcall *)(SBDrawUnk005e5ec0Surface *, void *))surface->m_vtable[26])(surface, context);
        }
        else
        {
            surface = *(SBDrawUnk005e5ec0Surface **)((char *)found.m_node + 0x10);
            ((long (__stdcall *)(SBDrawUnk005e5ec0Surface *, void *))surface->m_vtable[26])(surface, context);
        }
    }
    return true;
}

// FUNCTION: GAME 0x005ed500
bool SBDrawManager::PrintNice(unsigned short x, unsigned short y, const char *format, ...)
{
    char buffer[132];
    va_list arguments;
    va_start(arguments, format);
    vsprintf(buffer, format, arguments);
    if (m_4c == 0)
    {
        unsigned long key = 1;
        SBDrawUnk005efc10Iterator found;
        found = SBDrawFindSurface(m_surfaces, key);
        if (found == m_surfaces.End())
            SBAssert(0, "P:\\Robin Hood\\SBLibNG\\SBDrawManager.cpp", 0x2d25,
                "Trying to output text without any surfaces");
        void *context;
        SBDrawUnk005e5ec0Surface *surface = *(SBDrawUnk005e5ec0Surface **)((char *)found.m_node + 0x10);
        long result = ((long (__stdcall *)(SBDrawUnk005e5ec0Surface *, void **))surface->m_vtable[17])(surface, &context);
        if (result != 0)
        {
            SBSimpleUnk005f9510(g_unk0x006c13c0, "%d", result);
            SBAssert(0, "P:\\Robin Hood\\SBLibNG\\SBDrawManager.cpp", 0x2d2c,
                "Unable to retrieve a drawing context from a surface DxERR=%s", SBDrawStringData(FUN_005f81d0(result)));
        }
        if (SelectObject(context, m_textFont))
        {
            SetTextAlign(context, 0);
            SetBkMode(context, 1);
            SetTextColor(context, 0);
            TextOutA(context, x + 1, y + 1, buffer, strlen(buffer));
            SetTextColor(context, 0xffffff);
            TextOutA(context, x, y, buffer, strlen(buffer));
            surface = *(SBDrawUnk005e5ec0Surface **)((char *)found.m_node + 0x10);
            ((long (__stdcall *)(SBDrawUnk005e5ec0Surface *, void *))surface->m_vtable[26])(surface, context);
        }
        else
        {
            surface = *(SBDrawUnk005e5ec0Surface **)((char *)found.m_node + 0x10);
            ((long (__stdcall *)(SBDrawUnk005e5ec0Surface *, void *))surface->m_vtable[26])(surface, context);
        }
    }
    return true;
}

// FUNCTION: GAME 0x005ed740
bool FUN_005ed740(SBDrawManager *draw, unsigned short cursor, const char *format, ...)
{
    struct TextExtent { long width; long height; } size, cursorSize;
    SBGeoBoundingBox2D bounds;
    if (!*(bool *)((char *)draw + 0x114))
        return false;
    char buffer[132];
    va_list arguments;
    va_start(arguments, format);
    vsprintf(buffer, format, arguments);
    typedef SBDrawUnk005efc10Iterator (SBDrawUnk005efc10::*Find)(const unsigned long &);
    SBDrawUnk005efc10Iterator found;
    found = ((*(SBDrawUnk005efc10 *)((char *)draw + 0x54)).*static_cast<Find>(&SBDrawUnk005efc10::FUN_005efbc0))(
        *(unsigned long *)((char *)draw + 0x78));
    if (found.m_node == *(SBDrawUnk005f0090Node **)((char *)draw + 0x58))
        SBAssert(0, "P:\\Robin Hood\\SBLibNG\\SBDrawManager.cpp", 0x2dbc,
            "Trying to output text without any surfaces");
    SBGeoBoundingBox2D &console = *(SBGeoBoundingBox2D *)((char *)draw + 0x118);
    ((RHMobileUnk00607da0 *)&bounds)->FUN_00607da0((const RHMobileUnk00607da0 &)console);
    bounds.SetValue4(bounds.m_p1.m_y - *(unsigned short *)((char *)draw + 0x12c));
    draw->FUN_005e61e0(*(unsigned long *)((char *)draw + 0x78), &bounds, 0, 0);
    void *context;
    SBDrawUnk005e5ec0Surface *surface = *(SBDrawUnk005e5ec0Surface **)((char *)found.m_node + 0x10);
    long result = ((long (__stdcall *)(SBDrawUnk005e5ec0Surface *, void **))surface->m_vtable[17])(surface, &context);
    if (result != 0)
    {
        SBSimpleUnk005f9510(g_unk0x006c13c0, "%d", result);
        SBAssert(0, "P:\\Robin Hood\\SBLibNG\\SBDrawManager.cpp", 0x2dc9,
            "Unable to retrieve a drawing context from a surface DxERR=%s", SBDrawStringData(FUN_005f81d0(result)));
    }
    if (SelectObject(context, *(void **)((char *)draw + 0x104)))
    {
        SetTextAlign(context, 8);
        SetBkColor(context, 0);
        SetTextColor(context, 0xffffff);
        GetTextExtentPoint32A(context, buffer, strlen(buffer), (long *)&size);
        GetTextExtentPoint32A(context, buffer, cursor, (long *)&cursorSize);
        TextOutA(context, (int)console.Min().GetX(), (int)((SBGeoBoundingBox2D *)((char *)draw + 0x118))->Max().GetY(), buffer, strlen(buffer));
        surface = *(SBDrawUnk005e5ec0Surface **)((char *)found.m_node + 0x10);
        ((long (__stdcall *)(SBDrawUnk005e5ec0Surface *, void *))surface->m_vtable[26])(surface, context);
        draw->FUN_005e61e0(*(unsigned long *)((char *)draw + 0x78),
            &SBGeoBoundingBox2D(
                SBGeoPoint2D(console.Min().GetX() + cursorSize.width,
                    ((SBGeoBoundingBox2D *)((char *)draw + 0x118))->Max().GetY() - (*(unsigned short *)((char *)draw + 0x12c) >> 2)),
                SBGeoPoint2D(console.Min().GetX() + cursorSize.width + 8.0f, ((SBGeoBoundingBox2D *)((char *)draw + 0x118))->Max().GetY())),
            0xffff, 0);
    }
    else
    {
        surface = *(SBDrawUnk005e5ec0Surface **)((char *)found.m_node + 0x10);
        ((long (__stdcall *)(SBDrawUnk005e5ec0Surface *, void *))surface->m_vtable[26])(surface, context);
    }
    return true;
}

// Parked at 0.8431: rectangle locals and callee-save scheduling differ.
// STUB: GAME 0x005edae0
bool FUN_005edae0(SBDrawManager *draw, const char *format, ...)
{
    if (!*(bool *)((char *)draw + 0x114))
        return false;
    char buffer[132];
    va_list arguments;
    va_start(arguments, format);
    vsprintf(buffer, format, arguments);
    typedef SBDrawUnk005efc10Iterator (SBDrawUnk005efc10::*Find)(const unsigned long &);
    SBDrawUnk005efc10Iterator found = ((*(SBDrawUnk005efc10 *)((char *)draw + 0x54)).*static_cast<Find>(&SBDrawUnk005efc10::FUN_005efbc0))(
        *(unsigned long *)((char *)draw + 0x78));
    if (found.m_node == *(SBDrawUnk005f0090Node **)((char *)draw + 0x58))
    {
        SBAssert(0, "P:\\Robin Hood\\SBLibNG\\SBDrawManager.cpp", 0x2e12,
            "Trying to output text without any surfaces");
        return false;
    }
    long destination[4];
    long source[4];
    destination[0] = (long)*(float *)((char *)draw + 0x118);
    destination[2] = (long)*(float *)((char *)draw + 0x120);
    source[1] = (long)*(float *)((char *)draw + 0x11c);
    source[3] = (long)*(float *)((char *)draw + 0x124);
    unsigned height = *(unsigned short *)((char *)draw + 0x12c);
    destination[1] = source[1] + height;
    destination[3] = source[3] - height * 2;
    source[0] = destination[0];
    source[2] = destination[2];
    source[3] -= height * 3;
    SBDrawUnk005e5ec0Surface *surface = *(SBDrawUnk005e5ec0Surface **)((char *)found.m_node + 0x10);
    long result = ((long (__stdcall *)(SBDrawUnk005e5ec0Surface *, long *, SBDrawUnk005e5ec0Surface *, long *, unsigned long, void *))surface->m_vtable[5])(
        surface, source, surface, destination, 0x1000000, 0);
    if (result != 0)
        SBAssert(0, "P:\\Robin Hood\\SBLibNG\\SBDrawManager.cpp", 0x2e24,
            // STRING: GAME 0x006b9c88
            "Error during blitting DxERR=%s", SBDrawStringData(FUN_005f81d0(result)));
    destination[1] = source[3];
    unsigned long effect[25] = {0};
    effect[0] = 100;
    effect[20] = 0;
    surface = *(SBDrawUnk005e5ec0Surface **)((char *)found.m_node + 0x10);
    ((long (__stdcall *)(SBDrawUnk005e5ec0Surface *, long *, void *, void *, unsigned long, void *))surface->m_vtable[5])(
        surface, destination, 0, 0, 0x1000400, effect);
    void *context;
    surface = *(SBDrawUnk005e5ec0Surface **)((char *)found.m_node + 0x10);
    result = ((long (__stdcall *)(SBDrawUnk005e5ec0Surface *, void **))surface->m_vtable[17])(surface, &context);
    if (result != 0)
    {
        SBSimpleUnk005f9510(g_unk0x006c13c0, "%d", result);
        SBAssert(0, "P:\\Robin Hood\\SBLibNG\\SBDrawManager.cpp", 0x2e35,
            "Unable to retrieve a drawing context from a surface DxERR=%s", SBDrawStringData(FUN_005f81d0(result)));
    }
    if (SelectObject(context, *(void **)((char *)draw + 0x104)))
    {
        SetTextAlign(context, 8);
        SetBkColor(context, 0);
        SetTextColor(context, 0xffffff);
        TextOutA(context, (int)*(float *)((char *)draw + 0x118),
            (int)(*(float *)((char *)draw + 0x124) - *(unsigned short *)((char *)draw + 0x12c) * 2), buffer, strlen(buffer));
        surface = *(SBDrawUnk005e5ec0Surface **)((char *)found.m_node + 0x10);
        ((long (__stdcall *)(SBDrawUnk005e5ec0Surface *, void *))surface->m_vtable[26])(surface, context);
    }
    else
    {
        surface = *(SBDrawUnk005e5ec0Surface **)((char *)found.m_node + 0x10);
        ((long (__stdcall *)(SBDrawUnk005e5ec0Surface *, void *))surface->m_vtable[26])(surface, context);
    }
    if (*(unsigned char *)((char *)draw + 0x113) == 1)
        ((SBDrawManager *)draw)->FUN_005e5260();
    return true;
}

#include "RHTextChunk.h"
#include "SBListCursor.h"

DECOMP_SIZE_ASSERT(RHTextChunk, 0xb4)
DECOMP_SIZE_ASSERT(RHTextChunkList, 0xd4)
DECOMP_SIZE_ASSERT(RHUnk00624a60, 0xd8)

extern "C" __declspec(dllimport) void *__stdcall CreateFontA(int, int, int, int, int,
    unsigned long, unsigned long, unsigned long, unsigned long, unsigned long,
    unsigned long, unsigned long, unsigned long, const char *);
extern "C" __declspec(dllimport) int __stdcall DeleteObject(void *);

static inline RHTextChunk &SBDrawConsoleChunk(RHUnk00624a60 &parser, int index)
{
    ((RHProfileListCursor *)&parser.m_list)->GoTo(index);
    return parser.m_list.m_current->_Value;
}

inline const char *RHTextChunkList::TextAt(int wanted)
{
    RHTextChunkList &list = *this;
    int count = list.size();
    if (list.m_dirty)
    {
        if (wanted <= (count + 1) / 2)
        {
            std::bidirectional_iterator_tag category;
            FUN_005c9010((RHUnk005c9010Iterator &)list.SetCurrent(RHTextChunkList::Iterator((RHTextChunkList::Node *)((RHUnk0046eb30 *)&list)->FUN_0046eb80().node)), wanted, category);
        }
        else
        {
            std::bidirectional_iterator_tag category;
            FUN_005c9010((RHUnk005c9010Iterator &)list.SetCurrent(list.End()), wanted - count, category);
        }
        list.m_dirty = false;
        list.m_index = wanted;
    }
    else
    {
        int previous = list.m_index;
        if (wanted != previous)
        {
            if (wanted < previous)
            {
                if (wanted < (previous + 1) / 2)
                {
                    std::bidirectional_iterator_tag category;
                    FUN_005c9010((RHUnk005c9010Iterator &)list.SetCurrent(RHTextChunkList::Iterator((RHTextChunkList::Node *)((RHUnk0046eb30 *)&list)->FUN_0046eb80().node)), wanted, category);
                }
                else
                {
                    std::bidirectional_iterator_tag category;
                    FUN_005c9010((RHUnk005c9010Iterator &)list.m_current, wanted - previous, category);
                }
            }
            else if (wanted < (previous + count) / 2)
            {
                std::bidirectional_iterator_tag category;
                FUN_005c9010((RHUnk005c9010Iterator &)list.m_current, wanted - previous, category);
            }
            else
            {
                std::bidirectional_iterator_tag category;
                FUN_005c9010((RHUnk005c9010Iterator &)list.SetCurrent(list.End()), wanted - count, category);
            }
            list.m_index = wanted;
        }
    }
    return list.m_current->_Value.m_text;
}

// STUB: GAME 0x005ede40
bool FUN_005ede40(SBDrawManager *draw, const char *format, ...)
{
    if (!draw->m_114)
        return false;
    char buffer[512];
    va_list arguments;
    va_start(arguments, format);
    vsprintf(buffer, format, arguments);
    typedef SBDrawUnk005efc10Iterator (SBDrawUnk005efc10::*Find)(const unsigned long &);
    SBDrawUnk005efc10Iterator found;
    found = (draw->m_surfaces.*static_cast<Find>(&SBDrawUnk005efc10::FUN_005efbc0))(draw->m_consoleSurface);
    if (found.m_node == draw->m_surfaces.m_head)
    {
        SBAssert(0, "P:\\Robin Hood\\SBLibNG\\SBDrawManager.cpp", 0x2e7e,
            "Trying to output text without any surfaces");
        return false;
    }
    void *context;
    SBDrawUnk005e5ec0Surface *surface = *(SBDrawUnk005e5ec0Surface **)((char *)found.m_node + 0x10);
    long result = ((long (__stdcall *)(SBDrawUnk005e5ec0Surface *, void **))surface->m_vtable[17])(surface, &context);
    if (result != 0)
        SBAssert(0, "P:\\Robin Hood\\SBLibNG\\SBDrawManager.cpp", 0x2e85,
            "Unable to retrieve a drawing context from a surface DxERR=%s", SBDrawStringData(FUN_005f81d0(result)));
    if (SelectObject(context, *(void **)((char *)draw + 0x104)))
    {
        RHUnk00624a60 parser;
        unsigned short x = (unsigned short)draw->m_bounds.Min().GetX();
        unsigned short height = 0;
        unsigned short count = parser.FUN_006250d0(buffer);
        struct TextExtent { long width; long height; } size;
        for (unsigned short index = 0; index < count; ++index)
        {
            unsigned short flags = SBDrawConsoleChunk(parser, index).m_flags;
            int weight = flags & 1 ? 700 : 400;
            unsigned long family = SBDrawConsoleChunk(parser, index).m_ac;
            int fontHeight = SBDrawConsoleChunk(parser, index).m_size;
            void *font = CreateFontA(fontHeight, 0, 0, 0, weight,
                flags & 2, flags & 4, 0, 0, 0, 0, 0, family, parser.FUN_00624ed0(index));
            SetTextAlign(context, 8);
            SelectObject(context, font);
            GetTextExtentPoint32A(context, SBDrawConsoleChunk(parser, index).m_text,
                strlen(SBDrawConsoleChunk(parser, index).m_text), (long *)&size);
            if (size.height > height)
                height = (unsigned short)size.height;
            DeleteObject(font);
        }
        surface = *(SBDrawUnk005e5ec0Surface **)((char *)found.m_node + 0x10);
        result = ((long (__stdcall *)(SBDrawUnk005e5ec0Surface *, void *))surface->m_vtable[26])(surface, context);
        if (result != 0)
            SBAssert(0, "P:\\Robin Hood\\SBLibNG\\SBDrawManager.cpp", 0x2eaf,
                "Unable to retrieve a drawing context from a surface DxERR=%s", SBDrawStringData(FUN_005f81d0(result)));
        struct Rectangle { long left; long top; long right; long bottom; } destination, source;
        destination.left = source.left = (long)draw->m_bounds.Min().GetX();
        destination.right = source.right = (long)draw->m_bounds.Max().GetX();
        source.top = (long)draw->m_bounds.Min().GetY();
        source.bottom = (long)draw->m_bounds.Max().GetY();
        destination.top = source.top + height;
        destination.bottom = source.bottom - 2 * height;
        source.bottom -= 3 * height;
        surface = *(SBDrawUnk005e5ec0Surface **)((char *)found.m_node + 0x10);
        result = ((long (__stdcall *)(SBDrawUnk005e5ec0Surface *, Rectangle *, SBDrawUnk005e5ec0Surface *, Rectangle *, unsigned long, void *))surface->m_vtable[5])(
            surface, &source, surface, &destination, 0x1000000, 0);
        if (result != 0)
            SBAssert(0, "P:\\Robin Hood\\SBLibNG\\SBDrawManager.cpp", 0x2ec1,
                "Error during blitting DxERR=%s", SBDrawStringData(FUN_005f81d0(result)));
        destination.top = source.bottom;
        unsigned long effect[25];
        memset(effect, 0, sizeof(effect));
        effect[0] = 100;
        effect[20] = 0;
        surface = *(SBDrawUnk005e5ec0Surface **)((char *)found.m_node + 0x10);
        ((long (__stdcall *)(SBDrawUnk005e5ec0Surface *, Rectangle *, void *, void *, unsigned long, void *))surface->m_vtable[5])(
            surface, &destination, 0, 0, 0x1000400, effect);
        surface = *(SBDrawUnk005e5ec0Surface **)((char *)found.m_node + 0x10);
        result = ((long (__stdcall *)(SBDrawUnk005e5ec0Surface *, void **))surface->m_vtable[17])(surface, &context);
        if (result != 0)
            SBAssert(0, "P:\\Robin Hood\\SBLibNG\\SBDrawManager.cpp", 0x2ed0,
                "Unable to retrieve a drawing context from a surface DxERR=%s", SBDrawStringData(FUN_005f81d0(result)));
        for (index = 0; index < count; ++index)
        {
            unsigned short flags = SBDrawConsoleChunk(parser, index).m_flags;
            int weight = flags & 1 ? 700 : 400;
            unsigned long family = SBDrawConsoleChunk(parser, index).m_ac;
            int fontHeight = SBDrawConsoleChunk(parser, index).m_size;
            void *font = CreateFontA(fontHeight, 0, 0, 0, weight,
                flags & 2, flags & 4, 0, 0, 0, 0, 0, family, parser.FUN_00624ed0(index));
            SetTextAlign(context, 8);
            SetBkColor(context, 0);
            SetTextColor(context, SBDrawConsoleChunk(parser, index).m_color);
            SelectObject(context, font);
            GetTextExtentPoint32A(context, SBDrawConsoleChunk(parser, index).m_text,
                strlen(SBDrawConsoleChunk(parser, index).m_text), (long *)&size);
            TextOutA(context, x,
                (int)(((SBGeoBoundingBox2D *)((char *)draw + 0x118))->Max().GetY() - (size.height + *(unsigned short *)((char *)draw + 0x12c))),
                parser.m_list.TextAt(index), strlen(SBDrawConsoleChunk(parser, index).m_text));
            x += size.width;
            DeleteObject(font);
        }
        surface = *(SBDrawUnk005e5ec0Surface **)((char *)found.m_node + 0x10);
        ((long (__stdcall *)(SBDrawUnk005e5ec0Surface *, void *))surface->m_vtable[26])(surface, context);
    }
    else
    {
        surface = *(SBDrawUnk005e5ec0Surface **)((char *)found.m_node + 0x10);
        ((long (__stdcall *)(SBDrawUnk005e5ec0Surface *, void *))surface->m_vtable[26])(surface, context);
    }
    if (*(unsigned char *)((char *)draw + 0x113) == 1)
        ((SBDrawManager *)draw)->FUN_005e5260();
    return true;
}

#include "SBList.h"
#include <stdlib.h>

struct RHUnk005c9010Iterator;
void FUN_005c9010(RHUnk005c9010Iterator &, int, std::bidirectional_iterator_tag);

#define SBDrawAdvancePolygonCursor(Current, Distance) \
    std::_Advance((std::list<unsigned long>::iterator &)(Current), (long)(Distance), std::bidirectional_iterator_tag())

template<> inline void SBList<SBGeoPoint2D>::GoTo(int wanted)
{
    int count = _Size;
    if (m_dirty)
    {
        if (wanted <= (count + 1) / 2)
        {
            m_current = begin();
            std::bidirectional_iterator_tag category;
            FUN_005c9010((RHUnk005c9010Iterator &)m_current, wanted, category);
        }
        else
        {
            m_current = end();
            std::bidirectional_iterator_tag category;
            FUN_005c9010((RHUnk005c9010Iterator &)m_current, wanted - count, category);
        }
        m_dirty = false;
    }
    else
    {
        int previous = m_index;
        if (wanted == previous)
            return;
        if (wanted < previous)
        {
            if (wanted < (previous + 1) / 2)
            {
                m_current = begin();
                std::bidirectional_iterator_tag category;
                FUN_005c9010((RHUnk005c9010Iterator &)m_current, wanted, category);
            }
            else
            {
                std::bidirectional_iterator_tag category;
                FUN_005c9010((RHUnk005c9010Iterator &)m_current, wanted - previous, category);
            }
        }
        else if (wanted < (count + previous) / 2)
        {
            int distance = wanted - previous;
            SBDrawAdvancePolygonCursor(m_current, distance);
        }
        else
        {
            m_current = end();
            SBDrawAdvancePolygonCursor(m_current, wanted - count);
        }
    }
    m_index = wanted;
}

template<> inline void SBList<SBGeoPoint2D>::GoToForTraversal(int wanted)
{
    int count = _Size;
    if (m_dirty)
    {
        if (wanted <= (count + 1) / 2)
        {
            m_current = begin();
            std::bidirectional_iterator_tag category;
            FUN_005c9010((RHUnk005c9010Iterator &)m_current, wanted, category);
        }
        else
        {
            m_current = end();
            SBDrawAdvancePolygonCursor(m_current, wanted - count);
        }
        m_dirty = false;
    }
    else
    {
        int previous = m_index;
        if (wanted == previous)
            return;
        if (wanted < previous)
        {
            if (wanted < (previous + 1) / 2)
            {
                m_current = begin();
                SBDrawAdvancePolygonCursor(m_current, wanted);
            }
            else
            {
                int distance = wanted - previous;
                SBDrawAdvancePolygonCursor(m_current, distance);
            }
        }
        else if (wanted < (count + previous) / 2)
        {
            int distance = wanted - previous;
            SBDrawAdvancePolygonCursor(m_current, distance);
        }
        else
        {
            m_current = end();
            SBDrawAdvancePolygonCursor(m_current, wanted - count);
        }
    }
    m_index = wanted;
}

template<> inline SBGeoPoint2D &SBList<SBGeoPoint2D>::Get(int wanted)
{
    GoTo(wanted);
    return *m_current;
}

template<> inline SBGeoPoint2D &SBList<SBGeoPoint2D>::GetForTraversal(int wanted)
{
    GoToForTraversal(wanted);
    return *m_current;
}

#undef SBDrawAdvancePolygonCursor

DECOMP_SIZE_ASSERT(SBDrawUnk005eec00Edge, 0x1c)
DECOMP_SIZE_ASSERT(SBList<SBGeoPoint2D>, 0x28)
DECOMP_STATIC_ASSERT(offsetof(SBList<SBGeoPoint2D>, m_current) == 0xc)
DECOMP_STATIC_ASSERT(offsetof(SBList<SBGeoPoint2D>, m_dirty) == 0x10)
DECOMP_STATIC_ASSERT(offsetof(SBList<SBGeoPoint2D>, m_index) == 0x14)
DECOMP_STATIC_ASSERT(offsetof(SBList<SBGeoPoint2D>, m_20) == 0x20)
DECOMP_STATIC_ASSERT(offsetof(SBDrawUnk005eec00Edge, m_04) == 4)
DECOMP_STATIC_ASSERT(offsetof(SBDrawUnk005eec00Edge, m_08) == 8)
DECOMP_STATIC_ASSERT(offsetof(SBDrawUnk005eec00Edge, m_0c) == 0xc)
DECOMP_STATIC_ASSERT(offsetof(SBDrawUnk005eec00Edge, m_10) == 0x10)
DECOMP_STATIC_ASSERT(offsetof(SBDrawUnk005eec00Edge, m_14) == 0x14)
DECOMP_STATIC_ASSERT(offsetof(SBDrawUnk005eec00Edge, m_18) == 0x18)
DECOMP_STATIC_ASSERT(offsetof(SBDrawManager, m_130) == 0x130)
DECOMP_STATIC_ASSERT(offsetof(SBDrawManager, m_134) == 0x134)
DECOMP_STATIC_ASSERT(offsetof(SBDrawManager, m_138) == 0x138)
DECOMP_STATIC_ASSERT(offsetof(SBDrawManager, m_13c) == 0x13c)
DECOMP_STATIC_ASSERT(offsetof(SBDrawManager, m_144) == 0x144)
DECOMP_STATIC_ASSERT(offsetof(SBDrawManager, m_14c) == 0x14c)

// STUB: GAME 0x005ee640
bool SBDrawManager::FUN_005ee640(SBList<SBGeoPoint2D> &polygon, const SBGeoVector2D &offset)
{
    SBGeoPoint2D point;
    unsigned long previousX;
    unsigned long previousY;
    unsigned long x;
    unsigned long y;
    SBDrawUnk005eec00Edge *&edges = m_134;
    unsigned long *&active = m_13c;
    unsigned long &edgeCount = m_130;
    unsigned long &activeCount = m_138;
    unsigned long &firstY = m_144;
    unsigned long &lastY = m_14c;
    if (edges)
    {
        operator delete(edges);
        edges = 0;
    }
    if (active)
    {
        operator delete(active);
        active = 0;
    }
    unsigned long count = polygon.size();
    if (count < 2)
        return false;
    edges = (SBDrawUnk005eec00Edge *)operator new(count * sizeof(SBDrawUnk005eec00Edge));
    active = (unsigned long *)operator new(count * sizeof(unsigned long));
    edgeCount = 0;
    activeCount = 0;
    firstY = ~0UL;
    lastY = 0;
    point = polygon.Get(count - 1).Unk005fc190(offset);
    previousX = (int)point.m_x;
    previousY = (int)point.m_y;
    for (unsigned long index = 0; index < count; ++index)
    {
        point = polygon.GetForTraversal(index).Unk005fc190(offset);
        x = (int)point.m_x;
        y = (int)point.m_y;
        if (abs((int)(y - previousY)) > 0)
        {
            if (y < firstY)
                firstY = y;
            if (y > lastY)
                lastY = y;
            int rise = y - previousY;
            int run = x - previousX;
            SBDrawUnk005eec00Edge *edge = &edges[edgeCount];
            edge->m_00 = false;
            if (previousY > y)
            {
                edge->m_04 = x;
                edge->m_0c = previousX;
                edge->m_10 = previousY;
                edge->m_08 = y;
                run = -run;
                rise = -rise;
            }
            else
            {
                edge->m_0c = x;
                edge->m_04 = previousX;
                edge->m_08 = previousY;
                edge->m_10 = y;
            }
            edge->m_14 = edge->m_04 << 16;
            edge->m_18 = (run << 16) / rise;
            ++edgeCount;
        }
        previousX = x;
        previousY = y;
    }
    if (edgeCount < 2)
        return false;
    for (index = 0; index < edgeCount; ++index)
        if (edges[index].m_08 == firstY)
            active[activeCount++] = index;
    count = activeCount;
    if ((count % 2) == true)
        return false;
    if (count)
    {
        unsigned long passes = count - 1;
        while (passes)
        {
            for (count = 0; count < passes; ++count)
            {
                unsigned long right = active[count + 1];
                SBDrawUnk005eec00Edge *rightEdge = &edges[right];
                unsigned long left = active[count];
                SBDrawUnk005eec00Edge *leftEdge = &edges[left];
                int difference = leftEdge->m_14 - rightEdge->m_14;
                if (difference > 0 || (difference == 0 && leftEdge->m_18 > rightEdge->m_18))
                {
                    active[count + 1] = left;
                    active[count] = right;
                }
            }
            --passes;
        }
    }
    return true;
}

// Parked: scanline frame, callback selection, and active-edge scheduling differ.
// STUB: GAME 0x005eec00
bool SBDrawManager::FUN_005eec00(unsigned long destination, unsigned long source, void *polygon,
    unsigned long scale, unsigned long offsetX, unsigned long offsetY, unsigned long color, unsigned long alpha)
{
    SBGeoVector2D point;
    SBDrawViewport destinationView;
    SBDrawViewport sourceView;
    if (source == 0 && !*(unsigned char *)((char *)this + 0x112)) {
        source = 1;
        if (destination == 0) destination = 1;
    }
    point.m_x = 0;
    point.m_y = 0;
    if (!FUN_005ee640(*(SBList<SBGeoPoint2D> *)polygon, point)) return false;
    unsigned long tint = ((((color >> 16) & 0xff) * alpha) & 0xff00) << 8;
    tint |= ((color & 0xff) * alpha) >> 8;
    tint |= (((color >> 8) & 0xff) * alpha) & 0xff00;
    unsigned long inverseAlpha = 0x100 - alpha;
    SBDrawManager *draw = this;
    if (!((SBDrawManager *)draw)->FUN_005e5a00(source, sourceView, 0)) {
        SBAssert(0, "P:\\Robin Hood\\SBLibNG\\SBDrawManager.cpp", 0x33f6,
            // STRING: GAME 0x006b98b4
            "Cannot get source surface viewport");
        return false;
    }
    switch (sourceView.m_depth) {
    case 16:
        if (scale == 1) color = 0x00624748;
        else if (scale == 2) color = 0x006245fc;
        else color = 0x0062469c;
        break;
    case 15:
        if (scale == 1) color = 0x00624934;
        else if (scale == 2) color = 0x006247e8;
        else color = 0x00624888;
        break;
    }
    unsigned long sourcePitch = sourceView.m_pitch >> 1;
    unsigned short *sourceData = sourceView.m_pixels;
    unsigned long destinationPitch;
    unsigned short *destinationData;
    if (destination != source) {
        if (!((SBDrawManager *)draw)->FUN_005e5a00(destination, destinationView, 0)) {
            ((SBDrawManager *)draw)->FUN_005e5ea0(sourceView);
            SBAssert(0, "P:\\Robin Hood\\SBLibNG\\SBDrawManager.cpp", 0x342a,
                "Cannot get source surface viewport");
            return false;
        }
        destinationPitch = destinationView.m_pitch >> 1;
        destinationData = destinationView.m_pixels;
    } else {
        destinationPitch = sourcePitch;
        destinationData = sourceData;
    }
    SBDrawUnk005eec00Edge *&edges = *(SBDrawUnk005eec00Edge **)((char *)this + 0x134);
    unsigned long *&active = *(unsigned long **)((char *)this + 0x13c);
    unsigned long y = *(unsigned long *)((char *)this + 0x144);
    unsigned long &endY = *(unsigned long *)((char *)this + 0x14c);
    unsigned long &activeCount = *(unsigned long *)((char *)this + 0x138);
    unsigned long &edgeCount = *(unsigned long *)((char *)this + 0x130);
    typedef void (__cdecl *Blit)(unsigned short *, unsigned short *, unsigned long,
        unsigned long, unsigned long, unsigned long);
    while (y < endY) {
        unsigned long nextY = ~0UL;
        for (unsigned long i = 0; i < activeCount; ++i)
            if (edges[active[i]].m_10 < nextY) nextY = edges[active[i]].m_10;
        for (i = 0; i < edgeCount; ++i)
            if (!edges[i].m_00 && edges[i].m_08 > y && edges[i].m_08 < nextY)
                nextY = edges[i].m_08;
        unsigned long rows = nextY - y;
        if (rows != 0) {
            unsigned long sourceRow = y * scale;
            unsigned long destinationRow = y * destinationPitch;
            unsigned long sourceOffset = scale * offsetY;
            y += rows;
            do {
                unsigned long sourceBase = ((sourceRow - sourceOffset) >> 1) * sourcePitch;
                for (i = 0; i < (activeCount >> 1); ++i) {
                    unsigned long x = (unsigned long)edges[active[i * 2]].m_14 >> 16;
                    unsigned long right = (unsigned long)edges[active[i * 2 + 1]].m_14 >> 16;
                    ((Blit)color)(destinationData + destinationRow + x,
                        sourceData + sourceBase + (((x - offsetX) * scale) >> 1),
                        sourcePitch * 2, right - x + 1, inverseAlpha, tint);
                }
                for (i = 0; i < activeCount; ++i)
                    edges[active[i]].m_14 += edges[active[i]].m_18;
                sourceRow += scale;
                destinationRow += destinationPitch;
            } while (--rows != 0);
        }
        for (i = 0; i < activeCount; ++i)
            if (edges[active[i]].m_10 == y) edges[active[i]].m_00 = 1;
        activeCount = 0;
        for (i = 0; i < edgeCount; ++i)
            if (!edges[i].m_00 && edges[i].m_08 <= y) active[activeCount++] = i;
        if (activeCount != 0) {
            unsigned long passes = activeCount - 1;
            while (passes != 0) {
                for (i = 0; i < passes; ++i) {
                    unsigned long left = active[i];
                    unsigned long right = active[i + 1];
                    int difference = edges[left].m_14 - edges[right].m_14;
                    if (difference > 0 || (difference == 0 && edges[left].m_18 > edges[right].m_18)) {
                        active[i + 1] = left;
                        active[i] = right;
                    }
                }
                --passes;
            }
        }
    }
    if (y == endY) {
        unsigned long sourceBase = (((y - offsetY) * scale) >> 1) * sourcePitch;
        unsigned long destinationRow = y * destinationPitch;
        for (unsigned long i = 0; i < (activeCount >> 1); ++i) {
            unsigned long x = (unsigned long)edges[active[i * 2]].m_14 >> 16;
            unsigned long right = (unsigned long)edges[active[i * 2 + 1]].m_14 >> 16;
            ((Blit)color)(destinationData + destinationRow + x,
                sourceData + sourceBase + (((x - offsetX) * scale) >> 1),
                sourcePitch * 2, right - x + 1, inverseAlpha, tint);
        }
    }
    if (source != destination) ((SBDrawManager *)draw)->FUN_005e5ea0(destinationView);
    ((SBDrawManager *)draw)->FUN_005e5ea0(sourceView);
    return true;
}

struct SBDrawTreeNode
{
    SBDrawTreeNode *m_left;
    SBDrawTreeNode *m_parent;
    SBDrawTreeNode *m_right;
    unsigned long m_key;
};

// FUNCTION: GAME 0x005ef380
bool SBDrawManager::FUN_005ef380(int value)
{
    *((unsigned char *)this + 0x113) = (unsigned char)value;
    return true;
}

// GLOBAL: GAME 0x006c11dc
SBDrawTreeNode *g_unk0x006c11dc;

#include "RHUnk00608f10.h"

// FUNCTION: GAME 0x005ef3a0
unsigned char SBDrawManager::IsOnScreen(const SBGeoBoundingBox2D &box) const
{
    SBGeoBoundingBox2D screen(0.0f, 0.0f, (float)m_width, (float)m_height);
    return (unsigned char)((RHUnk00608f10 *)&screen)->FUN_00608f10((void *)&box);
}

unsigned char EmitSBDrawManagerIsOnScreen(const SBDrawManager *draw, const SBGeoBoundingBox2D &box)
{
    return draw->IsOnScreen(box);
}

struct SBDrawDecIterator
{
    SBDrawDecNode *m_node;
    void FUN_005f00e0();
};

// FUNCTION: GAME 0x005ef440
SBDrawUnk005ef440Result SBDrawUnk005efc10::FUN_005ef440(const SBDrawUnk005e4f70Pair &value)
{
    SBDrawDecNode *parent = (SBDrawDecNode *)m_head;
    SBDrawDecNode *node = InsertRoot();
    bool left = true;
    {
        std::_Lockit lock;
        while (node != (SBDrawDecNode *)g_unk0x006c11dc) {
            parent = node;
            left = value.first < node->m_0c;
            node = left ? node->m_00 : node->m_08;
        }
    }
    if (*(bool *)&m_08) {
        SBDrawUnk005ef440Result result(FUN_005efcc0(node, parent, (const SBDrawSurfaceEntry &)value), true);
        return result;
    }
    SBDrawDecIterator previous;
    previous.m_node = parent;
    if (left) {
        if (previous.m_node == (SBDrawDecNode *)Leftmost()) {
            SBDrawUnk005ef440Result result(FUN_005efcc0(node, parent, (const SBDrawSurfaceEntry &)value), true);
            return result;
        }
        previous.FUN_005f00e0();
    }
    if (previous.m_node->m_0c < value.first) {
        SBDrawUnk005ef440Result result(FUN_005efcc0(node, parent, (const SBDrawSurfaceEntry &)value), true);
        return result;
    }
    SBDrawUnk005ef440Result result(SBDrawUnk005efc10Iterator((SBDrawUnk005f0090Node *)previous.m_node), false);
    return result;
}

static inline SBDrawDecNode *SBDrawEraseMinimum(SBDrawDecNode *node)
{
    std::_Lockit lock;
    while (node->m_00 != (SBDrawDecNode *)g_unk0x006c11dc)
        node = node->m_00;
    return node;
}

static inline SBDrawDecNode *SBDrawEraseMaximum(SBDrawDecNode *node)
{
    std::_Lockit lock;
    while (node->m_08 != (SBDrawDecNode *)g_unk0x006c11dc)
        node = node->m_08;
    return node;
}

// FUNCTION: GAME 0x005ef570
SBDrawUnk005efc10Iterator SBDrawUnk005efc10::FUN_005ef570(SBDrawUnk005efc10Iterator position)
{
    Node *x;
    Node *y = (Node *)(position++).m_node;
    Node *z = y;
    std::_Lockit lock;
    if (Left(y) == (Node *)g_unk0x006c11dc)
        x = Right(y);
    else if (Right(y) == (Node *)g_unk0x006c11dc)
        x = Left(y);
    else
    {
        y = SBDrawEraseMinimum(Right(y));
        x = Right(y);
    }
    {
        if (y != z)
        {
            Parent(Left(z)) = y;
            Left(y) = Left(z);
            if (y == Right(z))
                Parent(x) = y;
            else
            {
                Parent(x) = Parent(y);
                Left(Parent(y)) = x;
                Right(y) = Right(z);
                Parent(Right(z)) = y;
            }
            if (InsertRoot() == z)
                InsertRoot() = y;
            else if (Left(Parent(z)) == z)
                Left(Parent(z)) = y;
            else
                Right(Parent(z)) = y;
            Parent(y) = Parent(z);
            std::swap(Color(y), Color(z));
            y = z;
        }
        else
        {
            Parent(x) = Parent(y);
            if (InsertRoot() == z)
                InsertRoot() = x;
            else if (Left(Parent(z)) == z)
                Left(Parent(z)) = x;
            else
                Right(Parent(z)) = x;
            if (EraseLeftmost() == z)
            {
                if (Right(z) == (Node *)g_unk0x006c11dc)
                    EraseLeftmost() = Parent(z);
                else
                    EraseLeftmost() = SBDrawEraseMinimum(x);
            }
            if (EraseRightmost() == z)
            {
                if (Left(z) == (Node *)g_unk0x006c11dc)
                    EraseRightmost() = Parent(z);
                else
                    EraseRightmost() = SBDrawEraseMaximum(x);
            }
        }
        if (Color(y) == 1)
        {
            while (x != InsertRoot() && Color(x) == 1)
            {
                if (x == Left(Parent(x)))
                {
                    Node *w = Right(Parent(x));
                    if (Color(w) == 0)
                    {
                        Color(w) = 1;
                        Color(Parent(x)) = 0;
                        Lrotate(Parent(x));
                        w = Right(Parent(x));
                    }
                    if (Color(Left(w)) == 1 && Color(Right(w)) == 1)
                    {
                        Color(w) = 0;
                        x = Parent(x);
                    }
                    else
                    {
                        if (Color(Right(w)) == 1)
                        {
                            Color(Left(w)) = 1;
                            Color(w) = 0;
                            Rrotate(w);
                            w = Right(Parent(x));
                        }
                        Color(w) = Color(Parent(x));
                        Color(Parent(x)) = 1;
                        Color(Right(w)) = 1;
                        Lrotate(Parent(x));
                        break;
                    }
                }
                else
                {
                    Node *w = Left(Parent(x));
                    if (Color(w) == 0)
                    {
                        Color(w) = 1;
                        Color(Parent(x)) = 0;
                        Rrotate(Parent(x));
                        w = Left(Parent(x));
                    }
                    if (Color(Right(w)) == 1 && Color(Left(w)) == 1)
                    {
                        Color(w) = 0;
                        x = Parent(x);
                    }
                    else
                    {
                        if (Color(Left(w)) == 1)
                        {
                            Color(Right(w)) = 1;
                            Color(w) = 0;
                            Lrotate(w);
                            w = Left(Parent(x));
                        }
                        Color(w) = Color(Parent(x));
                        Color(Parent(x)) = 1;
                        Color(Left(w)) = 1;
                        Rrotate(Parent(x));
                        break;
                    }
                }
            }
            Color(x) = 1;
        }
    }
    operator delete(y);
    --m_size;
    return position;
}

// FUNCTION: GAME 0x005efa90
SBDrawUnk005efc10Iterator SBDrawUnk005efc10::FUN_005efa90(SBDrawUnk005efc10Iterator first, SBDrawUnk005efc10Iterator last)
{
    if (m_size != 0 && first.m_node == *(SBDrawUnk005f0090Node **)m_head && last.m_node == m_head) {
        std::_Lockit lock;
        SBDrawUnk005f0090Node *node = Root();
        {
            std::_Lockit inner;
            for (SBDrawUnk005f0090Node *next = node; next != (SBDrawUnk005f0090Node *)g_unk0x006c11dc; node = next) {
                FUN_005efc30(*(SBDrawUnk005f0090Node **)((char *)next + 8));
                next = *(SBDrawUnk005f0090Node **)next;
                operator delete(node);
            }
        }
        Root() = (SBDrawUnk005f0090Node *)g_unk0x006c11dc;
        m_size = 0;
        Leftmost() = m_head;
        Rightmost() = m_head;
        return Begin();
    }
    while (first != last)
        FUN_005ef570(first++);
    return first;
}

// FUNCTION: GAME 0x005efbc0
SBDrawUnk005efc10Iterator SBDrawUnk005efc10::FUN_005efbc0(const unsigned long &key)
{
    SBDrawUnk005efc10Iterator found(((SBDrawUnk005f0090 *)this)->FUN_005f0090(key));
    return found.m_node == m_head || key < found.m_node->m_key ? SBDrawUnk005efc10Iterator(m_head) : found;
}

// FUNCTION: GAME 0x005efc10
SBDrawUnk005efc10Iterator SBDrawUnk005efc10::FUN_005efc10(const unsigned long &key)
{
    return SBDrawUnk005efc10Iterator(((SBDrawUnk005f0090 *)this)->FUN_005f0090(key));
}

void FUN_005f0320(SBDrawSurfaceEntry *, const SBDrawSurfaceEntry &);

// FUNCTION: GAME 0x005efc30
void SBDrawUnk005efc10::FUN_005efc30(SBDrawUnk005f0090Node *node)
{
    std::_Lockit lock;
    for (SBDrawUnk005f0090Node *next = node; next != (SBDrawUnk005f0090Node *)g_unk0x006c11dc; node = next) {
        FUN_005efc30(*(SBDrawUnk005f0090Node **)((char *)next + 8));
        next = *(SBDrawUnk005f0090Node **)next;
        operator delete(node);
    }
}

inline void SBDrawUnk005efc10::Lrotate(SBDrawDecNode *x)
{
    std::_Lockit lock;
    SBDrawDecNode *y = x->m_08;
    x->m_08 = y->m_00;
    if (y->m_00 != (SBDrawDecNode *)g_unk0x006c11dc)
        y->m_00->m_04 = x;
    y->m_04 = x->m_04;
    if (x == InsertRoot())
        InsertRoot() = y;
    else if (x == x->m_04->m_00)
        x->m_04->m_00 = y;
    else
        x->m_04->m_08 = y;
    y->m_00 = x;
    x->m_04 = y;
}

inline void SBDrawUnk005efc10::Rrotate(SBDrawDecNode *x)
{
    std::_Lockit lock;
    SBDrawDecNode *y = x->m_00;
    x->m_00 = y->m_08;
    if (y->m_08 != (SBDrawDecNode *)g_unk0x006c11dc)
        y->m_08->m_04 = x;
    y->m_04 = x->m_04;
    if (x == InsertRoot())
        InsertRoot() = y;
    else if (x == x->m_04->m_08)
        x->m_04->m_08 = y;
    else
        x->m_04->m_00 = y;
    y->m_08 = x;
    x->m_04 = y;
}

// FUNCTION: GAME 0x005efcc0
SBDrawUnk005efc10Iterator SBDrawUnk005efc10::FUN_005efcc0(SBDrawDecNode *x, SBDrawDecNode *y, const SBDrawSurfaceEntry &value)
{
    std::_Lockit lock;
    SBDrawDecNode *z = (SBDrawDecNode *)operator new(sizeof(SBDrawDecNode));
    z->m_04 = y;
    z->m_28 = 0;
    z->m_00 = (SBDrawDecNode *)g_unk0x006c11dc;
    z->m_08 = (SBDrawDecNode *)g_unk0x006c11dc;
    FUN_005f0320((SBDrawSurfaceEntry *)&z->m_0c, value);
    ++m_size;
    if (y == (SBDrawDecNode *)m_head || x != (SBDrawDecNode *)g_unk0x006c11dc || *(const unsigned long *)&value < y->m_0c)
    {
        y->m_00 = z;
        if (y == (SBDrawDecNode *)m_head)
        {
            InsertRoot() = z;
            ((SBDrawDecNode *)m_head)->m_08 = z;
        }
        else if (y == ((SBDrawDecNode *)m_head)->m_00)
            ((SBDrawDecNode *)m_head)->m_00 = z;
    }
    else
    {
        y->m_08 = z;
        if (y == ((SBDrawDecNode *)m_head)->m_08)
            ((SBDrawDecNode *)m_head)->m_08 = z;
    }
    for (x = z; x != InsertRoot() && x->m_04->m_28 == 0; )
        if (x->m_04 == SBDrawDecNode::Left(x->m_04->m_04))
        {
            y = x->m_04->m_04->m_08;
            if (y->m_28 == 0)
            {
                x->m_04->m_28 = 1;
                y->m_28 = 1;
                x->m_04->m_04->m_28 = 0;
                x = x->m_04->m_04;
            }
            else
            {
                if (x == x->m_04->m_08)
                {
                    x = x->m_04;
                    Lrotate(x);
                }
                x->m_04->m_28 = 1;
                x->m_04->m_04->m_28 = 0;
                Rrotate(x->m_04->m_04);
            }
        }
        else
        {
            y = SBDrawDecNode::Left(x->m_04->m_04);
            if (y->m_28 == 0)
            {
                x->m_04->m_28 = 1;
                y->m_28 = 1;
                x->m_04->m_04->m_28 = 0;
                x = x->m_04->m_04;
            }
            else
            {
                if (x == x->m_04->m_00)
                {
                    x = x->m_04;
                    Rrotate(x);
                }
                x->m_04->m_28 = 1;
                x->m_04->m_04->m_28 = 0;
                Lrotate(x->m_04->m_04);
            }
        }
    InsertRoot()->m_28 = 1;
    return SBDrawUnk005efc10Iterator((SBDrawUnk005f0090Node *)z);
}

void EmitSBDrawInsert(SBDrawUnk005efc10 &tree, const SBDrawSurfaceEntry &value)
{
    tree.FUN_005efcc0(0, 0, value);
    tree.FUN_005e3ed0();
}

// FUNCTION: GAME 0x005f0070
SBDrawUnk005efc10Iterator SBDrawUnk005efc10::FUN_005f0070(const unsigned long &key)
{
    return SBDrawUnk005efc10Iterator(((SBDrawUnk005f0090 *)this)->FUN_005f01a0(key));
}

static inline SBDrawDecNode *SBDrawMinimum(SBDrawDecNode *node)
{
    std::_Lockit lock;
    while (node->m_00 != (SBDrawDecNode *)g_unk0x006c11dc)
        node = node->m_00;
    return node;
}

// FUNCTION: GAME 0x005effc0
void SBDrawUnk005efc10Iterator::FUN_005effc0()
{
    std::_Lockit lock;
#define drawNode (*(SBDrawDecNode **)&m_node)
    if (drawNode->m_08 != (SBDrawDecNode *)g_unk0x006c11dc)
        drawNode = SBDrawMinimum(drawNode->m_08);
    else {
        SBDrawDecNode *parent;
        while (drawNode == (parent = drawNode->m_04)->m_08)
            drawNode = parent;
        if (drawNode->m_08 != parent)
            drawNode = parent;
    }
#undef drawNode
}

// FUNCTION: GAME 0x005f0090
SBDrawUnk005f0090Node *SBDrawUnk005f0090::FUN_005f0090(const unsigned long &key)
{
    std::_Lockit lock;
    SBDrawTreeNode *node = ((SBDrawTreeNode *)m_head)->m_parent;
    SBDrawTreeNode *result = (SBDrawTreeNode *)m_head;
    while (node != g_unk0x006c11dc)
    {
        if (node->m_key < key)
            node = node->m_right;
        else
            result = node, node = node->m_left;
    }
    return (SBDrawUnk005f0090Node *)result;
}

static inline SBDrawDecNode *&SBDrawDecLeft(SBDrawDecNode *value) { return value->m_00; }

static inline SBDrawDecNode *SBDrawDecMax(SBDrawDecNode *node)
{
    std::_Lockit lock;
    while (node->m_08 != (SBDrawDecNode *)g_unk0x006c11dc)
        node = node->m_08;
    return node;
}

// FUNCTION: GAME 0x005f00e0
void SBDrawDecIterator::FUN_005f00e0()
{
    std::_Lockit lock;
    if (m_node->m_28 == 0 && m_node->m_04->m_04 == m_node)
        m_node = m_node->m_08;
    else if (SBDrawDecLeft(m_node) != (SBDrawDecNode *)g_unk0x006c11dc)
        m_node = SBDrawDecMax(SBDrawDecLeft(m_node));
    else
    {
        SBDrawDecNode *parent;
        while (m_node == (parent = m_node->m_04)->m_00)
            m_node = parent;
        m_node = parent;
    }
}

void EmitSBDrawDec()
{
    SBDrawDecIterator iterator;
    iterator.FUN_005f00e0();
}

// FUNCTION: GAME 0x005f01a0
SBDrawUnk005f0090Node *SBDrawUnk005f0090::FUN_005f01a0(const unsigned long &key)
{
    std::_Lockit lock;
    SBDrawTreeNode *node = ((SBDrawTreeNode *)m_head)->m_parent;
    SBDrawTreeNode *result = (SBDrawTreeNode *)m_head;
    while (node != g_unk0x006c11dc)
    {
        if (key < node->m_key)
            result = node, node = node->m_left;
        else
            node = node->m_right;
    }
    return (SBDrawUnk005f0090Node *)result;
}

typedef SBDrawUnk005efc10Iterator SBDrawTreeIterator;
typedef SBDrawUnk005efc10Iterator SBDrawTreeIteratorB;

// FUNCTION: GAME 0x005f02f0
void FUN_005f02f0(SBDrawTreeIterator first, SBDrawTreeIterator last, int &count)
{
    SBDrawTreeIterator current;
    current.m_node = first.m_node;
    for (; current != last; ++current)
        ++count;
}

struct SBDrawSurfaceEntry
{
    unsigned long m_values[7];
};

// FUNCTION: GAME 0x005f0320
void FUN_005f0320(SBDrawSurfaceEntry *entry, const SBDrawSurfaceEntry &value)
{
    if (entry != 0)
        *entry = value;
}

// FUNCTION: GAME 0x005f0440
void FUN_005f0440(SBDrawTreeIteratorB first, SBDrawTreeIteratorB last, int &count, std::bidirectional_iterator_tag)
{
    for (; first != last; ++first)
        ++count;
}

void EmitSBDrawManager(SBDrawManager *manager, SBDrawUnk005e8450 *draw, void *buffer)
{
    manager->FUN_005e4f70(0, 0, 0, 0);
    manager->FUN_005e5890(0, (void **)buffer, 0);
    manager->FUN_005e5d30(0);
    manager->FUN_005e5bd0(0, buffer);
    manager->FUN_005e3f70();
    manager->FUN_005e3f40(*(const std::string *)buffer);
    manager->FUN_005eec00(0, 0, buffer, 0, 0, 0, 0, 0);
    draw->FUN_005e7880(buffer, buffer, buffer, 0, 0, 0, 0, 0, 0);
    draw->FUN_005e7d30(buffer, buffer, buffer, 0, 0, 0, 0, 0, 0);
    draw->FUN_005e7d70(buffer, buffer, buffer, 0, 0, 0, 0, 0, 0);
    draw->FUN_005e7da0(buffer, buffer, buffer, 0, 0, 0, 0, 0, 0);
    draw->FUN_005e7f60(buffer, buffer, buffer, 0, 0, 0, 0, 0, 0);
    draw->FUN_005e8410(buffer, buffer, buffer, 0, 0, 0, 0, 0, 0);
    draw->FUN_005e8450(buffer, buffer, buffer, 0, 0, 0, 0, 0, 0);
    draw->FUN_005e84a0(buffer, buffer, buffer, 0, 0, 0, 0, 0, 0);
    draw->FUN_005e84e0(buffer, buffer, buffer, 0, 0, 0, 0, 0, 0, 0);
    draw->FUN_005e85b0(buffer, buffer, buffer, 0, 0, 0, 0, 0, 0, 0);
    draw->FUN_005e8670(buffer, buffer, buffer, 0, 0, 0, 0, 0, 0, 0);
    draw->FUN_005e8740((unsigned short *)buffer, (unsigned short *)buffer,
        (unsigned short *)buffer, 0, 0, 0, 0, 0, 0);
    draw->FUN_005e92f0(buffer, buffer, buffer, 0, 0, 0, 0, 0, 0, 0);
    draw->FUN_005e9790(buffer, buffer, buffer, 0, 0, 0, 0, 0, 0, 0);
    draw->FUN_005e9860(buffer, buffer, buffer, 0, 0, 0, 0, 0, 0, 0);
    draw->FUN_005e9920(buffer, buffer, buffer, 0, 0, 0, 0, 0, 0, 0);
    draw->FUN_005ea5a0(buffer, buffer, buffer, 0, 0, 0, 0, 0, 0, 0);
    draw->FUN_005ec230(buffer, buffer, 0, 0, 0, 0, 0, 0, 0, 0);
    draw->FUN_005ec320(buffer, buffer, 0, 0, 0, 0, 0, 0, 0, 0);
    draw->FUN_005ec410(buffer, buffer, 0, 0, 0, 0, 0, 0, 0, 0);
    draw->FUN_005ec500(buffer, buffer, 0, 0, 0, 0, 0, 0, 0, 0);
    ((SBDrawUnk005efc10 *)buffer)->FUN_005efbc0(0);
    ((SBDrawUnk005efc10 *)buffer)->FUN_005efa90(
        ((SBDrawUnk005efc10 *)buffer)->Begin(), SBDrawUnk005efc10Iterator(0));
    ((SBDrawUnk005efc10 *)buffer)->FUN_005f0070(0);
    int count = 0;
    FUN_005f02f0(*(SBDrawTreeIterator *)buffer, *(SBDrawTreeIterator *)buffer, count);
    FUN_005f0320((SBDrawSurfaceEntry *)buffer, *(SBDrawSurfaceEntry *)buffer);
    FUN_005f0440(*(SBDrawTreeIteratorB *)buffer, *(SBDrawTreeIteratorB *)buffer, count, std::bidirectional_iterator_tag());
}

// GLOBAL: GAME 0x006c11b8
unsigned __int64 g_unk0x006c11b8;

// GLOBAL: GAME 0x006c11c8
unsigned __int64 g_unk0x006c11c8;

inline unsigned __int64 SBDrawMultiplyHigh(unsigned __int64 left, unsigned __int64 right)
{
    union Channels {
        unsigned __int64 packed;
        unsigned short lane[4];
    } lhs, rhs, result;
    lhs.packed = left;
    rhs.packed = right;
    for (unsigned i = 0; i < 4; ++i) {
        int product = (short)lhs.lane[i] * (short)rhs.lane[i];
        result.lane[i] = (unsigned short)(product >> 16);
    }
    return result.packed;
}

inline unsigned __int64 SBDrawSaturatedAdd(unsigned __int64 left, unsigned __int64 right)
{
    union Channels {
        unsigned __int64 packed;
        unsigned short lane[4];
    } lhs, rhs, result;
    lhs.packed = left;
    rhs.packed = right;
    for (unsigned i = 0; i < 4; ++i) {
        unsigned sum = lhs.lane[i] + rhs.lane[i];
        if (sum > 0xffff) sum = 0xffff;
        result.lane[i] = (unsigned short)sum;
    }
    return result.packed;
}

inline unsigned SBDrawDoubleBytes(unsigned value)
{
    unsigned result = 0;
    for (unsigned shift = 0; shift < 32; shift += 8) {
        unsigned doubled = (unsigned char)(value >> shift) * 2;
        if (doubled > 0xff) doubled = 0xff;
        result |= doubled << shift;
    }
    return result;
}

template<int Depth>
inline unsigned short SBDrawScalarScale(unsigned short pixel, unsigned short alpha)
{
    unsigned short red = (pixel & (Depth == 16 ? 0xf800 : 0x7c00)) >> (Depth == 16 ? 11 : 10);
    unsigned short green = (pixel & (Depth == 16 ? 0x7e0 : 0x3e0)) >> 5;
    unsigned short blue = pixel & 0x1f;
    red = (unsigned short)(red * alpha) >> 8;
    green = (unsigned short)(green * alpha) >> 8;
    blue = (unsigned short)(blue * alpha) >> 8;
    return (unsigned short)((red << (Depth == 16 ? 11 : 10)) | (green << 5) | blue);
}

#define SBDRAW_SCALAR_KEYING_BODY(Depth, Transparent) \
    unsigned short *src = (unsigned short *)source; \
    unsigned short *dst = (unsigned short *)destination; \
    unsigned rows = (unsigned short)height; \
    do { \
        unsigned columns = (unsigned short)width; \
        do { \
            unsigned short pixel = *src++; \
            if (pixel == 0x1f) pixel = SBDrawScalarScale<Depth>(*dst, (unsigned short)alpha); \
            else if (Transparent && pixel == (Depth == 16 ? 0x7c0 : 0x3e0)) { \
                ++dst; \
                continue; \
            } \
            *dst++ = pixel; \
        } while ((columns = (unsigned short)(columns - 1)) != 0); \
        src = (unsigned short *)((char *)src + sourceStride); \
        dst = (unsigned short *)((char *)dst + destinationStride); \
    } while ((rows = (unsigned short)(rows - 1)) != 0);

// FUNCTION: GAME 0x00621d80
__declspec(naked) void FUN_00621d80()
{
    __asm {
        push ebp
        _emit 0x89
        _emit 0xe5
        pushad
        pushfd
        pop eax
        _emit 0x89
        _emit 0xc3
        xor eax, 00200000h
        push eax
        popfd
        pushfd
        pop eax
        _emit 0x39
        _emit 0xd8
        je unsupported
        _emit 0x31
        _emit 0xc0
        cpuid
        mov eax, 1
        cpuid
        test edx, 00080000h
        je unsupported
        mov eax, 1
        jmp $ + 7
    unsupported:
        _emit 0x31
        _emit 0xc0
        popad
        pop ebp
        ret
    }
}

// Parked: handwritten pusha/bswap register packing differs from VC6 C++.
// STUB: GAME 0x00621db8
void FUN_00621db8(void *source, void *destination, int width, int height,
    int sourceStride, int destinationStride, unsigned alpha, unsigned unused)
{
    SBDRAW_SCALAR_KEYING_BODY(16, true)
}

// Parked: handwritten pusha/bswap register packing differs from VC6 C++.
// STUB: GAME 0x00621e5c
void FUN_00621e5c(void *source, void *destination, int width, int height,
    int sourceStride, int destinationStride, unsigned alpha, unsigned unused)
{
    SBDRAW_SCALAR_KEYING_BODY(16, false)
}

// Parked: handwritten pusha/bswap register packing differs from VC6 C++.
// STUB: GAME 0x00621ef0
void FUN_00621ef0(void *source, void *destination, int width, int height,
    int sourceStride, int destinationStride, unsigned alpha, unsigned unused)
{
    SBDRAW_SCALAR_KEYING_BODY(15, true)
}

// Parked: handwritten pusha/bswap register packing differs from VC6 C++.
// STUB: GAME 0x00621f94
void FUN_00621f94(void *source, void *destination, int width, int height,
    int sourceStride, int destinationStride, unsigned alpha, unsigned unused)
{
    SBDRAW_SCALAR_KEYING_BODY(15, false)
}

#undef SBDRAW_SCALAR_KEYING_BODY

template<int Depth>
inline unsigned __int64 SBDrawUnpackPixel(unsigned short pixel)
{
    unsigned channels = (pixel & (Depth == 16 ? 0x7ff : 0x3ff)) << 3;
    unsigned char green = (unsigned char)(channels >> 8);
    green <<= Depth == 16 ? 1 : 2;
    channels = (channels & 0xffff0000) | ((unsigned)green << 8) | ((unsigned char)channels >> 1);
    channels |= (pixel & (Depth == 16 ? 0xf800 : 0x7c00)) << (Depth == 16 ? 7 : 8);
    return ((unsigned __int64)(unsigned char)channels << 8) |
        ((unsigned __int64)(unsigned char)(channels >> 8) << 24) |
        ((unsigned __int64)(unsigned char)(channels >> 16) << 40) |
        ((unsigned __int64)(unsigned char)(channels >> 24) << 56);
}

template<int Depth>
inline unsigned short SBDrawPackPixel(unsigned __int64 channels)
{
    channels &= Depth == 16 ? g_unk0x006c11c8 : g_unk0x006c11b8;
    unsigned low = (unsigned)channels;
    unsigned pixel = (unsigned char)(low >> 8) | (low >> (Depth == 16 ? 18 : 19));
    pixel |= (unsigned)(channels >> (Depth == 16 ? 29 : 30));
    return (unsigned short)pixel;
}

inline unsigned __int64 SBDrawConstantWeight(unsigned alpha)
{
    unsigned weight = alpha << 6;
    weight |= weight << 16;
    return ((unsigned __int64)weight << 32) | weight;
}

inline unsigned __int64 SBDrawChannelWeight(unsigned alpha)
{
    unsigned char value = (unsigned char)alpha;
    return ((unsigned __int64)value << 8) | ((unsigned __int64)value << 24) |
        ((unsigned __int64)value << 40);
}

template<int Depth, int Mode>
inline unsigned short SBDrawAlphaPixel(unsigned short source, unsigned short destination, unsigned short alpha)
{
    unsigned weight;
    if (Mode == 0) {
        unsigned value = Depth == 16 ? alpha : (unsigned)alpha * 2;
        weight = SBDrawDoubleBytes(value) >> 10;
    } else if (Mode == 3) {
        weight = (source & 0x1f) * 2;
    } else {
        weight = (alpha & 0x1f) * 2;
    }
    if (Mode == 1)
        return SBDrawPackPixel<Depth>(SBDrawMultiplyHigh(SBDrawUnpackPixel<Depth>(destination), SBDrawChannelWeight(weight)));
    unsigned sourceWeight = Mode == 3 ? ((weight ^ 0x3f) + 1) : weight;
    unsigned destinationWeight = Mode == 3 ? weight : ((weight ^ 0x3f) + 1);
    unsigned __int64 foreground = SBDrawMultiplyHigh(SBDrawUnpackPixel<Depth>(source), SBDrawChannelWeight(sourceWeight));
    unsigned __int64 background = SBDrawMultiplyHigh(SBDrawUnpackPixel<Depth>(destination), SBDrawChannelWeight(destinationWeight));
    return SBDrawPackPixel<Depth>(SBDrawSaturatedAdd(foreground, background));
}

#define SBDRAW_RECTANGLE_SETUP(Scale) \
    unsigned columns = (unsigned)width; \
    unsigned rows = (unsigned)height; \
    if (Scale == 2) { columns >>= 1; rows >>= 1; } \
    if (columns == 0 || rows == 0) return; \
    unsigned short *src = (unsigned short *)source; \
    unsigned short *dst = (unsigned short *)destination; \
    int destinationRow = destinationStride; \
    if (Scale == 2) { \
        sourceStride -= columns * 2; \
        destinationStride = (destinationStride - columns * 2) * 2; \
    } else if (Scale == 0) { \
        sourceStride = (sourceStride - columns * 2) * 2; \
        destinationStride -= columns * 2; \
    }

#define SBDRAW_STORE_PIXEL(Scale, Pixel) \
    if (Scale == 2) { \
        unsigned pair = (unsigned)(Pixel) | ((unsigned)(Pixel) << 16); \
        *(unsigned *)dst = pair; \
        *(unsigned *)((char *)dst + destinationRow) = pair; \
    } else *dst = (Pixel);

#define SBDRAW_KEYING_BODY(Depth, Scale, Transparent) \
    SBDRAW_RECTANGLE_SETUP(Scale) \
    unsigned __int64 weight = SBDrawConstantWeight(alpha); \
    do { \
        for (unsigned count = columns; count != 0; --count) { \
            unsigned short pixel = *src; \
            if (!Transparent || pixel != (Depth == 16 ? 0x7c0 : 0x3e0)) { \
                if ((unsigned)pixel == key) pixel = SBDrawPackPixel<Depth>(SBDrawMultiplyHigh(SBDrawUnpackPixel<Depth>(*dst), weight)); \
                SBDRAW_STORE_PIXEL(Scale, pixel) \
            } \
            src += Scale == 0 ? 2 : 1; \
            dst += Scale == 2 ? 2 : 1; \
        } \
        src = (unsigned short *)((char *)src + sourceStride); \
        dst = (unsigned short *)((char *)dst + destinationStride); \
    } while (--rows != 0);

// Parked: handwritten pusha/MMX/emms differs from scalar VC6 C++.
// STUB: GAME 0x00622028
void FUN_00622028(void *source, void *destination, int width, int height,
    int sourceStride, int destinationStride, unsigned alpha, unsigned key)
{
    SBDRAW_KEYING_BODY(16, 1, false)
}

// Parked: handwritten pusha/MMX/emms differs from scalar VC6 C++.
// STUB: GAME 0x006220ec
void FUN_006220ec(void *source, void *destination, int width, int height,
    int sourceStride, int destinationStride, unsigned alpha, unsigned key)
{
    SBDRAW_KEYING_BODY(16, 2, false)
}

// Parked: handwritten pusha/MMX/emms differs from scalar VC6 C++.
// STUB: GAME 0x006221e4
void FUN_006221e4(void *source, void *destination, int width, int height,
    int sourceStride, int destinationStride, unsigned alpha, unsigned key)
{
    SBDRAW_KEYING_BODY(16, 0, false)
}

// Parked: handwritten pusha/MMX/emms differs from scalar VC6 C++.
// STUB: GAME 0x006222bc
void FUN_006222bc(void *source, void *destination, int width, int height,
    int sourceStride, int destinationStride, unsigned alpha, unsigned key)
{
    SBDRAW_KEYING_BODY(15, 1, false)
}

// Parked: handwritten pusha/MMX/emms differs from scalar VC6 C++.
// STUB: GAME 0x00622380
void FUN_00622380(void *source, void *destination, int width, int height,
    int sourceStride, int destinationStride, unsigned alpha, unsigned key)
{
    SBDRAW_KEYING_BODY(15, 2, false)
}

// Parked: handwritten pusha/MMX/emms differs from scalar VC6 C++.
// STUB: GAME 0x00622478
void FUN_00622478(void *source, void *destination, int width, int height,
    int sourceStride, int destinationStride, unsigned alpha, unsigned key)
{
    SBDRAW_KEYING_BODY(15, 0, false)
}

// Parked: handwritten pusha/MMX/emms differs from scalar VC6 C++.
// STUB: GAME 0x00622550
void FUN_00622550(void *source, void *destination, int width, int height,
    int sourceStride, int destinationStride, unsigned alpha, unsigned key)
{
    SBDRAW_KEYING_BODY(16, 1, true)
}

// Parked: handwritten pusha/MMX/emms differs from scalar VC6 C++.
// STUB: GAME 0x0062261c
void FUN_0062261c(void *source, void *destination, int width, int height,
    int sourceStride, int destinationStride, unsigned alpha, unsigned key)
{
    SBDRAW_KEYING_BODY(16, 2, true)
}

// Parked: handwritten pusha/MMX/emms differs from scalar VC6 C++.
// STUB: GAME 0x00622720
void FUN_00622720(void *source, void *destination, int width, int height,
    int sourceStride, int destinationStride, unsigned alpha, unsigned key)
{
    SBDRAW_KEYING_BODY(16, 0, true)
}

#define SBDRAW_ALPHA_BODY(Depth, Scale, Mode) \
    SBDRAW_RECTANGLE_SETUP(Scale) \
    unsigned short *mask = (unsigned short *)alpha; \
    if (Scale == 2) alphaStride -= columns * 2; \
    else if (Scale == 0) alphaStride = (alphaStride - columns * 2) * 2; \
    do { \
        for (unsigned count = columns; count != 0; --count) { \
            unsigned short pixel = *src; \
            if (pixel != (Depth == 16 ? 0x7c0 : 0x3e0)) { \
                pixel = SBDrawAlphaPixel<Depth, Mode>(pixel, *dst, *mask); \
                SBDRAW_STORE_PIXEL(Scale, pixel) \
            } \
            src += Scale == 0 ? 2 : 1; \
            dst += Scale == 2 ? 2 : 1; \
            mask += Scale == 0 ? 2 : 1; \
        } \
        src = (unsigned short *)((char *)src + sourceStride); \
        dst = (unsigned short *)((char *)dst + destinationStride); \
        mask = (unsigned short *)((char *)mask + alphaStride); \
    } while (--rows != 0);

// Parked: handwritten pusha/MMX/emms differs from scalar VC6 C++.
// STUB: GAME 0x00622800
void FUN_00622800(void *source, void *destination, void *alpha, int width, int height,
    int sourceStride, int destinationStride, int alphaStride)
{
    SBDRAW_ALPHA_BODY(16, 1, 0)
}

// Parked: handwritten pusha/MMX/emms differs from scalar VC6 C++.
// STUB: GAME 0x00622924
void FUN_00622924(void *source, void *destination, void *alpha, int width, int height,
    int sourceStride, int destinationStride, int alphaStride)
{
    SBDRAW_ALPHA_BODY(16, 2, 0)
}

// Parked: handwritten pusha/MMX/emms differs from scalar VC6 C++.
// STUB: GAME 0x00622a7c
void FUN_00622a7c(void *source, void *destination, void *alpha, int width, int height,
    int sourceStride, int destinationStride, int alphaStride)
{
    SBDRAW_ALPHA_BODY(16, 0, 0)
}

// Parked: handwritten pusha/MMX/emms differs from scalar VC6 C++.
// STUB: GAME 0x00622bc0
void FUN_00622bc0(void *source, void *destination, void *alpha, int width, int height,
    int sourceStride, int destinationStride, int alphaStride)
{
    SBDRAW_ALPHA_BODY(16, 1, 1)
}

// Parked: handwritten pusha/MMX/emms differs from scalar VC6 C++.
// STUB: GAME 0x00622ca0
void FUN_00622ca0(void *source, void *destination, void *alpha, int width, int height,
    int sourceStride, int destinationStride, int alphaStride)
{
    SBDRAW_ALPHA_BODY(16, 2, 1)
}

// Parked: handwritten pusha/MMX/emms differs from scalar VC6 C++.
// STUB: GAME 0x00622db4
void FUN_00622db4(void *source, void *destination, void *alpha, int width, int height,
    int sourceStride, int destinationStride, int alphaStride)
{
    SBDRAW_ALPHA_BODY(16, 0, 1)
}

// FUNCTION: GAME 0x00622eb4
__declspec(naked) void FUN_00622eb4(void *source, void *destination, void *alpha, int width, int height,
    int sourceStride, int destinationStride, int alphaStride)
{
#define BLIT565_BYTES2(op, modrm) __asm _emit op __asm _emit modrm
#define BLIT565_SMALL_IMM32(value) __asm _emit value __asm _emit 0 __asm _emit 0 __asm _emit 0
#define BLIT565_MOV_EBP_ESP BLIT565_BYTES2(0x89, 0xe5)
#define BLIT565_OR_ECX_ECX BLIT565_BYTES2(0x09, 0xc9)
#define BLIT565_OR_EDX_EDX BLIT565_BYTES2(0x09, 0xd2)
#define BLIT565_XOR_EAX_EAX BLIT565_BYTES2(0x31, 0xc0)
#define BLIT565_MOV_EBX_EAX BLIT565_BYTES2(0x89, 0xc3)
#define BLIT565_OR_EAX_EBX BLIT565_BYTES2(0x09, 0xd8)
#define BLIT565_ADD_EAX_EAX BLIT565_BYTES2(0x01, 0xc0)
#define BLIT565_MOV_AH_AL BLIT565_BYTES2(0x88, 0xc4)
#define BLIT565_MOV_BH_BL BLIT565_BYTES2(0x88, 0xdf)
#define BLIT565_MOV_AL_AH BLIT565_BYTES2(0x88, 0xe0)
#define BLIT565_MOV_BL_BH BLIT565_BYTES2(0x88, 0xfb)
#define BLIT565_MOV_AL_BH BLIT565_BYTES2(0x88, 0xf8)
#define BLIT565_SUB_ESP(value) BLIT565_BYTES2(0x81, 0xec) BLIT565_SMALL_IMM32(value)
#define BLIT565_AND_EAX(value) __asm _emit 0x25 BLIT565_SMALL_IMM32(value)
#define BLIT565_XOR_EBX(value) BLIT565_BYTES2(0x81, 0xf3) BLIT565_SMALL_IMM32(value)
#define BLIT565_ADD_ESI(value) BLIT565_BYTES2(0x81, 0xc6) BLIT565_SMALL_IMM32(value)
#define BLIT565_ADD_EDI(value) BLIT565_BYTES2(0x81, 0xc7) BLIT565_SMALL_IMM32(value)
#define BLIT565_ADD_EBP(value) BLIT565_BYTES2(0x81, 0xc5) BLIT565_SMALL_IMM32(value)
#define BLIT565_ADD_ESP(value) BLIT565_BYTES2(0x81, 0xc4) BLIT565_SMALL_IMM32(value)
    __asm {
        push ebp
        BLIT565_MOV_EBP_ESP
        pushad
        mov edx, height
        mov ecx, width
        BLIT565_OR_ECX_ECX
        jz finished
        BLIT565_OR_EDX_EDX
        jz finished
        BLIT565_SUB_ESP(4)
        mov [esp], ecx
        mov esi, source
        mov edi, destination
        mov ebp, alpha

    drawRow:
        mov ecx, [esp]
        nop
    drawPixel:
        BLIT565_XOR_EAX_EAX
        mov ax, [esi]
        cmp eax, 07c0h
        je advancePixel
        BLIT565_MOV_EBX_EAX
        and eax, 07ffh
        and ebx, 0f800h
        shl eax, 3
        shl ebx, 7
        shl ah, 1
        pxor mm0, mm0
        shr al, 1
        BLIT565_OR_EAX_EBX
        movd mm7, eax
        BLIT565_XOR_EAX_EAX
        mov ax, [ebp]
        punpcklbw mm0, mm7
        BLIT565_AND_EAX(0x1f)
        pxor mm1, mm1
        BLIT565_ADD_EAX_EAX
        BLIT565_MOV_EBX_EAX
        BLIT565_MOV_AH_AL
        BLIT565_XOR_EBX(0x3f)
        pxor mm3, mm3
        inc ebx
        shl eax, 8
        BLIT565_MOV_BH_BL
        BLIT565_MOV_AL_AH
        shl ebx, 8
        movd mm7, eax
        BLIT565_MOV_BL_BH
        punpcklbw mm1, mm7
        pmulhw mm0, mm1

        BLIT565_XOR_EAX_EAX
        mov ax, [edi]
        movd mm6, ebx
        BLIT565_MOV_EBX_EAX
        and eax, 07ffh
        and ebx, 0f800h
        punpcklbw mm3, mm6
        shl eax, 3
        shl ebx, 7
        shl ah, 1
        pxor mm2, mm2
        shr al, 1
        BLIT565_OR_EAX_EBX
        movd mm7, eax
        punpcklbw mm2, mm7
        pmulhw mm2, mm3

        BLIT565_XOR_EAX_EAX
        paddusw mm0, mm2
        pand mm0, g_unk0x006c11c8
        movd ebx, mm0
        BLIT565_MOV_AL_BH
        shr ebx, 18
        psrlq mm0, 29
        BLIT565_OR_EAX_EBX
        movd ebx, mm0
        BLIT565_OR_EAX_EBX
        mov [edi], ax

    advancePixel:
        BLIT565_ADD_ESI(2)
        BLIT565_ADD_EDI(2)
        BLIT565_ADD_EBP(2)
        dec ecx
        jnz drawPixel
        add esi, [esp+40h]
        add edi, [esp+44h]
        add ebp, [esp+48h]
        dec edx
        jnz drawRow
        emms
        BLIT565_ADD_ESP(4)
    finished:
        popad
        pop ebp
        ret
    }
#undef BLIT565_MOV_EBP_ESP
#undef BLIT565_OR_ECX_ECX
#undef BLIT565_OR_EDX_EDX
#undef BLIT565_XOR_EAX_EAX
#undef BLIT565_MOV_EBX_EAX
#undef BLIT565_OR_EAX_EBX
#undef BLIT565_ADD_EAX_EAX
#undef BLIT565_MOV_AH_AL
#undef BLIT565_MOV_BH_BL
#undef BLIT565_MOV_AL_AH
#undef BLIT565_MOV_BL_BH
#undef BLIT565_MOV_AL_BH
#undef BLIT565_SUB_ESP
#undef BLIT565_AND_EAX
#undef BLIT565_XOR_EBX
#undef BLIT565_ADD_ESI
#undef BLIT565_ADD_EDI
#undef BLIT565_ADD_EBP
#undef BLIT565_ADD_ESP
#undef BLIT565_SMALL_IMM32
#undef BLIT565_BYTES2
}

// Parked: handwritten pusha/MMX/emms differs from scalar VC6 C++.
// STUB: GAME 0x00622fd4
void FUN_00622fd4(void *source, void *destination, void *alpha, int width, int height,
    int sourceStride, int destinationStride, int alphaStride)
{
    SBDRAW_ALPHA_BODY(16, 2, 2)
}

// Parked: handwritten pusha/MMX/emms differs from scalar VC6 C++.
// STUB: GAME 0x00623128
void FUN_00623128(void *source, void *destination, void *alpha, int width, int height,
    int sourceStride, int destinationStride, int alphaStride)
{
    SBDRAW_ALPHA_BODY(16, 0, 2)
}

#define SBDRAW_INVERSE_ALPHA_BODY(Depth, Scale) \
    SBDRAW_RECTANGLE_SETUP(Scale) \
    do { \
        for (unsigned count = columns; count != 0; --count) { \
            unsigned short pixel = *src; \
            if (pixel != (Depth == 16 ? 0x7c0 : 0x3e0)) { \
                pixel = SBDrawAlphaPixel<Depth, 3>(pixel, *dst, 0); \
                SBDRAW_STORE_PIXEL(Scale, pixel) \
            } \
            src += Scale == 0 ? 2 : 1; \
            dst += Scale == 2 ? 2 : 1; \
        } \
        src = (unsigned short *)((char *)src + sourceStride); \
        dst = (unsigned short *)((char *)dst + destinationStride); \
    } while (--rows != 0);

// Parked: handwritten pusha/MMX/emms differs from scalar VC6 C++.
// STUB: GAME 0x00623268
void FUN_00623268(void *source, void *destination, int width, int height,
    int sourceStride, int destinationStride)
{
    SBDRAW_INVERSE_ALPHA_BODY(16, 1)
}

// Parked: handwritten pusha/MMX/emms differs from scalar VC6 C++.
// STUB: GAME 0x00623360
void FUN_00623360(void *source, void *destination, int width, int height,
    int sourceStride, int destinationStride)
{
    SBDRAW_INVERSE_ALPHA_BODY(16, 2)
}

// Parked: handwritten pusha/MMX/emms differs from scalar VC6 C++.
// STUB: GAME 0x0062348c
void FUN_0062348c(void *source, void *destination, int width, int height,
    int sourceStride, int destinationStride)
{
    SBDRAW_INVERSE_ALPHA_BODY(16, 0)
}

// Parked: handwritten pusha/MMX/emms differs from scalar VC6 C++.
// STUB: GAME 0x00623598
void FUN_00623598(void *source, void *destination, int width, int height,
    int sourceStride, int destinationStride, unsigned alpha, unsigned key)
{
    SBDRAW_KEYING_BODY(15, 1, true)
}

// Parked: handwritten pusha/MMX/emms differs from scalar VC6 C++.
// STUB: GAME 0x00623668
void FUN_00623668(void *source, void *destination, int width, int height,
    int sourceStride, int destinationStride, unsigned alpha, unsigned key)
{
    SBDRAW_KEYING_BODY(15, 2, true)
}

// Parked: handwritten pusha/MMX/emms differs from scalar VC6 C++.
// STUB: GAME 0x0062376c
void FUN_0062376c(void *source, void *destination, int width, int height,
    int sourceStride, int destinationStride, unsigned alpha, unsigned key)
{
    SBDRAW_KEYING_BODY(15, 0, true)
}

// Parked: handwritten pusha/MMX/emms differs from scalar VC6 C++.
// STUB: GAME 0x00623850
void FUN_00623850(void *source, void *destination, void *alpha, int width, int height,
    int sourceStride, int destinationStride, int alphaStride)
{
    SBDRAW_ALPHA_BODY(15, 1, 0)
}

// Parked: handwritten pusha/MMX/emms differs from scalar VC6 C++.
// STUB: GAME 0x00623978
void FUN_00623978(void *source, void *destination, void *alpha, int width, int height,
    int sourceStride, int destinationStride, int alphaStride)
{
    SBDRAW_ALPHA_BODY(15, 2, 0)
}

// Parked: handwritten pusha/MMX/emms differs from scalar VC6 C++.
// STUB: GAME 0x00623ad4
void FUN_00623ad4(void *source, void *destination, void *alpha, int width, int height,
    int sourceStride, int destinationStride, int alphaStride)
{
    SBDRAW_ALPHA_BODY(15, 0, 0)
}

// Parked: handwritten pusha/MMX/emms differs from scalar VC6 C++.
// STUB: GAME 0x00623c1c
void FUN_00623c1c(void *source, void *destination, void *alpha, int width, int height,
    int sourceStride, int destinationStride, int alphaStride)
{
    SBDRAW_ALPHA_BODY(15, 1, 1)
}

// Parked: handwritten pusha/MMX/emms differs from scalar VC6 C++.
// STUB: GAME 0x00623cfc
void FUN_00623cfc(void *source, void *destination, void *alpha, int width, int height,
    int sourceStride, int destinationStride, int alphaStride)
{
    SBDRAW_ALPHA_BODY(15, 2, 1)
}

// Parked: handwritten pusha/MMX/emms differs from scalar VC6 C++.
// STUB: GAME 0x00623e10
void FUN_00623e10(void *source, void *destination, void *alpha, int width, int height,
    int sourceStride, int destinationStride, int alphaStride)
{
    SBDRAW_ALPHA_BODY(15, 0, 1)
}

// Parked: handwritten pusha/MMX/emms differs from scalar VC6 C++.
// STUB: GAME 0x00623f10
void FUN_00623f10(void *source, void *destination, void *alpha, int width, int height,
    int sourceStride, int destinationStride, int alphaStride)
{
    SBDRAW_ALPHA_BODY(15, 1, 2)
}

// Parked: handwritten pusha/MMX/emms differs from scalar VC6 C++.
// STUB: GAME 0x00624030
void FUN_00624030(void *source, void *destination, void *alpha, int width, int height,
    int sourceStride, int destinationStride, int alphaStride)
{
    SBDRAW_ALPHA_BODY(15, 2, 2)
}

// Parked: handwritten pusha/MMX/emms differs from scalar VC6 C++.
// STUB: GAME 0x00624184
void FUN_00624184(void *source, void *destination, void *alpha, int width, int height,
    int sourceStride, int destinationStride, int alphaStride)
{
    SBDRAW_ALPHA_BODY(15, 0, 2)
}

// Parked: handwritten pusha/MMX/emms differs from scalar VC6 C++.
// STUB: GAME 0x006242c4
void FUN_006242c4(void *source, void *destination, int width, int height,
    int sourceStride, int destinationStride)
{
    SBDRAW_INVERSE_ALPHA_BODY(15, 1)
}

// Parked: handwritten pusha/MMX/emms differs from scalar VC6 C++.
// STUB: GAME 0x006243c0
void FUN_006243c0(void *source, void *destination, int width, int height,
    int sourceStride, int destinationStride)
{
    SBDRAW_INVERSE_ALPHA_BODY(15, 2)
}

// Parked: handwritten pusha/MMX/emms differs from scalar VC6 C++.
// STUB: GAME 0x006244ec
void FUN_006244ec(void *source, void *destination, int width, int height,
    int sourceStride, int destinationStride)
{
    SBDRAW_INVERSE_ALPHA_BODY(15, 0)
}

#define SBDRAW_TINTED_LINE_BODY(Depth, Scale) \
    if (Scale == 0) width = (unsigned)width >> 1; \
    if (width <= 0) return; \
    unsigned short *src = (unsigned short *)source; \
    unsigned short *dst = (unsigned short *)destination; \
    unsigned __int64 tint = ((unsigned __int64)(unsigned char)color << 5) | \
        ((unsigned __int64)(unsigned char)(color >> 8) << 21) | \
        ((unsigned __int64)(unsigned char)(color >> 16) << 37) | \
        ((unsigned __int64)(unsigned char)(color >> 24) << 53); \
    unsigned __int64 weight = SBDrawConstantWeight(alpha); \
    for (; width != 0; --width) { \
        unsigned short pixel = SBDrawPackPixel<Depth>(SBDrawSaturatedAdd(SBDrawMultiplyHigh(SBDrawUnpackPixel<Depth>(*src), weight), tint)); \
        SBDRAW_STORE_PIXEL(Scale, pixel) \
        src += Scale == 0 ? 2 : 1; \
        dst += Scale == 2 ? 2 : 1; \
    }

// Parked: handwritten pusha/MMX/emms differs from scalar VC6 C++.
// STUB: GAME 0x006245fc
void FUN_006245fc(void *source, void *destination, int destinationRow, int width,
    unsigned color, unsigned alpha)
{
    SBDRAW_TINTED_LINE_BODY(16, 1)
}

// Parked: handwritten pusha/MMX/emms differs from scalar VC6 C++.
// STUB: GAME 0x0062469c
void FUN_0062469c(void *source, void *destination, int destinationRow, int width,
    unsigned color, unsigned alpha)
{
    SBDRAW_TINTED_LINE_BODY(16, 2)
}

// Parked: handwritten pusha/MMX/emms differs from scalar VC6 C++.
// STUB: GAME 0x00624748
void FUN_00624748(void *source, void *destination, int destinationRow, int width,
    unsigned color, unsigned alpha)
{
    SBDRAW_TINTED_LINE_BODY(16, 0)
}

// Parked: handwritten pusha/MMX/emms differs from scalar VC6 C++.
// STUB: GAME 0x006247e8
void FUN_006247e8(void *source, void *destination, int destinationRow, int width,
    unsigned color, unsigned alpha)
{
    SBDRAW_TINTED_LINE_BODY(15, 1)
}

// Parked: handwritten pusha/MMX/emms differs from scalar VC6 C++.
// STUB: GAME 0x00624888
void FUN_00624888(void *source, void *destination, int destinationRow, int width,
    unsigned color, unsigned alpha)
{
    SBDRAW_TINTED_LINE_BODY(15, 2)
}

// Parked: handwritten pusha/MMX/emms differs from scalar VC6 C++.
// STUB: GAME 0x00624934
void FUN_00624934(void *source, void *destination, int destinationRow, int width,
    unsigned color, unsigned alpha)
{
    SBDRAW_TINTED_LINE_BODY(15, 0)
}

#undef SBDRAW_TINTED_LINE_BODY
#undef SBDRAW_INVERSE_ALPHA_BODY
#undef SBDRAW_ALPHA_BODY
#undef SBDRAW_KEYING_BODY
#undef SBDRAW_STORE_PIXEL
#undef SBDRAW_RECTANGLE_SETUP

// FUNCTION: GAME 0x005e6000
bool SBDrawManager::FUN_005e6000(SBGeoBoundingBox2D &destination, SBGeoBoundingBox2D &source)
{
    SBGeoVector2D offset;
    offset.m_x = destination.m_p0.m_x < 0.0f ? -destination.m_p0.m_x : 0.0f;
    offset.m_y = destination.m_p0.m_y < 0.0f ? -destination.m_p0.m_y : 0.0f;
    destination.SetMin(destination.m_p0.Unk005fc190(offset));
    source.SetMin(source.m_p0.Unk005fc190(offset));
    {
        float maximum = destination.m_p1.m_x;
        float width;
        *(volatile float *)&width = (float)m_width;
        if (maximum > *(const float *)&width)
            offset.m_x = *(const float *)&width - *(volatile float *)&destination.m_p1.m_x;
        else
            offset.m_x = 0.0f;
    }
    {
        float maximum = destination.m_p1.m_y;
        float height;
        *(volatile float *)&height = (float)m_height;
        if (maximum > *(const float *)&height)
            offset.m_y = *(const float *)&height - *(volatile float *)&destination.m_p1.m_y;
        else
            offset.m_y = 0.0f;
    }
    destination.SetMax(destination.m_p1.Unk005fc190(offset));
    source.SetMax(source.m_p1.Unk005fc190(offset));
    return true;
}

struct SBDrawWindowClass
{
    unsigned cbSize;
    unsigned style;
    long (__stdcall *lpfnWndProc)(void *, unsigned, unsigned long, long);
    int cbClsExtra;
    int cbWndExtra;
    void *hInstance;
    void *hIcon;
    void *hCursor;
    void *hbrBackground;
    const char *lpszMenuName;
    const char *lpszClassName;
    void *hIconSm;
};

inline SBDrawUnk005efc10::SBDrawUnk005efc10(const std::allocator<SBDrawDecNode> &allocator,
    const std::less<unsigned long> &compare)
{
    m_00[0] = *(const char *)&allocator;
    m_00[1] = *(const char *)&compare;
    *(unsigned char *)&m_08 = 0;
    {
        std::_Lockit lock;
        if (g_unk0x006c11dc == 0)
        {
            Node *root = (Node *)operator new(sizeof(Node));
            Parent(root) = 0;
            Color(root) = 1;
            g_unk0x006c11dc = (SBDrawTreeNode *)root;
            Left((Node *)g_unk0x006c11dc) = 0;
            Right((Node *)g_unk0x006c11dc) = 0;
        }
        ++g_unk0x006c11d8;
        Node *parent = (Node *)g_unk0x006c11dc;
        Node *head = (Node *)operator new(sizeof(Node));
        Parent(head) = parent;
        Color(head) = 0;
        m_head = (SBDrawUnk005f0090Node *)head;
        m_size = 0;
        Leftmost() = m_head;
        Rightmost() = m_head;
    }
}

// FUNCTION: GAME 0x005e3c20
SBDrawManager::SBDrawManager(void *instance, void *icon, int show, bool fullscreen, void *proc, void *param)
{
    m_8c = 0;
    m_88 = 0;
    m_84 = 0;
    m_fullscreen = (unsigned char)fullscreen;
    m_112 = 0;
    m_115 = 0;
    m_instance = instance;

    SBDrawWindowClass windowClass;
    windowClass.cbSize = 0x30;
    windowClass.style = 3;
    windowClass.lpfnWndProc = (long (__stdcall *)(void *, unsigned, unsigned long, long))proc;
    windowClass.cbClsExtra = 0;
    windowClass.cbWndExtra = 0;
    windowClass.hInstance = instance;
    windowClass.hIcon = icon;
    windowClass.hCursor = LoadCursorA(0, (const char *)0x7f00);
    windowClass.hbrBackground = GetStockObject(5);
    windowClass.lpszMenuName = 0;
    windowClass.lpszClassName = "SBDRAW";
    windowClass.hIconSm = icon;
    if (RegisterClassExA(&windowClass) == 0)
        SBAssert(1, "P:\\Robin Hood\\SBLibNG\\SBDrawManager.cpp", 0x9c,
            "Unable to register window class");

    if (!fullscreen)
        m_window = (HWND__ *)CreateWindowExA(0, "SBDRAW", "SBDrawManager Window", 0xcf0000,
            (int)0x80000000, (int)0x80000000, 0x288, 0x1fb, 0, 0, instance, param);
    else
        m_window = (HWND__ *)CreateWindowExA(8, "SBDRAW", "SBDrawManager Window", 0x80000000,
            0, 0, GetSystemMetrics(0), GetSystemMetrics(1), 0, 0, instance, 0);
    m_81 = 1;
    ShowWindow(m_window, show);
    UpdateWindow(m_window);

    m_113 = 0;
    m_114 = 0;
    g_unk0x6c11d0 = this;
    DirectDrawEnumerateExA(FUN_005e3b10, &m_driverList, 1);
    m_48 = 0;
    m_4c = 0;
    m_134 = 0;
    m_13c = 0;
    InitializeCriticalSection(this);
}

// FUNCTION: GAME 0x005e41d0
bool SBDrawManager::FUN_005e41d0(unsigned short width, unsigned short height, unsigned long flags)
{
    m_width = width;
    m_height = height;
    m_7c = flags;

    SBDrawUnk005e4f70Surface first;
    first.m_width = width;
    first.m_height = height;
    first.m_locked = false;
    first.m_section = operator new(0x18);
    InitializeCriticalSection(first.m_section);

    SBDrawUnk005e4f70Surface second;
    second.m_width = width;
    second.m_height = height;
    second.m_locked = false;
    second.m_section = operator new(0x18);
    InitializeCriticalSection(second.m_section);

    DirectDrawCreate(0, (void **)&m_84, 0);
    m_depth = 0xffff;
    m_74 = flags;

    unsigned long description[31];
    if (!m_fullscreen)
    {
        ((long (__stdcall *)(SBDrawUnk005e5ec0Surface *, void *, unsigned long))m_84->m_vtable[20])(
            m_84, m_window, 8);
        ((long (__stdcall *)(SBDrawUnk005e5ec0Surface *, const void *, void **))m_84->m_vtable[0])(
            m_84, &g_unk0x0067a788, (void **)&m_88);

        memset(description, 0, sizeof(description));
        description[0] = 0x7c;
        description[1] = 1;
        description[26] = 0x200;
        SetWindowPos(m_window, 0, (int)0x80000000, (int)0x80000000,
            width + 8, height + 0x1b, 2);
        ((long (__stdcall *)(SBDrawUnk005e5ec0Surface *, void *, void **, void *))m_88->m_vtable[6])(
            m_88, description, &first.m_object, 0);
        ((long (__stdcall *)(SBDrawUnk005e5ec0Surface *, unsigned long, void **, void *))m_88->m_vtable[4])(
            m_88, 0, (void **)&m_8c, 0);
        ((long (__stdcall *)(SBDrawUnk005e5ec0Surface *, unsigned long, void *))m_8c->m_vtable[8])(
            m_8c, 0, m_window);
        SBDrawUnk005e5ec0Surface *surface = (SBDrawUnk005e5ec0Surface *)first.m_object;
        ((long (__stdcall *)(SBDrawUnk005e5ec0Surface *, void *))surface->m_vtable[28])(surface, m_8c);
        m_surfaces.FUN_005ef440(SBDrawUnk005e4f70Pair(0, first));
        m_50 = 1;
        if (flags & 1)
            Unk005e4ed0(width, height, 2, false);
        else
            Unk005e4ed0(width, height, 1, false);
    }
    else
    {
        long result = ((long (__stdcall *)(SBDrawUnk005e5ec0Surface *, void *, unsigned long))m_84->m_vtable[20])(
            m_84, m_window, 0x413);
        if (result != 0)
            SBAssert(0, "P:\\Robin Hood\\SBLibNG\\SBDrawManager.cpp", 0x180,
                "Unable to set cooperative level: %s\n", SBDrawStringData(FUN_005f81d0(result)));
        result = ((long (__stdcall *)(SBDrawUnk005e5ec0Surface *, const void *, void **))m_84->m_vtable[0])(
            m_84, &g_unk0x0067a788, (void **)&m_88);
        if (result != 0)
            SBAssert(0, "P:\\Robin Hood\\SBLibNG\\SBDrawManager.cpp", 0x186,
                "Unable to query an IDirectDraw7 interface: %s\n", SBDrawStringData(FUN_005f81d0(result)));
        result = ((long (__stdcall *)(SBDrawUnk005e5ec0Surface *, unsigned long, unsigned long,
            unsigned long, unsigned long, unsigned long))m_88->m_vtable[21])(
            m_88, width, height, 16, 0, 0);
        if (result != 0)
            SBAssert(0, "P:\\Robin Hood\\SBLibNG\\SBDrawManager.cpp", 0x18c,
                "Unable to set the display mode: %s\n", SBDrawStringData(FUN_005f81d0(result)));

        memset(description, 0, sizeof(description));
        if (flags & 1)
        {
            memset(description, 0, sizeof(description));
            description[0] = 0x7c;
            description[1] = 0x21;
            description[26] = 0x218;
            description[5] = 1;
        }
        else
        {
            memset(description, 0, sizeof(description));
            description[0] = 0x7c;
            description[1] = 1;
            description[26] = 0x200;
        }
        ((long (__stdcall *)(SBDrawUnk005e5ec0Surface *, void *, void **, void *))m_88->m_vtable[6])(
            m_88, description, &first.m_object, 0);
        m_surfaces.FUN_005ef440(SBDrawUnk005e4f70Pair(0, first));
        if (flags & 1)
        {
            description[26] = 4;
            SBDrawUnk005e5ec0Surface *surface = (SBDrawUnk005e5ec0Surface *)first.m_object;
            result = ((long (__stdcall *)(SBDrawUnk005e5ec0Surface *, unsigned long *, void **))
                surface->m_vtable[12])(surface, description + 26, &second.m_object);
            if (result != 0)
                SBAssert(0, "P:\\Robin Hood\\SBLibNG\\SBDrawManager.cpp", 0x1b3,
                    "Unable to get the back surface: %s\n", SBDrawStringData(FUN_005f81d0(result)));
            m_surfaces.FUN_005ef440(SBDrawUnk005e4f70Pair(1, second));
            m_50 = 2;
        }
        else
        {
            m_50 = 1;
            Unk005e4ed0(m_width, m_height, 1, false);
        }
    }

    unsigned long format[8];
    memset(format, 0, sizeof(format));
    format[0] = 0x20;
    SBDrawUnk005e5ec0Surface *surface = (SBDrawUnk005e5ec0Surface *)first.m_object;
    long result = ((long (__stdcall *)(SBDrawUnk005e5ec0Surface *, unsigned long *))surface->m_vtable[21])(
        surface, format);
    if (result != 0)
        SBAssert(0, "P:\\Robin Hood\\SBLibNG\\SBDrawManager.cpp", 0x1c9,
            "Unable to get the pixel format: %s\n", SBDrawStringData(FUN_005f81d0(result)));
    switch (format[5]) {
    case 0x3e0:
        m_depth = 0xf;
        m_70 = 0x10000;
        g_unk0x006c11b8 = 0x1f001f001f001f00;
        break;
    case 0x7e0:
        m_depth = 0x10;
        m_70 = 0x20000;
        g_unk0x006c11c8 = 0x1f001f001f801f00;
    }
    m_115 = 1;
    return true;
}

// STUB: GAME 0x005e4ca0
SBDrawManager::~SBDrawManager()
{
    for (SBDrawUnk005efc10Iterator it = m_surfaces.Begin(); it != m_surfaces.End(); ++it)
    {
        if (m_fullscreen == 1 && it.m_node->m_key == 1)
            DeleteCriticalSection(*(void **)((char *)it.m_node + 0x24));
        else
        {
            SBDrawUnk005e5ec0Surface *surface = *(SBDrawUnk005e5ec0Surface **)((char *)it.m_node + 0x10);
            ((unsigned long (__stdcall *)(SBDrawUnk005e5ec0Surface *))surface->m_vtable[2])(surface);
            DeleteCriticalSection(*(void **)((char *)it.m_node + 0x24));
        }
        operator delete(*(void **)((char *)it.m_node + 0x24));
    }
    // STRING: GAME 0x006a7300
    UnregisterClassA("SBDRAW", m_instance);
    SBDrawUnk005efc10Iterator first(m_surfaces.Leftmost());
    SBDrawUnk005efc10Iterator last(m_surfaces.m_head);
    m_surfaces.FUN_005efa90(first, last);
    if (m_8c)
        ((unsigned long (__stdcall *)(SBDrawUnk005e5ec0Surface *))m_8c->m_vtable[2])(m_8c);
    if (m_88)
        ((unsigned long (__stdcall *)(SBDrawUnk005e5ec0Surface *))m_88->m_vtable[2])(m_88);
    if (m_84)
        ((unsigned long (__stdcall *)(SBDrawUnk005e5ec0Surface *))m_84->m_vtable[2])(m_84);
    DeleteCriticalSection(this);
}

#include <stddef.h>

DECOMP_STATIC_ASSERT(offsetof(SBDrawUnk005f0090Node, m_object) == 0x10)
DECOMP_STATIC_ASSERT(offsetof(SBDrawUnk005f0090Node, m_width) == 0x14)
DECOMP_STATIC_ASSERT(offsetof(SBDrawUnk005f0090Node, m_height) == 0x16)
DECOMP_SIZE_ASSERT(SBDrawUnk005e4f70Surface, 0x18)
DECOMP_STATIC_ASSERT(offsetof(SBDrawManager, m_surfaces) == 0x54)
DECOMP_STATIC_ASSERT(offsetof(SBDrawManager, m_fullscreen) == 0x80)
DECOMP_STATIC_ASSERT(offsetof(SBDrawManager, m_width) == 0x10e)
DECOMP_STATIC_ASSERT(offsetof(SBDrawManager, m_height) == 0x110)
