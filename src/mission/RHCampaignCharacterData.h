#ifndef RHCAMPAIGNCHARACTERDATA_H
#define RHCAMPAIGNCHARACTERDATA_H

#include <string>
#include "Decomp.h"
#include "RHCivilianProfile.h"
#include "SBGeoBoundingBox2DCore.h"

struct RHCampaignCharacterData
{
    undefined4 m_00; // 0x00
    std::string m_04; // 0x04
    std::string m_14; // 0x14
    RHProfileString m_24; // 0x24
    undefined m_34; // 0x34
    undefined m_35; // 0x35
    undefined2 m_36; // 0x36
    undefined2 m_38; // 0x38
    undefined2 m_3a; // 0x3a
    undefined4 m_3c; // 0x3c
    undefined4 m_40; // 0x40
    undefined4 m_44; // 0x44
    int m_48[3]; // 0x48
    undefined4 m_54; // 0x54
    undefined2 m_58; // 0x58
    int m_5c[4]; // 0x5c
    undefined m_6c; // 0x6c
    SBGeoBoundingBox2D m_70; // 0x70
    SBGeoPoint2D m_84; // 0x84
    undefined2 m_8c[4]; // 0x8c
    undefined4 m_94; // 0x94
    undefined4 m_98; // 0x98
};

#endif
