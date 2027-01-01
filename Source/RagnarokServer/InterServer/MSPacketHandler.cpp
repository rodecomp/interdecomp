#include <winsock2.h>
#include <windows.h>
#include <timeapi.h>
#include <string>
#include <vector>

namespace std {

// OFFSET: 0x00409E0C
// FUNCTION: fn_00460
template <>
void vector<char>::_Reallocate_exactly(const size_type _Newcapacity) {
  const size_type _Size = size();
  const pointer _Newvec = this->_Getal().allocate(_Newcapacity);
  _TRY_BEGIN
  _Umove_if_noexcept(this->_Myfirst(), this->_Mylast(), _Newvec);
  _CATCH_ALL
  this->_Getal().deallocate(_Newvec, _Newcapacity);
  _RERAISE;
  _CATCH_END
  _Change_array(_Newvec, _Size, _Newcapacity);
}

template class vector<char>;

}

#include <malloc.h>

#include "RagnarokServer/NetLib/AsyncStream.h"
#include "RagnarokServer/NetLib/PacketQueue.h"
#include "RagnarokServer/shared/CErrorLog.h"
#include "RagnarokServer/shared/CPacketSizeMgr.h"
#include "RagnarokServer/shared/CServerInfoMgr.h"
#include "RagnarokServer/shared/Client.h"
#include "RagnarokServer/shared/NCriticalErrorLog.h"
#include "RagnarokServer/shared/NIPAddr.h"
#include "RagnarokServer/InterServer/CManagerAuth.h"
#include "RagnarokServer/InterServer/IGuildMgr.h"
#include "RagnarokServer/InterServer/MClient.h"
#include "RagnarokServer/InterServer/MServerLog.h"
#include "RagnarokServer/InterServer/ServerExpInfoMgr.h"
#include "RagnarokServer/InterServer/ZSvr/CZsvrMgr.h"

const char* NIPAddapter(const NIPAddr& addr);

enum ManagerPacketHeader {
  HEADER_CONNECTION_CLOSED = 0x2911,
  HEADER_IZ_MSG = 0x291F,
  HEADER_IZ_SHOTDOWN = 0x292F,
  HEADER_IZ_REQ_SERVERSTATE = 0x2933,
  HEADER_IZ_EXP_INFO = 0x2A3F,
  HEADER_MI_ENTER = 0x2AF8,
  HEADER_MI_REQ_SERVERSTATE = 0x2AF9,
  HEADER_MI_MSG = 0x2AFA,
  HEADER_MI_SHOTDOWN = 0x2AFB,
  HEADER_IM_CONTROLFAIL = 0x2AFC,
  HEADER_IM_ZONE_SERVERS = 0x2AFD,
  HEADER_IM_SERVERSTATE = 0x2AFE,
  HEADER_MI_GET_GUILD_INFO = 0x2B01,
  HEADER_MI_GUILD_INFO_INIT = 0x2B03,
  HEADER_IM_GUILD_INFO_INIT = 0x2B04,
  HEADER_MI_ALLY_GUILD_INIT = 0x2B05,
  HEADER_IM_ALLY_GUILD_INIT = 0x2B06,
  HEADER_MI_REQ_EDIT_EXP = 0x2B09,
  HEADER_IM_EXP_INFO = 0x2B0A,
  HEADER_MI_REQ_EDIT_EXP2 = 0x2B0B,
  HEADER_MI_2B0D = 0x2B0D,
};

#pragma pack(push, 1)
struct PACKET_MI_REQ_SERVERSTATE {
  /* 0000 */ short header;
  /* 0002 */ int zoneServerId;
  /* 0006 */ int field_0006;
};

struct PACKET_IZ_REQ_SERVERSTATE {
  /* 0000 */ short header;
  /* 0002 */ int field_0002;
  /* 0006 */ int managerId;
};

struct PACKET_IM_SERVERSTATE {
  /* 0000 */ short header;
  /* 0002 */ int zoneServerId;
  /* 0006 */ int field_0006;
  /* 000A */ int field_000A;
  /* 000E */ int field_000E;
};

struct PACKET_IM_CONTROLFAIL {
  /* 0000 */ short header;
  /* 0002 */ int errorCode;
};

struct PACKET_MI_REQ_EDIT_EXP {
  /* 0000 */ short header;
  /* 0002 */ char id[24];
  /* 001A */ char password[24];
  /* 0032 */ int exp;
  /* 0036 */ int death;
  /* 003A */ int drop;
};

struct PACKET_MI_REQ_EDIT_EXP2 {
  /* 0000 */ short header;
  /* 0002 */ int exp;
  /* 0006 */ int death;
  /* 000A */ int drop;
};

struct PACKET_MI_ENTER {
  /* 0000 */ short header;
  /* 0002 */ char id[24];
  /* 001A */ char password[24];
};

struct PACKET_IM_EXP_INFO {
  /* 0000 */ short header;
  /* 0002 */ int result;
  /* 0006 */ int exp;
  /* 000A */ int death;
  /* 000E */ int drop;
};

struct PACKET_IZ_EXP_INFO {
  /* 0000 */ short header;
  /* 0002 */ int managerId;
  /* 0006 */ int exp;
  /* 000A */ int death;
  /* 000E */ int drop;
};

struct PACKET_MI_GUILD_REQUEST {
  /* 0000 */ short header;
  /* 0002 */ unsigned long GDID;
};

struct PACKET_IM_GUILD_RESULT {
  /* 0000 */ short header;
  /* 0002 */ char result;
};

struct PACKET_MI_MSG {
  /* 0000 */ short header;
  /* 0002 */ unsigned short length;
  /* 0004 */ int unknown_0004;
  /* 0008 */ char message[1];
};

struct PACKET_IZ_MSG {
  /* 0000 */ short header;
  /* 0002 */ unsigned short length;
};

struct PACKET_MI_SHOTDOWN {
  /* 0000 */ short header;
  /* 0002 */ char unknown_0002[0x1C];
};

struct PACKET_IZ_SHOTDOWN {
  /* 0000 */ short header;
};

struct PACKET_IM_ZONE_SERVERS {
  /* 0000 */ short header;
  /* 0002 */ unsigned short length;
  /* 0004 */ int SIDs[1];
};

struct PACKET_MI_2B0D {
  /* 0000 */ short header;
};
#pragma pack(pop)

static_assert(sizeof(PACKET_MI_REQ_SERVERSTATE) == 0x0A, "");
static_assert(sizeof(PACKET_IZ_REQ_SERVERSTATE) == 0x0A, "");
static_assert(sizeof(PACKET_IM_SERVERSTATE) == 0x12, "");
static_assert(sizeof(PACKET_IM_CONTROLFAIL) == 0x06, "");
static_assert(sizeof(PACKET_MI_REQ_EDIT_EXP) == 0x3E, "");
static_assert(sizeof(PACKET_MI_REQ_EDIT_EXP2) == 0x0E, "");
static_assert(sizeof(PACKET_MI_ENTER) == 0x32, "");
static_assert(sizeof(PACKET_IM_EXP_INFO) == 0x12, "");
static_assert(sizeof(PACKET_IM_GUILD_RESULT) == 0x03, "");
static_assert(sizeof(PACKET_MI_SHOTDOWN) == 0x1E, "");

// GLOBAL: gl_00082
CServerExpInfoMgr* CServerExpInfoMgr::m_cpSelf = NULL;

// GLOBAL: gl_00083
CManagerAuth* CManagerAuth::m_cpSelf = NULL;

// GLOBAL: gl_00084
CErrorLog g_killAllLog;

// GLOBAL: gl_00085
CPacketSizeMgr g_packetSizeMgr;

// OFFSET: 0x0041718A
// FUNCTION: fn_00875
CMCPacketHandler::~CMCPacketHandler() {
}

// OFFSET: 0x004171B3
// FUNCTION: fn_00877
int CMCPacketHandler::DispatchPacket(short header, int length) {
  switch (header) {
  case HEADER_CONNECTION_CLOSED:
    return 0;
  case HEADER_MI_ENTER:
    this->OnEnter(length);
    break;
  case HEADER_MI_REQ_SERVERSTATE:
    this->OnReqServerState(length);
    break;
  case HEADER_MI_MSG: {
    std::vector<char> buffer(length, 0);
    this->m_recvQueue->GetData(length, &buffer[0]);
    this->OnMI_MSG(&buffer[0]);
    break;
  }
  case HEADER_MI_SHOTDOWN:
    this->OnShotdown(length);
    break;
  case HEADER_MI_GET_GUILD_INFO:
    this->OnGetGuildInfo(length);
    break;
  case HEADER_MI_GUILD_INFO_INIT:
    this->OnGuildInfoInit(length);
    break;
  case HEADER_MI_ALLY_GUILD_INIT:
    this->OnAllyGuildInit(length);
    break;
  case HEADER_MI_REQ_EDIT_EXP: {
    PACKET_MI_REQ_EDIT_EXP packet = {0};
    this->m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
    this->OnMI_REQ_EDIT_EXP(&packet);
    break;
  }
  case HEADER_MI_REQ_EDIT_EXP2: {
    PACKET_MI_REQ_EDIT_EXP2 packet = {0};
    this->m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
    this->OnMI_REQ_EDIT_EXP2(&packet);
    break;
  }
  case HEADER_MI_2B0D: {
    PACKET_MI_2B0D packet = {0};
    this->m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
    break;
  }
  default:
    this->m_client->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\mspackethandler.cpp", 226, 4, timeGetTime());
    NCriticalErrorLog::GetObj()->WriteFmt(
      "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\mspackethandler.cpp", 230,
      "Unknown Manager packetsize:%d Freesize:%d , Size:%d, header:%d", length, this->m_recvQueue->GetFreeSize(), this->m_recvQueue->GetSize(), header
    );
    return 0;
  }
  return -1;
}

// OFFSET: 0x00437ECA
// FUNCTION: fn_01916
int CPacketHandler::OnRecvHook(int length, char* data) {
  return 0;
}

// FOLDED: fn_00679
void CPacketHandler::OnRecvOverflow(int length) {
}

// FOLDED: fn_00679
void CPacketHandler::OnRecv(int length) {
}

// OFFSET: 0x00417375
// FUNCTION: fn_00878
void CPacketHandler::OnCloseByReason(int reason) {
  this->OnClose();
}

// FOLDED: fn_00679
void CPacketHandler::SetLastError(int error) {
}

// FOLDED: fn_00679
void CPacketHandler::AddSendBytes(int length) {
}

// OFFSET: 0x0041737D
// FUNCTION: fn_00879
void CMCPacketHandler::OnClose() {
  this->m_client->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\mspackethandler.cpp", 43, 4, timeGetTime());
}

// OFFSET: 0x0041739F
// FUNCTION: fn_00880
void CMCPacketHandler::OnAllyGuildInit(int length) {
  PACKET_MI_GUILD_REQUEST request;
  this->m_recvQueue->GetData(sizeof(request), reinterpret_cast<char*>(&request));
  PACKET_IM_GUILD_RESULT packet;
  packet.header = HEADER_IM_ALLY_GUILD_INIT;
  packet.result = CIGuildMgr::GetObj()->AllyGuildInit(request.GDID);
  this->m_client->Send(sizeof(request), reinterpret_cast<const char*>(&packet));
}

// OFFSET: 0x004173E3
// FUNCTION: fn_00881
void CMCPacketHandler::OnEnter(int length) {
  PACKET_MI_ENTER request;
  this->m_recvQueue->GetData(sizeof(request), reinterpret_cast<char*>(&request));

  if (this->m_client->Authenticate(request.id, request.password)) {
    this->m_client->fn_00850(1);

    std::vector<int> SIDs = CServerInfoMgr::GetObj()->GetZoneServerSIDs(CServerInfoMgr::GetObj()->m_LocalServerInfo.m_SID);
    int packetLength = sizeof(int) * SIDs.size() + offsetof(PACKET_IM_ZONE_SERVERS, SIDs);
    PACKET_IM_ZONE_SERVERS* packet = static_cast<PACKET_IM_ZONE_SERVERS*>(_malloca(packetLength));
    if (packet != NULL) {
      packet->header = HEADER_IM_ZONE_SERVERS;
      packet->length = packetLength;
      if (!SIDs.empty()) {
        memcpy_s(packet->SIDs, packetLength - offsetof(PACKET_IM_ZONE_SERVERS, SIDs), &SIDs[0], sizeof(int) * SIDs.size());
      }
      this->m_client->Send(packet->length, reinterpret_cast<const char*>(packet));
      _freea(packet);
    }

    PACKET_IM_EXP_INFO reply = {0};
    reply.header = HEADER_IM_EXP_INFO;
    reply.result = 0;
    reply.exp = CServerExpInfoMgr::GetObj()->m_expFactor.m_rate;
    reply.death = CServerExpInfoMgr::GetObj()->m_deathFactor.m_rate;
    reply.drop = CServerExpInfoMgr::GetObj()->m_dropFactor.m_rate;
    this->m_client->Send(sizeof(reply), reinterpret_cast<const char*>(&reply));
  } else {
    PACKET_IM_CONTROLFAIL packet;
    packet.header = HEADER_IM_CONTROLFAIL;
    packet.errorCode = 0;
    this->m_client->Send(sizeof(packet), reinterpret_cast<const char*>(&packet));
    this->m_client->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\mspackethandler.cpp", 314, 4, timeGetTime());
  }
}

// OFFSET: 0x00417569
// FUNCTION: fn_00882
void CMCPacketHandler::OnGetGuildInfo(int length) {
  PACKET_MI_GUILD_REQUEST request;
  this->m_recvQueue->GetData(sizeof(request), reinterpret_cast<char*>(&request));
  char packet[0x23];
  CIGuildMgr::GetObj()->GetGuildInfo(request.GDID, packet);
  this->m_client->Send(sizeof(packet), packet);
}

// OFFSET: 0x004175B9
// FUNCTION: fn_00883
void CMCPacketHandler::OnGuildInfoInit(int length) {
  PACKET_MI_GUILD_REQUEST request;
  this->m_recvQueue->GetData(sizeof(request), reinterpret_cast<char*>(&request));
  PACKET_IM_GUILD_RESULT packet;
  packet.header = HEADER_IM_GUILD_INFO_INIT;
  packet.result = CIGuildMgr::GetObj()->GuildInfoInit(request.GDID);
  this->m_client->Send(sizeof(packet), reinterpret_cast<const char*>(&packet));
}

// OFFSET: 0x004175FD
// FUNCTION: fn_00884
void CMCPacketHandler::OnReqServerState(int length) {
  this->m_client->SetLastPacketTime(timeGetTime());

  PACKET_MI_REQ_SERVERSTATE request = {0};
  this->m_recvQueue->GetData(sizeof(request), reinterpret_cast<char*>(&request));

  if (!this->m_client->GetState()) {
    this->m_client->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\mspackethandler.cpp", 325, 4, timeGetTime());
    return;
  }

  PACKET_IZ_REQ_SERVERSTATE zoneRequest;
  zoneRequest.header = HEADER_IZ_REQ_SERVERSTATE;
  zoneRequest.field_0002 = request.field_0006;
  zoneRequest.managerId = this->m_client->GetClientID();
  if (CZsvrMgr::GetObj()->IsExist(request.zoneServerId)) {
    CZsvrMgr::GetObj()->Send(request.zoneServerId, sizeof(zoneRequest), reinterpret_cast<const char*>(&zoneRequest));
  } else {
    PACKET_IM_SERVERSTATE state;
    SecureZeroMemory(&state, sizeof(state));
    state.header = HEADER_IM_SERVERSTATE;
    state.zoneServerId = request.zoneServerId;
    state.field_0006 = request.field_0006;
    state.field_000A = 0;
    state.field_000E = -1;
    this->m_client->Send(sizeof(state), reinterpret_cast<const char*>(&state));
  }
}

// OFFSET: 0x004176ED
// FUNCTION: fn_00885
void CMCPacketHandler::OnShotdown(int length) {
  CAsyncStream* stream = this->m_client->m_stream;
  unsigned long ipAddr = stream->GetPeerAddress();
  in_addr addr;
  memcpy(&addr, &ipAddr, sizeof(ipAddr));
  char ipText[80];
  wsprintfA(ipText, "%d.%d.%d.%d", addr.S_un.S_un_b.s_b1, addr.S_un.S_un_b.s_b2, addr.S_un.S_un_b.s_b3, addr.S_un.S_un_b.s_b4);
  g_killAllLog.KillAllLog(ipText);

  PACKET_MI_SHOTDOWN request;
  this->m_recvQueue->GetData(sizeof(request), reinterpret_cast<char*>(&request));
  CIGuildMgr::GetObj()->GuildInfoAllUpdate();

  if (CManagerAuth::GetObj()->GetRight(this->m_client->GetID()) & 2) {
    PACKET_IZ_SHOTDOWN packet;
    packet.header = HEADER_IZ_SHOTDOWN;
    CZsvrMgr::GetObj()->SendAll(sizeof(packet), reinterpret_cast<const char*>(&packet));
  } else {
    this->SendControlFail(2, false);
  }
}

// OFFSET: 0x004177E2
// FUNCTION: fn_00886
void CMCPacketHandler::OnMI_MSG(const char* data) {
  if (!(CManagerAuth::GetObj()->GetRight(this->m_client->GetID()) & 1)) {
    this->SendControlFail(3, false);
    return;
  }

  const PACKET_MI_MSG* request = reinterpret_cast<const PACKET_MI_MSG*>(data);
  int messageLength = request->length - offsetof(PACKET_MI_MSG, message);
  if (messageLength > 0 && messageLength <= 0x200) {
    std::vector<char> buffer(sizeof(PACKET_IZ_MSG), 0);
    PACKET_IZ_MSG* packet = reinterpret_cast<PACKET_IZ_MSG*>(&buffer[0]);
    packet->header = HEADER_IZ_MSG;
    packet->length = messageLength + sizeof(PACKET_IZ_MSG);
    const char* message = request->message;
    buffer.insert(buffer.end(), message, message + messageLength);
    buffer.back() = 0;
    CZsvrMgr::GetObj()->SendAll(buffer.size(), &buffer[0]);
  } else {
    this->m_client->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\mspackethandler.cpp", 365, 4, timeGetTime());
  }
}

// OFFSET: 0x004178DA
// FUNCTION: fn_00887
void CMCPacketHandler::OnMI_REQ_EDIT_EXP2(const PACKET_MI_REQ_EDIT_EXP2* packet) {
  if (!(CManagerAuth::GetObj()->GetRight(this->m_client->GetID()) & 4)) {
    this->SendControlFail(4, false);
    return;
  }

  CMServerLog::GetObj()->WriteFmt("[EDD] %s request exp:%d death:%d drop:%d", NIPAddapter(NIPAddr(this->m_client->GetIPAddr())), packet->exp,
                                  packet->death, packet->drop);

  if (!CServerExpInfoMgr::GetObj()->SetExpInfo(packet->exp, packet->death, packet->drop)) {
    CMServerLog::GetObj()->WriteFmt("[EDD] %s restrict", NIPAddapter(NIPAddr(this->m_client->GetIPAddr())));
    PACKET_IM_EXP_INFO reply = {0};
    reply.header = HEADER_IM_EXP_INFO;
    reply.result = 3;
    this->m_client->Send(sizeof(reply), reinterpret_cast<const char*>(&reply));
    return;
  }

  CMServerLog::GetObj()->WriteFmt("[EDD] %s complete exp:%d death:%d drop:%d", NIPAddapter(NIPAddr(this->m_client->GetIPAddr())),
                                  CServerExpInfoMgr::GetObj()->m_expFactor.m_rate,
                                  CServerExpInfoMgr::GetObj()->m_deathFactor.m_rate, CServerExpInfoMgr::GetObj()->m_dropFactor.m_rate);
  CServerExpInfoMgr::GetObj()->CreateExpInfoFile(CServerExpInfoMgr::GetObj()->m_expFactor.m_rate, CServerExpInfoMgr::GetObj()->m_deathFactor.m_rate,
                                        CServerExpInfoMgr::GetObj()->m_dropFactor.m_rate);

  {
    PACKET_IM_EXP_INFO reply = {0};
    reply.header = HEADER_IM_EXP_INFO;
    reply.result = 0;
    reply.exp = CServerExpInfoMgr::GetObj()->m_expFactor.m_rate;
    reply.death = CServerExpInfoMgr::GetObj()->m_deathFactor.m_rate;
    reply.drop = CServerExpInfoMgr::GetObj()->m_dropFactor.m_rate;
    this->m_client->Send(sizeof(reply), reinterpret_cast<const char*>(&reply));
  }

  {
    PACKET_IZ_EXP_INFO zonePacket = {0};
    zonePacket.header = HEADER_IZ_EXP_INFO;
    zonePacket.managerId = this->m_client->GetClientID();
    zonePacket.exp = CServerExpInfoMgr::GetObj()->m_expFactor.m_rate * 1000;
    zonePacket.death = CServerExpInfoMgr::GetObj()->m_deathFactor.m_rate * 1000;
    zonePacket.drop = CServerExpInfoMgr::GetObj()->m_dropFactor.m_rate * 1000;
    CZsvrMgr::GetObj()->SendAll(sizeof(zonePacket), reinterpret_cast<const char*>(&zonePacket));
  }
}

// OFFSET: 0x00417AE7
// FUNCTION: fn_00888
void CMCPacketHandler::OnMI_REQ_EDIT_EXP(const PACKET_MI_REQ_EDIT_EXP* packet) {
  CMServerLog::GetObj()->WriteFmt("[EDD] %s request exp:%d death:%d drop:%d", NIPAddapter(NIPAddr(this->m_client->GetIPAddr())), packet->exp,
                                  packet->death, packet->drop);

  if (!CServerExpInfoMgr::GetObj()->IsAuthenticate(std::string(packet->id, packet->id + sizeof(packet->id)),
                                              std::string(packet->password, packet->password + sizeof(packet->password)))) {
    CMServerLog::GetObj()->WriteFmt("[EDD] %s auth fail", NIPAddapter(NIPAddr(this->m_client->GetIPAddr())));
    PACKET_IM_EXP_INFO reply = {0};
    reply.header = HEADER_IM_EXP_INFO;
    reply.result = 2;
    this->m_client->Send(sizeof(reply), reinterpret_cast<const char*>(&reply));
    return;
  }

  if (!CServerExpInfoMgr::GetObj()->SetExpInfo(packet->exp, packet->death, packet->drop)) {
    CMServerLog::GetObj()->WriteFmt("[EDD] %s restrict", NIPAddapter(NIPAddr(this->m_client->GetIPAddr())));
    PACKET_IM_EXP_INFO reply = {0};
    reply.header = HEADER_IM_EXP_INFO;
    reply.result = 3;
    this->m_client->Send(sizeof(reply), reinterpret_cast<const char*>(&reply));
    return;
  }

  CMServerLog::GetObj()->WriteFmt("[EDD] %s complete exp:%d death:%d drop:%d", NIPAddapter(NIPAddr(this->m_client->GetIPAddr())),
                                  CServerExpInfoMgr::GetObj()->m_expFactor.m_rate,
                                  CServerExpInfoMgr::GetObj()->m_deathFactor.m_rate, CServerExpInfoMgr::GetObj()->m_dropFactor.m_rate);
  CServerExpInfoMgr::GetObj()->CreateExpInfoFile(CServerExpInfoMgr::GetObj()->m_expFactor.m_rate, CServerExpInfoMgr::GetObj()->m_deathFactor.m_rate,
                                        CServerExpInfoMgr::GetObj()->m_dropFactor.m_rate);

  {
    PACKET_IM_EXP_INFO reply = {0};
    reply.header = HEADER_IM_EXP_INFO;
    reply.result = 0;
    reply.exp = CServerExpInfoMgr::GetObj()->m_expFactor.m_rate;
    reply.death = CServerExpInfoMgr::GetObj()->m_deathFactor.m_rate;
    reply.drop = CServerExpInfoMgr::GetObj()->m_dropFactor.m_rate;
    this->m_client->Send(sizeof(reply), reinterpret_cast<const char*>(&reply));
  }

  {
    PACKET_IZ_EXP_INFO zonePacket = {0};
    zonePacket.header = HEADER_IZ_EXP_INFO;
    zonePacket.managerId = this->m_client->GetClientID();
    zonePacket.exp = CServerExpInfoMgr::GetObj()->m_expFactor.m_rate * 1000;
    zonePacket.death = CServerExpInfoMgr::GetObj()->m_deathFactor.m_rate * 1000;
    zonePacket.drop = CServerExpInfoMgr::GetObj()->m_dropFactor.m_rate * 1000;
    CZsvrMgr::GetObj()->SendAll(sizeof(zonePacket), reinterpret_cast<const char*>(&zonePacket));
  }
}

// OFFSET: 0x00417D47
// FUNCTION: fn_00889
int CMCPacketHandler::OnProcess() {
  short count = 0;
  while (this->m_recvQueue->GetSize() > 1 && count++ < 40) {
    int header = 0;
    this->m_recvQueue->PeekData(sizeof(short), reinterpret_cast<char*>(&header));

    unsigned short packetSize;
    CPacketSizeMgr::Info info = g_packetSizeMgr.IsFixedPacket(static_cast<short>(header));
    if (info.type == 1) {
      packetSize = info.size;
    } else if (info.type == 0) {
      if (this->m_recvQueue->GetSize() < 4) {
        break;
      }
      unsigned long packetHeader = 0;
      this->m_recvQueue->PeekData(sizeof(packetHeader), reinterpret_cast<char*>(&packetHeader));
      packetSize = HIWORD(packetHeader);
      if (packetSize < info.size) {
        NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\mspackethandler.cpp", 71,
                                              "variable packet size minimum guarantee. header(%d) packetSize(%d) min(%d)", static_cast<short>(header),
                                              packetSize, info.size);
        return 0;
      }
    } else {
      NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\mspackethandler.cpp", 77,
                                            "unknown packet receive header(%d)", static_cast<short>(header));
      return 0;
    }

    if (packetSize == 0 || packetSize > 2000) {
      NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\mspackethandler.cpp", 100,
                                            "packetsize:%d Freesize:%d , Size:%d, header:%d, Oldheader:%d", packetSize, this->m_recvQueue->GetFreeSize(),
                                            this->m_recvQueue->GetSize(), static_cast<short>(header), this->m_oldHeader);
      return 0;
    }

    if (this->m_recvQueue->GetSize() >= packetSize) {
      int result = this->DispatchPacket(static_cast<short>(header), packetSize);
      if (result != -1) {
        return result;
      }
      this->m_oldHeader = static_cast<short>(header);
    }
  }
  return -1;
}

// OFFSET: 0x00417EA6
// FUNCTION: fn_00890
void CMCPacketHandler::SendControlFail(int errorCode, bool addError) {
  PACKET_IM_CONTROLFAIL packet;
  packet.header = HEADER_IM_CONTROLFAIL;
  packet.errorCode = errorCode;
  this->m_client->Send(sizeof(packet), reinterpret_cast<const char*>(&packet));
  if (addError == true) {
    this->m_client->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\mspackethandler.cpp", 690, 4, timeGetTime());
  }
}

// OFFSET: 0x00417EF6
// FUNCTION: fn_00891
void CMCPacketHandler::SetMyOwner(CMClient* client) {
  this->m_oldHeader = 0;
  this->m_client = client;
}
