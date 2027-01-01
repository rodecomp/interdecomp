#pragma once

#include <windows.h>
#include <string>

#include "RagnarokServer/InterServer/Memorial_Dungeon/MemorialDungeon.h"
#include "RagnarokServer/InterServer/Memorial_Dungeon/N2DualKeyMap.h"

extern unsigned long g_memorialDungeonSeq;

class CMemorialDungeonMgr {
private:
  static CMemorialDungeonMgr* m_cpSelf;

  /* 0004 */ bool m_bOK;
  /* 0005 */ bool m_bConfig;
  /* 0008 */ unsigned long m_LastTime;
  /* 000C */ N2DualKeyMap<unsigned long, unsigned int, CMemorialDungeon*> m_Dungeons;
  /* 0020 */ N2DualKeyMap<unsigned long, unsigned long, CMemorialDungeonReservedPlayer> m_ReservedPlayers;

  CMemorialDungeonMgr();
  virtual ~CMemorialDungeonMgr();

  void CommandMemorialDungeonDestroy(const unsigned long in_hPartyID);
  void CommandSubscriptionCancel(const unsigned long in_hPartyID);
  bool Init();

public:
  static bool CreateInstance();
  static void DestroyInstance();
  // INLINED
  static CMemorialDungeonMgr* GetObj() {
    return m_cpSelf;
  }
  // INLINED
  bool isOK() const {
    return m_bOK;
  }

  void Command(const unsigned long in_hPartyID, const int in_Type);
  int Create(CMemorialDungeonReservedPlayer& in_ReservedPlayer);
  void CreateResult(const unsigned long in_hPartyID, const bool in_bSuccess);
  void Destroy();
  void DisconnectZSvr(const int in_ZSID);
  bool Exist(const unsigned long in_MemorialDungeonID);
  void SendMemorialDungeonList(const int in_ZSID, const unsigned int& in_Time);
  void NotifyQueue();
  void PlayerEnter(const unsigned long in_hPartyID, const unsigned long in_AID, const unsigned long in_GID, const std::string in_MapName);
  void PlayerLeave(const unsigned long in_AID, const unsigned long in_GID, const std::string in_Name);
  void PlayerJoin(const int in_ZSID, const unsigned long in_AID, const unsigned long in_GID, const unsigned long in_hPartyID,
                const std::string in_MapName);
  void RequestDestroy(const unsigned long in_MemorialDungeonID);
  void PlayerKick(const unsigned long in_MemorialDungeonID, const unsigned long in_GID, const unsigned long in_AID);
  void Update();
  void Subscription(const int in_ZSID, const unsigned long in_MasterGID, const unsigned long in_AID, const std::string in_MemorialDungeonName,
                    const std::string in_Name, const unsigned long in_hPartyID, const std::string in_PartyName);
  void Visa(const int in_unknown_0002, const unsigned long in_AID, const unsigned long in_hPartyID);
  bool IsReserved(const unsigned long in_hPartyID);
};
