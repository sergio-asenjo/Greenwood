#ifndef RH_UNK00408F50_H
#define RH_UNK00408F50_H

#include <string>

class RHUnk00408f50
{
public:
    RHUnk00408f50();
    ~RHUnk00408f50();
    void SetDefaultDirectories();
    unsigned short m_00;
    unsigned short m_02;
    unsigned short m_04;
    unsigned short m_captureInterval;
    unsigned short m_captureStep;
    unsigned short m_versionMode;
    std::string m_versionText;
    std::string m_1c;
    std::string m_2c;
    std::string m_3c;
    std::string m_4c;
    unsigned short m_difficultyOverride;
    char m_5e[2];
    std::string m_60;
    std::string m_70;
    std::string m_80;
    std::string m_90;
    std::string m_a0;
    std::string m_b0;
    std::string m_c0;
    std::string m_d0;
    std::string m_e0;
    std::string m_f0;
};

extern RHUnk00408f50 g_unk0x006c0580;
extern bool g_showEngineVersion;

#endif
