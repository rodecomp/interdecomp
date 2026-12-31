#pragma once

#include "RagnarokServer/InterServer/MSPacketHandler.h"
#include "RagnarokServer/shared/Client.h"

class CMClient : public CClient {
private:
  /* 0028 */ CMCPacketHandler m_packetHandler;
  /* 0038 */ unsigned long m_lastPacketTime;
  /* 003C */ int m_state;
  /* 0040 */ char m_id[24];
  /* 0058 */ char m_password[24];
  /* 0070 */ int m_clientId;
  /* 0074 */ unsigned long m_ipAddr;

public:
  CMClient();
  virtual ~CMClient();

  void Init(CAsyncStream* stream, unsigned long ipAddr);
  int Process();
  int fn_00842(char* id, char* password);
  const char* fn_00843();
  int fn_00844();
  int fn_00846();
  void fn_00848(unsigned long time);
  void fn_00849(int clientId);
  void fn_00850(int state);
};

static_assert(sizeof(CMClient) == 0x78, "");

extern CMClient g_mClient;
