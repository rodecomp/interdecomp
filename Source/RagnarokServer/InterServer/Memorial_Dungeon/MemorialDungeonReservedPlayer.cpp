#include <windows.h>
#include <timeapi.h>
#include <string>

#include "RagnarokServer/InterServer/Memorial_Dungeon/MemorialDungeon.h"

// OFFSET: 0x00431317
// FUNCTION: fn_01638
CMemorialDungeonReservedPlayer::CMemorialDungeonReservedPlayer(const int in_ZSID, const int in_Queue, const std::string in_MemorialDungeonName,
                                                               const std::string in_Name, const unsigned long in_hPartyID,
                                                               const std::string in_PartyName)
    : m_Name(in_MemorialDungeonName),
      m_PartyName(in_Name),
      m_hPartyID(in_hPartyID),
      m_MemorialDungeonName(in_PartyName),
      m_bCreated(false),
      m_Queue(in_Queue),
      m_ReserveTime(timeGetTime()),
      m_LastNotifyTime(timeGetTime()),
      m_ZSID(in_ZSID) {
}

// OFFSET: 0x004313D0
// FUNCTION: fn_01639
CMemorialDungeonReservedPlayer::~CMemorialDungeonReservedPlayer() {
}
