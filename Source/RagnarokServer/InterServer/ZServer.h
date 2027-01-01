#pragma once

#include <winsock2.h>
#include <windows.h>
#include <timeapi.h>
#include <algorithm>
#include <list>
#include <map>
#include <memory>
#include <set>
#include <string>

#include "RagnarokServer/NetLib/PacketHandler.h"
#include "RagnarokServer/NetLib/PacketQueue.h"
#include "RagnarokServer/shared/Client.h"
#include "RagnarokServer/shared/N3Scheduler.h"

class CAsyncStream;
class CZServer;

extern unsigned long g_memorialDungeonSeq;

class CZSPacketHandler : public CPacketHandler {
public:
  /* 0008 */ CZServer* m_pZServer;
  /* 000C */ unsigned long m_LastRecvTime;

  CZSPacketHandler();
  ~CZSPacketHandler();
  virtual int OnProcess();
  virtual int OnRecvHook(int length, char* data);
  virtual void OnRecvOverflow(int length);
  virtual void OnRecv(int length);
  virtual void OnClose();
  virtual void OnCloseByReason(int reason);
  virtual void SetLastError(int error);
  virtual void AddSendBytes(int length);
  virtual void SetQueue(CPacketQueue* queue);

  void SetMyOwner(CZServer* in_pZServer);
};

static_assert(sizeof(CZSPacketHandler) == 0x10, "");

class CZServer : public CClient {
public:
  /* 0028 */ CZSPacketHandler m_PacketHandler;
  /* 0038 */ int m_ZSID;
  /* 003C */ unsigned long m_IPAddr;
  /* 0040 */ int m_bNeedGuildInit;
  /* 0044 */ unsigned long m_GuildInitTime;
  /* 0048 */ std::list<unsigned long> m_GuildList;
  /* 0050 */ int m_bGuildInfoSent;
  /* 0054 */ int m_HSID;
  /* 0058 */ N3Scheduler<CZServer> m_Scheduler;
  /* 0064 */ unsigned long m_LastSendTime;
  /* 0068 */ std::map<std::string, int> m_Maps;
  /* 0070 */ int unknown_0070;
  /* 0074 */ int m_UsedMemoryKBytes;
  /* 0078 */ int unknown_0078;
  /* 007C */ int m_InstantMapCnt;
  /* 0080 */ int m_bRefuseCreateInstantMap;
  /* 0084 */ unsigned long m_ConnectSeq;

  CZServer();
  virtual ~CZServer();
  virtual void AddErrorCnt(const char* in_pFileName, const int in_Line, const unsigned long in_Cnt, const unsigned long in_Time);
  virtual void Send(const int in_Length, const char* in_pData);

  void AddInstantMap(const int in_MapID, const std::string in_MapName, const int in_Type);
  void EnterMap(const std::string in_MapName);
  void OnClose();
  int GetZSID();
  // INLINED
  int GetHSID() const {
    return m_HSID;
  }
  // INLINED
  int GetUnknown0070() const {
    return unknown_0070;
  }
  // INLINED
  int GetUnknown0078() const {
    return unknown_0078;
  }
  // INLINED
  int GetInstantMapCnt() const {
    return m_InstantMapCnt;
  }
  void Init(const int in_SID, CAsyncStream* in_pStream);
  void SetConnectSeq();
  int Process();
  void WriteMapStatistic(const long in_Time);
  void WriteZSvrStatistic(const long in_Time);
  void RemoveInstantMap(const std::string in_MapName);
  void LeaveMap(const std::string in_MapName);
  void SendInstantMapResult(const int in_MapID, const unsigned char in_Result, const std::string in_MapName);
  void SetServerInfo(const int in_ZSID, const unsigned long in_IPAddr);
};

static_assert(sizeof(CZServer) == 0x88, "");

namespace std {
template <>
template <>
pair<map<int, CZServer*>::iterator, bool> map<int, CZServer*>::_Try_emplace(const int& _Keyval);
}
