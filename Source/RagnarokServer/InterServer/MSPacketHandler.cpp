#include <winsock2.h>
#include <windows.h>
#include <timeapi.h>
#include <string>
#include <vector>

#include "RagnarokServer/NetLib/PacketQueue.h"
#include "RagnarokServer/shared/NCriticalErrorLog.h"

enum ManagerPacketHeader {
  HEADER_CONNECTION_CLOSED = 0x2911,
  HEADER_IZ_REQ_SERVERSTATE = 0x2933,
  HEADER_MI_ENTER = 0x2AF8,
  HEADER_MI_REQ_SERVERSTATE = 0x2AF9,
  HEADER_MI_MSG = 0x2AFA,
  HEADER_MI_SHOTDOWN = 0x2AFB,
  HEADER_IM_CONTROLFAIL = 0x2AFC,
  HEADER_IM_SERVERSTATE = 0x2AFE,
  HEADER_MI_GET_GUILD_INFO = 0x2B01,
  HEADER_MI_GUILD_INFO_INIT = 0x2B03,
  HEADER_MI_ALLY_GUILD_INIT = 0x2B05,
  HEADER_MI_REQ_EDIT_EXP = 0x2B09,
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

class CClient {
public:
  virtual ~CClient();
  virtual int GetType() = 0;
  virtual int GetClientType() = 0;
  virtual void fn_02553(const char* fileName, int line, unsigned long count, unsigned long time);
  virtual void Init();
  virtual void Send(int length, const char* data);
};

class CMClient : public CClient {
public:
  int fn_00844();
  int fn_00846();
  void fn_00848(unsigned long time);
};

class CZsvrMgr {
  static CZsvrMgr* m_cpSelf;

public:
  // INLINED
  static CZsvrMgr* GetObj() {
    return m_cpSelf;
  }

  virtual ~CZsvrMgr();

  int fn_00629(int zoneServerId);
  void fn_00634(int zoneServerId, short length, const char* data);
};

class CPacketHandler {
public:
  /* 0004 */ CPacketQueue* m_recvQueue;

  virtual int OnProcess() = 0;
  virtual int OnRecvHook(int length, char* data) = 0;
  virtual void OnRecvOverflow(int length) = 0;
  virtual void OnRecv(int length) = 0;
  virtual void OnClose();
  virtual void OnCloseByReason(int reason);
  virtual void SetLastError(int error) = 0;
  virtual void AddSendBytes(int length) = 0;
  virtual void SetQueue(CPacketQueue* queue) = 0;
};

class CMCPacketHandler : public CPacketHandler {
public:
  /* 0008 */ short m_oldHeader;
  /* 000C */ CMClient* m_client;

  virtual void OnClose();
  virtual ~CMCPacketHandler();

  int DispatchPacket(short header, int length);
  void fn_00880(int length);
  void fn_00881(int length);
  void fn_00882(int length);
  void fn_00883(int length);
  void OnReqServerState(int length);
  void fn_00885(int length);
  void fn_00886(const char* data);
  void fn_00887(const PACKET_MI_REQ_EDIT_EXP2* packet);
  void fn_00888(const PACKET_MI_REQ_EDIT_EXP* packet);
  void SendControlFail(int errorCode, bool addError);
};

static_assert(sizeof(CMCPacketHandler) == 0x10, "");

// OFFSET: 0x004171B3
// FUNCTION: fn_00877
int CMCPacketHandler::DispatchPacket(short header, int length) {
  switch (header) {
  case HEADER_CONNECTION_CLOSED:
    return 0;
  case HEADER_MI_ENTER:
    this->fn_00881(length);
    break;
  case HEADER_MI_REQ_SERVERSTATE:
    this->OnReqServerState(length);
    break;
  case HEADER_MI_MSG: {
    std::vector<char> buffer(length, 0);
    this->m_recvQueue->GetData(length, &buffer[0]);
    this->fn_00886(&buffer[0]);
    break;
  }
  case HEADER_MI_SHOTDOWN:
    this->fn_00885(length);
    break;
  case HEADER_MI_GET_GUILD_INFO:
    this->fn_00882(length);
    break;
  case HEADER_MI_GUILD_INFO_INIT:
    this->fn_00883(length);
    break;
  case HEADER_MI_ALLY_GUILD_INIT:
    this->fn_00880(length);
    break;
  case HEADER_MI_REQ_EDIT_EXP: {
    PACKET_MI_REQ_EDIT_EXP packet = {0};
    this->m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
    this->fn_00888(&packet);
    break;
  }
  case HEADER_MI_REQ_EDIT_EXP2: {
    PACKET_MI_REQ_EDIT_EXP2 packet = {0};
    this->m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
    this->fn_00887(&packet);
    break;
  }
  case HEADER_MI_2B0D: {
    PACKET_MI_2B0D packet = {0};
    this->m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
    break;
  }
  default:
    this->m_client->fn_02553("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\mspackethandler.cpp", 226, 4, timeGetTime());
    NCriticalErrorLog::GetObj()->WriteFmt(
      "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\mspackethandler.cpp", 230,
      "Unknown Manager packetsize:%d Freesize:%d , Size:%d, header:%d", length, this->m_recvQueue->GetFreeSize(), this->m_recvQueue->GetSize(), header
    );
    return 0;
  }
  return -1;
}

// OFFSET: 0x00417375
// FUNCTION: fn_00878
void CPacketHandler::OnCloseByReason(int reason) {
  this->OnClose();
}

// OFFSET: 0x0041737D
// FUNCTION: fn_00879
void CMCPacketHandler::OnClose() {
  this->m_client->fn_02553("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\mspackethandler.cpp", 43, 4, timeGetTime());
}

// OFFSET: 0x004175FD
// FUNCTION: fn_00884
void CMCPacketHandler::OnReqServerState(int length) {
  this->m_client->fn_00848(timeGetTime());

  PACKET_MI_REQ_SERVERSTATE request = {0};
  this->m_recvQueue->GetData(sizeof(request), reinterpret_cast<char*>(&request));

  if (!this->m_client->fn_00846()) {
    this->m_client->fn_02553("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\mspackethandler.cpp", 325, 4, timeGetTime());
    return;
  }

  PACKET_IZ_REQ_SERVERSTATE zoneRequest;
  zoneRequest.header = HEADER_IZ_REQ_SERVERSTATE;
  zoneRequest.field_0002 = request.field_0006;
  zoneRequest.managerId = this->m_client->fn_00844();
  if (CZsvrMgr::GetObj()->fn_00629(request.zoneServerId)) {
    CZsvrMgr::GetObj()->fn_00634(request.zoneServerId, sizeof(zoneRequest), reinterpret_cast<const char*>(&zoneRequest));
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

// OFFSET: 0x00417EA6
// FUNCTION: fn_00890
void CMCPacketHandler::SendControlFail(int errorCode, bool addError) {
  PACKET_IM_CONTROLFAIL packet;
  packet.header = HEADER_IM_CONTROLFAIL;
  packet.errorCode = errorCode;
  this->m_client->Send(sizeof(packet), reinterpret_cast<const char*>(&packet));
  if (addError == true) {
    this->m_client->fn_02553("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\mspackethandler.cpp", 690, 4, timeGetTime());
  }
}
