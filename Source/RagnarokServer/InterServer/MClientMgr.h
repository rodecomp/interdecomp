#pragma once

#include <windows.h>
#include <map>

#include "RagnarokServer/InterServer/MClient.h"
#include "RagnarokServer/NetLib/MemoryMgr.h"

class CMClientMgr {
protected:
  /* 0004 */ int m_lastClientId;
  /* 0008 */ std::map<int, CMClient*> m_clients;
  /* 0010 */ CMemoryMgr<CMClient> m_clientPool;
  /* 0034 */ CRITICAL_SECTION m_CS;

public:
  CMClientMgr();
  virtual ~CMClientMgr();

  int Add(CMClient* client);
  CMClient* Alloc();
  void Free(CMClient* client);
  void Init(int count);
  void Send(int clientId, short length, const char* data);
};

static_assert(sizeof(CMClientMgr) == 0x4C, "");
