#pragma once

#include <windows.h>
#include <map>
#include <string>

#include "RagnarokServer/shared/N3Inter.h"
#include "RagnarokServer/shared/N3Object.h"

class CMemorialDungeonReservedPlayer {
public:
  /* 0004 */ std::string m_Name;
  /* 001C */ std::string m_PartyName;
  /* 0034 */ unsigned long m_hPartyID;
  /* 0038 */ std::string m_MemorialDungeonName;
  /* 0050 */ bool m_bCreated;
  /* 0054 */ int m_Queue;
  /* 0058 */ unsigned long m_ReserveTime;
  /* 005C */ unsigned long m_LastNotifyTime;
  /* 0060 */ int m_ZSID;

  CMemorialDungeonReservedPlayer(const int in_ZSID, const int in_Queue, const std::string in_MemorialDungeonName, const std::string in_Name,
                                const unsigned long in_hPartyID, const std::string in_PartyName);
  virtual ~CMemorialDungeonReservedPlayer();
};

class CMemorialDungeon : public N3Object, public N3Inter {
public:
  class CPlayer {
  public:
    /* 0004 */ unsigned long m_AID;
    /* 0008 */ unsigned long m_GID;

    virtual ~CPlayer();
  };

  /* 000C */ char unknown_000C[8];
  /* 0014 */ bool m_bOK;
  /* 0018 */ char unknown_0018[0x38];
  /* 0050 */ std::string m_Name;
  /* 0068 */ std::string m_PartyName;
  /* 0080 */ unsigned long m_hPartyID;
  /* 0084 */ std::string m_MemorialDungeonName;
  /* 009C */ unsigned long m_MemorialDungeonID;
  /* 00A0 */ int m_ZSID;
  /* 00A4 */ unsigned long m_DestroyTime;
  /* 00A8 */ std::string m_MapName;
  /* 00C0 */ int unknown_00C0;
  /* 00C4 */ int unknown_00C4;
  /* 00C8 */ int unknown_00C8;
  /* 00CC */ int m_RequestZSID;
  /* 00D0 */ int m_State;
  /* 00D4 */ unsigned int m_MaxPlayer;
  /* 00D8 */ std::map<unsigned long, CPlayer> m_Players;
  /* 00E0 */ std::map<unsigned long, unsigned long> unknown_00E0;
  /* 00E8 */ void* unknown_00E8;
  /* 00EC */ int unknown_00EC;

  CMemorialDungeon(const std::string in_MemorialDungeonName, const std::string in_Name, const unsigned long in_hPartyID,
                   const std::string in_PartyName, const unsigned long in_MemorialDungeonID, const int in_ZSID);
  virtual ~CMemorialDungeon();

  virtual void Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam);

  // INLINED
  bool isOK() const {
    return m_bOK;
  }
  std::string GetName();
  std::string fn_01280();
  std::string fn_01515();
  unsigned long fn_01524(const int in_Type);
  void fn_01516(unsigned long* in_pAID, unsigned long* in_pGID);
  void fn_01517(const unsigned long in_AID);
  void fn_01518(const unsigned long in_GID, const unsigned long in_AID);
  void fn_01519();
};
