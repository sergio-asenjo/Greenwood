#include "SBNullstr.h"
#include "RHProfileManager.h"
#include "RHMissionProfile.h"
#include "RHActorProfiles.h"
#include "RHProfileFile.h"
#include <algorithm>

template<class T>
void RHProfileArrayStorage<T>::Insert(T *position, unsigned count, const T &value)
{
    if ((unsigned)(m_end - m_last) < count) {
        unsigned capacity = GetSize() + (count < GetSize() ? GetSize() : count);
        T *storage = m_allocator.allocate(capacity, (void *)0);
        T *destination = RHProfileConstructCopy(m_first, position, storage);
        RHProfileConstructFill(destination, count, value);
        RHProfileConstructCopy(position, m_last, destination + count);
        RHProfileDestroy(m_first, m_last);
        m_allocator.deallocate(m_first, m_end - m_first);
        m_end = storage + capacity;
        m_last = storage + GetSize() + count;
        m_first = storage;
    } else if ((unsigned)(m_last - position) < count) {
        RHProfileConstructCopy(position, m_last, position + count);
        RHProfileConstructFill(m_last, count - (m_last - position), value);
        std::fill(position, m_last, value);
        m_last += count;
    } else if (count > 0) {
        RHProfileConstructCopy(m_last - count, m_last, m_last);
        std::copy_backward(position, m_last - count, m_last);
        std::fill(position, position + count, value);
        m_last += count;
    }
}

// TEMPLATE: GAME 0x004582d0 FOLDED
// ?Insert@?$RHProfileArrayStorage@K@@QAEXPAKIABK@Z
template class RHProfileArrayStorage<unsigned long>;
// TEMPLATE: GAME 0x004582d0 FOLDED
// ?Insert@?$RHProfileArrayStorage@PAVRHCharacterProfile@@@@QAEXPAPAVRHCharacterProfile@@IABQAV2@@Z
template class RHProfileArrayStorage<RHCharacterProfile *>;
// TEMPLATE: GAME 0x004582d0 FOLDED
// ?Insert@?$RHProfileArrayStorage@PAVRHSoldierProfile@@@@QAEXPAPAVRHSoldierProfile@@IABQAV2@@Z
template class RHProfileArrayStorage<RHSoldierProfile *>;
// TEMPLATE: GAME 0x004582d0 FOLDED
// ?Insert@?$RHProfileArrayStorage@PAVRHHtHWeaponProfile@@@@QAEXPAPAVRHHtHWeaponProfile@@IABQAV2@@Z
template class RHProfileArrayStorage<RHHtHWeaponProfile *>;
// TEMPLATE: GAME 0x004582d0 FOLDED
// ?Insert@?$RHProfileArrayStorage@PAUProfile@RHBow@@@@QAEXPAPAUProfile@RHBow@@IABQAU23@@Z
template class RHProfileArrayStorage<RHBow::Profile *>;
// TEMPLATE: GAME 0x004582d0 FOLDED
// ?Insert@?$RHProfileArrayStorage@PAVRHMissionProfile@@@@QAEXPAPAVRHMissionProfile@@IABQAV2@@Z
template class RHProfileArrayStorage<RHMissionProfile *>;
// TEMPLATE: GAME 0x004582d0 FOLDED
// ?Insert@?$RHProfileArrayStorage@PAURHCivilianProfile@@@@QAEXPAPAURHCivilianProfile@@IABQAU2@@Z
template class RHProfileArrayStorage<RHCivilianProfile *>;

// TEMPLATE: GAME 0x0059fba0 FOLDED
// ??0?$RHMissionArray@PAVRHCharacterProfile@@@@QAE@ABV?$allocator@PAVRHCharacterProfile@@@std@@@Z
template<> RHMissionArray<RHCharacterProfile *>::RHMissionArray(const std::allocator<RHCharacterProfile *> &allocator)
    : RHProfileArrayStorage<RHCharacterProfile *>(allocator)
{
}

// TEMPLATE: GAME 0x0059fba0 FOLDED
// ??0?$RHMissionArray@K@@QAE@ABV?$allocator@K@std@@@Z
template<> RHMissionArray<unsigned long>::RHMissionArray(const std::allocator<unsigned long> &allocator)
    : RHProfileArrayStorage<unsigned long>(allocator)
{
}

// TEMPLATE: GAME 0x00401ee0 FOLDED
// ?_Tidy@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@AAEX_N@Z

// TEMPLATE: GAME 0x00401ee0 FOLDED
// ?FUN_00401ee0@RHProfileText@@QAEX_N@Z
void RHProfileText::FUN_00401ee0(bool release)
{
    if (release && m_chars != 0)
    {
        unsigned char *reference = (unsigned char *)m_chars - 1;
        if (*reference != 0 && *reference != 255)
            --*reference;
        else
            operator delete(reference);
    }
    m_chars = 0;
    m_size = 0;
    m_capacity = 0;
}

// TEMPLATE: GAME 0x0059fba0 FOLDED
// ??0RHProfileString@@QAE@ABV?$allocator@D@std@@@Z
RHProfileString::RHProfileString(const std::allocator<char> &allocator) : std::basic_string<char>(allocator) {}
void RHProfileText::FUN_00401ce0(const std::string &, unsigned int, unsigned int) {}





bool RHProfileText::FUN_00402280(unsigned int, bool) { return false; }
RHProfileText operator+(const RHProfileText &, const RHProfileText &) { return RHProfileText(); }
RHProfileFile::RHProfileFile() {}
RHProfileFile::~RHProfileFile() {}
int RHProfileFile::FUN_005f5090(const RHProfileText &, int) { return -1; }
