#pragma once

#include <map>
#include <string>

#include "RagnarokServer/shared/N3Inter.h"
#include "RagnarokServer/shared/N3MessageQueue.h"
#include "RagnarokServer/shared/N3Object.h"

class CInstantMap : public N3Object, public N3Inter {
private:
  enum enumState {
    STATE_CREATE_WAIT = 0,
    STATE_DESTROYED = 1,
    STATE_RUN = 2,
    STATE_DESTROY_WAIT = 3,
    STATE_DESTROY = 4,
  };

  enum enumTimer {
    TIMER_DESTROY_WAIT = 0,
    TIMER_CREATE_WAIT = 1,
  };

  typedef void (CInstantMap::*MESSAGEHANDLER)(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam);
  typedef std::multimap<unsigned int, int> TIMERCONTAINER;
  typedef TIMERCONTAINER::iterator TIMERCONTAINERITOR;

  /* 000C */ bool m_bOK;
  /* 0010 */ const int m_ZSID;
  /* 0014 */ const int m_MapType;
  /* 0018 */ const std::string m_MapName;
  /* 0030 */ int m_MapID;
  /* 0034 */ const unsigned int m_ParentID;
  /* 0038 */ unsigned int m_CreateIndex;
  /* 003C */ N3MessageQueue m_MessageQueue;
  /* 0074 */ int m_State;
  /* 0078 */ TIMERCONTAINER m_Timers;
  /* 0080 */ MESSAGEHANDLER m_MessageHandler;

public:
  CInstantMap(const unsigned int in_ParentID, const int in_ZSID, const std::string in_MapName, const int in_MapType, const unsigned int in_Param);
  virtual ~CInstantMap();
  virtual void Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam);
  void Process();
  // INLINED
  bool isOK() const {
    return m_bOK;
  }
  // INLINED
  bool isRun() const {
    return m_State == STATE_RUN;
  }
  // INLINED
  bool isDestroy() const {
    return m_State == STATE_DESTROY;
  }
  // INLINED
  int GetZSID() const {
    return m_ZSID;
  }
  // INLINED
  int GetMapType() const {
    return m_MapType;
  }
  // OFFSET: 0x00434987
  // FUNCTION: fn_01767
  std::string GetMapName() const {
    return m_MapName;
  }
  // INLINED
  int GetMapID() const {
    return m_MapID;
  }
  // INLINED
  unsigned int GetCreateIndex() const {
    return m_CreateIndex;
  }

private:
  static void BroadcastAdd(int in_ZSID, int in_MapID, int in_MapType, std::string in_MapName, bool in_bPlayerEnter);
  static void BroadcastPlayerEnter(int in_MapID, bool in_bPlayerEnter);
  static void BroadcastRemove(int in_ZSID, int in_MapID, std::string in_MapName);

  void ProcessRun(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam);
  void ProcessCreate(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam);
  void InsertTimer(const unsigned int in_Time, const int in_Type);
  void ProcessTimer();
  void DeleteTimer(const int in_Type);
};

static_assert(sizeof(CInstantMap) == 0x88, "");
