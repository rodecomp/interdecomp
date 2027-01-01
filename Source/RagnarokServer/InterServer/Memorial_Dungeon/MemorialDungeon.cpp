#include "RagnarokServer/InterServer/Memorial_Dungeon/MemorialDungeon.h"

#include <windows.h>
#include <ctime>
#include <list>
#include <tuple>
#include <utility>

#include "RagnarokServer/InterServer/Instant_Map/InstantMapMgr.h"
#include "RagnarokServer/InterServer/Memorial_Dungeon/MemorialDungeonConfig.h"
#include "RagnarokServer/InterServer/Memorial_Dungeon/MemorialDungeonDBLogMgr.h"
#include "RagnarokServer/InterServer/Memorial_Dungeon/MemorialDungeonFactorGenerator.h"
#include "RagnarokServer/InterServer/Memorial_Dungeon/MemorialDungeonMgr.h"
#include "RagnarokServer/InterServer/PartyMgr.h"
#include "RagnarokServer/shared/CMemorialDungeonFileLog.h"
#include "RagnarokServer/shared/MemorialDungeonName.h"
#include "RagnarokServer/shared/N3MessageMgr.h"
#include "RagnarokServer/shared/NCriticalErrorLog.h"

void SendPacket_IZ_MEMORIALDUNGEON_MSG2(const int in_ZSID, const unsigned long in_hPartyID, const int in_Code, const std::string in_Name);
void SendPacket_IZ_MEMORIALDUNGEON_SYNC2(const int in_RequestZSID, const int in_TargetZSID, const unsigned long in_ID, const std::string in_MemorialDungeonName,
              const unsigned long in_hPartyID, const std::string in_PartyName, const int in_ZSID, const int in_MemorialDungeonID,
              const int in_Code);
void SendMemorialDungeonCommand(int in_ServerType, unsigned long in_AID, int in_unknown_0002, int in_unknown_000A);
void SendMemorialDungeonChange(int in_ServerType, unsigned long in_PartyID, int in_unknown_000A, int in_unknown_000E);

// OFFSET: 0x0042CC19
// FUNCTION: fn_01503
CMemorialDungeon::CMemorialDungeon(const std::string in_MemorialDungeonName, const std::string in_Name, const unsigned long in_hPartyID,
                                   const std::string in_PartyName, const int in_ZSID, const int in_RequestZSID)
    : m_MemorialDungeonName(in_MemorialDungeonName),
      m_Name(in_Name),
      m_hPartyID(in_hPartyID),
      m_PartyName(in_PartyName),
      m_MemorialDungeonID(CMemorialDungeonFactorGenerator::GetObj()->Alloc()),
      m_ZSID(in_ZSID),
      m_DestroyTime(0),
      m_RequestZSID(in_RequestZSID),
      m_State(STATE_CREATE),
      m_MessageHandler(&CMemorialDungeon::ProcessCreate) {
  m_bOK = false;
  N3MessageMgr::GetObj()->Insert(GetMyID(), this);
  if (m_MemorialDungeonID < 0)
    return;

  CParty* party = g_partyMgr.SearchParty(m_hPartyID);
  if (party == NULL) {
    SendPacket_IZ_MEMORIALDUNGEON_MSG2(in_RequestZSID, in_hPartyID, 0, in_MemorialDungeonName);
    return;
  }
  if (party->GetOnlineMemberCount() != party->GetMemberCount()) {
    SendPacket_IZ_MEMORIALDUNGEON_MSG2(in_RequestZSID, in_hPartyID, 8, in_MemorialDungeonName);
    return;
  }

  std::pair<bool, CMemorialDungeonConfig::CInfo> info = CMemorialDungeonConfig::GetObj()->GetInfo(m_MemorialDungeonName);
  if (!info.first)
    return;

  for (std::list<CMemorialDungeonConfig::CMap>::iterator itor = info.second.m_MapList.begin(); itor != info.second.m_MapList.end(); ++itor) {
    if (!m_Maps.insert(MAPCONTAINER::value_type(GetInstantMapName(m_MemorialDungeonID, itor->m_MapName), CMapInfo(itor->m_Count))).second)
      return;
  }

  m_LiveTimeMinute = info.second.m_LiveTimeMinute;
  m_MapName = GetInstantMapName(m_MemorialDungeonID, info.second.m_EnterMap.m_MapName);
  m_EnterX = info.second.m_EnterMap.m_X;
  m_EnterY = info.second.m_EnterMap.m_Y;
  m_MaxPlayer = info.second.m_LimitNumber;
  N3MessageMgr::GetObj()->Post(GetMyID(), N3MSGID(N3Object::CMemorialDungeon, 4), 0, 0);
  m_bOK = true;
}

// OFFSET: 0x0042D10F
// FUNCTION: fn_01509
CMemorialDungeon::~CMemorialDungeon() {
  CMemorialDungeonFactorGenerator::GetObj()->Free(m_MemorialDungeonID);
  N3MessageMgr::GetObj()->Remove(GetMyID(), this);
}

// FOLDED: fn_01280
std::string CMemorialDungeon::GetMemorialDungeonName() {
  return m_MemorialDungeonName;
}

// OFFSET: 0x0042D2BF
// FUNCTION: fn_01515
std::string CMemorialDungeon::GetPartyName() {
  return m_PartyName;
}

// OFFSET: 0x0042D3B0
// FUNCTION: fn_01517
void CMemorialDungeon::PlayerLeave(const unsigned long in_AID, const unsigned long in_GID) {
  PLAYERCONTAINERITOR itor = m_Players.find(in_AID);
  if (itor != m_Players.end())
    m_Players.erase(itor);

  if (m_Players.size() <= 0) {
    const unsigned int currentTime = _time32(NULL);
    const unsigned int destroyTime = currentTime + CMemorialDungeonConfig::GetObj()->GetNoPlayerMinute() * 60;
    InsertTimer(destroyTime, TIMER_NO_PLAYER);
    SendMemorialDungeonChange(m_RequestZSID, m_hPartyID, 0, destroyTime);
  }
}

// OFFSET: 0x0042D42A
// FUNCTION: fn_01518
void CMemorialDungeon::PlayerKick(const unsigned long in_GID, const unsigned long in_AID) {
  PLAYERCONTAINERITOR itor = m_Players.find(in_AID);
  if (itor != m_Players.end())
    SendMemorialDungeonCommand(m_RequestZSID, itor->second.m_GID, itor->second.m_AID, 0);
}

// OFFSET: 0x0042D470
// FUNCTION: fn_01519
void CMemorialDungeon::Process() {
  std::tr1::tuple<bool, const unsigned int, const unsigned int, const unsigned int> message = m_MessageQueue.Get();
  if (std::tr1::get<0>(message) == true)
    (this->*m_MessageHandler)(std::tr1::get<1>(message), std::tr1::get<2>(message), std::tr1::get<3>(message));

  ProcessTimer();
}

// OFFSET: 0x0042D4AC
// FUNCTION: fn_01520
void CMemorialDungeon::ProcessCreate(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam) {
  switch (in_Msg) {
    case N3MSGID(N3Object::CMemorialDungeon, 4): {
      for (MAPCONTAINER::iterator itor = m_Maps.begin(); itor != m_Maps.end(); ++itor) {
        if (itor->second.m_bCreated == true)
          continue;
        CMemorialDungeonFileLog::GetObj()->WriteLog(
            "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\memorial dungeon\\memorialdungeon.cpp", 181, GetMyID(),
            m_hPartyID, "request instant map create TargetZSID(%d) [%s]", m_ZSID, itor->first.c_str());
        std::pair<bool, std::string> result =
            CInstantMapMgr::GetObj()->RequestCreate(GetMyID(), m_ZSID, itor->first, itor->second.m_MapType, m_hPartyID);
        if (!result.first) {
          CMemorialDungeonFileLog::GetObj()->WriteLog(
              "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\memorial dungeon\\memorialdungeon.cpp", 189, GetMyID(),
              m_hPartyID, "faile instant map create TargetZSID(%d) [%s]", m_ZSID, itor->first.c_str());
          NCriticalErrorLog::GetObj()->WriteFmt(
              "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\memorial dungeon\\memorialdungeon.cpp", 190,
              "[MD] TargetZSID(%d), MapName(%s) MapType(%d)", m_ZSID, itor->first.c_str(), itor->second.m_MapType);
          NCriticalErrorLog::GetObj()->WriteFmt(
              "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\memorial dungeon\\memorialdungeon.cpp", 191,
              "[MD] fail %s", result.second.c_str());
          m_State = STATE_DESTROY;
          CMemorialDungeonMgr::GetObj()->CreateResult(m_hPartyID, false);
          m_MessageHandler = &CMemorialDungeon::ProcessDestroy;
          N3MessageMgr::GetObj()->Post(GetMyID(), N3MSGID(N3Object::CMemorialDungeon, 5), 0, 0);
          return;
        }
        itor->second.m_bCreated = true;
        return;
      }
      CMemorialDungeonFileLog::GetObj()->WriteLog(
          "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\memorial dungeon\\memorialdungeon.cpp", 206, GetMyID(),
          m_hPartyID, "complete create all instant map");
      unsigned int currentTime = _time32(NULL);
      InsertTimer(currentTime + m_LiveTimeMinute * 60, TIMER_LIVE_TIME);

      currentTime = _time32(NULL);
      InsertTimer(currentTime + CMemorialDungeonConfig::GetObj()->GetNoPlayerMinute() * 60, TIMER_NO_PLAYER);

      SendPacket_IZ_MEMORIALDUNGEON_SYNC2(m_RequestZSID, -1, GetMyID(), m_MemorialDungeonName, m_hPartyID, m_PartyName, m_ZSID, m_MemorialDungeonID, 0);
      m_DestroyTime = ++g_memorialDungeonSeq;
      CMemorialDungeonMgr::GetObj()->CreateResult(m_hPartyID, true);
      m_MessageHandler = &CMemorialDungeon::ProcessRun;
      m_State = STATE_RUN;
      break;
    }
    case N3MSGID(N3Object::CMemorialDungeon, 3):
      m_State = STATE_DESTROY;
      m_MessageHandler = &CMemorialDungeon::ProcessDestroy;
      N3MessageMgr::GetObj()->Post(GetMyID(), N3MSGID(N3Object::CMemorialDungeon, 5), 0, 0);
      break;
    case N3MSGID(N3Object::CMemorialDungeon, 0):
      Sleep(0);
      break;
    case N3MSGID(N3Object::CInstantMap, 2): {
      std::string mapName = CInstantMapMgr::GetObj()->GetMapName(in_wParam);
      MAPCONTAINER::iterator itor = m_Maps.find(mapName);
      if (itor != m_Maps.end()) {
        N3MessageMgr::GetObj()->Post(GetMyID(), N3MSGID(N3Object::CMemorialDungeon, 4), 0, 0);
      } else {
        NCriticalErrorLog::GetObj()->WriteFmt(
            "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\memorial dungeon\\memorialdungeon.cpp", 242,
            "notify programmer..");
      }
      break;
    }
    case N3MSGID(N3Object::CInstantMap, 1):
    case N3MSGID(N3Object::CInstantMap, 6):
      m_State = STATE_DESTROY;
      CMemorialDungeonMgr::GetObj()->CreateResult(m_hPartyID, false);
      m_MessageHandler = &CMemorialDungeon::ProcessDestroy;
      N3MessageMgr::GetObj()->Post(GetMyID(), N3MSGID(N3Object::CMemorialDungeon, 5), 0, 0);
      NCriticalErrorLog::GetObj()->WriteFmt(
          "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\memorial dungeon\\memorialdungeon.cpp", 254,
          "[MD] fail MSG(0x%08X) TargetZSID(%d) Name(%s)", in_Msg, m_ZSID, m_MemorialDungeonName.c_str());
      break;
    default:
      NCriticalErrorLog::GetObj()->WriteFmt(
          "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\memorial dungeon\\memorialdungeon.cpp", 260,
          "unknown message receive(Msg:0x%X)", in_Msg);
      break;
  }
}

// OFFSET: 0x0042D8E6
// FUNCTION: fn_01521
void CMemorialDungeon::ProcessDestroy(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam) {
  switch (static_cast<int>(in_Msg)) {
    case N3MSGID(N3Object::CInstantMap, 1):
    case N3MSGID(N3Object::CInstantMap, 2):
    case N3MSGID(N3Object::CInstantMap, 6):
      break;
    case N3MSGID(N3Object::CMemorialDungeon, 0):
      Sleep(0);
      break;
    case N3MSGID(N3Object::CMemorialDungeon, 5):
      for (MAPCONTAINER::iterator itor = m_Maps.begin(); itor != m_Maps.end(); ++itor) {
        if (itor->second.m_bCreated) {
          CInstantMapMgr::GetObj()->RequestDestroy(GetMyID(), itor->first);
          itor->second.m_bCreated = false;
        }
      }
      m_State = STATE_DESTROYED;
      if (m_DestroyTime == 0)
        return;
      SendPacket_IZ_MEMORIALDUNGEON_SYNC2(m_RequestZSID, -1, GetMyID(), m_MemorialDungeonName, m_hPartyID, m_PartyName, m_ZSID, m_MemorialDungeonID, 1);
      break;
    default:
      NCriticalErrorLog::GetObj()->WriteFmt(
          "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\memorial dungeon\\memorialdungeon.cpp", 302,
          "unknown message receive(Msg:0x%08X)", in_Msg);
      break;
  }
}

// OFFSET: 0x0042DA30
// FUNCTION: fn_01522
void CMemorialDungeon::ProcessRun(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam) {
  switch (in_Msg) {
    case N3MSGID(N3Object::CMemorialDungeon, 3):
      m_State = STATE_DESTROY;
      m_MessageHandler = &CMemorialDungeon::ProcessDestroy;
      N3MessageMgr::GetObj()->Post(GetMyID(), N3MSGID(N3Object::CMemorialDungeon, 5), 0, 0);
      break;
    case N3MSGID(N3Object::CMemorialDungeon, 0):
      Sleep(0);
      break;
    default:
      NCriticalErrorLog::GetObj()->WriteFmt(
          "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\memorial dungeon\\memorialdungeon.cpp", 152,
          "unknown message receive(Msg:0x%X)", in_Msg);
      break;
  }
}

// OFFSET: 0x0042DAA3
// FUNCTION: fn_01523
void CMemorialDungeon::InsertTimer(const unsigned int in_Time, const int in_Type) {
  m_Timers.insert(TIMERCONTAINER::value_type(in_Time, in_Type));
}

// OFFSET: 0x0042DAD1
// FUNCTION: fn_01524
unsigned long CMemorialDungeon::GetTimerTime(const int in_Type) {
  for (TIMERCONTAINERITOR itor = m_Timers.begin(); itor != m_Timers.end(); ++itor) {
    if (in_Type == itor->second)
      return itor->first;
  }
  return 0;
}

// OFFSET: 0x0042DB0A
// FUNCTION: fn_01525
void CMemorialDungeon::ProcessTimer() {
  if (m_State != STATE_RUN)
    return;

  const unsigned int currentTime = _time32(NULL);
  TIMERCONTAINERITOR itor = m_Timers.begin();
  while (itor != m_Timers.end()) {
    if (itor->first > currentTime)
      break;

    switch (itor->second) {
      case TIMER_LIVE_TIME:
        CMemorialDungeonDBLogMgr::GetObj()->Add(5, GetMemorialDungeonName(), GetPartyName(), m_hPartyID, m_ZSID);
        SendMemorialDungeonChange(m_RequestZSID, m_hPartyID, 1, 0);
        m_State = STATE_DESTROY;
        m_MessageHandler = &CMemorialDungeon::ProcessDestroy;
        N3MessageMgr::GetObj()->Post(GetMyID(), N3MSGID(N3Object::CMemorialDungeon, 5), 0, 0);
        break;
      case TIMER_NO_PLAYER:
        CMemorialDungeonDBLogMgr::GetObj()->Add(6, GetMemorialDungeonName(), GetPartyName(), m_hPartyID, m_ZSID);
        SendMemorialDungeonChange(m_RequestZSID, m_hPartyID, 2, 0);
        m_State = STATE_DESTROY;
        m_MessageHandler = &CMemorialDungeon::ProcessDestroy;
        N3MessageMgr::GetObj()->Post(GetMyID(), N3MSGID(N3Object::CMemorialDungeon, 5), 0, 0);
        break;
    }
    itor = m_Timers.erase(itor);
  }
}

// OFFSET: 0x0042D2FB
// FUNCTION: fn_01516
void CMemorialDungeon::PlayerEnter(const unsigned long in_AID, const unsigned long in_GID) {
  m_Players.insert(PLAYERCONTAINER::value_type(in_AID, CPlayer(in_AID, in_GID)));

  TIMERCONTAINERITOR itor = m_Timers.begin();
  while (itor != m_Timers.end()) {
    if (itor->second == TIMER_NO_PLAYER) {
      itor = m_Timers.erase(itor);
      SendMemorialDungeonChange(m_RequestZSID, m_hPartyID, 0, 0);
    } else {
      ++itor;
    }
  }
}
