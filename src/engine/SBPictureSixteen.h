#ifndef SBPICTURESIXTEEN_H
#define SBPICTURESIXTEEN_H

#include "SBPicture.h"

struct SBPictureSixteenHeader
{
    unsigned short m_width;
    unsigned short m_height;
    unsigned long m_compression;
    unsigned long m_size;
};

// VTABLE: GAME 0x0067a880
class SBPictureSixteen : public SBPicture
{
public:
    SBPictureSixteen();
    ~SBPictureSixteen();
    const SBPictureInfo &GetInfoFromFile(const std::string &name);
    bool LoadFromFile(const std::string &name);
    bool LoadFromStream(SBFile &file);
    bool SaveToFile(const std::string &name);
    bool SaveToStream(SBFile &file);
    void SerializeHeader(SBFile &file, SBPictureSixteenHeader &header);

    unsigned long m_compression;
    unsigned long m_storedSize;
};

#endif
