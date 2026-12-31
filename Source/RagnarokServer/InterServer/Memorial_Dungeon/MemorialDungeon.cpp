#include "RagnarokServer/InterServer/Memorial_Dungeon/MemorialDungeon.h"

#include <windows.h>
#include <ctime>
#include <list>
#include <tuple>
#include <utility>

#include "RagnarokServer/InterServer/Memorial_Dungeon/MemorialDungeonConfig.h"
#include "RagnarokServer/InterServer/Memorial_Dungeon/MemorialDungeonDBLogMgr.h"
#include "RagnarokServer/InterServer/Memorial_Dungeon/MemorialDungeonFactorGenerator.h"
#include "RagnarokServer/InterServer/PartyMgr.h"
#include "RagnarokServer/shared/MemorialDungeonName.h"
#include "RagnarokServer/shared/N3MessageMgr.h"

void fn_01481(const int in_ZSID, const unsigned long in_hPartyID, const int in_Code, const std::string in_Name);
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
      m_MemorialDungeonID(CMemorialDungeonFactorGenerator::GetObj()->fn_02785()),
      m_ZSID(in_ZSID),
      m_DestroyTime(0),
      m_RequestZSID(in_RequestZSID),
      m_State(STATE_CREATE),
      m_MessageHandler(&CMemorialDungeon::fn_01520) {
  m_bOK = false;
  N3MessageMgr::GetObj()->Insert(GetMyID(), this);
  if (m_MemorialDungeonID < 0)
    return;

  CParty* party = g_partyMgr.SearchParty(m_hPartyID);
  if (party == NULL) {
    fn_01481(in_RequestZSID, in_hPartyID, 0, in_MemorialDungeonName);
    return;
  }
  if (party->GetOnlineMemberCount() != party->GetMemberCount()) {
    fn_01481(in_RequestZSID, in_hPartyID, 8, in_MemorialDungeonName);
    return;
  }

  std::pair<bool, CMemorialDungeonConfig::CInfo> info = CMemorialDungeonConfig::GetObj()->GetInfo(m_MemorialDungeonName);
  if (!info.first)
    return;

  for (std::list<CMemorialDungeonConfig::CMap>::iterator itor = info.second.m_MapList.begin(); itor != info.second.m_MapList.end(); ++itor) {
    if (!m_Maps.insert(MAPCONTAINER::value_type(fn_02777(m_MemorialDungeonID, itor->m_MapName), CMapInfo(itor->m_Count))).second)
      return;
  }

  m_LiveTimeMinute = info.second.m_LiveTimeMinute;
  m_MapName = fn_02777(m_MemorialDungeonID, info.second.m_EnterMap.m_MapName);
  m_EnterX = info.second.m_EnterMap.m_X;
  m_EnterY = info.second.m_EnterMap.m_Y;
  m_MaxPlayer = info.second.m_LimitNumber;
  N3MessageMgr::GetObj()->Post(GetMyID(), N3MSGID(N3Object::CMemorialDungeon, 4), 0, 0);
  m_bOK = true;
}

// OFFSET: 0x0042D10F
// FUNCTION: fn_01509
CMemorialDungeon::~CMemorialDungeon() {
  CMemorialDungeonFactorGenerator::GetObj()->fn_02786(m_MemorialDungeonID);
  N3MessageMgr::GetObj()->Remove(GetMyID(), this);
}

// FOLDED: fn_01280
std::string CMemorialDungeon::fn_01280() {
  return m_MemorialDungeonName;
}

// OFFSET: 0x0042D2BF
// FUNCTION: fn_01515
std::string CMemorialDungeon::fn_01515() {
  return m_PartyName;
}

// OFFSET: 0x0042D42A
// FUNCTION: fn_01518
void CMemorialDungeon::fn_01518(const unsigned long in_GID, const unsigned long in_AID) {
  PLAYERCONTAINERITOR itor = m_Players.find(in_AID);
  if (itor != m_Players.end())
    SendMemorialDungeonCommand(m_RequestZSID, itor->second.m_GID, itor->second.m_AID, 0);
}

// OFFSET: 0x0042D470
// FUNCTION: fn_01519
void CMemorialDungeon::fn_01519() {
  std::tr1::tuple<bool, const unsigned int, const unsigned int, const unsigned int> message = m_MessageQueue.Get();
  if (std::tr1::get<0>(message) == true)
    (this->*m_MessageHandler)(std::tr1::get<1>(message), std::tr1::get<2>(message), std::tr1::get<3>(message));

  ProcessTimer();
}

// OFFSET: 0x0042DAA3
// FUNCTION: fn_01523
void CMemorialDungeon::InsertTimer(const unsigned int in_Time, const int in_Type) {
  m_Timers.insert(TIMERCONTAINER::value_type(in_Time, in_Type));
}

// OFFSET: 0x0042DAD1
// FUNCTION: fn_01524
unsigned long CMemorialDungeon::fn_01524(const int in_Type) {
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
        CMemorialDungeonDBLogMgr::GetObj()->fn_01543(5, fn_01280(), fn_01515(), m_hPartyID, m_ZSID);
        SendMemorialDungeonChange(m_RequestZSID, m_hPartyID, 1, 0);
        m_State = STATE_DESTROY;
        m_MessageHandler = &CMemorialDungeon::fn_01521;
        N3MessageMgr::GetObj()->Post(GetMyID(), N3MSGID(N3Object::CMemorialDungeon, 5), 0, 0);
        break;
      case TIMER_NO_PLAYER:
        CMemorialDungeonDBLogMgr::GetObj()->fn_01543(6, fn_01280(), fn_01515(), m_hPartyID, m_ZSID);
        SendMemorialDungeonChange(m_RequestZSID, m_hPartyID, 2, 0);
        m_State = STATE_DESTROY;
        m_MessageHandler = &CMemorialDungeon::fn_01521;
        N3MessageMgr::GetObj()->Post(GetMyID(), N3MSGID(N3Object::CMemorialDungeon, 5), 0, 0);
        break;
    }
    itor = m_Timers.erase(itor);
  }
}
