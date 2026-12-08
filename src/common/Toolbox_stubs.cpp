#include "SBNullstr.h"
#include "Toolbox.h"

// FUNCTION: GAME 0x00611aa0
void SBPictureSixteen::SerializeHeader(SBFile &file, SBPictureSixteenHeader &header)
{
    file.Access(&header.m_width, 2);
    file.Access(&header.m_height, 2);
    file.Access(&header.m_compression, 4);
    file.Access(&header.m_size, 4);
}

// FUNCTION: GAME 0x006114c0
SBPictureSixteen::SBPictureSixteen()
{
    m_compression = 2;
}

// FUNCTION: GAME 0x006114e0
void *SBPicture::FUN_006114e0()
{
    return m_14;
}

// FUNCTION: GAME 0x006114f0
unsigned int SBPicture::FUN_006114f0()
{
    return m_1c;
}

// FUNCTION: GAME 0x00611520
unsigned short SBPicture::FUN_00611520()
{
    return m_24;
}

// FUNCTION: GAME 0x00611530
int SBPicture::FUN_00611530()
{
    return m_1c != 0;
}

// SYNTHETIC: GAME 0x00611540
// SBPictureSixteen::`scalar deleting destructor'

// FUNCTION: GAME 0x00611560
SBPictureSixteen::~SBPictureSixteen()
{
}

int RHUnk005f4fc0::FUN_005f5090(const RHProfileText &, int) { return 0; }
// FUNCTION: GAME 0x005e3070
void ToolboxChunks::FUN_005e3070() { _Buyback(); }
// LIBRARY: GAME 0x005e2ea0
// ?substr@?$basic_string@GU?$char_traits@G@std@@V?$allocator@G@2@@std@@QBE?AV12@II@Z

// TEMPLATE: GAME 0x005e31d0 FOLDED
// ?_Growmap@?$deque@UToolboxChunk@@V?$allocator@UToolboxChunk@@@std@@@std@@IAEPAPAUToolboxChunk@@I@Z
// TEMPLATE: GAME 0x0053dca0 FOLDED
// ??0const_iterator@?$deque@UToolboxChunk@@V?$allocator@UToolboxChunk@@@std@@@std@@QAE@XZ

// TEMPLATE: GAME 0x0053e080 FOLDED
// ??0?$ToolboxDequeIterator@UToolboxChunk@@@@QAE@PAUToolboxChunk@@PAPAU1@@Z
template <class T>
ToolboxDequeIterator<T>::ToolboxDequeIterator(T *next, T **map)
    : m_first(*map), m_last(*map + (4096 < sizeof(T) ? 1 : 4096 / sizeof(T))), m_next(next), m_map(map) {}

template struct ToolboxDequeIterator<ToolboxChunk>;
