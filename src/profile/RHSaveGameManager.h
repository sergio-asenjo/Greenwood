#ifndef RHSAVEGAMEMANAGER_H
#define RHSAVEGAMEMANAGER_H

#include "RHSaveGame.h"
#include "SBVectorInsert.h"

template <class T>
T *copy(T *first, T *last, T *dest)
{
    for (; first != last; ++dest, ++first)
        *dest = *first;
    return dest;
}

namespace std {
template<> void vector<RHSaveGame *>::insert(RHSaveGame **, unsigned, RHSaveGame *const &);
}

// VTABLE: GAME 0x00679be8
class RHSaveGameManager
{
public:
    RHSaveGameManager();
    ~RHSaveGameManager();
    virtual std::string GetSaveGameDirectory() const = 0;
    bool Serialize(SBFile &file);
    void Emit(SBFile &file);

    int m_04;
    std::vector<RHSaveGame *> m_saveGames;

    std::string GetNextSaveGameFileName();
    unsigned long CreateSaveGame(const std::wstring &name);
    RHSaveGame *GetSaveGame(unsigned long index) const;
    unsigned long GetSaveGameCount() const;
    void RemoveSaveGame(unsigned long index);
    void RemoveSaveGameFile(const RHSaveGame *saveGame);
    void SortSaveGames();
    void FUN_0056f700(RHSaveGame *source, RHSaveGame *target, const std::wstring &text);
    RHSaveGame *FUN_0056f730(const std::wstring &text, const std::string &fileName);
    RHSaveGame *FUN_0056fb70(const std::string &fileName);

    static std::string sSaveGameFileContinue;
    static std::string sSaveGameFileExQuick;
    static std::string sSaveGameFileQuick;
    static std::string sSaveGameFileRestart;
    static std::string sSaveGameFileSherwood;
};

void RHSerializeName(SBFile &file, const char *name);

#endif
