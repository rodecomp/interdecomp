#pragma once

#include <winsock2.h>
#include <windows.h>
#include <map>
#include <string>

#include "RagnarokServer/InterServer/ZServer.h"
#include "RagnarokServer/NetLib/MemoryMgr.h"

class CZServerMgr {
public:
  /* 0004 */ CMemoryMgr<CZServer> m_zsvrMPool;
  /* 0028 */ CRITICAL_SECTION m_cs;
  /* 0040 */ int unknown_0040;
  /* 0044 */ int unknown_0044;
  /* 0048 */ std::map<int, CZServer*> m_zsvrs;

  CZServerMgr();
  virtual ~CZServerMgr();

  void AddInstantMap(int zsid, const int mapID, const std::string mapName, const int type);
  void Add(int zsid, CZServer* zsvr, unsigned long ipAddr);
  CZServer* Alloc();
  void SendAll(short length, const char* data);
  void SendAll(int hsid, int length, const char* data);
  CAsyncStream* GetStream(int zsid);
  void Free(CZServer* zsvr);
  int GetCount();
  bool InitPool(int count);
  BOOL IsExist(int zsid);
  void WriteMapStatistic(long time);
  void WriteZSvrStatistic(long time);
  void RemoveInstantMap(int zsid, const std::string mapName);
  int SearchInstantMapZSID(int hsid, int zsid);
  void Send(int zsid, short length, const char* data);
  void Send(int hsid, int zsid, int length, const char* data);
};

static_assert(sizeof(CZServerMgr) == 0x50, "");
