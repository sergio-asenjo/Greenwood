#include "SBNullstr.h"
#include "RHSound.h"

namespace std
{
template <> void _Construct(pair<const unsigned long, string> *output, const pair<const unsigned long, string> &value)
{
    new ((void *)output) pair<const unsigned long, string>(value);
}
}

// FUNCTION: GAME 0x005af4c0
RHSoundFileTree::Value::Value(const unsigned long &key, const std::string &name)
    : m_key(key), m_value(name)
{
}

#include <windows.h>

// GLOBAL: GAME 0x006c0685
char g_unk0x006c0685 = 0;
// GLOBAL: GAME 0x006c1078
RHSoundQueue g_unk0x006c1078;

// SYNTHETIC: GAME 0x005a5eb0
// $E19

// SYNTHETIC: GAME 0x005a5ef0
// $E20

// GLOBAL: GAME 0x006c0610
std::string g_unk0x006c0610;



RHSoundSource *RHSoundSourceManager::FUN_005b4e00(unsigned short) { return 0; }

// FUNCTION: GAME 0x005a5f60
RHSoundPendingData::RHSoundPendingData(const RHSoundSettings &settings) : m_00(settings)
{
    m_18 = -2;
    m_1c = 0;
    m_20 = 0;
}

int RHSoundChannels::FUN_0045a490() { return Size(); }

// FUNCTION: GAME 0x005b2410
RHUnk005b2410::RHUnk005b2410(float first, float second, float third, float fourth) : m_00(first), m_04(second), m_08(third), m_0c(fourth) {}

// LIBRARY: GAME 0x00643030
extern "C" double _CIpow() { return 0; }

// GLOBAL: GAME 0x006c10b4
RHSoundFileTree::Node *g_unk0x006c10b4 = 0;
