#ifndef SBPICTURE_H
#define SBPICTURE_H

#include <string>
#ifndef SBGEO_VECTOR2D_VIEW
#include "SBGeoVector2D.h"
#endif

class SBFile;
struct SBPictureInfo
{
    unsigned short m_width;
    unsigned short m_height;
    unsigned short m_depth;
    unsigned int m_size;
};
class SBDrawManager;
class SBPictureUnkDrawManager;
class SBGeoVector2D;
class SBGeoPoint2D;

// VTABLE: GAME 0x0067a8bc
class SBPicture
{
public:
    SBPicture();
    virtual ~SBPicture();
    virtual void FUN_00611c50();
    virtual const SBPictureInfo &GetInfoFromFile(const std::string &name);
    virtual bool LoadFromFile(const std::string &name);
    virtual bool LoadFromStream(SBFile &file);
    virtual bool FUN_00611c80(SBPictureUnkDrawManager *, unsigned long);
    virtual bool SaveToFile(const std::string &name);
    virtual bool SaveToStream(SBFile &file);
    virtual bool Unk00613530(SBDrawManager *, unsigned long);
    virtual void *FUN_006114e0();
    virtual unsigned int FUN_006114f0();
    // FUNCTION: GAME 0x00611500
    virtual unsigned short GetWidth() const { return m_20; }
    // FUNCTION: GAME 0x00611510
    virtual unsigned short GetHeight() const { return m_22; }
    virtual unsigned short FUN_00611520();
    virtual int FUN_00611530();
    int m_04;
    SBPictureInfo m_info;
    unsigned char *m_14;
    void *m_18;
    unsigned int m_1c;
    unsigned short m_20;
    unsigned short m_22;
    unsigned short m_24;
    char m_26[2];
    SBGeoVector2D m_28;

    bool Unk00611e10(unsigned long format, unsigned long mode);
    bool Clone(const SBPicture &source);
    bool FUN_00611ea0(int);
    bool FUN_00611f70(int);
    bool FUN_00612040(int);
    bool FUN_00612150(int);
    bool FUN_00612260(int);
    bool FUN_006122b0(int);
    bool FUN_00612300(const SBGeoVector2D &, int);
    bool FUN_00612350(const SBGeoVector2D &);
    unsigned short FUN_006124f0(unsigned short *, unsigned short, unsigned short, unsigned short);
    unsigned short FUN_006125c0(unsigned short *, unsigned short, unsigned short, unsigned short);
    bool FUN_00612690(const SBGeoVector2D &);
    bool FUN_006128b0(const SBGeoVector2D &);
    SBPicture *Unk00612ad0(const SBGeoPoint2D &, const SBGeoVector2D &);
    bool FUN_00612d80(unsigned short, unsigned short);
    bool FUN_00612e30(unsigned short, unsigned short);
    bool FUN_006131a0(unsigned short, unsigned short);
};

#endif
