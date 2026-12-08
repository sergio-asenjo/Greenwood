// AVI recording stream owner reached through the global at 0x006c06a4.
// No __FILE__ or oracle binding: class and method identity are unproven.
// Offsets are exact from Game.exe.

#include "SBNullstr.h"
#include "RHUnk005e05e0.h"
#include "SBDrawManager.h"
#include "SBDrawViewport.h"
#include "Decomp.h"
#include <stddef.h>
#include <stdio.h>
#include <string.h>

DECOMP_SIZE_ASSERT(RHBitmapInfoHeader, 0x28)
DECOMP_SIZE_ASSERT(RHAviStreamInfo, 0x8c)
DECOMP_SIZE_ASSERT(RHAviCompressOptions, 0x2c)
DECOMP_STATIC_ASSERT(offsetof(RHUnk005e05e0, m_bitmapInfo) == 0x60)
DECOMP_STATIC_ASSERT(offsetof(RHUnk005e05e0, m_streamInfo) == 0x88)
DECOMP_STATIC_ASSERT(offsetof(RHUnk005e05e0, m_114) == 0x114)
DECOMP_STATIC_ASSERT(offsetof(RHUnk005e05e0, m_118) == 0x118)
DECOMP_STATIC_ASSERT(offsetof(RHUnk005e05e0, m_11c) == 0x11c)
DECOMP_STATIC_ASSERT(offsetof(RHUnk005e05e0, m_150) == 0x150)
DECOMP_STATIC_ASSERT(offsetof(RHUnk005e05e0, m_154) == 0x154)
DECOMP_STATIC_ASSERT(offsetof(RHUnk005e05e0, m_158) == 0x158)
DECOMP_STATIC_ASSERT(offsetof(RHUnk005e05e0, m_15c) == 0x15c)

extern "C" unsigned long __stdcall AVIStreamRelease(IAVIStream *);
extern "C" unsigned long __stdcall AVIFileRelease(IAVIFile *);
extern "C" unsigned long __stdcall AVIStreamWrite(IAVIStream *, long, long, void *, long,
    unsigned long, long *, long *);
extern "C" unsigned long __stdcall AVIFileOpenA(IAVIFile **, const char *, unsigned long,
    void *);
extern "C" unsigned long __stdcall AVIFileCreateStreamA(IAVIFile *, IAVIStream **,
    RHAviStreamInfo *);
extern "C" unsigned long __stdcall AVIMakeCompressedStream(IAVIStream **, IAVIStream *,
    RHAviCompressOptions *, void *);
extern "C" unsigned long __stdcall AVIStreamSetFormat(IAVIStream *, long, void *, long);

extern bool FUN_005f6400(const std::string &name);
extern SBDrawManager *g_unk0x6c11d0;

// GLOBAL: GAME 0x006c06a4
RHUnk005e05e0 *g_unk0x006c06a4;

// GLOBAL: GAME 0x006c0682
bool g_unk0x006c0682;

// GLOBAL: GAME 0x006c0683
bool g_unk0x006c0683;

// STUB: GAME 0x005e0020
bool RHUnk005e05e0::FUN_005e0020(std::string &name, int, unsigned long viewport,
    unsigned short step)
{
    char suffix[16];
    SBDrawViewport view;
    m_154 = viewport;
    g_unk0x6c11d0->FUN_005e5a00(viewport, view, 0);
    g_unk0x6c11d0->FUN_005e5ea0(view);
    m_158 = operator new((view.UnkWidth() / step) * (view.m_height / step) * 2);
    RHBitmapInfoHeader &bitmap = m_bitmapInfo;
    m_15c = step;
    bitmap.biSize = sizeof(bitmap);
    const int width = view.UnkWidth() / step;
    m_bitmapInfo.biBitCount = 16;
    m_bitmapInfo.biClrUsed = 0;
    m_bitmapInfo.biClrImportant = 0;
    m_bitmapInfo.biCompression = 0;
    m_bitmapInfo.biPlanes = 1;
    m_bitmapInfo.biWidth = width;
    const int height = view.m_height / step;
    m_bitmapInfo.biHeight = height;
    m_bitmapInfo.biSizeImage = width * height * 2;
    m_bitmapInfo.biXPelsPerMeter = 0x48;
    m_bitmapInfo.biYPelsPerMeter = 0x48;
    memset(&m_streamInfo, 0, sizeof(m_streamInfo));

    // STRING: GAME 0x006b8f90
    if (FUN_005f6400(name + std::string(".avi")))
    {
        for (int index = 0; index < 999; ++index)
        {
            std::string numbered;
            // STRING: GAME 0x006b8f88
            sprintf(suffix, "_%03d", index);
            numbered = name + std::string(suffix);
            if (!FUN_005f6400(numbered + std::string(".avi")))
            {
                name = numbered;
                break;
            }
        }
    }
    name = name + std::string(".avi");

    AVIFileOpenA(&m_11c, name.c_str(), 0x1001, 0);
    m_streamInfo.fccType = 0x73646976;
    m_streamInfo.wPriority = 1;
    m_streamInfo.dwScale = 1;
    m_streamInfo.fccHandler = 0;
    m_streamInfo.dwRate = 0x19;
    m_streamInfo.dwSuggestedBufferSize = (view.UnkWidth() / step) * (view.m_height / step) * 2;
    if (AVIFileCreateStreamA(m_11c, &m_118, &m_streamInfo) != 0)
        return false;
    AVIMakeCompressedStream(&m_114, m_118, &m_120, 0);
    if (AVIStreamSetFormat(m_114, 0, &bitmap, sizeof(bitmap)) != 0)
        return false;
    return true;
}

// STUB: GAME 0x005e0630
bool RHUnk005e05e0::FUN_005e0630()
{
    SBDrawViewport view;
    g_unk0x6c11d0->FUN_005e5a00(m_154, view, 0);
    long pitch = view.UnkPitch() >> 1;
    unsigned short width = view.UnkWidth();
    unsigned short height = view.m_height;
    unsigned long offset = 0;
    unsigned short y;
    unsigned short *source;
    if (view.UnkDepth() == 16)
    {
        source = view.UnkData() + (height - 1) * pitch;
        for (y = 0; y < height;)
        {
            unsigned short x = 0;
            if (x < width)
            {
                do
                {
                    unsigned short pixel = source[x];
                    unsigned short rgb = ((pixel >> 1) & 0x7fc0) | (pixel & 0x1f);
                    ((unsigned short *)m_158)[offset + x / m_15c] = rgb;
                    x += m_15c;
                } while (x < width);
            }
            unsigned short step = m_15c;
            offset += width / step;
            source -= pitch * step;
            y += step;
        }
    }
    else
    {
        source = view.UnkData() + (height - 1) * pitch;
        for (y = 0; y < height;)
        {
            for (unsigned short x = 0; x < width; x += m_15c)
            {
                unsigned short pixel = source[x];
                ((unsigned short *)m_158)[offset + x / m_15c] = pixel;
            }
            unsigned short step = m_15c;
            offset += width / step;
            source -= pitch;
            y += step;
        }
    }
    g_unk0x6c11d0->FUN_005e5ea0(view);
    unsigned long frame = m_150++;
    AVIStreamWrite(m_114, frame, 1, m_158,
        (width / m_15c) * (height / m_15c) * 2, 0, 0, 0);
    return true;
}

// STUB: GAME 0x005e08a0
bool RHUnk005e05e0::FUN_005e08a0()
{
    SBDrawViewport view;
    g_unk0x6c11d0->FUN_005e5a00(m_154, view, 0);
    int pitch = view.UnkPitch() >> 1;
    const unsigned short width = view.UnkWidth();
    const unsigned short height = view.m_height;
    unsigned long offset = 0;
    unsigned short y;
    if (view.UnkDepth() == 16)
    {
        unsigned short *source = view.UnkData() + (height - 1) * pitch;
        for (y = 0; y < height; y += m_15c)
        {
            for (unsigned short x = 0; x < width; x += m_15c)
            {
                unsigned short pixel = source[x];
                unsigned short red = pixel >> 11;
                unsigned short green = (pixel >> 5) & 0x3e;
                unsigned short blue = pixel & 0x1f;
                pixel = source[x + 1];
                red += pixel >> 11;
                green += (pixel >> 5) & 0x3e;
                blue += pixel & 0x1f;
                int previous = x - pitch;
                pixel = source[previous];
                red += pixel >> 11;
                green += (pixel >> 5) & 0x3e;
                blue += pixel & 0x1f;
                pixel = source[previous + 1];
                red += pixel >> 11;
                green += (pixel >> 5) & 0x3e;
                blue += pixel & 0x1f;
                red >>= 2;
                green >>= 2;
                blue >>= 2;
                pixel = (((red << 6) | (green & 0x3e)) << 5) | (blue & 0x1f);
                ((unsigned short *)m_158)[offset + x / m_15c] =
                    (unsigned short)(((pixel >> 1) & 0x7fc0) | (pixel & 0x1f));
            }
            offset += width / m_15c;
            source -= pitch * m_15c;
        }
    }
    else
    {
        unsigned short *source = view.UnkData() + (height - 1) * pitch;
        for (y = 0; y < height; y += m_15c)
        {
            for (unsigned short x = 0; x < width; x += m_15c)
            {
                unsigned short pixel = source[x];
                ((unsigned short *)m_158)[offset + x / m_15c] = pixel;
            }
            offset += width / m_15c;
            source -= pitch;
        }
    }
    g_unk0x6c11d0->FUN_005e5ea0(view);
    unsigned long frame = m_150++;
    AVIStreamWrite(m_114, frame, 1, m_158,
        (width / m_15c) * (height / m_15c) * 2, 0, 0, 0);
    return true;
}

// FUNCTION: GAME 0x005e05e0
bool RHUnk005e05e0::FUN_005e05e0()
{
    if (m_158)
    {
        operator delete(m_158);
        m_158 = 0;
        AVIStreamRelease(m_118);
        AVIStreamRelease(m_114);
        AVIFileRelease(m_11c);
    }
    return true;
}
