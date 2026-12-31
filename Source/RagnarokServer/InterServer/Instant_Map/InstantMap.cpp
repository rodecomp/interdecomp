#include <windows.h>
#include <cstring>
#include <ctime>
#include <map>
#include <string>
#include <tuple>

#include "RagnarokServer/shared/N3Inter.h"
#include "RagnarokServer/shared/N3MessageMgr.h"
#include "RagnarokServer/shared/N3MessageQueue.h"
#include "RagnarokServer/shared/N3Object.h"
#include "RagnarokServer/shared/NCriticalErrorLog.h"

#pragma pack(push, 1)
struct PACKET_IZ_INSTANTMAP_ADD {
  /* 0000 */ short PacketType;
  /* 0002 */ int ZSID;
  /* 0006 */ char MapName[16];
  /* 0016 */ int MapID;
  /* 001A */ int MapType;
  /* 001E */ bool PlayerEnter;
};

struct PACKET_IZ_INSTANTMAP_REMOVE {
  /* 0000 */ short PacketType;
  /* 0002 */ int ZSID;
  /* 0006 */ int MapID;
  /* 000A */ char MapName[16];
};

struct PACKET_IZ_INSTANTMAP_PLAYER_ENTER {
  /* 0000 */ short PacketType;
  /* 0002 */ int MapID;
  /* 0006 */ bool PlayerEnter;
};
#pragma pack(pop)

static_assert(sizeof(PACKET_IZ_INSTANTMAP_ADD) == 0x1F, "");
static_assert(sizeof(PACKET_IZ_INSTANTMAP_REMOVE) == 0x1A, "");
static_assert(sizeof(PACKET_IZ_INSTANTMAP_PLAYER_ENTER) == 0x07, "");

class CZsvrMgr {
  static CZsvrMgr* m_cpSelf;

public:
  // INLINED
  static CZsvrMgr* GetObj() {
    return m_cpSelf;
  }

  void fn_00622(short length, void* buffer);
  void fn_00632(int in_ZSID, std::string in_MapName);
};

void fn_01743(int in_ZSID, int in_MapID, std::string in_MapName);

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
  /* 0038 */ int m_CreateIndex;
  /* 003C */ N3MessageQueue m_MessageQueue;
  /* 0074 */ int m_State;
  /* 0078 */ TIMERCONTAINER m_Timers;
  /* 0080 */ MESSAGEHANDLER m_MessageHandler;

public:
  CInstantMap(const unsigned int in_ParentID, const int in_ZSID, const std::string in_MapName, const int in_MapType, const unsigned int in_Param);
  virtual ~CInstantMap();
  virtual void Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam);
  void Process();

private:
  static void BroadcastAdd(int in_ZSID, int in_MapID, int in_MapType, std::string in_MapName, bool in_bPlayerEnter);
  static void BroadcastPlayerEnter(int in_MapID, bool in_bPlayerEnter);
  static void BroadcastRemove(int in_ZSID, int in_MapID, std::string in_MapName);

  void fn_01735(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam);
  void fn_01736(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam);
  void InsertTimer(const unsigned int in_Time, const int in_Type);
  void ProcessTimer();
};

// OFFSET: 0x00433B71
// FUNCTION: fn_01731
void CInstantMap::BroadcastAdd(int in_ZSID, int in_MapID, int in_MapType, std::string in_MapName, bool in_bPlayerEnter) {
  PACKET_IZ_INSTANTMAP_ADD packet = {0};
  packet.PacketType = 0x2AB0;
  packet.ZSID = in_ZSID;
  packet.MapID = in_MapID;
  packet.MapType = in_MapType;
  packet.PlayerEnter = in_bPlayerEnter;
  strncpy_s(packet.MapName, in_MapName.c_str(), _TRUNCATE);
  packet.MapName[sizeof(packet.MapName) - 1] = '\0';
  CZsvrMgr::GetObj()->fn_00622(sizeof(packet), &packet);
}

// OFFSET: 0x00433BF2
// FUNCTION: fn_01732
void CInstantMap::BroadcastPlayerEnter(int in_MapID, bool in_bPlayerEnter) {
  PACKET_IZ_INSTANTMAP_PLAYER_ENTER packet;
  packet.PacketType = 0x2AB2;
  packet.MapID = in_MapID;
  packet.PlayerEnter = in_bPlayerEnter;
  CZsvrMgr::GetObj()->fn_00622(sizeof(packet), &packet);
}

// OFFSET: 0x00433C1F
// FUNCTION: fn_01733
void CInstantMap::BroadcastRemove(int in_ZSID, int in_MapID, std::string in_MapName) {
  PACKET_IZ_INSTANTMAP_REMOVE packet = {0};
  packet.PacketType = 0x2AB1;
  packet.ZSID = in_ZSID;
  packet.MapID = in_MapID;
  strncpy_s(packet.MapName, in_MapName.c_str(), _TRUNCATE);
  packet.MapName[sizeof(packet.MapName) - 1] = '\0';
  CZsvrMgr::GetObj()->fn_00622(sizeof(packet), &packet);
}

// OFFSET: 0x00433C93
// FUNCTION: fn_01734
void CInstantMap::Process() {
  static_assert(sizeof(CInstantMap) == 0x88, "");

  std::tr1::tuple<bool, const unsigned int, const unsigned int, const unsigned int> message = m_MessageQueue.Get();
  if (std::tr1::get<0>(message) == true)
    (this->*m_MessageHandler)(std::tr1::get<1>(message), std::tr1::get<2>(message), std::tr1::get<3>(message));

  ProcessTimer();
}

// OFFSET: 0x00434088
// FUNCTION: fn_01737
void CInstantMap::Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam) {
  m_MessageQueue.Put(in_Msg, in_wParam, in_lParam);
}

// OFFSET: 0x00434094
// FUNCTION: fn_01738
void CInstantMap::InsertTimer(const unsigned int in_Time, const int in_Type) {
  m_Timers.insert(std::make_pair(in_Time, in_Type));
}

// OFFSET: 0x004340CB
// FUNCTION: fn_01739
void CInstantMap::ProcessTimer() {
  const unsigned int currentTime = _time32(NULL);
  TIMERCONTAINERITOR itor = m_Timers.begin();
  while (itor != m_Timers.end()) {
    if (itor->first > currentTime)
      break;

    switch (itor->second) {
      case TIMER_DESTROY_WAIT:
        fn_01743(m_ZSID, m_MapID, m_MapName);
        CZsvrMgr::GetObj()->fn_00632(m_ZSID, m_MapName);
        m_State = STATE_DESTROY;
        break;
      case TIMER_CREATE_WAIT:
        m_State = STATE_DESTROYED;
        N3MessageMgr::GetObj()->Post(m_ParentID, N3MSGID(N3Object::CInstantMap, 1), 0, 0);
        NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\instant map\\instantmap.cpp", 382,
                                              "\xC1\xB8\xBC\xAD\xB9\xF6\xB0\xA1 \xC0\xCE\xBD\xBA\xB8\xCA\xBB\xFD\xBC\xBA\xBF\xA1 \xB0\xFC\xC7\xD1 \xC0\xC0\xB4\xE4\xC0\xBB \xBD\xC3\xB0\xA3\xB3\xBB\xBF\xA1 \xC1\xD6\xC1\xF6 \xBE\xCA\xBE\xD2\xB4\xD9.");
        break;
    }
    itor = m_Timers.erase(itor);
  }
}
