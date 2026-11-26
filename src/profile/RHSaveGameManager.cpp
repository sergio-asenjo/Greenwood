// RHSaveGameManager.cpp — translation unit with __FILE__ evidence at 0x0056ff10
// ("P:\Robin Hood\RHsavegamemanager.cpp", symbols/functions-by-file.tsv).
//
// BINDING (0x0056ff10 -> RHSaveGameManager::Serialize(SBFile&)):
//   - TU:     rhsavegamemanager.cpp (embedded __FILE__ string 0x006b2314).
//   - Class:  RHSaveGameManager (symbols/oracle-correlation.tsv:
//             rhsavegamemanager -> class RHSaveGameManager, 27 methods).
//   - Method: RHSaveGameManager::Serialize(SBFile&) (symbols/mac-RH.txt).
//   - Signals:
//       * the first act writes the tag "RHSaveGameManager" (string 0x006b2374)
//         via RHSerializeName;
//       * a __thiscall(SBFile&) with an EH frame (new/delete below);
//       * the body drives a vector<RHSaveGame*> at this+0x8: it deletes every
//         element, clears the array (inlined erase/copy), reads a count and
//         re-creates that many RHSaveGame objects on load, then serialises every
//         element through RHSaveGame::Serialize.

#include "SBNullstr.h"
#include "RHSaveGameManager.h"
#include <vector>
#include <algorithm>

extern "C" __declspec(dllimport) int __stdcall DeleteFileA(const char *);

#include "RHGameSaveCalls.h"

// SIZE 0x48
struct RHSaveGameStrings
{
    char m_00[0x08];       // 0x00
    std::string m_08;      // 0x08
    std::string m_18;      // 0x18
    std::wstring m_28;     // 0x28
    char m_38[0x10];       // 0x38
};

void RHSaveGameManager::Emit(SBFile &file)
{
    GetNextSaveGameFileName();
    CreateSaveGame(std::wstring());
    GetSaveGame(0);
    GetSaveGameCount();
    RemoveSaveGame(0);
    Serialize(file);
}

// FUNCTION: GAME 0x0056f600
RHSaveGameManager::RHSaveGameManager() : m_04(0)
{
}

// FUNCTION: GAME 0x0056f620
RHSaveGameManager::~RHSaveGameManager()
{
    RHSaveGame **it;
    for (it = m_saveGames.begin(); it != m_saveGames.end(); ++it)
        delete (RHSaveGameStrings *)*it;
    m_saveGames.erase(m_saveGames.begin(), m_saveGames.end());
}

// FUNCTION: GAME 0x0056f700
void RHSaveGameManager::FUN_0056f700(RHSaveGame *source, RHSaveGame *target, const std::wstring &text)
{
    target->CopyFiles(source);
    target->SetText(text);
}

// FUNCTION: GAME 0x0056f730
RHSaveGame *RHSaveGameManager::FUN_0056f730(const std::wstring &text, const std::string &fileName)
{
    RHSaveGame *saveGame = FUN_0056fb70(fileName);
    if (!saveGame)
    {
        saveGame = new RHSaveGame(this, fileName, text);
        m_saveGames.push_back(saveGame);
    }
    saveGame->SetText(text);
    return saveGame;
}

// FUNCTION: GAME 0x0056f940
unsigned long RHSaveGameManager::CreateSaveGame(const std::wstring &name)
{
    RHSaveGame *saveGame = new RHSaveGame(this, GetNextSaveGameFileName(), name);
    SBVectorAppend(m_saveGames, saveGame);
    return m_saveGames.size() - 1;
}

// FUNCTION: GAME 0x0056fa30
std::string RHSaveGameManager::GetNextSaveGameFileName()
{
    char name[256];
    sprintf(name,
        // STRING: GAME 0x006b2364
        "Savegame_%03i", m_04++);
    return std::string(name);
}

// FUNCTION: GAME 0x0056fb30
RHSaveGame *RHSaveGameManager::GetSaveGame(unsigned long index) const
{
    return m_saveGames.at(index);
}

// FUNCTION: GAME 0x0056fb70
RHSaveGame *RHSaveGameManager::FUN_0056fb70(const std::string &fileName)
{
    RHSaveGame *saveGame = 0;
    std::string path = GetSaveGameDirectory() + "\\" + fileName;
    RHSaveGame **it;
    for (it = m_saveGames.begin(); it != m_saveGames.end(); ++it)
    {
        if ((*it)->FUN_0056e5d0() == path)
        {
            saveGame = *it;
            break;
        }
    }
    return saveGame;
}

// FUNCTION: GAME 0x0056fd00
unsigned long RHSaveGameManager::GetSaveGameCount() const
{
    return m_saveGames.size();
}

// Parked: carried index and receiver use different registers from the target.
// STUB: GAME 0x0056fd20
void RHSaveGameManager::RemoveSaveGame(unsigned long index)
{
    std::vector<RHSaveGame *> &games = m_saveGames;
    RemoveSaveGameFile(*(index + games.begin()));
    delete *(index + games.begin());
    games.erase(games.begin() + index);
}

// FUNCTION: GAME 0x0056fe30
void RHSaveGameManager::RemoveSaveGameFile(const RHSaveGame *saveGame)
{
    std::string name = saveGame->FUN_0056e5d0();
    std::string settingsName = ((RHGameSaveCalls *)saveGame)->FUN_0056e6b0();
    DeleteFileA(name.c_str());
    DeleteFileA(settingsName.c_str());
}

// FUNCTION: GAME 0x0056ff10
bool RHSaveGameManager::Serialize(SBFile &file)
{
    std::vector<RHSaveGame *> &list = m_saveGames;
    unsigned int count = list.size();

    // STRING: GAME 0x6b2374
    RHSerializeName(file, "RHSaveGameManager");

    if (file.Access(&m_04, 4) < 0)
    {
        SBString *err = file.GetError();
        const char *reason = err->m_chars ? err->m_chars : "";
        SBAssert(0,
                 // STRING: GAME 0x6b2314
                 "P:\\Robin Hood\\RHsavegamemanager.cpp",
                 0x149,
                 "Serialize failed reason is %s",
                 reason);
        return false;
    }
    if (file.Access(&count, 4) < 0)
    {
        SBString *err = file.GetError();
        const char *reason = err->m_chars ? err->m_chars : "";
        SBAssert(0,
                 "P:\\Robin Hood\\RHsavegamemanager.cpp",
                 0x14a,
                 "Serialize failed reason is %s",
                 reason);
        return false;
    }

    if (file.m_bLoading)
    {
        RHSaveGame **it;
        for (it = list.begin(); it != list.end(); ++it)
        {
            RHSaveGame *p = *it;
            if (p)
                delete p;
        }
        list.erase(list.begin(), list.end());
        while (count != 0)
        {
            SBVectorAppend(list, new RHSaveGame(this));
            --count;
        }
    }

    RHSaveGame **it;
    for (it = m_saveGames.begin(); it != m_saveGames.end(); ++it)
        (*it)->Serialize(file);

    return true;
}

bool FUN_00570320(const RHSaveGame *first, const RHSaveGame *second);

// FUNCTION: GAME 0x005700d0
void RHSaveGameManager::SortSaveGames()
{
    std::sort(m_saveGames.begin(), m_saveGames.end(), FUN_00570320);
}

// TEMPLATE: GAME 0x00570360
// ?_Xran@?$vector@PAVRHSaveGame@@V?$allocator@PAVRHSaveGame@@@std@@@std@@IBEXXZ

// TEMPLATE: GAME 0x00570470
// ?_Sort@std@@YAXPAPAVRHSaveGame@@0P6A_NPBV2@1@Z0@Z
