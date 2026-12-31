#include "RagnarokServer/InterServer/Instant_Map/InstantMap.h"

#include <windows.h>
#include <cstring>
#include <ctime>
#include <tuple>

#include "RagnarokServer/InterServer/Instant_Map/InstantMapConfiguration.h"
#include "RagnarokServer/InterServer/Instant_Map/InstantMapIDGenerator.h"
#include "RagnarokServer/InterServer/Instant_Map/InstantMapPacket.h"
#include "RagnarokServer/InterServer/Memorial_Dungeon/MemorialDungeonMgr.h"
#include "RagnarokServer/shared/CMemorialDungeonFileLog.h"
#include "RagnarokServer/shared/N3MessageMgr.h"
#include "RagnarokServer/shared/NCriticalErrorLog.h"

class CZsvrMgr {
  static CZsvrMgr* m_cpSelf;

public:
  // INLINED
  static CZsvrMgr* GetObj() {
    return m_cpSelf;
  }

  void fn_00619(int in_ZSID, int in_MapID, std::string in_MapName, int in_MapType);
  void fn_00622(short length, void* buffer);
  void fn_00632(int in_ZSID, std::string in_MapName);
};

class CInstantMapCreateResult {
public:
  /* 0000 */ std::string m_MapName;
  /* 0018 */ int m_MapID;
  /* 001C */ unsigned char m_bSuccess;
};

// OFFSET: 0x00433935
// FUNCTION: fn_01727
CInstantMap::CInstantMap(const unsigned int in_ParentID, const int in_ZSID, const std::string in_MapName, const int in_MapType, const unsigned int in_Param)
    : m_ZSID(in_ZSID),
      m_MapType(in_MapType),
      m_MapName(in_MapName),
      m_MapID(0),
      m_ParentID(in_ParentID),
      m_CreateIndex(0),
      m_State(STATE_CREATE_WAIT),
      m_MessageHandler(&CInstantMap::fn_01736) {
  m_bOK = false;
  N3MessageMgr::GetObj()->Insert(GetMyID(), this);
  m_MapID = CInstantMapIDGenerator::GetObj()->fn_02785();
  if (m_MapID <= 0)
    return;

  CMemorialDungeonFileLog::GetObj()->fn_02615("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\instant map\\instantmap.cpp", 195, m_ParentID, 0, "InstantMap alloc mapid ZSID(%d) [%s](%d)", m_ZSID, m_MapName.c_str(), m_MapID);
  N3MessageMgr::GetObj()->Post(GetMyID(), N3MSGID(N3Object::CInstantMap, 3), in_Param, 0);
  m_bOK = true;
}

// OFFSET: 0x00433A56
// FUNCTION: fn_01728
CInstantMap::~CInstantMap() {
  if (m_MapID > 0) {
    CMemorialDungeonFileLog::GetObj()->fn_02615("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\instant map\\instantmap.cpp", 209, m_ParentID, 0, "InstantMap free mapid ZSID(%d) [%s](%d)", m_ZSID, m_MapName.c_str(), m_MapID);
    CInstantMapIDGenerator::GetObj()->fn_02786(m_MapID);
    m_MapID = 0;
  }
  N3MessageMgr::GetObj()->Remove(GetMyID(), this);
}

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
  std::tr1::tuple<bool, const unsigned int, const unsigned int, const unsigned int> message = m_MessageQueue.Get();
  if (std::tr1::get<0>(message) == true)
    (this->*m_MessageHandler)(std::tr1::get<1>(message), std::tr1::get<2>(message), std::tr1::get<3>(message));

  ProcessTimer();
}

// OFFSET: 0x00433CCF
// FUNCTION: fn_01735
void CInstantMap::fn_01735(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam) {
  switch (in_Msg) {
    case N3MSGID(N3Object::CInstantMap, 0):
      Sleep(0);
      break;
    case N3MSGID(N3Object::CInstantMap, 5):
      m_State = STATE_DESTROYED;
      N3MessageMgr::GetObj()->Post(m_ParentID, N3MSGID(N3Object::CInstantMap, 6), 0, 0);
      break;
    case N3MSGID(N3Object::CInstantMap, 7): {
      BroadcastPlayerEnter(m_MapID, false);
      BroadcastRemove(m_ZSID, m_MapID, m_MapName);
      m_State = STATE_DESTROY_WAIT;
      const unsigned int currentTime = _time32(NULL);
      InsertTimer(currentTime + CInstantMapConfiguration::GetObj()->GetDestroyWaitSecond(), TIMER_DESTROY_WAIT);
      break;
    }
    default:
      NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\instant map\\instantmap.cpp", 341, "unknown message receive(Msg:0x%X)", in_Msg);
      break;
  }
}

// OFFSET: 0x00433DA9
// FUNCTION: fn_01736
void CInstantMap::fn_01736(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam) {
  switch (in_Msg) {
    case N3MSGID(N3Object::CInstantMap, 0):
      Sleep(0);
      break;
    case N3MSGID(N3Object::CInstantMap, 3): {
      CMemorialDungeonFileLog::GetObj()->fn_02615("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\instant map\\instantmap.cpp", 222, m_ParentID, 0, "InstantMap create request ZSID(%d) [%s](%d)", m_ZSID, m_MapName.c_str(), m_MapID);
      fn_01742(m_ZSID, GetMyID(), m_MapName, m_MapID, m_MapType, in_wParam);
      const unsigned int currentTime = _time32(NULL);
      InsertTimer(currentTime + CInstantMapConfiguration::GetObj()->GetCreateWaitSecond(), TIMER_CREATE_WAIT);
      break;
    }
    case N3MSGID(N3Object::CInstantMap, 7):
      BroadcastPlayerEnter(m_MapID, false);
      BroadcastRemove(m_ZSID, m_MapID, m_MapName);
      fn_01743(m_ZSID, m_MapID, m_MapName);
      m_State = STATE_DESTROY;
      break;
    case N3MSGID(N3Object::CInstantMap, 4): {
      CInstantMapCreateResult* result = reinterpret_cast<CInstantMapCreateResult*>(in_wParam);
      if (m_MapID == result->m_MapID && m_MapName.compare(result->m_MapName) == 0) {
        DeleteTimer(TIMER_CREATE_WAIT);
        if (result->m_bSuccess == 1) {
          CMemorialDungeonFileLog::GetObj()->fn_02615("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\instant map\\instantmap.cpp", 267, m_ParentID, 0, "InstantMap sucess create from zsvr(%d)", m_ZSID);
          CZsvrMgr::GetObj()->fn_00619(m_ZSID, m_MapID, m_MapName, m_MapType);
          m_CreateIndex = ++g_memorialDungeonSeq;
          BroadcastAdd(m_ZSID, m_MapID, m_MapType, m_MapName, true);
          BroadcastPlayerEnter(m_MapID, true);
          N3MessageMgr::GetObj()->Post(m_ParentID, N3MSGID(N3Object::CInstantMap, 2), GetMyID(), 0);
          m_MessageHandler = &CInstantMap::fn_01735;
          m_State = STATE_RUN;
        } else {
          CMemorialDungeonFileLog::GetObj()->fn_02615("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\instant map\\instantmap.cpp", 286, m_ParentID, 0, "InstantMap fail create from zsvr(%d)", m_ZSID);
          NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\instant map\\instantmap.cpp", 287,
                                                "\xC1\xB8\xBC\xAD\xB9\xF6(%d)\xB0\xA1 \xC0\xCE\xBD\xBA\xB8\xCA\xBB\xFD\xBC\xBA\xC0\xBB \xBD\xC7\xC6\xD0\xC7\xDF\xB4\xD9.", m_ZSID);
          m_State = STATE_DESTROYED;
          N3MessageMgr::GetObj()->Post(m_ParentID, N3MSGID(N3Object::CInstantMap, 1), 0, 0);
        }
      }
      delete result;
      break;
    }
    default:
      NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\instant map\\instantmap.cpp", 299, "unknown message receive(Msg:0x%X)", in_Msg);
      break;
  }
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

// OFFSET: 0x004341CB
// FUNCTION: fn_01740
void CInstantMap::DeleteTimer(const int in_Type) {
  TIMERCONTAINERITOR itor = m_Timers.begin();
  while (itor != m_Timers.end()) {
    if (itor->second == in_Type)
      itor = m_Timers.erase(itor);
    else
      ++itor;
  }
}
