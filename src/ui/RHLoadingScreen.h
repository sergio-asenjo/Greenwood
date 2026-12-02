#include <string>
#include "Decomp.h"
#include "RHMission.h"
#include "SBGeoVector2D.h"
#include "SBDrawManagerCore.h"
#include "SBDrawViewport.h"

#include "SBPictureSixteen.h"

// SIZE 0x14
class RHMissionProfile
{
public:
    undefined m_00[4]; // +0x00
    std::string m_name; // +0x04
};

#include "RHLoadingScreenCore.h"

extern SBDrawManager *g_unk0x6c11d0;

bool FUN_005f6400(const std::string &);
extern unsigned char *g_unk0x006c0bd4;
