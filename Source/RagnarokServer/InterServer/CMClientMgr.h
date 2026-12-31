#pragma once

#include <winsock2.h>
#include <windows.h>
#include <map>

#include "RagnarokServer/NetLib/AsyncStream.h"
#include "RagnarokServer/NetLib/MemoryMgr.h"
#include "RagnarokServer/shared/Client.h"

class CMClient;

class CMCPacketHandler : public CAsyncStreamHandler {
public:
  /* 0004 */ CPacketQueue* m_recvQueue;
  /* 0008 */ short m_oldHeader;
  /* 000C */ CMClient* m_client;

  virtual int OnProcess();
  virtual int OnRecvHook(int length, char* data);
  virtual void OnRecvOverflow(int length);
  virtual void OnRecv(int length);
  virtual void OnClose();
  virtual void OnCloseByReason(int reason);
  virtual void SetLastError(int error);
  virtual void AddSendBytes(int length);
  virtual void SetQueue(CPacketQueue* queue);
};

static_assert(sizeof(CMCPacketHandler) == 0x10, "");

class CMClient : public CClient {
public:
  /* 0028 */ CMCPacketHandler m_packetHandler;
  /* 0038 */ unsigned long unknown_0038;
  /* 003C */ int unknown_003C;
  /* 0040 */ char m_id[24];
  /* 0058 */ char m_password[24];
  /* 0070 */ int unknown_0070;
  /* 0074 */ unsigned long m_ipAddr;

  void fn_00845(CAsyncStream* stream, unsigned long ipAddr);
  int fn_00847();
};

static_assert(offsetof(CMClient, m_ipAddr) == 0x74, "");

class CMClientMgr {
public:
  /* 0004 */ int m_lastClientId;
  /* 0008 */ std::map<int, CMClient*> m_clients;
  /* 0010 */ CMemoryMgr<CMClient> m_clientMPool;
  /* 0034 */ CRITICAL_SECTION m_CS;

  CMClientMgr();
  virtual ~CMClientMgr();

  int fn_00867(CMClient* client);
  CMClient* fn_00868();
  void fn_00869(CMClient* client);
  void Init(int count);
};

static_assert(sizeof(CMClientMgr) == 0x4C, "");
