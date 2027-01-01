#include "RagnarokServer/InterServer/ZServer.h"
#include <timeapi.h>
#include <cstddef>
#include <cstring>
#include <new>
#include <utility>
#include <vector>

#include "RagnarokServer/InterServer/IGuildMgr.h"
#include "RagnarokServer/InterServer/Ranking/CRankingMgr.h"
#include "RagnarokServer/InterServer/Statistics/MapStatisticLogMgr.h"
#include "RagnarokServer/InterServer/Statistics/ZSvrStatisticLogMgr.h"
#include "RagnarokServer/shared/CMapInfoMgr.h"
#include "RagnarokServer/shared/CServerInfoMgr.h"
#include "RagnarokServer/shared/NCriticalErrorLog.h"

int GetGuildWarEnabled(int in_Type);

enum {
  HEADER_ZI_CONNECT = 0x29C8,
  HEADER_IZ_INSTANTMAP_RESULT = 0x2A47,
  HEADER_IZ_LIVE_PING = 0x2A8F,
};

#pragma pack(push, 1)
struct PACKET_ZI_CONNECT {
  /* 0000 */ short header;
};

struct PACKET_IZ_LIVE_PING {
  /* 0000 */ short header;
};

struct PACKET_IZ_INSTANTMAP_RESULT {
  /* 0000 */ short header;
  /* 0002 */ int mapID;
  /* 0006 */ unsigned char result;
  /* 0007 */ char mapName[24];
};
#pragma pack(pop)

static_assert(sizeof(PACKET_IZ_INSTANTMAP_RESULT) == 0x1F, "");

class CAsyncStream {
public:
  /* 0004 */ char unknown_0004[0x34];
  /* 0038 */ CPacketQueue m_receiveQueue;

  virtual ~CAsyncStream();

  void Send(int size, const char* data);
};

namespace {
class lcZSVRLivePing : public N3SchedulerTask<CZServer> {
public:
  // INLINED
  lcZSVRLivePing() : N3SchedulerTask<CZServer>(1, timeGetTime() + 3000) {
  }
  virtual bool operator()(CZServer* in_pObject);

};

// OFFSET: 0x0040D610
// FUNCTION: fn_00571
bool lcZSVRLivePing::operator()(CZServer* in_pObject) {
  const unsigned long now = timeGetTime();
  if (in_pObject->m_PacketHandler.m_LastRecvTime + 18000 < now) {
    in_pObject->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\zserver.cpp", 119, 4, timeGetTime());
  } else if (in_pObject->m_LastSendTime + 3000 < now) {
    PACKET_IZ_LIVE_PING packet;
    packet.header = HEADER_IZ_LIVE_PING;
    in_pObject->Send(sizeof(packet), reinterpret_cast<const char*>(&packet));
  }
  m_Time += 3000;
  return false;
}
}

namespace std {
// OFFSET: 0x0040D28B
// FUNCTION: fn_00557
template <>
template <>
inline void shared_ptr<N3SchedulerTask<CZServer> >::_Setp(lcZSVRLivePing* _Px, false_type) {
  _TRY_BEGIN
  _Set_ptr_rep_and_enable_shared(_Px, new _Ref_count<lcZSVRLivePing>(_Px));
  _CATCH_ALL
  delete _Px;
  _RERAISE;
  _CATCH_END
}
}

// OFFSET: 0x0040D3A7
// FUNCTION: fn_00562
CZServer::CZServer() : m_IPAddr(0), m_LastSendTime(timeGetTime()) {
  m_ZSID = -1;
}

// OFFSET: 0x0040D58D
// FUNCTION: fn_00570
CZServer::~CZServer() {
}

// OFFSET: 0x0040D760
// FUNCTION: fn_00577
void CZServer::AddErrorCnt(const char* in_pFileName, const int in_Line, const unsigned long in_Cnt, const unsigned long in_Time) {
  NCriticalErrorLog::GetObj()->WriteFmt(in_pFileName, in_Line, "in_Cnt(%d)", in_Cnt);
  CClient::AddErrorCnt(in_pFileName, in_Line, in_Cnt, in_Time);
}

// OFFSET: 0x0040D79A
// FUNCTION: fn_00578
void CZServer::AddInstantMap(const int in_MapID, const std::string in_MapName, const int in_Type) {
  CMapInfo mapInfo;
  mapInfo.ZSID = m_ZSID;
  mapInfo.type = in_Type;
  mapInfo.MapID = in_MapID;
  mapInfo.bPlayerEnter = true;
  strncpy_s(mapInfo.Name, sizeof(mapInfo.Name), in_MapName.c_str(), _TRUNCATE);
  mapInfo.Name[sizeof(mapInfo.Name) - 1] = '\0';
  CMapInfoMgr::GetObj()->InstantMapAdd(mapInfo);
  m_Maps.insert(std::make_pair(in_MapName, 0));
  ++m_InstantMapCnt;
}

// OFFSET: 0x0040D85B
// FUNCTION: fn_00579
void CZServer::EnterMap(const std::string in_MapName) {
  std::map<std::string, int>::iterator iter = m_Maps.find(in_MapName);
  if (iter != m_Maps.end()) {
    ++iter->second;
    ++unknown_0070;
  }
}

// OFFSET: 0x0040D89F
// FUNCTION: fn_00580
void CZServer::OnClose() {
  m_Scheduler.Remove(1);
  m_Scheduler.Reset();
}

// OFFSET: 0x0040D90E
// FUNCTION: fn_00582
int CClient::GetType() {
  return 4;
}

// FOLDED: fn_00582
int CClient::GetClientType() {
  return 4;
}

// OFFSET: 0x0040D912
// FUNCTION: fn_00583
int CZServer::GetZSID() {
  return m_ZSID;
}

// OFFSET: 0x0040D91E
// FUNCTION: fn_00585
void CClient::Init() {
  m_time = timeGetTime();
}

// OFFSET: 0x0040D92C
// FUNCTION: fn_00586
void CZServer::Init(const int in_SID, CAsyncStream* in_pStream) {
  m_PacketHandler.SetMyOwner(this);
  m_ZSID = -1;
  m_stream = in_pStream;
  m_count = 0;
  m_IPAddr = 0;
  m_time = 0;
  m_bNeedGuildInit = 1;
  m_GuildInitTime = timeGetTime() + 1000;
  m_bGuildInfoSent = 1;
  m_GuildList.clear();
  m_Maps.clear();

  std::vector<int> mapIDs = CMapInfoMgr::GetObj()->GetMapIDList();
  for (std::vector<int>::iterator iter = mapIDs.begin(); iter != mapIDs.end(); ++iter) {
    std::pair<bool, CMapInfo> result = CMapInfoMgr::GetObj()->GetMapInfo(*iter);
    if (!result.first)
      continue;
    if (result.second.ZSID != in_SID)
      continue;
    m_Maps.insert(std::make_pair(std::string(result.second.Name), 0));
  }

  unknown_0070 = 0;
  m_UsedMemoryKBytes = 0;
  unknown_0078 = 0;
  m_InstantMapCnt = 0;
  m_ConnectSeq = 0;
  m_bRefuseCreateInstantMap = 1;

  PACKET_ZI_CONNECT packet;
  packet.header = HEADER_ZI_CONNECT;
  in_pStream->m_receiveQueue.resetANDinsert(sizeof(packet), reinterpret_cast<const char*>(&packet));
  m_HSID = CServerInfoMgr::GetObj()->GetDestinationSID(in_SID, CServerInfoMgr::TargetOneSID);
  m_LastSendTime = timeGetTime();
  m_Scheduler.Reset();
  lcZSVRLivePing* task = new (std::nothrow) lcZSVRLivePing;
  m_Scheduler.Insert(N3Scheduler<CZServer>::TaskPtr(task));
}

// OFFSET: 0x0040DB56
// FUNCTION: fn_00587
void CZServer::SetConnectSeq() {
  m_ConnectSeq = ++g_memorialDungeonSeq;
}

// OFFSET: 0x0040DB68
// FUNCTION: fn_00588
int CZServer::Process() {
  if (GetGuildWarEnabled(0) != 0) {
    if (m_bNeedGuildInit != 0) {
      if (m_GuildInitTime < timeGetTime()) {
        CIGuildMgr::GetObj()->InitZServerGuildInfo(m_ZSID, &m_GuildList);
        m_bNeedGuildInit = 0;
        if (m_GuildList.size() != 0) {
          m_bGuildInfoSent = 0;
        }
        CRankingMgr::GetObj()->SendAllRankLists();
      }
    }
    if (m_bGuildInfoSent == 0) {
      unsigned long GDID = m_GuildList.front();
      m_GuildList.pop_front();
      CIGuildMgr::GetObj()->SendGuildInfo(m_ZSID, GDID);
      if (m_GuildList.size() == 0) {
        m_bGuildInfoSent = 1;
      }
    }
  }
  m_Scheduler.Process(this);
  return m_PacketHandler.OnProcess() == -1 ? -1 : 0;
}

// OFFSET: 0x0040DC0A
// FUNCTION: fn_00589
void CZServer::WriteMapStatistic(const long in_Time) {
  std::map<std::string, int> maps;
  for (std::map<std::string, int>::iterator iter = m_Maps.begin(); iter != m_Maps.end(); ++iter) {
    maps.insert(std::make_pair(iter->first, iter->second));
  }
  CMAPStatisticLogMgr::GetObj()->Add(in_Time, m_ZSID, maps);
}

// OFFSET: 0x0040DCB7
// FUNCTION: fn_00590
void CZServer::WriteZSvrStatistic(const long in_Time) {
  CZSVRStatisticLogMgr::GetObj()->Add(in_Time, m_ZSID, unknown_0070, unknown_0078, m_UsedMemoryKBytes, m_Maps.size(), m_InstantMapCnt);
}

// OFFSET: 0x0040DCDE
// FUNCTION: fn_00591
void CZServer::RemoveInstantMap(const std::string in_MapName) {
  std::map<std::string, int>::iterator iter = m_Maps.find(in_MapName);
  if (iter != m_Maps.end()) {
    m_Maps.erase(iter);
    --m_InstantMapCnt;
  }
}

// OFFSET: 0x0040DD2C
// FUNCTION: fn_00592
void CZServer::LeaveMap(const std::string in_MapName) {
  std::map<std::string, int>::iterator iter = m_Maps.find(in_MapName);
  if (iter != m_Maps.end()) {
    --iter->second;
    --unknown_0070;
  }
}

// OFFSET: 0x0040DD70
// FUNCTION: fn_00593
void CClient::Send(const int in_Length, const char* in_pData) {
  m_stream->Send(in_Length, in_pData);
}

// OFFSET: 0x0040DD7C
// FUNCTION: fn_00594
void CZServer::Send(const int in_Length, const char* in_pData) {
  m_stream->Send(in_Length, in_pData);
  m_LastSendTime = timeGetTime();
}

// OFFSET: 0x0040DD9E
// FUNCTION: fn_00595
void CZServer::SendInstantMapResult(const int in_MapID, const unsigned char in_Result, const std::string in_MapName) {
  PACKET_IZ_INSTANTMAP_RESULT packet = {0};
  packet.header = HEADER_IZ_INSTANTMAP_RESULT;
  packet.mapID = in_MapID;
  packet.result = in_Result;
  strncpy_s(packet.mapName, sizeof(packet.mapName), in_MapName.c_str(), _TRUNCATE);
  Send(sizeof(packet), reinterpret_cast<const char*>(&packet));
}

// OFFSET: 0x0040DE14
// FUNCTION: fn_00596
void CZServer::SetServerInfo(const int in_ZSID, const unsigned long in_IPAddr) {
  m_ZSID = in_ZSID;
  m_IPAddr = in_IPAddr;
}

// OFFSET: 0x0040F3BC
// FUNCTION: fn_00664
CZSPacketHandler::CZSPacketHandler() {
  m_LastRecvTime = timeGetTime();
}

// OFFSET: 0x0040F5FC
// FUNCTION: fn_00673
CZSPacketHandler::~CZSPacketHandler() {
}
