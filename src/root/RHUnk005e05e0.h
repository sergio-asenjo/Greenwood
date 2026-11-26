#ifndef RHUNK005E05E0_H
#define RHUNK005E05E0_H

#include <string>

struct IAVIStream;
struct IAVIFile;

struct RHBitmapInfoHeader
{
    unsigned long biSize;
    long biWidth;
    long biHeight;
    unsigned short biPlanes;
    unsigned short biBitCount;
    unsigned long biCompression;
    unsigned long biSizeImage;
    long biXPelsPerMeter;
    long biYPelsPerMeter;
    unsigned long biClrUsed;
    unsigned long biClrImportant;
};

struct RHAviStreamInfo
{
    unsigned long fccType;
    unsigned long fccHandler;
    unsigned long dwFlags;
    unsigned long dwCaps;
    unsigned short wPriority;
    unsigned short wLanguage;
    unsigned long dwScale;
    unsigned long dwRate;
    unsigned long dwStart;
    unsigned long dwLength;
    unsigned long dwInitialFrames;
    unsigned long dwSuggestedBufferSize;
    unsigned long dwQuality;
    unsigned long dwSampleSize;
    long rcFrame[4];
    unsigned long dwEditCount;
    unsigned long dwFormatChangeCount;
    char szName[64];
};

struct RHAviCompressOptions
{
    unsigned long fccType;
    unsigned long fccHandler;
    unsigned long dwKeyFrameEvery;
    unsigned long dwQuality;
    unsigned long dwBytesPerSecond;
    unsigned long dwFlags;
    void *lpFormat;
    unsigned long cbFormat;
    void *lpParms;
    unsigned long cbParms;
    unsigned long dwInterleaveEvery;
};

class RHUnk005e05e0
{
public:
    virtual ~RHUnk005e05e0();
    bool FUN_005e0020(std::string &name, int flags, unsigned long viewport, unsigned short step);
    bool FUN_005e05e0();
    bool FUN_005e0630();
    bool FUN_005e08a0();
    char m_04[0x5c];
    RHBitmapInfoHeader m_bitmapInfo;
    RHAviStreamInfo m_streamInfo;
    IAVIStream *m_114;
    IAVIStream *m_118;
    IAVIFile *m_11c;
    RHAviCompressOptions m_120;
    char m_14c[4];
    unsigned long m_150;
    unsigned long m_154;
    void *m_158;
    unsigned short m_15c;
};

extern RHUnk005e05e0 *g_unk0x006c06a4;
extern bool g_unk0x006c0682;
extern bool g_unk0x006c0683;

#endif
