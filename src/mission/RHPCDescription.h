#ifndef RHPCDESCRIPTION_H
#define RHPCDESCRIPTION_H

class RHCharacterProfile;
class SBFile;

class RHPCDescription
{
public:
    RHPCDescription();
    RHPCDescription(void *profile, bool playable);
    ~RHPCDescription();
    void *FUN_00459dd0(unsigned flags);
    void FUN_00459fd0();
    bool FUN_0055bb30(SBFile &file);
    char m_0[0x3c];
    short m_3c;
    char m_3e[2];
    RHCharacterProfile *m_profile;
    bool m_44;
};

#endif
