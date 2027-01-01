#include <winsock2.h>
#include <windows.h>
#include <timeapi.h>
#include <cstring>
#include <new>
#include <string>
#include <utility>

#include "RagnarokServer/InterServer/Memorial_Dungeon/MemorialDungeonConfig.h"
#include "RagnarokServer/InterServer/Memorial_Dungeon/MemorialDungeonDBLogMgr.h"
#include "RagnarokServer/InterServer/Memorial_Dungeon/MemorialDungeonFactorGenerator.h"
#include "RagnarokServer/InterServer/Memorial_Dungeon/MemorialDungeonMgr.h"
#include "RagnarokServer/InterServer/PartyMgr.h"
#include "RagnarokServer/InterServer/UserMgr.h"
#include "RagnarokServer/InterServer/ZSvr/CZsvrMgr.h"
#include "RagnarokServer/shared/CMapInfoMgr.h"
#include "RagnarokServer/shared/CMemorialDungeonFileLog.h"
#include "RagnarokServer/shared/CServerInfoMgr.h"
#include "RagnarokServer/shared/MemorialDungeonName.h"
#include "RagnarokServer/shared/N2System/N2IDAllocator.h"
#include "RagnarokServer/shared/N3MessageMgr.h"
#include "RagnarokServer/shared/NCriticalErrorLog.h"

#pragma pack(push, 1)
struct PACKET_IZ_MEMORIALDUNGEON_29D8 {
  /* 0000 */ short PacketType;
  /* 0002 */ int unknown_0002;
  /* 0006 */ unsigned long AID;
  /* 000A */ int ZSID;
  /* 000E */ char mapName[16];
  /* 001E */ int EnterX;
  /* 0022 */ int EnterY;
};
#pragma pack(pop)

static_assert(sizeof(PACKET_IZ_MEMORIALDUNGEON_29D8) == 0x26, "");

void SendPacket_IZ_MEMORIALDUNGEON_MSG2(const int in_ZSID, const unsigned long in_hPartyID, const int in_Code, const std::string in_Name);
void SendPacket_IZ_MEMORIALDUNGEON_INFO2(const int in_ZSID, const unsigned long in_hPartyID, const std::string in_Name, const unsigned long in_Value1,
              const unsigned long in_Value2);
void SendPacket_IZ_MEMORIALDUNGEON_SUBSCRIPTION_INFO2(const int in_ZSID, const unsigned long in_hPartyID, const short in_Queue, const std::string in_Name);
void SendPacket_IZ_MEMORIALDUNGEON_SYNC2(const int in_RequestZSID, const int in_TargetZSID, const unsigned long in_ObjectID, const std::string in_MemorialDungeonName,
              const unsigned long in_hPartyID, const std::string in_PartyName, const int in_ZSID, const int in_MemorialDungeonID,
              const int in_Value);
void SendMemorialDungeonCommand(int in_ServerType, unsigned long in_AID, int in_unknown_0002, int in_unknown_000A);
void SendMemorialDungeonCommand(unsigned long in_AID, int in_unknown_0002, int in_unknown_000A);
void SendMemorialDungeonChange(int in_ServerType, unsigned long in_PartyID, int in_unknown_000A, int in_unknown_000E);
void SendMemorialDungeonOrder(int in_ServerType, unsigned long in_PartyID, short in_Order);

// GLOBAL: gl_00060
CMemorialDungeonMgr* CMemorialDungeonMgr::m_cpSelf = NULL;

// GLOBAL: gl_00061
unsigned long g_memorialDungeonSeq = 0;

// OFFSET: 0x0042EBB2
// FUNCTION: fn_01569
CMemorialDungeonMgr::CMemorialDungeonMgr() : m_bConfig(true), m_LastTime(timeGetTime()) {
  m_bOK = false;
  if (this->Init()) {
    m_bOK = true;
  }
}

// OFFSET: 0x0042EC0D
// FUNCTION: fn_01570
CMemorialDungeonReservedPlayer::CMemorialDungeonReservedPlayer(const CMemorialDungeonReservedPlayer& in_Other) = default;

// OFFSET: 0x0042EFA6
// FUNCTION: fn_01581
CMemorialDungeonMgr::~CMemorialDungeonMgr() {
  Destroy();
}

// OFFSET: 0x0042F1FF
// FUNCTION: fn_01592
void CMemorialDungeonMgr::Command(const unsigned long in_hPartyID, const int in_Type) {
  switch (in_Type) {
  case 0:
    CommandSubscriptionCancel(in_hPartyID);
    break;
  case 1:
  case 2:
    CommandMemorialDungeonDestroy(in_hPartyID);
    break;
  }
}

// OFFSET: 0x0042F225
// FUNCTION: fn_01593
void CMemorialDungeonMgr::CommandMemorialDungeonDestroy(const unsigned long in_hPartyID) {
  N2DualKeyMap<unsigned long, unsigned int, CMemorialDungeon*>::Iterator itor = m_Dungeons.find(in_hPartyID);
  if (itor == m_Dungeons.end()) {
    return;
  }

  CMemorialDungeon* dungeon = *itor;
  CMemorialDungeonDBLogMgr::GetObj()->Add(4, dungeon->GetMemorialDungeonName(), dungeon->GetPartyName(), dungeon->m_hPartyID, dungeon->m_ZSID);
  SendMemorialDungeonChange(dungeon->m_RequestZSID, dungeon->m_hPartyID, 3, 0);
  N3MessageMgr::GetObj()->Post(dungeon->GetMyID(), 0xB0003, 0, 0);
}

// OFFSET: 0x0042F2FC
// FUNCTION: fn_01594
void CMemorialDungeonMgr::CommandSubscriptionCancel(const unsigned long in_hPartyID) {
  N2DualKeyMap<unsigned long, unsigned long, CMemorialDungeonReservedPlayer>::Iterator itor = m_ReservedPlayers.find2(in_hPartyID);
  if (itor == m_ReservedPlayers.end()) {
    return;
  }

  CMemorialDungeonReservedPlayer& player = *itor;
  if (player.m_bCreated == true) {
    SendPacket_IZ_MEMORIALDUNGEON_MSG2(player.m_ZSID, player.m_hPartyID, 4, player.m_Name);
    return;
  }

  SendMemorialDungeonOrder(player.m_ZSID, in_hPartyID, -1);
  CMemorialDungeonDBLogMgr::GetObj()->Add(1, player.m_Name, player.m_MemorialDungeonName, player.m_hPartyID, 0);
  m_ReservedPlayers.erase(itor);
  NotifyQueue();
}

// OFFSET: 0x0042F434
// FUNCTION: fn_01595
bool CMemorialDungeonMgr::Init() {
  if (!N2IDAllocator::GetObj()->Insert(3, 1, 999)) {
    return false;
  }
  if (!CMemorialDungeonFactorGenerator::CreateInstance()) {
    return false;
  }
  if (!CMemorialDungeonDBLogMgr::CreateInstance()) {
    return false;
  }
  if (!CMemorialDungeonConfig::CreateInstance()) {
    return false;
  }
  if (!CMemorialDungeonConfig::GetObj()->Init()) {
    return false;
  }

  m_bConfig = CMemorialDungeonConfig::GetObj()->unknown_0038;
  return true;
}

// OFFSET: 0x0042F48D
// FUNCTION: fn_01596
bool CMemorialDungeonMgr::CreateInstance() {
  if (m_cpSelf != NULL) {
    return false;
  }
  if (!N2IDAllocator::GetObj()->Insert(2, 1, 1)) {
    return false;
  }

  m_cpSelf = new (std::nothrow) CMemorialDungeonMgr();
  if (m_cpSelf == NULL) {
    return false;
  }
  if (!m_cpSelf->isOK()) {
    delete m_cpSelf;
    m_cpSelf = NULL;
    return false;
  }
  return true;
}

// OFFSET: 0x0042F50C
// FUNCTION: fn_01597
int CMemorialDungeonMgr::Create(CMemorialDungeonReservedPlayer& in_ReservedPlayer) {
  int zsid = -1;
  std::pair<bool, CMemorialDungeonConfig::CInfo> info = CMemorialDungeonConfig::GetObj()->GetInfo(in_ReservedPlayer.m_Name);
  if (!info.first) {
    NCriticalErrorLog::GetObj()->WriteFmt(
        "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\memorial dungeon\\memorialdungeonmgr.cpp", 453,
        "\xB8\xDE\xB8\xF0\xB8\xAE\xBE\xF3\xB4\xF8\xC1\xAF config\xB8\xA6 \xC3\xA3\xC0\xBB\xBC\xF6\xBE\xF8\xB4\xD9(%s)",
        in_ReservedPlayer.m_Name.c_str());
    CMemorialDungeonFileLog::GetObj()->WriteLog(
        "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\memorial dungeon\\memorialdungeonmgr.cpp", 454, 0,
        in_ReservedPlayer.m_hPartyID, "fail create can't find [%s] memorial dungeon configuration", in_ReservedPlayer.m_Name.c_str());
    return -1;
  }

  if (!info.second.m_PlaceMapName.empty()) {
    int placeZSID = CMapInfoMgr::GetObj()->GetServerID(info.second.m_PlaceMapName.c_str());
    if (in_ReservedPlayer.m_ZSID == CServerInfoMgr::GetObj()->GetDestinationSID(placeZSID, CServerInfoMgr::TargetOneSID)) {
      zsid = placeZSID;
    } else {
      CMemorialDungeonFileLog::GetObj()->WriteLog(
          "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\memorial dungeon\\memorialdungeonmgr.cpp", 467, 0,
          in_ReservedPlayer.m_hPartyID, "fail create [%s] can't find palce with map[%s]", in_ReservedPlayer.m_Name.c_str(),
          info.second.m_PlaceMapName.c_str());
      NCriticalErrorLog::GetObj()->WriteFmt(
          "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\memorial dungeon\\memorialdungeonmgr.cpp", 468,
          "[\xB8\xDE\xB8\xF0\xB8\xAE\xBE\xF3\xB4\xF8\xC1\xAF] \xC6\xAF\xC1\xA4\xBF\xF9\xB5\xE5(%d)\xC0\xC7 \xC6\xAF\xC1\xA4\xB8\xCA(%s)\xC0\xBB \xC3\xA3\xC0\xBB\xBC\xF6 \xBE\xF8\xBD\xC0\xB4\xCF\xB4\xD9",
          in_ReservedPlayer.m_ZSID, info.second.m_PlaceMapName.c_str());
    }
  }

  zsid = CZsvrMgr::GetObj()->SearchInstantMapZSID(in_ReservedPlayer.m_ZSID, zsid);
  if (zsid < 0) {
    return 0;
  }

  CMemorialDungeon* dungeon = new (std::nothrow)
      CMemorialDungeon(in_ReservedPlayer.m_Name, in_ReservedPlayer.m_PartyName, in_ReservedPlayer.m_hPartyID,
                       in_ReservedPlayer.m_MemorialDungeonName, zsid, in_ReservedPlayer.m_ZSID);
  if (dungeon == NULL) {
    return -1;
  }
  if (!dungeon->isOK()) {
    delete dungeon;
    return -1;
  }
  if (!m_Dungeons.insert(dungeon->GetPartyID(), dungeon->m_MemorialDungeonID, dungeon)) {
    delete dungeon;
    return -1;
  }

  CMemorialDungeonFileLog::GetObj()->WriteLog(
      "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\memorial dungeon\\memorialdungeonmgr.cpp", 524, 0,
      in_ReservedPlayer.m_hPartyID, "create start... HsvrID(%d) TargetZSVR( %d )", in_ReservedPlayer.m_ZSID, zsid);
  return 1;
}

// OFFSET: 0x0042F78C
// FUNCTION: fn_01598
void CMemorialDungeonMgr::CreateResult(const unsigned long in_hPartyID, const bool in_bSuccess) {
  N2DualKeyMap<unsigned long, unsigned long, CMemorialDungeonReservedPlayer>::Iterator itor = m_ReservedPlayers.begin();
  if (itor == m_ReservedPlayers.end()) {
    return;
  }

  CMemorialDungeonReservedPlayer& player = *itor;
  if (!player.m_bCreated) {
    return;
  }
  if (in_hPartyID != player.m_hPartyID) {
    return;
  }

  if (!in_bSuccess) {
    CMemorialDungeonDBLogMgr::GetObj()->Add(2, player.m_Name, player.m_MemorialDungeonName, player.m_hPartyID, 0);
    SendMemorialDungeonOrder(player.m_ZSID, in_hPartyID, -1);
  } else {
    N2DualKeyMap<unsigned long, unsigned int, CMemorialDungeon*>::Iterator dungeonItor = m_Dungeons.find(in_hPartyID);
    if (dungeonItor == m_Dungeons.end()) {
      return;
    }

    CMemorialDungeon* dungeon = *dungeonItor;
    SendPacket_IZ_MEMORIALDUNGEON_INFO2(dungeon->GetRequestZSID(), dungeon->GetPartyID(), dungeon->GetMemorialDungeonName(), dungeon->GetTimerTime(CMemorialDungeon::TIMER_LIVE_TIME),
             dungeon->GetTimerTime(CMemorialDungeon::TIMER_NO_PLAYER));
    CMemorialDungeonDBLogMgr::GetObj()->Add(3, dungeon->GetMemorialDungeonName(), dungeon->GetPartyName(), dungeon->m_hPartyID, dungeon->m_ZSID);
  }

  m_ReservedPlayers.erase(itor);
  NotifyQueue();
}

// OFFSET: 0x0042F990
// FUNCTION: fn_01599
void CMemorialDungeonMgr::Destroy() {
  for (N2DualKeyMap<unsigned long, unsigned int, CMemorialDungeon*>::Iterator itor = m_Dungeons.begin(); itor != m_Dungeons.end(); ++itor) {
    if (*itor != NULL) {
      delete *itor;
    }
  }
  m_Dungeons.clear();
  CMemorialDungeonFactorGenerator::DestroyInstance();
  CMemorialDungeonDBLogMgr::DestroyInstance();
  CMemorialDungeonConfig::DestroyInstance();
}

// OFFSET: 0x0042FA5B
// FUNCTION: fn_01600
void CMemorialDungeonMgr::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}

// OFFSET: 0x0042FA73
// FUNCTION: fn_01601
void CMemorialDungeonMgr::DisconnectZSvr(const int in_ZSID) {
  N2DualKeyMap<unsigned long, unsigned int, CMemorialDungeon*>::Iterator itor = m_Dungeons.begin();
  while (itor != m_Dungeons.end()) {
    CMemorialDungeon* dungeon = *itor;
    if (in_ZSID == dungeon->m_ZSID) {
      N3MessageMgr::GetObj()->Post(dungeon->GetMyID(), 0xB0003, 0, 0);
    }
    ++itor;
  }
}

// OFFSET: 0x0042FB34
// FUNCTION: fn_01602
bool CMemorialDungeonMgr::Exist(const unsigned long in_MemorialDungeonID) {
  return m_Dungeons.find(in_MemorialDungeonID) != m_Dungeons.end();
}

// OFFSET: 0x0042FB8A
// FUNCTION: fn_01603
std::string CMemorialDungeon::GetName() {
  return m_MapName;
}

// OFFSET: 0x0042FBC6
// FUNCTION: fn_01604
void CMemorialDungeonMgr::SendMemorialDungeonList(const int in_ZSID, const unsigned int& in_Time) {
  N2DualKeyMap<unsigned long, unsigned int, CMemorialDungeon*>::Iterator itor = m_Dungeons.begin();
  while (itor != m_Dungeons.end()) {
    CMemorialDungeon* dungeon = *itor;
    if (dungeon->m_State != CMemorialDungeon::STATE_DESTROYED && dungeon->m_DestroyTime != 0 && in_Time > dungeon->m_DestroyTime) {
      SendPacket_IZ_MEMORIALDUNGEON_SYNC2(dungeon->GetRequestZSID(), in_ZSID, dungeon->GetMyID(), dungeon->GetMemorialDungeonName(), dungeon->GetPartyID(), dungeon->GetPartyName(),
               dungeon->m_ZSID, dungeon->m_MemorialDungeonID, 0);
    }
    ++itor;
  }
}

// OFFSET: 0x0042FDD2
// FUNCTION: fn_01606
void CMemorialDungeonMgr::PlayerEnter(const unsigned long in_hPartyID, const unsigned long in_AID, const unsigned long in_GID,
                                   const std::string in_MapName) {
  int memorialDungeonID = GetInstantMapFactor(in_MapName);
  if (memorialDungeonID <= 0) {
    return;
  }

  N2DualKeyMap<unsigned long, unsigned int, CMemorialDungeon*>::Iterator itor = m_Dungeons.find2(memorialDungeonID);
  if (itor == m_Dungeons.end()) {
    return;
  }

  CMemorialDungeon* dungeon = *itor;
  if (dungeon->m_State != CMemorialDungeon::STATE_RUN || in_hPartyID != dungeon->GetPartyID()) {
    SendMemorialDungeonCommand(dungeon->m_RequestZSID, in_GID, in_AID, 0);
    return;
  }
  if (dungeon->m_Players.size() >= dungeon->m_MaxPlayer) {
    SendMemorialDungeonCommand(dungeon->m_RequestZSID, in_GID, in_AID, 2);
    return;
  }
  dungeon->PlayerEnter(in_AID, in_GID);
}

// OFFSET: 0x0042FCD8
// FUNCTION: fn_01605
void CMemorialDungeonMgr::NotifyQueue() {
  int queue = 1;
  unsigned long interval = 10000;
  const unsigned long currentTime = timeGetTime();
  for (N2DualKeyMap<unsigned long, unsigned long, CMemorialDungeonReservedPlayer>::Iterator itor = m_ReservedPlayers.begin();
       itor != m_ReservedPlayers.end(); ++itor, ++queue) {
    CMemorialDungeonReservedPlayer& player = *itor;
    player.m_Queue = queue;
    if (queue <= 10) {
      player.m_ReserveTime = currentTime;
      SendMemorialDungeonOrder(player.m_ZSID, player.m_hPartyID, queue);
    } else {
      if (currentTime - player.m_ReserveTime > interval) {
        player.m_ReserveTime = currentTime;
        SendMemorialDungeonOrder(player.m_ZSID, player.m_hPartyID, queue);
      }
      interval += 2000;
    }
  }
}

// OFFSET: 0x0042FEBE
// FUNCTION: fn_01607
void CMemorialDungeonMgr::PlayerLeave(const unsigned long in_AID, const unsigned long in_GID, const std::string in_Name) {
  int memorialDungeonID = GetInstantMapFactor(in_Name);
  if (memorialDungeonID <= 0) {
    return;
  }

  N2DualKeyMap<unsigned long, unsigned int, CMemorialDungeon*>::Iterator itor = m_Dungeons.find2(memorialDungeonID);
  if (itor == m_Dungeons.end()) {
    return;
  }

  CMemorialDungeon* dungeon = *itor;
  if (dungeon->m_State == CMemorialDungeon::STATE_RUN) {
    dungeon->PlayerLeave(in_AID, in_GID);
  }
}

// OFFSET: 0x0042FF72
// FUNCTION: fn_01608
void CMemorialDungeonMgr::PlayerJoin(const int in_ZSID, const unsigned long in_AID, const unsigned long in_GID, const unsigned long in_hPartyID,
                                   const std::string in_MapName) {
  N2DualKeyMap<unsigned long, unsigned long, CMemorialDungeonReservedPlayer>::Iterator itor = m_ReservedPlayers.find2(in_hPartyID);
  if (itor != m_ReservedPlayers.end()) {
    CMemorialDungeonReservedPlayer& player = *itor;
    SendPacket_IZ_MEMORIALDUNGEON_SUBSCRIPTION_INFO2(player.m_ZSID, player.m_hPartyID, player.m_Queue, player.m_Name);
    return;
  }

  N2DualKeyMap<unsigned long, unsigned int, CMemorialDungeon*>::Iterator dungeonItor = m_Dungeons.find(in_hPartyID);
  if (dungeonItor != m_Dungeons.end()) {
    CMemorialDungeon* dungeon = *dungeonItor;
    SendPacket_IZ_MEMORIALDUNGEON_INFO2(dungeon->GetRequestZSID(), dungeon->GetPartyID(), dungeon->GetMemorialDungeonName(), dungeon->GetTimerTime(CMemorialDungeon::TIMER_LIVE_TIME),
             dungeon->GetTimerTime(CMemorialDungeon::TIMER_NO_PLAYER));
  }
  PlayerEnter(in_hPartyID, in_AID, in_GID, in_MapName);
}

// OFFSET: 0x004301F8
// FUNCTION: fn_01611
void CMemorialDungeonMgr::Update() {
  for (N2DualKeyMap<unsigned long, unsigned int, CMemorialDungeon*>::Iterator itor = m_Dungeons.begin(); itor != m_Dungeons.end();) {
    CMemorialDungeon* dungeon = *itor;
    if (dungeon->m_State == CMemorialDungeon::STATE_DESTROYED) {
      delete dungeon;
      itor = m_Dungeons.erase(itor);
    } else {
      dungeon->Process();
      ++itor;
    }
  }

  N2DualKeyMap<unsigned long, unsigned long, CMemorialDungeonReservedPlayer>::Iterator reservedItor = m_ReservedPlayers.begin();
  if (reservedItor != m_ReservedPlayers.end()) {
    CMemorialDungeonReservedPlayer& player = *reservedItor;
    const unsigned long currentTime = timeGetTime();
    if (!player.m_bCreated) {
      const unsigned long timeout = CMemorialDungeonConfig::GetObj()->GetTimeout() * 1000;
      if (player.m_LastNotifyTime + timeout <= currentTime && m_LastTime + 1000 <= currentTime) {
        m_LastTime = currentTime;

        if (!m_bConfig) {
          CMemorialDungeonFileLog::GetObj()->WriteLog(
              "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\memorial dungeon\\memorialdungeonmgr.cpp", 115, 0,
              player.m_hPartyID, "fail Subscription inter server configuration");
          SendPacket_IZ_MEMORIALDUNGEON_MSG2(player.m_ZSID, player.m_hPartyID, 7, player.m_Name);
          SendMemorialDungeonChange(player.m_ZSID, player.m_hPartyID, 4, 0);
          m_ReservedPlayers.erase(reservedItor);
          NotifyQueue();
        } else {
          int result = Create(player);
          if (result == 1) {
            CMemorialDungeonFileLog::GetObj()->WriteLog(
                "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\memorial dungeon\\memorialdungeonmgr.cpp", 145, 0,
                player.m_hPartyID, "create start.");
            player.m_bCreated = true;
          } else if (result != 0) {
            CMemorialDungeonFileLog::GetObj()->WriteLog(
                "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\memorial dungeon\\memorialdungeonmgr.cpp", 157, 0,
                player.m_hPartyID, "fail create");
            SendPacket_IZ_MEMORIALDUNGEON_MSG2(player.m_ZSID, player.m_hPartyID, 6, player.m_Name);
            SendMemorialDungeonChange(player.m_ZSID, player.m_hPartyID, 4, 0);
            m_ReservedPlayers.erase(reservedItor);
            NotifyQueue();
          }
        }
      }
    } else if (currentTime - m_LastTime > 600000) {
      NCriticalErrorLog::GetObj()->WriteFmt(
          "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\memorial dungeon\\memorialdungeonmgr.cpp", 189,
          "\xB8\xDE\xB8\xF0\xB8\xAE\xBE\xF3\xB4\xF8\xC1\xAF\xC0\xCC 10\xBA\xD0\xB5\xBF\xBE\xC8 idle\xBB\xF3\xC5\xC2 \xC0\xD4\xB4\xCF\xB4\xD9.");
      NCriticalErrorLog::GetObj()->WriteFmt(
          "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\memorial dungeon\\memorialdungeonmgr.cpp", 190,
          "\xB8\xDE\xB8\xF0\xB8\xAE\xBE\xF3\xB4\xF8\xC1\xAF\xB8\xED:%s \xC6\xC4\xC6\xBC\xB8\xED:%s", player.m_Name.c_str(), player.m_MemorialDungeonName.c_str());

      N2DualKeyMap<unsigned long, unsigned int, CMemorialDungeon*>::Iterator dungeonItor = m_Dungeons.find(player.m_hPartyID);
      if (dungeonItor != m_Dungeons.end()) {
        CMemorialDungeon* dungeon = *dungeonItor;
        NCriticalErrorLog::GetObj()->WriteFmt(
            "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\memorial dungeon\\memorialdungeonmgr.cpp", 198,
            "\xBB\xF3\xC5\xC2(%d) \xC5\xB8\xB0\xD9ZsvrID(%d)", dungeon->m_State, dungeon->m_ZSID);
        N3MessageMgr::GetObj()->Post(dungeon->GetMyID(), 0xB0003, 0, 0);
      }
      m_ReservedPlayers.erase(reservedItor);
      NotifyQueue();
    }
  }
}

// OFFSET: 0x004305DE
// FUNCTION: fn_01612
void CMemorialDungeonMgr::Subscription(const int in_ZSID, const unsigned long in_MasterGID, const unsigned long in_AID,
                                       const std::string in_MemorialDungeonName, const std::string in_Name, const unsigned long in_hPartyID,
                                       const std::string in_PartyName) {
  const unsigned long masterGID = g_partyMgr.GetMasterAID(in_hPartyID);
  if (masterGID != in_MasterGID) {
    CMemorialDungeonFileLog::GetObj()->WriteLog(
        "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\memorial dungeon\\memorialdungeonmgr.cpp", 321, 0,
        in_hPartyID, "fail Subscription only request Party Master(%d)", masterGID);
    SendPacket_IZ_MEMORIALDUNGEON_MSG2(in_ZSID, in_hPartyID, 2, in_MemorialDungeonName);
    return;
  }

  if (!m_bConfig) {
    CMemorialDungeonFileLog::GetObj()->WriteLog(
        "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\memorial dungeon\\memorialdungeonmgr.cpp", 334, 0,
        in_hPartyID, "fail Subscription Inter Server Configuration");
    SendPacket_IZ_MEMORIALDUNGEON_MSG2(in_ZSID, in_hPartyID, 7, in_MemorialDungeonName);
    return;
  }

  N2DualKeyMap<unsigned long, unsigned long, CMemorialDungeonReservedPlayer>::Iterator reservedItor = m_ReservedPlayers.find2(in_hPartyID);
  if (reservedItor != m_ReservedPlayers.end()) {
    CMemorialDungeonReservedPlayer& player = *reservedItor;
    CMemorialDungeonFileLog::GetObj()->WriteLog(
        "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\memorial dungeon\\memorialdungeonmgr.cpp", 356, 0,
        in_hPartyID, "fail Subscription duplicate");
    SendPacket_IZ_MEMORIALDUNGEON_MSG2(in_ZSID, in_hPartyID, 1, player.m_Name);
    return;
  }

  N2DualKeyMap<unsigned long, unsigned int, CMemorialDungeon*>::Iterator dungeonItor = m_Dungeons.find(in_hPartyID);
  if (dungeonItor != m_Dungeons.end()) {
    CMemorialDungeon* dungeon = *dungeonItor;
    CMemorialDungeonFileLog::GetObj()->WriteLog(
        "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\memorial dungeon\\memorialdungeonmgr.cpp", 378, 0,
        in_hPartyID, "fail Subscription already used[%s]", dungeon->GetMemorialDungeonName().c_str());
    SendPacket_IZ_MEMORIALDUNGEON_MSG2(in_ZSID, in_hPartyID, 3, dungeon->GetMemorialDungeonName());
    return;
  }

  const int queue = m_ReservedPlayers.size() + 1;
  ++g_memorialDungeonSeq;
  if (m_ReservedPlayers.insert(g_memorialDungeonSeq, in_hPartyID,
                               CMemorialDungeonReservedPlayer(in_ZSID, queue, in_MemorialDungeonName, in_Name, in_hPartyID, in_PartyName)) == true) {
    CMemorialDungeonFileLog::GetObj()->WriteLog(
        "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\memorial dungeon\\memorialdungeonmgr.cpp", 407, 0,
        in_hPartyID, "success Subscription");
    SendPacket_IZ_MEMORIALDUNGEON_SUBSCRIPTION_INFO2(in_ZSID, in_hPartyID, queue, in_MemorialDungeonName);
    CMemorialDungeonDBLogMgr::GetObj()->Add(0, in_MemorialDungeonName, in_PartyName, in_hPartyID, 0);
  } else {
    CMemorialDungeonFileLog::GetObj()->WriteLog(
        "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\memorial dungeon\\memorialdungeonmgr.cpp", 421, 0,
        in_hPartyID, "fail Subscription unknwon");
    SendPacket_IZ_MEMORIALDUNGEON_MSG2(in_ZSID, in_hPartyID, 0, in_MemorialDungeonName);
  }
}

// OFFSET: 0x00430994
// FUNCTION: fn_01613
void CMemorialDungeonMgr::Visa(const int in_unknown_0002, const unsigned long in_AID, const unsigned long in_hPartyID) {
  N2DualKeyMap<unsigned long, unsigned int, CMemorialDungeon*>::Iterator itor = m_Dungeons.find(in_hPartyID);
  if (itor == m_Dungeons.end()) {
    return;
  }

  CMemorialDungeon* dungeon = *itor;
  if (dungeon->m_State != CMemorialDungeon::STATE_RUN) {
    return;
  }
  if (dungeon->GetName().empty()) {
    return;
  }
  if (dungeon->m_Players.size() >= dungeon->m_MaxPlayer) {
    SendMemorialDungeonCommand(in_AID, in_unknown_0002, 1);
    return;
  }

  PACKET_IZ_MEMORIALDUNGEON_29D8 packet = {};
  packet.PacketType = 0x29D8;
  packet.unknown_0002 = in_unknown_0002;
  packet.AID = in_AID;
  packet.ZSID = dungeon->m_ZSID;
  memcpy(packet.mapName, dungeon->GetName().c_str(), sizeof(packet.mapName));
  packet.mapName[sizeof(packet.mapName) - 1] = '\0';
  packet.EnterX = dungeon->m_EnterX;
  packet.EnterY = dungeon->m_EnterY;
  g_userMgr.SendToZoneServer(packet.AID, sizeof(packet), reinterpret_cast<const char*>(&packet));
}

// OFFSET: 0x004312BA
// FUNCTION: fn_01637
bool CMemorialDungeonMgr::IsReserved(const unsigned long in_hPartyID) {
  N2DualKeyMap<unsigned long, unsigned long, CMemorialDungeonReservedPlayer>::Iterator itor = m_ReservedPlayers.find2(in_hPartyID);
  return itor != m_ReservedPlayers.end();
}

// OFFSET: 0x004300F6
// FUNCTION: fn_01609
void CMemorialDungeonMgr::RequestDestroy(const unsigned long in_MemorialDungeonID) {
  N2DualKeyMap<unsigned long, unsigned int, CMemorialDungeon*>::Iterator itor = m_Dungeons.find(in_MemorialDungeonID);
  if (itor == m_Dungeons.end()) {
    return;
  }
  CMemorialDungeon* dungeon = *itor;
  if (dungeon->m_State == CMemorialDungeon::STATE_RUN) {
    N3MessageMgr::GetObj()->Post(dungeon->GetMyID(), 0xB0003, 0, 0);
  }
}

// OFFSET: 0x0043017C
// FUNCTION: fn_01610
void CMemorialDungeonMgr::PlayerKick(const unsigned long in_MemorialDungeonID, const unsigned long in_GID, const unsigned long in_AID) {
  N2DualKeyMap<unsigned long, unsigned int, CMemorialDungeon*>::Iterator itor = m_Dungeons.find(in_MemorialDungeonID);
  if (itor == m_Dungeons.end()) {
    return;
  }
  CMemorialDungeon* dungeon = *itor;
  if (dungeon->m_State == CMemorialDungeon::STATE_RUN) {
    dungeon->PlayerKick(in_GID, in_AID);
  }
}

