#include "SBNullstr.h"
#include "SBNarrowStringLiteral.h"
#include "RHUnk00408f50.h"
#include "RHSound.h"
#include "RHSoundSourceCore.h"
#include "RHElementActor.h"
#include "RHTreeDec.h"
#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <stddef.h>

extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime();

DECOMP_SIZE_ASSERT(RHSound, 0x294)
DECOMP_SIZE_ASSERT(RHUnk005a7220, 0x50)
DECOMP_SIZE_ASSERT(RHUnk005a9260, 0x0c)
DECOMP_SIZE_ASSERT(RHUnk005ad570Profiles, 0x6c)
DECOMP_SIZE_ASSERT(RHSoundFileTree, 0x10)
DECOMP_SIZE_ASSERT(RHSoundFileTree::Value, 0x14)
DECOMP_STATIC_ASSERT(offsetof(RHSoundFileTree::Value, m_value) == 4)
DECOMP_STATIC_ASSERT(offsetof(RHSoundFileTree::Node, m_key) == 0xc)
DECOMP_STATIC_ASSERT(offsetof(RHSoundFileTree::Node, m_value) == 0x10)
DECOMP_SIZE_ASSERT(RHSoundQueue, 0x0c)
DECOMP_SIZE_ASSERT(RHSoundSourceArray, 0x20)
DECOMP_SIZE_ASSERT(RHSoundSourceManager, 0x24)
DECOMP_SIZE_ASSERT(RHSoundChannelSettings, 0x20)
DECOMP_SIZE_ASSERT(RHSoundGeometryView, 0xc8)
DECOMP_SIZE_ASSERT(RHSoundChannel, 0x10)
DECOMP_SIZE_ASSERT(RHSoundChannels, 0x2c)
DECOMP_SIZE_ASSERT(RHSoundSettings, 0x18)
DECOMP_STATIC_ASSERT(offsetof(RHSoundSettings, m_remark) == 0xc)
DECOMP_STATIC_ASSERT(offsetof(RHSoundSettings, m_actor) == 0x14)
DECOMP_SIZE_ASSERT(RHSoundPendingData, 0x24)
DECOMP_SIZE_ASSERT(RHSoundPendingNode, 0x2c)
DECOMP_SIZE_ASSERT(RHSoundQueueNode, 0x40)
DECOMP_STATIC_ASSERT(offsetof(RHSoundQueueNode, m_08) == 0x08)
DECOMP_STATIC_ASSERT(offsetof(RHUnk005aa9f0, m_18) == 0x18)
DECOMP_SIZE_ASSERT(RHUnk005aada0, 0x10)
DECOMP_SIZE_ASSERT(RHUnk005b35e0Array<SBGeoPoint2D>, 0x24)
DECOMP_SIZE_ASSERT(RHUnk005b35e0Array<float>, 0x20)
DECOMP_STATIC_ASSERT(offsetof(RHSound, m_138) == 0x138)
DECOMP_STATIC_ASSERT(offsetof(RHSound, m_200) == 0x200)
DECOMP_STATIC_ASSERT(offsetof(RHSound, m_208) == 0x208)
DECOMP_STATIC_ASSERT(offsetof(RHSound, m_21c) == 0x21c)
DECOMP_STATIC_ASSERT(offsetof(RHSound, m_248) == 0x248)
DECOMP_STATIC_ASSERT(offsetof(RHSound, m_24c) == 0x24c)
DECOMP_STATIC_ASSERT(offsetof(RHSound, m_284) == 0x284)
DECOMP_STATIC_ASSERT(offsetof(RHSoundGeometry, m_24) == 0x24)
DECOMP_STATIC_ASSERT(offsetof(RHSoundGeometry, m_48) == 0x48)
DECOMP_STATIC_ASSERT(offsetof(RHSoundGeometry, m_68) == 0x68)
DECOMP_STATIC_ASSERT(offsetof(RHSoundGeometry, m_88) == 0x88)
DECOMP_STATIC_ASSERT(offsetof(RHSoundGeometry, m_ac) == 0xac)

extern double g_unk0x00677d90;

// GLOBAL: GAME 0x00677670
double g_unk0x00677670 = 2.0;






class RHProfileManager;
RHProfileManager *RHUnk00436500GetProfileManager();

#ifndef SBGEO_POINT2D_VIEW
#define SBGEO_POINT2D_VIEW
class SBGeoVector2D;
class SBGeoPoint2D
{
public:
    SBGeoPoint2D();
    SBGeoPoint2D(const SBGeoPoint2D &);
    ~SBGeoPoint2D();
    SBGeoVector2D Unk005fc110(const SBGeoPoint2D &) const;
    bool FUN_005fc0e0(const SBGeoPoint2D &) const;
    SBGeoPoint2D &operator=(const SBGeoPoint2D &);
    float m_x;
    float m_y;
};
#endif

#include "SBGeoVector2D.h"
#include "RHSoundGeometry.h"

inline void RHUnk005aada0::Destroy(SBGeoPoint2D *first, SBGeoPoint2D *last)
{
    for (; first != last; ++first)
        first->~SBGeoPoint2D();
}

inline SBGeoPoint2D *RHUnk005aada0::Remove(SBGeoPoint2D *first, SBGeoPoint2D *last)
{
    SBGeoPoint2D *next = std::copy(last, End(), first);
    Destroy(next, End());
    m_last = next;
    return first;
}

inline RHUnk005aada0::~RHUnk005aada0()
{
    Destroy(Begin(), End());
    operator delete(m_first);
    m_first = 0;
    m_last = 0;
    m_end = 0;
}

class RHUnk005aa860 : public RHUnk005aada0
{
public:
    ~RHUnk005aa860();
    unsigned char m_10[0xc];
    SBGeoPoint2D m_1c;
};

DECOMP_SIZE_ASSERT(RHUnk005aa860, 0x24)

DECOMP_SIZE_ASSERT(RHUnk005b2410, 0x10)
DECOMP_SIZE_ASSERT(SBGeoPoint2D, 0x08)



void RHSerializeName(SBFile &, const char *);
int FUN_005f54d0();
RHSoundChannel *FUN_005aad30(const RHSoundChannel *, const RHSoundChannel *, RHSoundChannel *);

// GLOBAL: GAME 0x006b79ac
static const char *g_unk0x006b79ac[8] = {
    "Jingle_01.wav", "Jingle_02.wav", "Jingle_03.wav", "Jingle_04.wav",
    "Jingle_05.wav", "Jingle_06.wav", "Jingle_07.wav", "Jingle_08.wav"
};

static inline const char *SoundStringData(const std::string &name)
{
    const char *chars = reinterpret_cast<const SBString *>(&name)->m_chars;
    return chars ? chars : "";
}

static inline RHSoundPendingNode *RHSoundAllocatePendingHead()
{
    RHSoundPendingNode *head = (RHSoundPendingNode *)operator new(sizeof(RHSoundPendingNode));
    head->m_00 = head;
    head->m_04 = head;
    return head;
}

// FUNCTION: GAME 0x005a5f90
RHSound::RHSound(void *owner)
    : m_200(new RHSoundSourceManager(&m_000)), m_204(owner), m_208(-1),
      m_20a(0), m_20b(0), m_20c(RHsoundPause), m_210(false), m_211(0), m_212(0),
      m_213(false), m_214(0), m_218(0), m_248(std::allocator<RHSoundPendingData>()),
      m_24c(RHSoundAllocatePendingHead()), m_250(0), m_254(0), m_258(0), m_25c(0),
      m_260(0), m_264(-1), m_268(0), m_26c(-1), m_270(0), m_274(-1),
      m_278(1), m_279(false), m_280(0), m_284(0)
{
    g_unk0x006c1070 = this;
}

// STUB: GAME 0x005a6100
RHSoundGeometry::~RHSoundGeometry()
{
}

// STUB: GAME 0x005a62b0
RHSound::~RHSound()
{
    if (m_20a)
    {
        short count = (short)m_200->m_sources.GetSize();
        for (short index = count - 1; index >= 0; --index)
        {
            RHSoundSource *source = m_200->GetSoundSource(index);
            m_200->FUN_005b4f00(source);
        }
        FUN_005a90d0(m_260, m_264);
        bool playing;
        do
        {
            playing = false;
            for (unsigned int channel = 0; channel < m_218; ++channel)
            {
                if (FSOUND_IsPlaying(channel))
                {
                    playing = true;
                    break;
                }
            }
            Sleep(1);
        }
        while (playing);
        m_000.FUN_005ae1c0(true);
        FSOUND_Close();
        m_20a = 0;
    }
    FUN_005f54d0();
    delete m_200;
    RHSoundPendingNode *head = m_24c;
    RHSoundPendingNode *node = head->m_00;
    while (node != head)
    {
        RHSoundPendingNode *next = node->m_00;
        ((RHSoundQueue *)&m_248)->FUN_005aa1c0(RHSoundQueueIterator((RHSoundQueueNode *)node));
        node = next;
    }
    operator delete(head);
    m_24c = 0;
    m_250 = 0;
}

// TEMPLATE: GAME 0x00402260 FOLDED
// ?_Eos@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@AAEXI@Z

// TEMPLATE: GAME 0x00402260 FOLDED
// ?FUN_00402260@RHProfileText@@QAEXI@Z
void RHProfileText::FUN_00402260(unsigned int size)
{
    m_size = size;
    m_chars[size] = 0;
}

// LIBRARY: GAME 0x0040bb20
// ?append@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEAAV12@ABV12@II@Z

// TEMPLATE: GAME 0x0052c5a0 FOLDED
// ??1RHMalignityOwnedPoint@@QAE@XZ

// TEMPLATE: GAME 0x0052c5a0 FOLDED
// ??1Occupant@RHSectorProduction@@QAE@XZ

// TEMPLATE: GAME 0x0052c5a0 FOLDED
// ?FUN_0052c5a0@RHSoundPendingData@@QAEXXZ
void RHSoundPendingData::FUN_0052c5a0()
{
    ((SBGeoPoint2D *)((char *)this + 4))->~SBGeoPoint2D();
}

#include "RHSoundSettingsLifetime.h"

inline RHSoundPendingData::~RHSoundPendingData()
{
}

#include <list>

namespace std
{
template <> void _Construct(RHSoundPendingData *, const RHSoundPendingData &);
}

namespace std
{
template <> void _Construct(RHUnk005aa9f0 *, const RHUnk005aa9f0 &);
}

// FUNCTION: GAME 0x005a6520
bool RHSound::FUN_005a6520(unsigned long &driver)
{
    std::string devices;
    std::string name;
    HKEY key;
    if (RegOpenKeyExA(HKEY_LOCAL_MACHINE,
        // STRING: GAME 0x006a6db4
        "Software\\Spellbound Software\\Robin Hood 1.0", 0, KEY_READ, &key) != ERROR_SUCCESS)
    {
        return false;
    }
    LONG (WINAPI *queryValue)(HKEY, LPCSTR, LPDWORD, LPDWORD, LPBYTE, LPDWORD) = RegQueryValueExA;
    unsigned long type;
    unsigned long hash;
    unsigned long size = 4;
    if (queryValue(key,
        // STRING: GAME 0x006b7b28
        "SoundConfig", 0, &type, (unsigned char *)&hash, &size) != ERROR_SUCCESS || type != REG_DWORD || size != 4)
    {
        RegCloseKey(key);
        return false;
    }
    if (queryValue(key,
        // STRING: GAME 0x006b7b1c
        "SoundDevice", 0, &type, (unsigned char *)&driver, &size) != ERROR_SUCCESS || type != REG_DWORD || size != 4)
    {
        RegCloseKey(key);
        return false;
    }
    RegCloseKey(key);
    unsigned int count = FSOUND_GetNumDrivers();
    for (unsigned int index = 0; index < count; ++index)
    {
        const char *device = FSOUND_GetDriverName(index);
        name.assign(device, strlen(device));
        if (name.size() == 0)
            SBAssert(1, "P:\\Robin Hood\\RHsound.cpp", 251,
                // STRING: GAME 0x006b7afc
                "Unable to get sound device name");
        devices.append(name);
    }
    return crc32(0, (const Bytef *)SoundStringData(devices), devices.size()) == hash;
}

// FUNCTION: GAME 0x005a67b0
void RHSound::FUN_005a67b0(unsigned long &driver)
{
    std::string devices;
    std::string name;
    unsigned int count = FSOUND_GetNumDrivers();
    driver = 0;
    for (unsigned int index = 0; index < count; ++index)
    {
        name = FSOUND_GetDriverName(index);
        if (name.size() == 0)
            SBAssert(1, "P:\\Robin Hood\\RHsound.cpp", 284, "Unable to get sound device name");
        unsigned int caps;
        if (!FSOUND_GetDriverCaps(index, &caps))
            SBAssert(1, "P:\\Robin Hood\\RHsound.cpp", 289,
                // STRING: GAME 0x006b7bdc
                "Unable to get caps for sound device \"%s\"", SoundStringData(name));
        if ((caps & 1) && index == 0)
            driver = index;
        devices.append(name);
    }
    unsigned long hash = crc32(0, (const Bytef *)SoundStringData(devices), devices.size());
    HKEY key;
    unsigned long disposition;
    if (RegCreateKeyExA(HKEY_LOCAL_MACHINE, "Software\\Spellbound Software\\Robin Hood 1.0", 0,
        // STRING: GAME 0x006b7bcc
        "Chuppa Chups", 0, KEY_WRITE, 0, &key, &disposition) != ERROR_SUCCESS)
        SBAssert(0, "P:\\Robin Hood\\RHsound.cpp", 306,
            // STRING: GAME 0x006b7ba4
            "Failed to create key in the registry");
    LONG (WINAPI *setValue)(HKEY, LPCSTR, DWORD, DWORD, const BYTE *, DWORD) = RegSetValueExA;
    LONG (__stdcall *closeKey)(HKEY);
    if (setValue(key, "SoundConfig", 0, REG_DWORD, (const unsigned char *)&hash, 4) != ERROR_SUCCESS)
    {
        closeKey = RegCloseKey;
        closeKey(key);
        SBAssert(0, "P:\\Robin Hood\\RHsound.cpp", 313,
            // STRING: GAME 0x006b7b6c
            "Failed to set value for sound config in the registry");
    }
    else
        closeKey = RegCloseKey;
    if (setValue(key, "SoundDevice", 0, REG_DWORD, (const unsigned char *)&driver, 4) != ERROR_SUCCESS)
    {
        closeKey(key);
        SBAssert(0, "P:\\Robin Hood\\RHsound.cpp", 321,
            // STRING: GAME 0x006b7b34
            "Failed to set value for sound device ID in the registry");
    }
    closeKey(key);
}

static inline void AssignSoundString(std::string &destination, const char *source)
{
    destination.assign(source, strlen(source));
}

namespace std {
template<> inline string &string::assign(const char *source)
{
    size_type length = traits_type::length(source);
    if (length > max_size())
        _Xlen();
    void (string::*tidy)(bool) = &string::_Tidy;
    if (_Ptr && _Refcnt(_Ptr) != 0 && _Refcnt(_Ptr) != _FROZEN)
    {
        if (length == 0)
        {
            --_Refcnt(_Ptr);
            (this->*tidy)(false);
            return *this;
        }
        _Copy(length);
    }
    else
    {
        if (length == 0)
        {
            (this->*tidy)(true);
            return *this;
        }
        if (_Res > _MIN_SIZE || _Res < length)
        {
            (this->*tidy)(true);
            _Copy(length);
        }
    }
    traits_type::copy(_Ptr, source, length);
    _Eos(length);
    return *this;
}

template<> inline string::basic_string(const char *source, const allocator_type &alloc)
    : allocator(alloc)
{
    _Tidy();
    AssignSoundString(*this, source);
}
}

static __forceinline bool SoundInitializationFailed(std::string &error, const char *message)
{
    error = message;
    return false;
}

// FUNCTION: GAME 0x005a6a50
bool RHSound::InitializeSound(unsigned short driver, bool spatial, std::string &error)
{
    if (!g_unk0x006c0685)
    {
        m_20a = 0;
        m_208 = driver;
        return true;
    }
    if (!FSOUND_SetHWND(m_204))
    {
        return SoundInitializationFailed(error,
            // STRING: GAME 0x006b7d4c
            "Unable to set window handle !");
    }
    if (!FSOUND_SetDriver(driver))
    {
        return SoundInitializationFailed(error,
            // STRING: GAME 0x006b7d30
            "Unable to select driver !");
    }
    if (!FSOUND_SetMixer(m_214 ? 4 : 0))
    {
        return SoundInitializationFailed(error,
            // STRING: GAME 0x006b7d18
            "Unable to set mixer !");
    }
    m_210 = m_211 && spatial;
    if (m_210)
    {
        if (!FSOUND_SetMinHardwareChannels(8))
        {
            return SoundInitializationFailed(error,
                // STRING: GAME 0x006b7ce0
                "Unable to set minimal number of 3D hardware channels !");
        }
        if (!FSOUND_SetMaxHardwareChannels(32))
        {
            return SoundInitializationFailed(error,
                // STRING: GAME 0x006b7ca8
                "Unable to set maximal number of 3D hardware channels !");
        }
    }
    if (!FSOUND_SetOutput(2))
    {
        return SoundInitializationFailed(error,
            // STRING: GAME 0x006b7c84
            "Unable to set DirectSound output !");
    }
    m_000.m_134 = m_210;
    m_208 = driver;
    if (!FSOUND_SetBufferSize(100))
    {
        return SoundInitializationFailed(error,
            // STRING: GAME 0x006b7c60
            "Unable to set mixing buffer size !");
    }
    m_20a = FSOUND_Init(44100, m_214 ? 32 : 16, 8) != 0;
    if (!m_20a)
    {
        return SoundInitializationFailed(error,
            // STRING: GAME 0x006b7c44
            "Unable to initialize FMod !");
    }
    if (m_210)
    {
        FSOUND_3D_Listener_SetDistanceFactor(1.0f);
        FSOUND_3D_Listener_SetRolloffFactor(1.0f);
    }
    m_218 = FSOUND_GetMaxChannels();
    unsigned int hardware = FSOUND_GetNumHardwareChannels();
    if (!m_210 || hardware < 8)
        m_218 -= hardware;
    RHSoundChannels &channels = m_21c;
    unsigned int available;
    RHSoundChannel *first = channels.Begin();
    if (first == 0)
        available = 0;
    else
        available = channels.End() - first;
    if (available < m_218)
    {
        RHSoundChannel value;
        channels.FUN_005aaa50(m_218, value);
        channels.m_14 = true;
    }
    for (unsigned int index = 0; index < m_218; ++index)
    {
        (index + m_21c.Begin())->m_00 = 0;
        (index + m_21c.Begin())->m_08 = 0;
        (index + m_21c.Begin())->m_0c = 0;
        (index + m_21c.Begin())->m_0c = 0;
        (index + m_21c.Begin())->m_04 = 0;
    }
    if (spatial && !m_211)
    {
        // STRING: GAME 0x006b7c08
        const char *message = "Want to use 3D sound on a device that doesn't support it !";
        SBAssert(0, "P:\\Robin Hood\\RHsound.cpp", 457, message);
        error.assign(message);
    }
    else
        m_20b = 0;
    return true;
}

// FUNCTION: GAME 0x005a6fb0
void RHSound::FUN_005a6fb0(int channel, int type, RHSoundCacheEntry *entry, void *value, void *value2, void *value3)
{
    if (channel != -1)
    {
        RHSoundCacheEntry *previous = m_21c[channel].m_08;
        if (previous)
            --*(unsigned short *)((char *)previous + 0x1e);
        m_21c[channel].m_00 = 0;
        m_21c[channel].m_08 = 0;
        m_21c[channel].m_0c = 0;
        m_21c[channel].m_0c = 0;
        m_21c[channel].m_04 = 0;
        switch (type)
        {
        case 1:
            if (value)
                m_21c[channel].m_0c = value;
            break;
        case 5:
            m_21c[channel].m_04 = value3;
            m_21c[channel].m_0c = value2;
            break;
        }
        m_21c[channel].m_00 = type;
        if (entry)
        {
            m_21c[channel].m_08 = entry;
            ++*(unsigned short *)((char *)m_21c[channel].m_08 + 0x1e);
        }
    }
}

// FUNCTION: GAME 0x005a6f90
void *RHSound::FUN_005a6f90()
{
    if (m_20a)
        return FSOUND_GetOutputHandle();
    return 0;
}

// FUNCTION: GAME 0x005a7080
RHSoundCacheEntry *RHSound::FUN_005a7080(const RHSoundSettings &sound, bool load)
{
    RHSoundCacheEntry *entry;
    switch (sound.m_00)
    {
    case 1:
        {
            RHUnk005a7220 *source = (RHUnk005a7220 *)sound.m_14;
            int type = source->m_08;
            unsigned long id = source->m_0c;
            entry = m_000.FUN_005ae670(load, id, type == 1);
        }
        break;
    case 2:
    case 4:
        entry = m_000.GetFXSample(load, (unsigned long)sound.m_0c, (unsigned char)sound.m_10[0]);
        break;
    case 3:
        entry = m_000.FUN_005ae640(load, (unsigned long)sound.m_0c);
        break;
    case 5:
        entry = m_000.GetExclamationSample(load, (unsigned long)sound.m_0c, *(unsigned long *)sound.m_10);
        break;
    }
    if (!entry || (load && !entry->m_sample))
        return 0;
    return entry;
}

// FUNCTION: GAME 0x005a7110
void RHSound::FUN_005a7110(RHSoundSource *source)
{
    RHSoundSettings settings;
    settings.m_00 = 1;
    settings.m_14 = source;
    RHSoundPendingData sound(settings);
    RHSoundPendingNode *head = m_24c;
    RHSoundPendingNode *previous = head->m_04;
    RHSoundPendingNode *node = (RHSoundPendingNode *)operator new(sizeof(RHSoundPendingNode));
    RHSoundPendingNode *nextLink = head;
    if (!head)
        nextLink = node;
    node->m_00 = nextLink;
    RHSoundPendingNode *previousLink = previous;
    if (!previous)
        previousLink = node;
    node->m_04 = previousLink;
    head->m_04 = node;
    RHSoundPendingNode *linkedPrevious = node->m_04;
    linkedPrevious->m_00 = node;
    std::_Construct(&node->m_08, sound);
    ++m_250;
}

// FUNCTION: GAME 0x005a71f0
bool RHSound::FUN_005a71f0(RHSoundSource *source)
{
    RHSoundPendingNode *node = m_24c->m_00;
    for (; node != m_24c; node = node->m_00)
        if (node->m_08.m_00.m_00 == 1 && node->m_08.m_00.m_14 == source)
            break;
    return node != m_24c;
}

// FUNCTION: GAME 0x005a7220
void RHSound::FUN_005a7220(void *value)
{
    RHUnk005a7220 *source = (RHUnk005a7220 *)value;
    switch (source->m_08)
    {
    case 0:
        source->m_4c = false;
        break;
    case 2:
        {
            float scale = source->m_48;
            int minimum = source->m_44;
            source->m_4a = (unsigned short)(((rand() * scale) * 0.00003051850944757461548f) * (source->m_46 - minimum)
                / scale + minimum);
        }
        break;
    case 3:
        source->m_4c = false;
        m_200->FUN_005b4f00((RHSoundSource *)source);
        break;
    }
}

// FUNCTION: GAME 0x005a72c0
int RHSound::FUN_005a72c0(const RHSoundSettings &sound, RHSoundChannelSettings &settings, unsigned int position)
{
    RHSoundCacheEntry *entry = FUN_005a7080(sound, true);
    if (!entry)
        return -1;
    if (m_210)
        m_138.FUN_005b3420(settings);
    else
        m_138.FUN_005b33b0(settings);
    int result = FSOUND_PlaySoundEx(-1, entry->m_sample, 0, true);
    if (result != -1)
    {
        int channel = result & 0xfff;
        FUN_005a7410(channel, settings);
        if (!FSOUND_SetCurrentPosition(channel, position))
            SBAssert(1, "P:\\Robin Hood\\RHsound.cpp", 756,
                // STRING: GAME 0x006b7d6c
                "Failed to set sample length !");
        FSOUND_SetPaused(result, false);
        switch (sound.m_00)
        {
        case 1:
            FUN_005a6fb0(channel, 1, entry, sound.m_14, 0, 0);
            break;
        case 2:
        case 4:
            FUN_005a6fb0(channel, sound.m_00, entry, 0, 0, sound.m_0c);
            break;
        case 3:
            FUN_005a6fb0(channel, 3, entry, 0, 0, sound.m_0c);
            break;
        case 5:
            FUN_005a6fb0(channel, 5, entry, 0, sound.m_14, sound.m_0c);
            break;
        }
        return channel;
    }
    return -1;
}

// FUNCTION: GAME 0x005a7410
void RHSound::FUN_005a7410(int channel, RHSoundChannelSettings &settings)
{
    if (m_210)
    {
        m_138.FUN_005b3420(settings);
        if (!FSOUND_3D_SetAttributes(channel, settings.m_14, 0))
            SBAssert(1,
                // STRING: GAME 0x006b78c8
                "P:\\Robin Hood\\RHsound.cpp", 808,
                // STRING: GAME 0x006b7dd8
                "Unable to set 3D position.\n");
    }
    else
    {
        m_138.FUN_005b33b0(settings);
        if (!FSOUND_SetPan(channel, settings.m_10))
            SBAssert(1, "P:\\Robin Hood\\RHsound.cpp", 817,
                // STRING: GAME 0x006b7dc0
                "Unable to set panning.\n");
    }
    if (!FSOUND_SetVolume(channel, settings.m_0e))
        SBAssert(1, "P:\\Robin Hood\\RHsound.cpp", 824,
            // STRING: GAME 0x006b7da8
            "Unable to set volume.\n");
    if (!FSOUND_SetPriority(channel, settings.m_0c))
        SBAssert(1, "P:\\Robin Hood\\RHsound.cpp", 829,
            // STRING: GAME 0x006b7d8c
            "Unable to set priority.\n");
}

// FUNCTION: GAME 0x005a74e0
void RHSound::FUN_005a74e0(unsigned long position)
{
    std::string name;
    switch (m_280)
    {
    case 0:
        {
            std::string *music = m_000.GetQuietMusic(m_284);
            name = *music;
        }
        break;
    case 1:
        {
            std::string *music = m_000.GetAlertMusic(m_284);
            name = *music;
        }
        break;
    case 2:
        {
            std::string *music = m_000.GetFightMusic(m_284);
            name = *music;
        }
        break;
    }
    if (m_254)
    {
        int channel = m_25c;
        FUN_005a90d0(m_254, channel);
    }
    if (name.compare("") != 0)
        m_258 = OpenStream(name, m_254, false, position);
    else
    {
        m_254 = 0;
        m_258 = 1;
    }
}

// Parked: integer volume loads and final stores reorder; effective-only match.
// STUB: GAME 0x005a7660
void RHSound::FUN_005a7660(bool dialogue)
{
    RHUnk005a9260 settings;
    settings = *(RHUnk005a9260 *)(((RHUnk0055dbb0 *)g_unk0x006c0e48)->FUN_0055dbb0() + 0x44);
    float first = (unsigned short)settings.m_6 * 0.1111111119389534f;
    float second = (unsigned short)settings.m_4 * 0.1111111119389534f;
    float third = (unsigned short)settings.m_2 * 0.1111111119389534f;
    float fourth = (unsigned short)settings.m_0 * 0.1111111119389534f;
    if (dialogue)
    {
        float firstVolume = first;
        first = firstVolume * 0.3f;
        float secondVolume = second;
        second = secondVolume * 0.3f;
        float fourthVolume = fourth;
        fourth = fourthVolume * 0.3f;
    }
    m_138.m_10 = second;
    m_138.m_14 = fourth;
    m_138.m_c = first;
    m_138.m_1c = third;
    m_27c = 1;
    m_27d = 1;
}

extern unsigned short g_unk0x006c07e4;
extern unsigned short g_unk0x006c07e6;

// FUNCTION: GAME 0x005a7750
bool FUN_005a7750()
{
    int state = g_unk0x006c07e6 ? 2 : (g_unk0x006c07e4 ? 1 : 0);
    switch (state)
    {
    case 0:
        ((RHScriptSoundStateCalls *)g_unk0x006c1070)->FUN_005a7ef0(0);
        break;
    case 1:
        ((RHScriptSoundStateCalls *)g_unk0x006c1070)->FUN_005a7ef0(1);
        break;
    case 2:
        ((RHScriptSoundStateCalls *)g_unk0x006c1070)->FUN_005a7ef0(2);
        break;
    }
    ((RHSound *)g_unk0x006c1070)->m_27a = 1;
    return false;
}

// FUNCTION: GAME 0x005a77d0
bool FUN_005a77d0()
{
    ((RHSound *)g_unk0x006c1070)->m_27e = 1;
    return false;
}

// FUNCTION: GAME 0x005a77e0
bool FUN_005a77e0()
{
    (*static_cast<RHSound *volatile *>(&g_unk0x006c1070))->m_278 = 1;
    ((RHSound *)g_unk0x006c1070)->m_27f = 1;
    return false;
}

// FUNCTION: GAME 0x005a7800
bool RHSound::InitializeSoundEngine(std::string &error)
{
    if (g_unk0x006c0685)
    {
        if (FSOUND_GetVersion() != 3.6f)
            SBAssert(1, "P:\\Robin Hood\\RHsound.cpp", 1027,
                // STRING: GAME 0x006b7e14
                "Invalid DLL version ! Need FMOD %.02f\n", 3.6f);
        FSOUND_SetOutput(2);
        unsigned long driver;
        if (!FUN_005a6520(driver))
            FUN_005a67b0(driver);
        unsigned int caps;
        if (!FSOUND_GetDriverCaps(driver, &caps))
            SBAssert(1, "P:\\Robin Hood\\RHsound.cpp", 1040,
                // STRING: GAME 0x006b7df4
                "Failed get sound device caps");
        m_211 = caps & 1;
        m_212 = (caps & 2) || (caps & 16);
        unsigned long value;
        if (!FUN_005a9260((unsigned short)driver, true, value, error))
            return false;
        m_000.InitializeMenuCache();
        m_000.InitializeFXCache();
        FUN_005ad570(RHUnk00436500GetProfileManager());
    }
    return true;
}

// FUNCTION: GAME 0x005a7900
void RHSound::Activate(const RHMissionProfile *profile, bool flag)
{
    if (m_20a)
    {
        if (profile)
            m_000.InitializeMusic(profile);
        m_213 = flag;
        if (!m_000.m_135)
            SBAssert(1, "P:\\Robin Hood\\RHsound.cpp", 1131,
                // STRING: GAME 0x006b7e6c
                "FATAL: RHSound: Some samples are missing !");
        unsigned short count = m_200->m_sources.GetSize();
        for (unsigned short index = 0; index < count; ++index)
        {
            RHSoundSource *source = m_200->GetSoundSource(index);
            if (source && *((char *)source + 0x4c))
                FUN_005a7110(source);
        }
        m_288 = 0;
        m_28c = 0;
        m_290 = 0;
        m_27a = 1;
        m_27e = 0;
        m_27f = 0;
        m_20b = 1;
        if (g_unk0x006c1080)
            SBAssert(0, "P:\\Robin Hood\\RHsound.cpp", 1164,
                // STRING: GAME 0x006b7e3c
                "Fx to play list not empty at sound activation !");
    }
}

// FUNCTION: GAME 0x005a79f0
void RHSound::FUN_005a79f0(bool clear)
{
    if (m_254)
    {
        int channel = m_25c;
        FUN_005a90d0(m_254, channel);
    }
    if (m_270)
        FUN_005a90d0(m_270, m_274);
    if (m_268)
        FUN_005a90d0(m_268, m_26c);
    for (unsigned int channel = 0; channel < m_218; ++channel)
        if (channel != m_264 && m_21c[channel].m_00 != 4)
            FUN_005a8420(channel);
    if (clear)
    {
        m_200->RHUnk005b4ae0();
        m_000.FUN_005ae1c0(false);
    }
    else
    {
        FUN_005a8780();
        m_000.FUN_005aeda0();
    }
    RHSoundPendingNode *head = m_24c;
    RHSoundPendingNode *node = head->m_00;
    while (node != head)
    {
        RHSoundPendingNode *removed = node;
        node = node->m_00;
        removed->m_04->m_00 = removed->m_00;
        removed->m_00->m_04 = removed->m_04;
        removed->m_08.FUN_0052c5a0();
        operator delete(removed);
        --m_250;
    }
    for (unsigned int index = 0; index < m_218; ++index)
        m_21c[index].m_00 = 0;
    m_20b = 0;
}

// FUNCTION: GAME 0x005a7b40
void RHSound::SetMode(RHsoundMode mode)
{
    if (!m_20a)
        return;
    if (mode == m_20c)
        return;
    switch (mode)
    {
    case RHsoundPause:
        FSOUND_SetPaused(-1000, true);
        break;
    case RHsoundResume:
        FSOUND_SetPaused(-1000, false);
        break;
    case RHsoundMenu:
        {
            FUN_005a90d0(m_260, m_264);
            OpenStream(std::string("menu"), m_260, true, 0);
            for (unsigned int index = 0; index < m_218; ++index)
            {
                if (index != (unsigned int)m_264 && m_21c[index].m_00 != 4)
                    FSOUND_SetPaused(index, true);
            }
            m_264 = FUN_005a9040(m_260, 0, -1);
            FSOUND_SetVolume(m_264, m_138.FUN_005b3490(false));
        }
        break;
    case RHsoundGame:
        FUN_005a90d0(m_260, m_264);
        FSOUND_SetPaused(-3, false);
        FUN_005a9420();
        break;
    }
    m_20c = mode;
}

// FUNCTION: GAME 0x005a7d40
void RHSound::ApplySoundSettings()
{
    if (m_20a)
    {
        std::string error;
        unsigned long value;
        if (!FUN_005a9260(m_208, false, value, error))
            SBAssert(0, "P:\\Robin Hood\\RHsound.cpp", 1330, SoundStringData(error));
        if (value != -1)
        {
            OpenStream(std::string(
                // STRING: GAME 0x006b7e98
                "menu"), m_260, true, value);
            m_264 = FUN_005a9040(m_260, 0, -1);
        }
        FSOUND_SetVolume(m_264, m_138.FUN_005b3490(false));
    }
}

// FUNCTION: GAME 0x005a7ef0
void RHScriptSoundStateCalls::FUN_005a7ef0(int state)
{
    RHSound *sound = (RHSound *)this;
    switch (state)
    {
    case 0:
        if (!sound->m_213)
        {
            sound->m_288 += 128;
            if (sound->m_288 > 256)
                sound->m_288 = 256;
            break;
        }
    case 1:
        sound->m_28c += 128;
        if (sound->m_28c > 256)
            sound->m_28c = 256;
        if (sound->m_280 < 1)
            sound->m_27a = 1;
        break;
    case 2:
        sound->m_290 += 128;
        if (sound->m_290 > 256)
            sound->m_290 = 256;
        if (sound->m_280 < 2)
            sound->m_27a = 1;
        break;
    }
}

// FUNCTION: GAME 0x005a7fb0
void RHScriptSoundStateCalls::FUN_005a7fb0(int state)
{
    RHSound *sound = (RHSound *)this;
    switch (state)
    {
    case 0:
    {
        unsigned long first = sound->m_213 ? 0 : 128;
        unsigned long second = sound->m_213 ? 128 : 0;
        sound->m_288 = first;
        sound->m_28c = second;
        sound->m_290 = 0;
        break;
    }
    case 1:
        sound->m_288 = 0;
        sound->m_290 = 0;
        sound->m_28c = 128;
        break;
    case 2:
        sound->m_288 = 0;
        sound->m_28c = 0;
        sound->m_290 = 128;
        break;
    }
    sound->m_27a = 1;
}

// FUNCTION: GAME 0x005a8040
unsigned short RHSound::GetStreamRelativePosition()
{
    if (m_254)
        return (unsigned short)(FSOUND_Stream_GetTime(m_254) * 100 / m_258);
    return 0;
}

// FUNCTION: GAME 0x005a8070
bool RHSound::FUN_005a8070(unsigned long id, const SBGeoPoint2D &position, unsigned kind)
{
    if (m_20b) {
        RHUnk005aa9f0 sound;
        sound.m_00.m_00 = 2;
        *(SBGeoPoint2D *)sound.m_00.m_04 = position;
        sound.m_00.m_0c = (void *)id;
        sound.m_00.m_10[0] = (unsigned char)kind;
        unsigned long duration = FUN_005a93e0((RHSoundPendingData &)sound.m_00);
        if (duration == 0)
            return false;
        if (duration < 800) {
            if (m_138.FUN_005b2ff0(sound.m_00, m_000.FUN_005ae320(id), sound.m_18)) {
                RHSoundQueueNode *head = g_unk0x006c1078.m_04;
                RHSoundQueueNode *previous = head->m_04;
                RHSoundQueueNode *node = (RHSoundQueueNode *)operator new(sizeof(RHSoundQueueNode));
                RHSoundQueueNode *nextLink = head;
                if (!head)
                    nextLink = node;
                node->m_00 = nextLink;
                RHSoundQueueNode *previousLink = previous;
                if (!previous)
                    previousLink = node;
                node->m_04 = previousLink;
                head->m_04 = node;
                RHSoundQueueNode *linkedPrevious = node->m_04;
                linkedPrevious->m_00 = node;
                std::_Construct(&node->m_08, sound);
                ++g_unk0x006c1080;
            }
        }
        else {
            RHSoundPendingData pending(sound.m_00);
            ((std::list<RHSoundPendingData> *)((char *)this + 0x248))->push_back(pending);
        }
    }
    return true;
}

// FUNCTION: GAME 0x005a8420
void RHSound::FUN_005a8420(int channel)
{
    if (channel != -1 && channel != -2)
    {
        if (!FSOUND_StopSound(channel))
            SBAssert(1, "P:\\Robin Hood\\RHsound.cpp", 1639,
                // STRING: GAME 0x006b7ea0
                "Unable to stop channel %d.\n", channel);
        FUN_005a6fb0(channel, 0, 0, 0, 0, 0);
    }
}

// GLOBAL: GAME 0x006c1084
unsigned g_unk0x006c1084;

inline RHSoundSourceIDTree::RHSoundSourceIDTree()
{
    char allocator;
    char comparison;
    m_00[0] = allocator;
    m_00[1] = comparison;
    *(bool *)&m_08 = false;
    {
        RHUnk00641782Lock lock;
        if (g_unk0x006c1088 == 0) {
            Node *node = (Node *)operator new(sizeof(Node));
            node->m_parent = 0;
            node->m_color = 1;
            g_unk0x006c1088 = (RHTreeDecNode10 *)node;
            g_unk0x006c1088->m_00 = 0;
            g_unk0x006c1088->m_08 = 0;
        }
        ++g_unk0x006c1084;
        Node *sentinel = (Node *)g_unk0x006c1088;
        Node *head = (Node *)operator new(sizeof(Node));
        head->m_parent = sentinel;
        head->m_color = 0;
        m_head = head;
        m_size = 0;
        m_head->m_left = m_head;
        m_head->m_right = m_head;
    }
}

// FUNCTION: GAME 0x005a8470
void RHSound::InitializeSoundSourcesFromProtoStream(SBFile &file, unsigned long mask)
{
    RHSoundSourceIDTree ids;
    m_200->InitializeSoundSourcesFromProtoStream(file, mask, ids);
    if (m_20a)
    {
        FUN_005ad400(&ids);
        m_200->FUN_005b4db0();
        m_000.FUN_005aec70();
    }
}

inline RHSoundSourceIDTree::Iterator RHSoundSourceIDTree::Iterator::operator++(int)
{
    Iterator previous = *this;
    ((RHTreeInc005aa7b0 *)this)->FUN_005aa7b0();
    return previous;
}

// SYNTHETIC: GAME 0x005a85e0
// RHSoundSourceIDTree::~RHSoundSourceIDTree

// FUNCTION: GAME 0x005a8650
void RHSound::FUN_005a8650(const SBGeoPoint2D &position, float zoom)
{
    SBGeoPoint2D &listener = *(SBGeoPoint2D *)((char *)this + 0x138);
    if (listener.FUN_005fc0e0(position))
    {
        listener = position;
        m_27d = 1;
    }
    if (((float *)((char *)this + 0x140))[0] != zoom)
    {
        ((RHSoundGeometry *)&m_138)->RHUnk005b2f30(zoom);
        m_27c = 1;
        m_27d = 1;
    }
    if (m_20b && m_210)
    {
        float attributes[3] = {0.0f, 0.0f, 0.0f};
        FSOUND_3D_Listener_SetAttributes(attributes, 0, 0.0f, 0.0f, -1.0f,
                                         0.0f, 1.0f, 0.0f);
    }
}

// FUNCTION: GAME 0x005a8700
void RHSound::FUN_005a8700(void *position, void *zoom)
{
    FUN_005a8650(*(const SBGeoPoint2D *)position, *(float *)&zoom);
    unsigned short count = (unsigned short)m_200->m_sources.GetSize();
    for (int index = 0; (unsigned short)index < count; ++index)
    {
        RHSoundSource *source = m_200->GetSoundSource(index);
        if (source && *((char *)source + 0x4c) && !FUN_005a71f0(source))
            FUN_005a7110(source);
    }
}

// FUNCTION: GAME 0x005a8780
void RHSound::FUN_005a8780()
{
    RHSoundPendingNode *node = m_24c->m_00;
    while (node != m_24c)
    {
        RHSoundPendingData &sound = node->m_08;
        if (sound.m_00.m_00 == 1)
        {
            FUN_005a8420(sound.m_18);
            RHSoundPendingNode *next = node->m_00;
            node->m_04->m_00 = node->m_00;
            node->m_00->m_04 = node->m_04;
            sound.FUN_0052c5a0();
            operator delete(node);
            --m_250;
            node = next;
        }
        else
            node = node->m_00;
    }
}

// FUNCTION: GAME 0x005a8880
bool RHSound::FUN_005a8880(RHSoundSource *source)
{
    if (m_20b)
        m_200->AddSoundSource(source);
    return true;
}

// FUNCTION: GAME 0x005a88a0
bool RHSound::FUN_005a88a0(void *source)
{
    if (m_20b && source)
    {
        FUN_005a8810(source);
        return m_200->FUN_005b4f00((RHSoundSource *)source);
    }
    return true;
}

// FUNCTION: GAME 0x005a88e0
void RHSound::PlayJingle(int jingle)
{
    if (m_20a)
    {
        std::string path;
        path = std::string(
            // STRING: GAME 0x006b7f5c
            "Data\\Sounds\\") + g_unk0x006b79ac[jingle];
        FUN_005a90d0(m_268, m_26c);
        m_26c = -1;
        m_268 = FSOUND_Stream_OpenFile(SoundStringData(path), 0x2000, 0);
        if (!m_268)
            SBAssert(1, "P:\\Robin Hood\\RHsound.cpp", 1890,
                // STRING: GAME 0x006b7f20
                "FATAL: MISSING FILE \"%s\". Unable to open jingle stream !", SoundStringData(path));
        if (!FSOUND_Stream_SetEndCallback(m_268, reinterpret_cast<void *>(FUN_005a77d0), 0))
            SBAssert(1, "P:\\Robin Hood\\RHsound.cpp", 1895,
                // STRING: GAME 0x006b7f00
                "Unable to set jingle callback !");
        if (jingle == 1 || jingle == 2)
        {
            int channel = m_25c;
            FUN_005a90d0(m_254, channel);
        }
        int channel = FSOUND_Stream_Play(-1, m_268);
        if (channel == -1)
            SBAssert(1, "P:\\Robin Hood\\RHsound.cpp", 1913,
                "Unable to play stream %s !", SoundStringData(path));
        m_26c = channel & 0xfff;
        if (!FSOUND_SetVolume(m_26c, m_138.FUN_005b34e0()))
            SBAssert(1, "P:\\Robin Hood\\RHsound.cpp", 1921,
                "Unable to set volume for channel %d.\n", m_26c);
        FUN_005a6fb0(m_26c, 8, 0, 0, 0, 0);
    }
}

// FUNCTION: GAME 0x005a8b70
void RHSound::PlayExclamation(int group, unsigned long speechId, unsigned short remark, long variant,
                              const SBGeoPoint2D &position, RHElementActor *actor)
{
    if (m_20b)
    {
        SBGeoPoint2D location;
        if (group == 0)
        {
            location = *(SBGeoPoint2D *)&m_138;
            if (m_210)
            {
                location.m_x -= 20.0f;
                location.m_y -= 20.0f;
            }
        }
        else
            location = position;
        RHSoundSettings settings;
        settings.m_00 = 5;
        *(SBGeoPoint2D *)settings.m_04 = location;
        settings.m_soundId = (speechId & 0xffff0000) | remark;
        *(long *)settings.m_10 = variant;
        settings.m_actor = actor;
        RHSoundPendingData data(settings);
        RHSoundPendingNode *head = m_24c;
        RHSoundPendingNode *previous = head->m_04;
        RHSoundPendingNode *node = (RHSoundPendingNode *)operator new(sizeof(RHSoundPendingNode));
        RHSoundPendingNode *nextLink = head;
        if (!head)
            nextLink = node;
        node->m_00 = nextLink;
        RHSoundPendingNode *previousLink = previous;
        if (!previous)
            previousLink = node;
        node->m_04 = previousLink;
        head->m_04 = node;
        RHSoundPendingNode *linkedPrevious = node->m_04;
        linkedPrevious->m_00 = node;
        std::_Construct(&node->m_08, data);
        ++m_250;
    }
    else if (actor)
        actor->SoundIsFinished(remark);
}

// FUNCTION: GAME 0x005a8d10
bool RHSound::StopExclamation(RHElementActor *actor)
{
    if (m_20b)
    {
        unsigned int channel = 0;
        for (; channel < m_218; ++channel)
        {
            RHSoundChannel &entry = m_21c[channel];
            if (entry.m_00 == 5 && entry.m_0c == actor)
            {
                FUN_005a8420(channel);
                break;
            }
        }
        RHSoundPendingNode *head = m_24c;
        RHSoundPendingNode *node = head->m_00;
        while (node != head)
        {
            if (node->m_08.m_00.m_00 == 5 && node->m_08.m_00.m_actor == actor)
            {
                node->m_04->m_00 = node->m_00;
                node->m_00->m_04 = node->m_04;
                node->m_08.FUN_0052c5a0();
                operator delete(node);
                --m_250;
                break;
            }
            node = node->m_00;
        }
        return channel < m_218;
    }
    return true;
}

// FUNCTION: GAME 0x005a8dd0
unsigned long RHSound::OpenStream(const std::string &name, void *&stream, bool loop, unsigned long position)
{
    std::string path;
    path = g_unk0x006c0580.m_90 + std::string("\\") + name + std::string(
        // STRING: GAME 0x006b7fa4
        ".wav");
    unsigned long mode = (loop ? 2 : 1) | 0x1002050;
    stream = FSOUND_Stream_OpenFile(path.c_str(), mode, 0);
    if (!stream)
        SBAssert(1, "P:\\Robin Hood\\RHsound.cpp", 2069,
            // STRING: GAME 0x006b7f6c
            "FATAL: MISSING FILE \"%s\". Unable to open music stream !", path.c_str());
    unsigned long length = FSOUND_Stream_GetLengthMs(stream);
    while (length == 0)
    {
        Sleep(1);
        length = FSOUND_Stream_GetLengthMs(stream);
    }
    if (position != 0 && position < length)
        while (!FSOUND_Stream_SetTime(stream, position))
            Sleep(1);
    return length;
}

// FUNCTION: GAME 0x005a9040
int RHSound::FUN_005a9040(void *stream, void *callback, int channel)
{
    if (stream)
    {
        if (!FSOUND_Stream_SetEndCallback(stream, callback, 0))
            SBAssert(1, "P:\\Robin Hood\\RHsound.cpp", 2107,
                // STRING: GAME 0x006b7fac
                "Unable to set stream callback !");
        int result;
        while ((result = FSOUND_Stream_Play(channel, stream)) == -1)
            Sleep(1);
        int index = result & 0xfff;
        FUN_005a6fb0(index, 6, 0, 0, 0, 0);
        return index;
    }
    return -1;
}

// FUNCTION: GAME 0x005a90d0
void RHSound::FUN_005a90d0(void *&stream, int &channel)
{
    if (stream)
    {
        FSOUND_Stream_SetEndCallback(stream, 0, 0);
        if (FSOUND_IsPlaying(channel) && !FSOUND_Stream_Stop(stream))
            SBAssert(1, "P:\\Robin Hood\\RHsound.cpp", 2146,
                // STRING: GAME 0x006b7fec
                "Unable to stop music !");
        if (!FSOUND_Stream_Close(stream))
            SBAssert(0, "P:\\Robin Hood\\RHsound.cpp", 2152,
                // STRING: GAME 0x006b7fcc
                "Unable to close music stream !");
        stream = 0;
        FUN_005a6fb0(channel, 0, 0, 0, 0, 0);
        channel = -1;
    }
}

// FUNCTION: GAME 0x005a9170
bool RHSound::FUN_005a9170(unsigned long id)
{
    if (m_20a)
    {
        RHSoundCacheEntry *entry = FUN_005ae9f0(id);
        if (!entry)
            return false;
        int result = FSOUND_PlaySound(-1, entry->m_sample);
        if (result == -1)
            return false;
        int channel = result & 0xfff;
        float volume = m_138.m_10;
        volume *= 255.0f;
        if (!FSOUND_SetVolume(channel, (unsigned short)volume))
            SBAssert(1, "P:\\Robin Hood\\RHsound.cpp", 2200,
                // STRING: GAME 0x006b8050
                "Unable to set volume for channel %d !", channel);
        if (!FSOUND_SetPan(channel, 128))
            SBAssert(1, "P:\\Robin Hood\\RHsound.cpp", 2205,
                // STRING: GAME 0x006b802c
                "Unable to set pan for channel %d !", channel);
        if (!FSOUND_SetPriority(channel, 255))
            SBAssert(1, "P:\\Robin Hood\\RHsound.cpp", 2210,
                // STRING: GAME 0x006b8004
                "Unable to set priority for channel %d !", channel);
        FUN_005a6fb0(channel, 4, entry, 0, 0, 0);
    }
    return true;
}

// FUNCTION: GAME 0x005a9260
bool RHSound::FUN_005a9260(unsigned short driver, bool force, unsigned long &position, std::string &error)
{
    RHUnk005a9260 settings;
    settings = *(RHUnk005a9260 *)(((RHUnk0055dbb0 *)g_unk0x006c0e48)->FUN_0055dbb0() + 0x44);
    position = -1;
    char mixer = settings.m_b == 0;
    bool reactivate = false;
    if (force || settings.m_a != m_210 || mixer != m_214)
    {
        m_210 = settings.m_a;
        m_214 = mixer;
        if (m_20a)
        {
            if (m_20b)
            {
                FUN_005a79f0(false);
                reactivate = true;
            }
            if (m_260)
            {
                position = FSOUND_Stream_GetTime(m_260);
                FUN_005a90d0(m_260, m_264);
            }
            m_000.FUN_005aeda0();
            FSOUND_Close();
            m_20a = 0;
        }
        if (!InitializeSound(driver, m_210, error))
            return false;
    }
    FUN_005a7660(m_279);
    if (reactivate)
        Activate(0, m_213);
    return true;
}

// FUNCTION: GAME 0x005a9380
void RHSound::FUN_005a9380()
{
    for (unsigned int channel = 0; channel < m_218; ++channel)
        if (!FSOUND_IsPlaying(channel))
            FUN_005a6fb0(channel, 0, 0, 0, 0, 0);
}

// FUNCTION: GAME 0x005a93c0
unsigned long FUN_005a93c0(unsigned long start, unsigned long end)
{
    unsigned long elapsed;
    if (start > end)
        elapsed = ~start + end + 1;
    else
        elapsed = end - start;
    return elapsed;
}

// FUNCTION: GAME 0x005a93e0
unsigned long RHSound::FUN_005a93e0(RHSoundPendingData &sound)
{
    unsigned long duration = 0;
    RHSoundCacheEntry *entry = FUN_005a7080(sound.m_00, false);
    if (entry)
        duration = entry->m_duration;
    return duration;
}

// FUNCTION: GAME 0x005a9400
bool RHSound::FUN_005a9400(const RHSoundSettings &sound)
{
    if (sound.m_00 == 2)
        return m_000.FUN_005ae320((unsigned long)sound.m_0c);
    return false;
}

// FUNCTION: GAME 0x005a9420
void RHSound::FUN_005a9420()
{
    if (m_20b)
    {
        int count = m_200->m_sources.GetSize();
        for (short index = 0; index < (unsigned short)count; ++index)
        {
            RHSoundSource *source = m_200->GetSoundSource(index);
            if (source && source->m_08 == 2 && source->m_4c && !FUN_005a71f0(source))
            {
                unsigned short &delay = source->m_10.m_3a;
                if (delay == 0)
                    FUN_005a7110(source);
                else
                    --delay;
            }
        }
        if (m_210)
            FSOUND_3D_Update();
        FUN_005a9380();
        if (m_27e)
        {
            FUN_005a90d0(m_268, m_26c);
            m_27e = 0;
        }
        if (m_27f)
        {
            FUN_005a90d0(m_270, m_274);
            m_27f = 0;
        }
        if (m_288)
            --m_288;
        if (m_28c)
            --m_28c;
        if (m_290)
            --m_290;
        if (m_27a)
        {
            unsigned long maximum;
            if (m_288 >= m_28c)
            {
                m_280 = 0;
                maximum = m_288;
            }
            else
            {
                m_280 = 1;
                maximum = m_28c;
            }
            if (m_290 > maximum)
                m_280 = 2;
            switch (m_280)
            {
            case 0:
                m_284 = (unsigned short)(rand() * (unsigned short)m_000.m_0b0.Size() * 0.00003051850944757461548f);
                break;
            case 1:
                m_284 = (unsigned short)(rand() * (unsigned short)m_000.m_0dc.Size() * 0.00003051850944757461548f);
                break;
            case 2:
                m_284 = (unsigned short)(rand() * (unsigned short)m_000.m_108.Size() * 0.00003051850944757461548f);
                break;
            }
            FUN_005a74e0(0);
            m_27a = 0;
            m_27b = 1;
        }
        if (m_27b)
        {
            FUN_005a9040(m_254, (void *)FUN_005a7750, m_25c);
            m_27b = 0;
            m_27c = 1;
        }
        if (m_27c && m_25c != -1)
        {
            if (!FSOUND_SetVolume(m_25c, m_138.FUN_005b3490(true)))
                SBAssert(1, "P:\\Robin Hood\\RHsound.cpp", 2539,
                    "Unable to set volume for channel %d.\n", m_25c);
            m_27c = 0;
        }
        RHSoundQueueIterator queued(g_unk0x006c1078.m_04->m_00);
        while (queued.m_node != g_unk0x006c1078.m_04)
        {
            RHUnk005aa9f0 &sound = queued.m_node->m_08;
            FUN_005a72c0(sound.m_00, sound.m_18, 0);
            queued++;
        }
        RHSoundQueueNode *head = g_unk0x006c1078.m_04;
        queued = RHSoundQueueIterator(head->m_00);
        while (queued.m_node != head)
        {
            g_unk0x006c1078.FUN_005aa1c0(queued++);
        }
        unsigned long time = timeGetTime();
        RHSoundPendingNode *node = m_24c->m_00;
        while (node != m_24c)
        {
            RHSoundPendingData &sound = node->m_08;
            if (sound.m_20 == 0)
            {
                sound.m_1c = time;
                sound.m_20 = FUN_005a93e0(sound);
            }
            unsigned long elapsed;
            if (!sound.m_20)
                elapsed = 0;
            else if (sound.m_00.m_00 == 1 && static_cast<RHSoundSource *>(sound.m_00.m_14)->m_08 == 1)
                elapsed = 0;
            else
                elapsed = FUN_005a93c0(sound.m_1c, time);
            if (elapsed >= sound.m_20)
            {
                switch (sound.m_00.m_00)
                {
                case 1:
                    FUN_005a7220(sound.m_00.m_14);
                    break;
                case 5:
                    if (sound.m_00.m_actor)
                        sound.m_00.m_actor->SoundIsFinished(sound.m_00.m_remark);
                    break;
                }
                RHSoundPendingNode *next = node->m_00;
                node->m_04->m_00 = next;
                node->m_00->m_04 = node->m_04;
                sound.FUN_0052c5a0();
                operator delete(node);
                --m_250;
                node = next;
            }
            else
                node = node->m_00;
        }
        RHSoundChannelSettings settings;
        if (m_27d)
        {
            for (node = m_24c->m_00; node != m_24c; node = node->m_00)
            {
                RHSoundPendingData &sound = node->m_08;
                bool flag = FUN_005a9400(sound.m_00);
                if (m_138.FUN_005b2ff0(sound.m_00, flag, settings))
                {
                    if (sound.m_18 != -2)
                    {
                        if (sound.m_18 != -1)
                            FUN_005a7410(sound.m_18, settings);
                        else
                            sound.m_18 = -2;
                    }
                }
                else
                {
                    FUN_005a8420(sound.m_18);
                    sound.m_18 = -1;
                }
            }
            m_27d = 0;
        }
        for (node = m_24c->m_00; node != m_24c; node = node->m_00)
        {
            RHSoundPendingData &sound = node->m_08;
            if (sound.m_18 == -2)
            {
                bool flag = FUN_005a9400(sound.m_00);
                if (m_138.FUN_005b2ff0(sound.m_00, flag, settings))
                {
                    RHSoundCacheEntry *entry = FUN_005a7080(sound.m_00, true);
                    if (entry)
                    {
                        float fraction = (float)FUN_005a93c0(sound.m_1c, time) / sound.m_20;
                        if (sound.m_00.m_00 == 1 && static_cast<RHSoundSource *>(sound.m_00.m_14)->m_08 == 1)
                            fraction -= floor(fraction);
                        int channel = FUN_005a72c0(sound.m_00, settings,
                            (unsigned int)(FSOUND_Sample_GetLength(entry->m_sample) * fraction));
                        if (channel != -1)
                            sound.m_18 = channel;
                    }
                }
                else
                    sound.m_18 = -1;
            }
        }
        FUN_005aec10();
    }
}

// FUNCTION: GAME 0x005a99b0
void RHSound::FUN_005a99b0()
{
    m_279 = true;
    FUN_005a7660(true);
}

// FUNCTION: GAME 0x005a99c0
void RHSound::FUN_005a99c0()
{
    m_279 = false;
    FUN_005a7660(false);
}

// FUNCTION: GAME 0x005a99d0
bool RHSound::PlayDialog(std::string &name)
{
    if (m_20a)
    {
        FUN_005a90d0(m_270, m_274);
        m_278 = 1;
        FUN_005f5a80(name, true);
        m_274 = -1;
        m_270 = FSOUND_Stream_OpenFile(SoundStringData(name), 0x2000, 0);
        if (!m_270)
            SBAssert(1, "P:\\Robin Hood\\RHsound.cpp", 2854,
                // STRING: GAME 0x006b809c
                "FATAL: MISSING FILE \"%s\". Unable to open dialog stream !", SoundStringData(name));
        if (!FSOUND_Stream_SetEndCallback(m_270, reinterpret_cast<void *>(FUN_005a77e0), 0))
            SBAssert(1, "P:\\Robin Hood\\RHsound.cpp", 2859,
                // STRING: GAME 0x006b8078
                "Unable to set dialogue callback !");
        int channel = FSOUND_Stream_Play(-1, m_270);
        if (channel == -1)
            SBAssert(1, "P:\\Robin Hood\\RHsound.cpp", 2868,
                // STRING: GAME 0x006b7ee4
                "Unable to play stream %s !", SoundStringData(name));
        m_274 = channel & 0xfff;
        if (!FSOUND_SetVolume(m_274, m_138.FUN_005b3500()))
            SBAssert(1, "P:\\Robin Hood\\RHsound.cpp", 2876,
                // STRING: GAME 0x006b7ebc
                "Unable to set volume for channel %d.\n", m_274);
        m_278 = 0;
        FUN_005a6fb0(m_274, 7, 0, 0, 0, 0);
    }
    return true;
}


// FUNCTION: GAME 0x005a9b30
float RHSound::GetDialogVolume()
{
    if (m_20a)
    {
        float left;
        float right;
        FSOUND_GetCurrentLevels(m_274, &left, &right);
        float sum = left + right;
        float level = sum < 1.0f ? sum : 1.0f;
        return 255.0f / (m_138.FUN_005b3500() > 1.0f ? m_138.FUN_005b3500() : 1.0f) * level;
    }
    return 0.0f;
}

// FUNCTION: GAME 0x005a9bf0
bool RHSound::IsDialogFinished()
{
    if (m_20a == 1)
        return *(bool *)&m_278;
    return true;
}

// FUNCTION: GAME 0x005a9c10
bool RHSound::CloseDialog()
{
    if (m_20a)
        FUN_005a90d0(m_270, m_274);
    return true;
}

#define RHSOUND_ACCESS(value, size, line) \
    if (file.Access(&(value), size) < 0) { \
        const char *reason = file.GetError()->m_chars; \
        SBAssert(0, "P:\\Robin Hood\\RHsound.cpp", line, "Serialize failed reason is %s", reason ? reason : ""); \
        return false; \
    }

// FUNCTION: GAME 0x005a9c30
void RHSound::GetCacheStats(RHsampleCacheStats *stats, int &count)
{
    m_000.GetCacheStats(stats);
    count = m_250;
}

// FUNCTION: GAME 0x005a9c50
bool RHSound::Serialize(SBFile &file)
{
    char available = g_unk0x006c0685;
    char loading = file.m_bLoading;
    RHSOUND_ACCESS(available, 1, 2991);
    if (available)
    {
        RHSerializeName(file,
            // STRING: GAME 0x006b80d8
            "RHSound");
        char enabled;
        char spatial;
        char active;
        if (!loading)
        {
            enabled = m_20a;
            spatial = m_210;
            active = m_20b;
        }
        RHSOUND_ACCESS(enabled, 1, 3010);
        RHSOUND_ACCESS(spatial, 1, 3011);
        RHSOUND_ACCESS(active, 1, 3012);
        if (loading)
            FUN_005a79f0(false);
        ((RHSoundGeometry *)&m_138)->Serialize(file);
        unsigned char mode;
        if (loading)
        {
            RHSOUND_ACCESS(mode, 1, 3032);
            m_280 = mode;
        }
        else
        {
            mode = (unsigned char)m_280;
            RHSOUND_ACCESS(mode, 1, 3039);
        }
        unsigned long index;
        RHSOUND_ACCESS(index, 2, 3044);
        RHSOUND_ACCESS(m_288, 4, 3046);
        RHSOUND_ACCESS(m_28c, 4, 3047);
        RHSOUND_ACCESS(m_290, 4, 3048);
        RHSOUND_ACCESS(m_284, 2, 3050);
        unsigned long position;
        if (loading)
        {
            RHSOUND_ACCESS(position, 4, 3054);
            FUN_005a74e0(position);
        }
        else
        {
            position = m_254 ? FSOUND_Stream_GetTime(m_254) : 0;
            RHSOUND_ACCESS(position, 4, 3069);
        }
        m_200->Serialize(file);
        if (loading)
        {
            Activate(0, m_213);
            if (g_unk0x006c0685)
            {
                m_27a = 0;
                m_27b = 1;
                m_27d = 1;
            }
        }
    }
    return true;
}

#undef RHSOUND_ACCESS

#pragma inline_depth(0)
void EmitRHSoundQueueDestructor(RHSoundQueue &queue)
{
    queue.~RHSoundQueue();
}
#pragma inline_depth(8)

static inline RHSoundSourceIDTree::Node *RHSoundSourceIDMin(RHSoundSourceIDTree::Node *node)
{
    RHUnk00641782Lock lock;
    while (node->m_left != (RHSoundSourceIDTree::Node *)g_unk0x006c1088)
        node = node->m_left;
    return node;
}

static inline RHSoundSourceIDTree::Node *RHSoundSourceIDMax(RHSoundSourceIDTree::Node *node)
{
    RHUnk00641782Lock lock;
    while (node->m_right != (RHSoundSourceIDTree::Node *)g_unk0x006c1088)
        node = node->m_right;
    return node;
}

// FUNCTION: GAME 0x005aa090
RHSoundSourceIDTree::Iterator RHSoundSourceIDTree::FUN_005aa090(Iterator first, Iterator last)
{
    if (m_size != 0 && first.m_node == m_head->m_left && last.m_node == m_head) {
        RHUnk00641782Lock lock;
        Node *node = Root();
        {
            RHUnk00641782Lock inner;
            for (Node *next = node; next != (Node *)g_unk0x006c1088; node = next) {
                FUN_005aa720(next->m_right);
                next = next->m_left;
                operator delete(node);
            }
        }
        Root() = (Node *)g_unk0x006c1088;
        m_size = 0;
        Leftmost() = m_head;
        Rightmost() = m_head;
        return Begin();
    }
    while (first != last)
        FUN_005aa200(first++);
    return first;
}

// FUNCTION: GAME 0x005aa200
RHSoundSourceIDTree::Iterator RHSoundSourceIDTree::FUN_005aa200(Iterator position)
{
    Node *x;
    Node *y = (position++).m_node;
    Node *z = y;
    RHUnk00641782Lock lock;
    if (Left(y) == (Node *)g_unk0x006c1088)
        x = Right(y);
    else if (Right(y) == (Node *)g_unk0x006c1088)
        x = Left(y);
    else
    {
        y = RHSoundSourceIDMin(Right(y));
        x = Right(y);
    }
    {
        if (y != z)
        {
            Parent(Left(z)) = y;
            Left(y) = Left(z);
            if (y == Right(z))
                Parent(x) = y;
            else
            {
                Parent(x) = Parent(y);
                Left(Parent(y)) = x;
                Right(y) = Right(z);
                Parent(Right(z)) = y;
            }
            if (Root() == z)
                Root() = y;
            else if (Left(Parent(z)) == z)
                Left(Parent(z)) = y;
            else
                Right(Parent(z)) = y;
            Parent(y) = Parent(z);
            std::swap(Color(y), Color(z));
            y = z;
        }
        else
        {
            Parent(x) = Parent(y);
            if (Root() == z)
                Root() = x;
            else if (Left(Parent(z)) == z)
                Left(Parent(z)) = x;
            else
                Right(Parent(z)) = x;
            if (Leftmost() == z)
            {
                if (Right(z) == (Node *)g_unk0x006c1088)
                    Leftmost() = Parent(z);
                else
                {
                    Leftmost() = RHSoundSourceIDMin(x);
                }
            }
            if (Rightmost() == z)
            {
                if (Left(z) == (Node *)g_unk0x006c1088)
                    Rightmost() = Parent(z);
                else
                {
                    Rightmost() = RHSoundSourceIDMax(x);
                }
            }
        }
        if (Color(y) == 1)
        {
            while (x != Root() && Color(x) == 1)
            {
                if (x == Left(Parent(x)))
                {
                    Node *w = Right(Parent(x));
                    if (Color(w) == 0)
                    {
                        Color(w) = 1;
                        Color(Parent(x)) = 0;
                        Lrotate(Parent(x));
                        w = Right(Parent(x));
                    }
                    if (Color(Left(w)) == 1 && Color(Right(w)) == 1)
                    {
                        Color(w) = 0;
                        x = Parent(x);
                    }
                    else
                    {
                        if (Color(Right(w)) == 1)
                        {
                            Color(Left(w)) = 1;
                            Color(w) = 0;
                            Rrotate(w);
                            w = Right(Parent(x));
                        }
                        Color(w) = Color(Parent(x));
                        Color(Parent(x)) = 1;
                        Color(Right(w)) = 1;
                        Lrotate(Parent(x));
                        break;
                    }
                }
                else
                {
                    Node *w = Left(Parent(x));
                    if (Color(w) == 0)
                    {
                        Color(w) = 1;
                        Color(Parent(x)) = 0;
                        Rrotate(Parent(x));
                        w = Left(Parent(x));
                    }
                    if (Color(Right(w)) == 1 && Color(Left(w)) == 1)
                    {
                        Color(w) = 0;
                        x = Parent(x);
                    }
                    else
                    {
                        if (Color(Left(w)) == 1)
                        {
                            Color(Right(w)) = 1;
                            Color(w) = 0;
                            Lrotate(w);
                            w = Left(Parent(x));
                        }
                        Color(w) = Color(Parent(x));
                        Color(Parent(x)) = 1;
                        Color(Left(w)) = 1;
                        Rrotate(Parent(x));
                        break;
                    }
                }
            }
            Color(x) = 1;
        }
    }
    operator delete(y);
    --m_size;
    return position;
}

// FUNCTION: GAME 0x005aa1c0
RHSoundQueueIterator RHSoundQueue::FUN_005aa1c0(RHSoundQueueIterator position)
{
    RHSoundQueueNode *node = (position++).m_node;
    node->m_04->m_00 = node->m_00;
    node->m_00->m_04 = node->m_04;
    ((RHSoundPendingData *)&node->m_08)->FUN_0052c5a0();
    operator delete(node);
    --m_08;
    return position;
}

// FUNCTION: GAME 0x005aa720
void RHSoundSourceIDTree::FUN_005aa720(Node *node)
{
    RHUnk00641782Lock lock;
    for (Node *next = node; next != (Node *)g_unk0x006c1088; node = next) {
        FUN_005aa720(next->m_right);
        next = next->m_left;
        operator delete(node);
    }
}

// FUNCTION: GAME 0x005aa860
RHUnk005aa860::~RHUnk005aa860()
{
    Remove(Begin(), End());
}

// FUNCTION: GAME 0x005aa920
RHSoundChannels::~RHSoundChannels()
{
    Remove(Begin(), End());
}

// TEMPLATE: GAME 0x005aa990
// ?_Construct@std@@YAXPAURHSoundPendingData@@ABU2@@Z
template <> void std::_Construct(RHSoundPendingData *destination, const RHSoundPendingData &source)
{
    new (destination) RHSoundPendingData(source);
}

DECOMP_SIZE_ASSERT(RHUnk005aa9f0, 0x38)

// TEMPLATE: GAME 0x005aa9f0
// ?_Construct@std@@YAXPAURHUnk005aa9f0@@ABU2@@Z
template <> void std::_Construct(RHUnk005aa9f0 *destination, const RHUnk005aa9f0 &source)
{
    new (destination) RHUnk005aa9f0(source);
}

void EmitSoundChannelCleanup(RHSoundChannels *channels)
{
    channels->~RHSoundChannels();
}

inline void RHSoundChannels::Insert(RHSoundChannel *position, unsigned int added, const RHSoundChannel &value)
{
    if ((unsigned int)(_End - _Last) < added)
    {
        typedef std::vector<RHSoundChannel> Values;
        unsigned (Values::*size)() const = &Values::size;
        void (RHSoundChannels::*destroy)(RHSoundChannel *, RHSoundChannel *) = &RHSoundChannels::_Destroy;
        unsigned int growth = added < Size() ? Size() : added;
        int capacity = (this->*size)() + growth;
        RHSoundChannel *storage = std::_Allocate((ptrdiff_t)capacity, (RHSoundChannel *)0);
        RHSoundChannel *next = FUN_005aaca0(_First, position, storage);
        FUN_005aacf0(next, added, value);
        FUN_005aaca0(position, _Last, next + added);
        (this->*destroy)(Begin(), End());
        operator delete(_First);
        _End = storage + capacity;
        _Last = storage + ((this->*size)() + added);
        _First = storage;
    }
    else if ((unsigned int)(_Last - position) < added)
    {
        FUN_005aaca0(position, _Last, position + added);
        FUN_005aacf0(_Last, added - (_Last - position), value);
        std::fill(position, _Last, value);
        _Last += added;
    }
    else if (added > 0)
    {
        FUN_005aaca0(_Last - added, _Last, _Last);
        std::copy_backward(position, _Last - added, _Last);
        std::fill(position, position + added, value);
        _Last += added;
    }
}

// TEMPLATE: GAME 0x005008e0 FOLDED
// ?_Destroy@?$vector@MV?$allocator@M@std@@@std@@IAEXPAM0@Z

// TEMPLATE: GAME 0x005008e0 FOLDED
// ?_Destroy@?$vector@URHSoundChannel@@V?$allocator@URHSoundChannel@@@std@@@std@@IAEXPAURHSoundChannel@@0@Z

// FUNCTION: GAME 0x005aaa50
void RHSoundChannels::FUN_005aaa50(unsigned int count, const RHSoundChannel &value)
{
    if (size() < count)
        Insert(End(), count - size(), value);
    else if (count < Size())
        Remove(Begin() + count, End());
}

// FUNCTION: GAME 0x005aaca0
RHSoundChannel *RHSoundChannels::FUN_005aaca0(RHSoundChannel *first, RHSoundChannel *last,
    RHSoundChannel *result)
{
    for (; first != last; ++first, ++result)
        new (result) RHSoundChannel(*first);
    return result;
}

// FUNCTION: GAME 0x005aacf0
void RHSoundChannels::FUN_005aacf0(RHSoundChannel *first, unsigned int count,
    const RHSoundChannel &value)
{
    for (; count > 0; --count, ++first)
        new (first) RHSoundChannel(value);
}

// FUNCTION: GAME 0x005aad30
RHSoundChannel *FUN_005aad30(const RHSoundChannel *first, const RHSoundChannel *last,
    RHSoundChannel *result)
{
    for (; first != last; ++first, ++result)
        *result = *first;
    return result;
}

// FUNCTION: GAME 0x005aada0
void RHUnk005aada0::FUN_005aada0()
{
    Remove(Begin(), End());
}

// FUNCTION: GAME 0x005aadf0
SBGeoPoint2D *FUN_005aadf0(const SBGeoPoint2D *first, const SBGeoPoint2D *last,
    SBGeoPoint2D *result)
{
    for (; first != last; ++first, ++result)
        *result = *first;
    return result;
}

void EmitSoundPointCleanup(RHUnk005aada0 *points)
{
    points->FUN_005aada0();
}

void EmitSoundPointSearchCleanup(RHUnk005aa860 *points)
{
    points->~RHUnk005aa860();
}

inline RHSoundSourceIDTree::Iterator &RHSoundSourceIDTree::Iterator::operator++()
{
    RHUnk00641782Lock lock;
    if (m_node->m_right != (Node *)g_unk0x006c1088)
        m_node = FUN_005b1540(m_node->m_right);
    else {
        Node *parent;
        while (m_node == (parent = m_node->m_parent)->m_right)
            m_node = parent;
        if (m_node->m_right != parent)
            m_node = parent;
    }
    return *this;
}

// FUNCTION: GAME 0x005ad400
void RHSound::FUN_005ad400(void *data)
{
    RHSoundSourceIDTree &ids = *(RHSoundSourceIDTree *)data;
    for (RHSoundSourceIDTree::Iterator entry = ids.Begin(); entry.m_node != ids.m_head; ++entry) {
        unsigned long id = entry.m_node->m_key;
        char name[16];
        sprintf(name,
            // STRING: GAME 0x006b8304
            "snd_%03d.wav", id);
        m_000.AddSoundEntry(id, std::string(name), m_000.m_044);
    }
}

// FUNCTION: GAME 0x005ad8c0
inline RHSoundFileTree::~RHSoundFileTree()
{
    Iterator first(Leftmost());
    Iterator last(m_head);
    FUN_005af380(first, last);
    operator delete(m_head);
    m_head = 0;
    m_size = 0;
    {
        RHUnk00641782Lock lock;
        if (--g_unk0x006c10b8 == 0) {
            operator delete(g_unk0x006c10b4);
            g_unk0x006c10b4 = 0;
        }
    }
}

inline std::string &RHSoundFileTree::operator[](const unsigned long &key)
{
    Iterator entry = FUN_005af320(Value(key, RHProfileString())).first;
    return entry.m_node->m_value;
}

// STUB: GAME 0x005ad570
void RHSound::FUN_005ad570(void *value)
{
    RHUnk005ad570Profiles *profiles = (RHUnk005ad570Profiles *)value;
    RHSoundFileTree files(std::less<unsigned long>(), false, std::allocator<std::string>());
    struct
    {
        unsigned long id;
        char terminator;
    } key;
    key.terminator = 0;
    char name[16];
    void **profile;
    std::string &(std::string::*assign)(const char *, unsigned) = &std::string::assign;
    for (profile = profiles->m_14; profile != profiles->m_18; ++profile)
    {
        key.id = *(unsigned long *)((char *)*profile + 0x3c);
        sprintf(name,
            // STRING: GAME 0x006b8314
            "actor%s.dat", &key.id);
        (files[key.id].*assign)(name, strlen(name));
    }
    for (profile = profiles->m_24; profile != profiles->m_28; ++profile)
    {
        key.id = *(unsigned long *)((char *)*profile + 0x44);
        sprintf(name, "actor%s.dat", &key.id);
        (files[key.id].*assign)(name, strlen(name));
    }
    for (profile = profiles->m_64; profile != profiles->m_68; ++profile)
    {
        key.id = *(unsigned long *)((char *)*profile + 0x38);
        sprintf(name, "actor%s.dat", &key.id);
        (files[key.id].*assign)(name, strlen(name));
    }
    for (RHSoundFileTree::Iterator entry = files.Begin(); entry.m_node != files.m_head; entry.FUN_005b1030())
        if (entry.m_node->m_key != 0)
            m_000.InitializeExclamationsForProfile(entry.m_node->m_value, entry.m_node->m_key & 0xffff0000);
}

// GLOBAL: GAME 0x006c10b8
unsigned g_unk0x006c10b8;

// FUNCTION: GAME 0x005ae9f0
RHSoundCacheEntry *RHSound::FUN_005ae9f0(unsigned long id)
{
    RHSoundCacheEntryMap &entries = *(RHSoundCacheEntryMap *)((char *)this + 0x94);
    RHSoundCacheGroupNode *found = entries.FUN_005b1430(id);
    RHSoundCacheGroupNode *head = *(RHSoundCacheGroupNode **)((char *)&entries + 4);
    RHSoundCacheGroupIterator entry(found);
    RHSoundCacheGroupIterator chosen = found == head || id < found->m_0c ? RHSoundCacheGroupIterator(head) : entry;
    if (chosen.m_node == *(RHSoundCacheGroupNode **)((char *)this + 0x98))
        return 0;
    RHSoundCacheEntry *sample = (RHSoundCacheEntry *)chosen.m_node->m_10;
    if (sample->m_sample)
    {
        ++*(unsigned int *)((char *)this + 0xa4);
        sample->m_stamp += 200;
    }
    else
        m_000.FUN_005ab7e0(sample, (char *)this + 0x54, 400, false);
    return sample;
}

// FUNCTION: GAME 0x005aec10
void RHSound::FUN_005aec10()
{
    m_000.UpdateCacheState(*(RHcacheData *)this, *(RHsampleCacheStats *)&m_000.m_01c, 5);
    m_000.UpdateCacheState(m_000.m_028, *(RHsampleCacheStats *)((char *)this + 0x38), 5);
    m_000.UpdateCacheState(m_000.m_044, *(RHsampleCacheStats *)((char *)this + 0x54), 2);
    m_000.UpdateCacheState(*(RHcacheData *)((char *)this + 0x60), *(RHsampleCacheStats *)&m_000.m_07c, 5);
    m_000.UpdateCacheState(m_000.m_094, *(RHsampleCacheStats *)((char *)this + 0xa4), 10);
}

// FUNCTION: GAME 0x005af320
RHSoundFileTree::Pair RHSoundFileTree::FUN_005af320(const Value &value)
{
    Pair answer;
    answer = FUN_005b0870(value);
    Pair result(answer.first, answer.second);
    return result;
}

// FUNCTION: GAME 0x005af350
RHSoundFileTree::RHSoundFileTree(const std::less<unsigned long> &compare, bool multi, const std::allocator<std::string> &allocator)
    : m_00(allocator), m_01(compare), m_multi(multi)
{
    FUN_005b0f80();
}

// FUNCTION: GAME 0x005af380
RHSoundFileTree::Iterator RHSoundFileTree::FUN_005af380(Iterator first, Iterator last)
{
    if (m_size != 0 && first.m_node == m_head->m_left && last.m_node == m_head) {
        RHUnk00641782Lock lock;
        Node *node = Root();
        {
            RHUnk00641782Lock inner;
            for (Node *next = node; next != g_unk0x006c10b4; node = next) {
                FUN_005b0ed0(next->m_right);
                next = next->m_left;
                ((RHProfileText *)&node->m_value)->FUN_00401ee0(true);
                operator delete(node);
            }
        }
        Root() = g_unk0x006c10b4;
        m_size = 0;
        Leftmost() = m_head;
        Rightmost() = m_head;
        return Begin();
    }
    while (first != last)
        FUN_005b09a0(first++);
    return first;
}

// FUNCTION: GAME 0x005b0870
RHSoundFileTree::Pair RHSoundFileTree::FUN_005b0870(const Value &value)
{
    Node *parent = m_head;
    Node *node = parent->m_parent;
    bool left = true;
    {
        RHUnk00641782 lock;
        while (node != g_unk0x006c10b4)
        {
            parent = node;
            left = value.m_key < node->m_key;
            node = left ? node->m_left : node->m_right;
        }
    }
    if (m_multi)
    {
        Pair result(FUN_005b1580(node, parent, value), true);
        return result;
    }
    Iterator previous;
    previous.m_node = parent;
    if (left)
    {
        if (previous.m_node == m_head->m_left)
        {
            Pair result(FUN_005b1580(node, parent, value), true);
            return result;
        }
        previous.FUN_005b1940();
    }
    if (previous.m_node->m_key < value.m_key)
    {
        Pair result(FUN_005b1580(node, parent, value), true);
        return result;
    }
    Pair result(previous, false);
    return result;
}

namespace std
{
template <> void _Construct(pair<const unsigned long, string> *, const pair<const unsigned long, string> &);
}

inline void RHSoundFileTree::Lrotate(Node *x)
{
    RHUnk00641782Lock lock;
    Node *y = x->m_right;
    x->m_right = y->m_left;
    if (y->m_left != g_unk0x006c10b4)
        y->m_left->m_parent = x;
    y->m_parent = x->m_parent;
    if (x == Root())
        Root() = y;
    else if (x == x->m_parent->m_left)
        x->m_parent->m_left = y;
    else
        x->m_parent->m_right = y;
    y->m_left = x;
    x->m_parent = y;
}

inline void RHSoundFileTree::Rrotate(Node *x)
{
    RHUnk00641782Lock lock;
    Node *y = x->m_left;
    x->m_left = y->m_right;
    if (y->m_right != g_unk0x006c10b4)
        y->m_right->m_parent = x;
    y->m_parent = x->m_parent;
    if (x == Root())
        Root() = y;
    else if (x == x->m_parent->m_right)
        x->m_parent->m_right = y;
    else
        x->m_parent->m_left = y;
    y->m_right = x;
    x->m_parent = y;
}

static inline RHSoundFileTree::Node *RHSoundFileMin(RHSoundFileTree::Node *node)
{
    RHUnk00641782Lock lock;
    while (node->m_left != g_unk0x006c10b4)
        node = node->m_left;
    return node;
}

static inline RHSoundFileTree::Node *RHSoundFileTreeMax(RHSoundFileTree::Node *node)
{
    RHUnk00641782Lock lock;
    while (node->m_right != g_unk0x006c10b4)
        node = node->m_right;
    return node;
}

// FUNCTION: GAME 0x005b09a0
RHSoundFileTree::Iterator RHSoundFileTree::FUN_005b09a0(Iterator position)
{
    Node *x;
    Node *y = (position++).m_node;
    Node *z = y;
    RHUnk00641782Lock lock;
    if (Left(y) == g_unk0x006c10b4)
        x = Right(y);
    else if (Right(y) == g_unk0x006c10b4)
        x = Left(y);
    else
    {
        y = RHSoundFileMin(Right(y));
        x = Right(y);
    }
    {
        if (y != z)
        {
            Parent(Left(z)) = y;
            Left(y) = Left(z);
            if (y == Right(z))
                Parent(x) = y;
            else
            {
                Parent(x) = Parent(y);
                Left(Parent(y)) = x;
                Right(y) = Right(z);
                Parent(Right(z)) = y;
            }
            if (Root() == z)
                Root() = y;
            else if (Left(Parent(z)) == z)
                Left(Parent(z)) = y;
            else
                Right(Parent(z)) = y;
            Parent(y) = Parent(z);
            std::swap(Color(y), Color(z));
            y = z;
        }
        else
        {
            Parent(x) = Parent(y);
            if (Root() == z)
                Root() = x;
            else if (Left(Parent(z)) == z)
                Left(Parent(z)) = x;
            else
                Right(Parent(z)) = x;
            if (Leftmost() == z)
            {
                if (Right(z) == g_unk0x006c10b4)
                    Leftmost() = Parent(z);
                else
                {
                    Leftmost() = RHSoundFileMin(x);
                }
            }
            if (Rightmost() == z)
            {
                if (Left(z) == g_unk0x006c10b4)
                    Rightmost() = Parent(z);
                else
                {
                    Rightmost() = RHSoundFileTreeMax(x);
                }
            }
        }
        if (Color(y) == 1)
        {
            while (x != Root() && Color(x) == 1)
            {
                if (x == Left(Parent(x)))
                {
                    Node *w = Right(Parent(x));
                    if (Color(w) == 0)
                    {
                        Color(w) = 1;
                        Color(Parent(x)) = 0;
                        Lrotate(Parent(x));
                        w = Right(Parent(x));
                    }
                    if (Color(Left(w)) == 1 && Color(Right(w)) == 1)
                    {
                        Color(w) = 0;
                        x = Parent(x);
                    }
                    else
                    {
                        if (Color(Right(w)) == 1)
                        {
                            Color(Left(w)) = 1;
                            Color(w) = 0;
                            Rrotate(w);
                            w = Right(Parent(x));
                        }
                        Color(w) = Color(Parent(x));
                        Color(Parent(x)) = 1;
                        Color(Right(w)) = 1;
                        Lrotate(Parent(x));
                        break;
                    }
                }
                else
                {
                    Node *w = Left(Parent(x));
                    if (Color(w) == 0)
                    {
                        Color(w) = 1;
                        Color(Parent(x)) = 0;
                        Rrotate(Parent(x));
                        w = Left(Parent(x));
                    }
                    if (Color(Right(w)) == 1 && Color(Left(w)) == 1)
                    {
                        Color(w) = 0;
                        x = Parent(x);
                    }
                    else
                    {
                        if (Color(Left(w)) == 1)
                        {
                            Color(Right(w)) = 1;
                            Color(w) = 0;
                            Lrotate(w);
                            w = Left(Parent(x));
                        }
                        Color(w) = Color(Parent(x));
                        Color(Parent(x)) = 1;
                        Color(Left(w)) = 1;
                        Rrotate(Parent(x));
                        break;
                    }
                }
            }
            Color(x) = 1;
        }
    }
    y->m_value.~basic_string();
    operator delete(y);
    --m_size;
    return position;
}

// FUNCTION: GAME 0x005b0ed0
void RHSoundFileTree::FUN_005b0ed0(Node *node)
{
    RHUnk00641782Lock lock;
    for (Node *next = node; next != g_unk0x006c10b4; node = next) {
        FUN_005b0ed0(next->m_right);
        next = next->m_left;
        node->m_value.~basic_string();
        operator delete(node);
    }
}

// FUNCTION: GAME 0x005b0f80
void RHSoundFileTree::FUN_005b0f80()
{
    RHUnk00641782Lock lock;
    if (g_unk0x006c10b4 == 0) {
        Node *node = (Node *)operator new(sizeof(Node));
        node->m_parent = 0;
        node->m_color = 1;
        g_unk0x006c10b4 = node;
        g_unk0x006c10b4->m_left = 0;
        g_unk0x006c10b4->m_right = 0;
    }
    ++g_unk0x006c10b8;
    Node *sentinel = g_unk0x006c10b4;
    Node *head = (Node *)operator new(sizeof(Node));
    head->m_parent = sentinel;
    head->m_color = 0;
    m_head = head;
    m_size = 0;
    m_head->m_left = m_head;
    m_head->m_right = m_head;
}

// FUNCTION: GAME 0x005b1030
void RHSoundFileTree::Iterator::FUN_005b1030()
{
    RHUnk00641782Lock lock;
    if (m_node->m_right != g_unk0x006c10b4)
        m_node = RHSoundFileMin(m_node->m_right);
    else {
        Node *parent;
        while (m_node == (parent = m_node->m_parent)->m_right)
            m_node = parent;
        if (m_node->m_right != parent)
            m_node = parent;
    }
}

void EmitRHSoundFileIncrement(RHSoundFileTree::Iterator &iterator)
{
    iterator.FUN_005b1030();
}

// FUNCTION: GAME 0x005b1540
RHSoundSourceIDTree::Node *RHSoundSourceIDTree::FUN_005b1540(Node *node)
{
    RHUnk00641782Lock lock;
    while (node->m_left != (Node *)g_unk0x006c1088)
        node = node->m_left;
    return node;
}

void EmitRHSoundSourceIDTree(RHSoundSourceIDTree *tree, RHSoundSourceIDTree::Node *node)
{
    tree->FUN_005aa720(node);
    RHSoundSourceIDTree::FUN_005b1540(node);
    tree->~RHSoundSourceIDTree();
}

// FUNCTION: GAME 0x005b1580
RHSoundFileTree::Iterator RHSoundFileTree::FUN_005b1580(Node *x, Node *y, const Value &value)
{
    RHUnk00641782Lock lock;
    Node *z = (Node *)operator new(sizeof(Node));
    z->m_parent = y;
    z->m_color = 0;
    z->m_left = g_unk0x006c10b4;
    z->m_right = g_unk0x006c10b4;
    typedef std::pair<const unsigned long, std::string> StoredValue;
    std::_Construct((StoredValue *)&z->m_key, *(const StoredValue *)&value);
    ++m_size;
    if (y == m_head || x != g_unk0x006c10b4 || value.m_key < y->m_key)
    {
        y->m_left = z;
        if (y == m_head)
        {
            Root() = z;
            m_head->m_right = z;
        }
        else if (y == m_head->m_left)
            m_head->m_left = z;
    }
    else
    {
        y->m_right = z;
        if (y == m_head->m_right)
            m_head->m_right = z;
    }
    for (x = z; x != Root() && x->m_parent->m_color == 0; )
        if (x->m_parent == Iterator::Left(x->m_parent->m_parent))
        {
            y = x->m_parent->m_parent->m_right;
            if (y->m_color == 0)
            {
                x->m_parent->m_color = 1;
                y->m_color = 1;
                x->m_parent->m_parent->m_color = 0;
                x = x->m_parent->m_parent;
            }
            else
            {
                if (x == x->m_parent->m_right)
                {
                    x = x->m_parent;
                    Lrotate(x);
                }
                x->m_parent->m_color = 1;
                x->m_parent->m_parent->m_color = 0;
                Rrotate(x->m_parent->m_parent);
            }
        }
        else
        {
            y = Iterator::Left(x->m_parent->m_parent);
            if (y->m_color == 0)
            {
                x->m_parent->m_color = 1;
                y->m_color = 1;
                x->m_parent->m_parent->m_color = 0;
                x = x->m_parent->m_parent;
            }
            else
            {
                if (x == x->m_parent->m_left)
                {
                    x = x->m_parent;
                    Rrotate(x);
                }
                x->m_parent->m_color = 1;
                x->m_parent->m_parent->m_color = 0;
                Lrotate(x->m_parent->m_parent);
            }
        }
    Root()->m_color = 1;
    return Iterator(z);
}

// FUNCTION: GAME 0x005b1940
void RHSoundFileTree::Iterator::FUN_005b1940()
{
    RHUnk00641782Lock lock;
    if (m_node->m_color == 0 && m_node->m_parent->m_parent == m_node)
        m_node = m_node->m_right;
    else if (Left(m_node) != g_unk0x006c10b4)
        m_node = RHSoundFileTreeMax(Left(m_node));
    else
    {
        Node *parent;
        while (m_node == (parent = m_node->m_parent)->m_left)
            m_node = parent;
        m_node = parent;
    }
}

// FUNCTION: GAME 0x005b23c0
RHSoundSettings::RHSoundSettings()
{
    ((SBGeoPoint2D *)m_04)->SBGeoPoint2D::SBGeoPoint2D();
}

// FUNCTION: GAME 0x005b23d0
RHSoundSettings::RHSoundSettings(const RHSoundSettings &other)
{
    m_00 = other.m_00;
    ((SBGeoPoint2D *)m_04)->SBGeoPoint2D::SBGeoPoint2D(*(const SBGeoPoint2D *)other.m_04);
    m_0c = other.m_0c;
    *(unsigned int *)m_10 = *(const unsigned int *)other.m_10;
    m_14 = other.m_14;
}

// FUNCTION: GAME 0x005b2ff0
bool RHSoundGeometryView::FUN_005b2ff0(const RHSoundSettings &sound, bool flag, RHSoundChannelSettings &settings)
{
    RHSoundGeometry *geometry = (RHSoundGeometry *)this;
    RHSoundGeometry *altitude = (RHSoundGeometry *)this;
    if (sound.m_00 == 1)
    {
        RHUnk005a7220 *source = (RHUnk005a7220 *)sound.m_14;
        if (source->m_10)
        {
            settings.m_00 = altitude->GetVolumeForAltitude(1.0f, (RHsoundSourceAltitude)*(int *)&source->m_40) * m_10;
            settings.m_04 = 0;
            settings.m_08 = 0;
        }
        else
        {
            RHUnk005b2410 bounds((float)source->m_14, source->m_1a * 0.003921568859368563f,
                (float)source->m_12, source->m_18 * 0.003921568859368563f);
            geometry->FUN_005b2a30(source, bounds);
            settings.m_00 = altitude->GetVolumeForAltitude(
                geometry->FUN_005b2510(*(float *)((char *)this + 0xb4), bounds),
                (RHsoundSourceAltitude)*(int *)&source->m_40) * m_10;
            if (settings.m_00 < 0.01f)
                return false;
            settings.m_04 = geometry->FUN_005b25e0(bounds);
            settings.m_08 = geometry->FUN_005b27e0(bounds);
            float volume = settings.m_00;
            settings.m_0c = 64 - (unsigned short)(volume * (-63.0f));
        }
    }
    else
    {
        SBGeoPoint2D point;
        float nearDistance;
        float farDistance;
        if (sound.m_00 == 5)
        {
            nearDistance = *(float *)((char *)this + 0xc0);
            farDistance = *(float *)((char *)this + 0xc4);
        }
        else
        {
            nearDistance = *(float *)((char *)this + 0xb8);
            farDistance = *(float *)((char *)this + 0xbc);
        }
        RHUnk005b2410 bounds(nearDistance, 0.0f, farDistance, 1.0f);
        point = ((const SBGeoPoint2D *)sound.m_04)->Unk005fc110(*(SBGeoPoint2D *)this);
        float y = point.m_y;
        point.m_y = y * 1.7434468269348145f;
        float distance = (float)sqrt(point.m_x * point.m_x + point.m_y * point.m_y);
        float volume = altitude->GetVolumeForAltitude(geometry->FUN_005b2510(distance, bounds), RH_ALTITUDE_0);
        if (sound.m_00 >= 2)
        {
            if (sound.m_00 > 4)
            {
                if (sound.m_00 == 5)
                    volume *= *(float *)((char *)this + 0xc);
            }
            else
                volume *= m_10;
        }
        if (volume < 0.01f)
            return false;
        settings.m_00 = volume;
        settings.m_04 = geometry->FUN_005b2560(point, bounds);
        settings.m_08 = geometry->FUN_005b2560(point, bounds);
        float channelVolume = settings.m_00;
        if (flag)
            channelVolume *= 63.0f;
        else
            channelVolume = channelVolume * 126.0f + 128.0f;
        settings.m_0c = (unsigned short)channelVolume;
    }
    return true;
}

// FUNCTION: GAME 0x005b33b0
void RHSoundGeometryView::FUN_005b33b0(RHSoundChannelSettings &settings)
{
    if (settings.m_00 < 0.019999999776482584)
    {
        settings.m_0e = 0;
        settings.m_10 = 128;
        settings.m_12 = 128;
        return;
    }
    float volume = settings.m_00;
    settings.m_0e = (unsigned short)(volume * 255.0f);
    float pan = settings.m_04;
    settings.m_10 = (unsigned short)((pan + 1.0f) * 127.5);
    float depth = settings.m_08;
    settings.m_12 = (unsigned short)((depth + 1.0f) * 127.5);
}

// FUNCTION: GAME 0x005b3420
void RHSoundGeometryView::FUN_005b3420(RHSoundChannelSettings &settings)
{
    FUN_005b33b0(settings);
    if (settings.m_00 < 0.019999999776482584)
    {
        settings.m_14[1] = 10000.0f;
        settings.m_14[0] = 0;
        settings.m_14[2] = 0;
        return;
    }
    settings.m_14[0] = -settings.m_04;
    double squared = pow(settings.m_08, g_unk0x00677670) + pow(settings.m_04, g_unk0x00677670);
    settings.m_14[2] = settings.m_08;
    settings.m_14[1] = (float)(g_unk0x00677d90 - sqrt(squared));
}

// FUNCTION: GAME 0x005b3490
unsigned short RHSoundGeometryView::FUN_005b3490(bool spatial)
{
    if (spatial)
    {
        float value = *(float *)((char *)this + 8);
        return (unsigned short)((255.0 - (value - 0.5) * 90.0)
            * *(float *)((char *)this + 0x14)) >> 1;
    }
    float value = *(float *)((char *)this + 0x14);
    return (unsigned short)(value * 255.0f) >> 1;
}

// FUNCTION: GAME 0x005b34e0
unsigned short RHSoundGeometryView::FUN_005b34e0()
{
    float value = m_10;
    *(float *)((char *)this + 0x18) = value;
    return (unsigned short)(*(float *)((char *)this + 0x18) * 255.0f);
}

// FUNCTION: GAME 0x005b3500
unsigned short RHSoundGeometryView::FUN_005b3500()
{
    float value = *(float *)((char *)this + 0x1c);
    return (unsigned short)(value * 255.0f);
}

void RHSound::Emit(SBFile &file, std::string &name, RHSoundChannelSettings &settings)
{
    unsigned long driver;
    FUN_005a6520(driver);
    FUN_005a67b0(driver);
    InitializeSound(0, false, name);
    FUN_005a6f90();
    RHSoundSettings sound;
    FUN_005a72c0(sound, settings, 0);
    FUN_005a7410(0, settings);
    InitializeSoundEngine(name);
    Activate(0, false);
    ApplySoundSettings();
    GetStreamRelativePosition();
    FUN_005a8420(0);
    FUN_005a8880(0);
    FUN_005a88a0(0);
    PlayJingle(0);
    OpenStream(name, m_270, false, 0);
    FUN_005a9040(0, 0, 0);
    FUN_005a90d0(m_270, m_274);
    FUN_005a9170(0);
    FUN_005a9420();
    PlayDialog(name);
    FUN_005a99b0();
    FUN_005a99c0();
    IsDialogFinished();
    GetDialogVolume();
    CloseDialog();
    RHsampleCacheStats stats[4];
    int count;
    GetCacheStats(stats, count);
    Serialize(file);
    FUN_005a71f0(0);
    RHSoundPendingData pending;
    FUN_005a93e0(pending);
    FUN_005a9400(sound);
    FUN_005a9380();
    m_138.FUN_005b34e0();
    m_138.FUN_005b3500();
}
