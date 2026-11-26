#ifndef RHCAMPAIGNPROFILES_H
#define RHCAMPAIGNPROFILES_H

#include "RHCampaignPointerArray.h"
#include "RHProfileManagerCore.h"
#include <string>
#include <string.h>

class RHCharacterProfile;

class RHCampaignCharacterName : public std::string
{
public:
    explicit RHCampaignCharacterName(const char *text)
    {
        std::string &(std::string::*assign)(const char *, unsigned) = &std::string::assign;
        (this->*assign)(text, strlen(text));
    }
};

#endif
