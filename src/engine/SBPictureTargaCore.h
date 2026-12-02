#ifndef SBPICTURETARGACORE_H
#define SBPICTURETARGACORE_H

#include "SBPicture.h"
#include <string>

class SBFile;
struct SBPictureInfo;
struct SBPictureTGAHeader;

// VTABLE: GAME 0x0067a8fc
class SBPictureTarga : public SBPicture
{
public:
    SBPictureTarga();
    ~SBPictureTarga();
    const SBPictureInfo &GetInfoFromFile(const std::string &name);
    bool LoadFromFile(const std::string &name);
    bool LoadFromStream(SBFile &file);
    bool SaveToFile(const std::string &name);
    bool SaveToStream(SBFile &file);
    void SerializeHeader(SBFile &file, SBPictureTGAHeader &header);
    SBPictureInfo &Info() { return m_info; }
};

#endif
