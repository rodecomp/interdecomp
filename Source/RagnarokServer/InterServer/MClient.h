#pragma once

#include "RagnarokServer/InterServer/MSPacketHandler.h"
#include "RagnarokServer/shared/Client.h"

class CMClient : public CClient {
public:
  /* 0028 */ CMCPacketHandler m_packetHandler;
  /* 0038 */ unsigned long m_lastPacketTime;
  /* 003C */ int m_state;
  /* 0040 */ char m_id[24];
  /* 0058 */ char m_password[24];
  /* 0070 */ int m_clientId;
  /* 0074 */ unsigned long m_ipAddr;

  CMClient();
  virtual ~CMClient();

  // INLINED
  unsigned long GetIPAddr() const {
    return m_ipAddr;
  }

  void Init(CAsyncStream* stream, unsigned long ipAddr);
  int Process();
  int Authenticate(char* id, char* password);
  const char* GetID();
  int GetClientID();
  int GetState();
  void SetLastPacketTime(unsigned long time);
  void SetClientID(int clientId);
  void fn_00850(int state);
};

static_assert(sizeof(CMClient) == 0x78, "");

extern CMClient g_mClient;
