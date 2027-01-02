#pragma once

#include <windows.h>
#include <map>
#include <string>

#include "RagnarokServer/shared/N3Inter.h"
#include "RagnarokServer/shared/N3MessageQueue.h"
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
  CMemorialDungeonReservedPlayer(const CMemorialDungeonReservedPlayer& in_Other);
  virtual ~CMemorialDungeonReservedPlayer();
};

class CMemorialDungeon : public N3Object, public N3Inter {
public:
  class CPlayer {
  public:
    /* 0004 */ unsigned long m_AID;
    /* 0008 */ unsigned long m_GID;

    // INLINED
    CPlayer(const unsigned long in_GID, const unsigned long in_AID) : m_AID(in_AID), m_GID(in_GID) {
    }
    // OFFSET: 0x0042D215
    // FUNCTION: fn_01510
    virtual ~CPlayer() {
    }
  };

  class CMapInfo {
  public:
    /* 0000 */ bool m_bCreated;
    /* 0004 */ int m_MapType;

    // INLINED
    CMapInfo(const int in_MapType) : m_bCreated(false), m_MapType(in_MapType) {
    }
  };

  enum enumState {
    STATE_CREATE = 0,
    STATE_RUN = 1,
    STATE_DESTROY = 2,
    STATE_DESTROYED = 3,
  };

  enum enumTimer {
    TIMER_LIVE_TIME = 0,
    TIMER_NO_PLAYER = 1,
  };

  typedef void (CMemorialDungeon::*MESSAGEHANDLER)(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam);
  typedef std::map<std::string, CMapInfo> MAPCONTAINER;
  typedef std::map<unsigned long, CPlayer> PLAYERCONTAINER;
  typedef PLAYERCONTAINER::iterator PLAYERCONTAINERITOR;
  typedef std::multimap<unsigned int, int> TIMERCONTAINER;
  typedef TIMERCONTAINER::iterator TIMERCONTAINERITOR;

  /* 000C */ MAPCONTAINER m_Maps;
  /* 0014 */ bool m_bOK;
  /* 0018 */ N3MessageQueue m_MessageQueue;
  /* 0050 */ std::string m_MemorialDungeonName;
  /* 0068 */ std::string m_Name;
  /* 0080 */ unsigned long m_hPartyID;
  /* 0084 */ std::string m_PartyName;
  /* 009C */ int m_MemorialDungeonID;
  /* 00A0 */ int m_ZSID;
  /* 00A4 */ unsigned long m_DestroyTime;
  /* 00A8 */ std::string m_MapName;
  /* 00C0 */ int m_EnterX;
  /* 00C4 */ int m_EnterY;
  /* 00C8 */ int m_LiveTimeMinute;
  /* 00CC */ int m_RequestZSID;
  /* 00D0 */ int m_State;
  /* 00D4 */ unsigned int m_MaxPlayer;
  /* 00D8 */ PLAYERCONTAINER m_Players;
  /* 00E0 */ TIMERCONTAINER m_Timers;
  /* 00E8 */ MESSAGEHANDLER m_MessageHandler;

  CMemorialDungeon(const std::string in_MemorialDungeonName, const std::string in_Name, const unsigned long in_hPartyID,
                   const std::string in_PartyName, const int in_ZSID, const int in_RequestZSID);
  virtual ~CMemorialDungeon();

  virtual void Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam);

  // INLINED
  bool isOK() const {
    return m_bOK;
  }
  // INLINED
  unsigned long GetPartyID() const {
    return m_hPartyID;
  }
  // INLINED
  int GetRequestZSID() const {
    return m_RequestZSID;
  }
  std::string GetName();
  std::string GetMemorialDungeonName();
  std::string GetPartyName();
  unsigned long GetTimerTime(const int in_Type);
  void PlayerEnter(const unsigned long in_GID, const unsigned long in_AID);
  void PlayerLeave(const unsigned long in_GID, const unsigned long in_AID);
  void PlayerKick(const unsigned long in_AID, const unsigned long in_GID);
  void Process();

private:
  void ProcessCreate(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam);
  void ProcessDestroy(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam);
  void ProcessRun(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam);
  void InsertTimer(const unsigned int in_Time, const int in_Type);
  void ProcessTimer();
};

static_assert(sizeof(CMemorialDungeon) == 0xF0, "");
