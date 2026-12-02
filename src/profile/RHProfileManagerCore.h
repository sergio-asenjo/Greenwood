#ifndef RHPROFILEMANAGERCORE_H
#define RHPROFILEMANAGERCORE_H

#include <list>
#include <vector>
#include "RHProfileArrayStorage.h"
#include <string>
#include "RHBow.h"

class SBFile;
class RHCharacterProfile;
class RHHtHWeaponProfile;
class RHMissionProfile;
class RHSoldierProfile;
struct RHCivilianProfile;

template <class T>
struct RHProfileArray : public RHProfileArrayStorage<T>
{
    explicit RHProfileArray(const std::allocator<T> &allocator = std::allocator<T>())
        : RHProfileArrayStorage<T>(allocator) {}
    ~RHProfileArray()
    {
        DestroyRange(m_first, m_last);
        m_allocator.deallocate(m_first, m_first == 0 ? 0 : m_end - m_first);
        m_first = 0;
        m_last = 0;
        m_end = 0;
    }
    void RemoveAll();
    void InsertLast(const T &value);
};

// VTABLE: GAME 0x00679be0
class RHProfileManager
{
public:
    RHProfileManager();
    explicit RHProfileManager(const char *directory);
    virtual ~RHProfileManager();
    RHCharacterProfile *FUN_0056d5d0(const std::string &name);
    bool SerializeShootWeapon(SBFile &file);
    void AddWarning(char *format, ...);
    void FUN_00564bf0(const char *name);
    void ImportCivilians(char *name);
    void FUN_0056a310(const char *name);
    void FUN_00565c10(const char *name);
    void ImportMissions(char *name);
    unsigned long ConvertToMissionID(const std::string &value, unsigned long line, unsigned long column);
    RHCharacterProfile *ConvertToCharacterProfile(const std::string &value);
    bool ConvertToYesNo(const std::string &value, unsigned long line, unsigned long column);
    unsigned ConvertToMissionType(const std::string &value, unsigned long line, unsigned long column);
    unsigned ConvertToMissionLocation(const std::string &value, unsigned long line, unsigned long column);
    void ImportHandToHandWeapon(char *name);
    void ImportSoldiers(char *name);
    bool SerializeHandToHandWeapon(SBFile &file);
    bool SerializeCivilians(SBFile &file);
    bool SerializeCharacters(SBFile &file);
    bool SerializeSoldiers(SBFile &file);
    bool SerializeMissions(SBFile &file);
    void FUN_00564e60(SBFile &file);
    void ImportBeamMes(RHMissionProfile *profile);
    RHMissionProfile *AddForcedMission(const std::string &first, const std::string &second, const std::string &third);
    bool SerializeProfilePointer(SBFile &file, const RHHtHWeaponProfile *&profile) const;
    bool SerializeProfilePointer(SBFile &file, RHMissionProfile *&profile) const;
    bool SerializeProfilePointer(SBFile &file, const RHBow::Profile *&profile) const;
    bool SerializeProfilePointer(SBFile &file, const RHCharacterProfile *&profile) const;

    int GetProfileIndex(const RHHtHWeaponProfile *profile) const;
    int GetProfileIndex(const RHMissionProfile *profile) const;
    int GetProfileIndex(const RHBow::Profile *profile) const;
    int GetProfileIndex(const RHCharacterProfile *profile) const;
    int FUN_0056cef0(const RHCharacterProfile *profile) const;

    void Emit(SBFile &file);

    std::list<std::string> m_warnings;
    RHProfileArray<RHCharacterProfile *> m_characters;
    RHProfileArray<RHSoldierProfile *> m_soldiers;
    RHProfileArray<RHHtHWeaponProfile *> m_handToHand;
    RHProfileArray<RHBow::Profile *> m_shoot;
    RHProfileArray<RHMissionProfile *> m_missions;
    std::vector<RHCivilianProfile *> m_civilians;
};

extern RHProfileManager *g_unk0x6c0e84;

#endif
