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

#include "RagnarokServer/NetLib/PacketQueue.h"
#include "RagnarokServer/shared/Client.h"

class CAsyncStream;
class CZServer;

extern unsigned long g_memorialDungeonSeq;

template <class T> class N3SchedulerTask {
public:
  /* 0004 */ int m_ID;
  /* 0008 */ unsigned long m_Time;

  // INLINED
  N3SchedulerTask(const int in_ID, const unsigned long in_Time) : m_ID(in_ID), m_Time(in_Time) {
  }
  // INLINED
  unsigned long GetExecuteTime() const {
    return m_Time;
  }
  virtual bool Execute(T* in_pObject) = 0;
  // OFFSET: 0x0040D472
  // FUNCTION: fn_00564
  virtual ~N3SchedulerTask() {
  }
};

template <class T> class N3Scheduler {
public:
  typedef std::shared_ptr<N3SchedulerTask<T>> TASK;

  struct lcLess {
    // INLINED
    bool operator()(const TASK& in_Left, const TASK& in_Right) const {
      return in_Left->GetExecuteTime() < in_Right->GetExecuteTime();
    }
  };

private:
  /* 0004 */ std::multiset<TASK, lcLess> m_Tasks;

public:
  // INLINED
  N3Scheduler() {
  }
  // INLINED
  virtual ~N3Scheduler() {
    m_Tasks.clear();
  }
  void fn_00094(const TASK& in_Task);
  void fn_00099(T* in_pObject);
  void Remove(const int in_ID);
  void Reset();
};

// FOLDED: fn_00094
template <class T> void N3Scheduler<T>::fn_00094(const TASK& in_Task) {
  if (in_Task.get() == NULL)
    return;
  m_Tasks.insert(in_Task);
}

// FOLDED: fn_00099
template <class T> void N3Scheduler<T>::fn_00099(T* in_pObject) {
  typename std::multiset<TASK, lcLess>::iterator iter = m_Tasks.begin();
  if (iter == m_Tasks.end())
    return;

  TASK task(*iter);
  if (task->GetExecuteTime() <= timeGetTime()) {
    m_Tasks.erase(iter);
    if (!task->Execute(in_pObject))
      fn_00094(task);
  }
}

// OFFSET: 0x0040D8B4
// FUNCTION: fn_00581
template <class T> void N3Scheduler<T>::Remove(const int in_ID) {
  typename std::multiset<TASK, lcLess>::iterator iter = m_Tasks.begin();
  do {
    iter = std::find_if(iter, m_Tasks.end(), [in_ID](const TASK& in_Task) { return in_Task->m_ID == in_ID; });
    if (iter == m_Tasks.end())
      break;
    iter = m_Tasks.erase(iter);
  } while (iter != m_Tasks.end());
}

// OFFSET: 0x0040D916
// FUNCTION: fn_00584
template <class T> void N3Scheduler<T>::Reset() {
  m_Tasks.clear();
}

class CPacketHandler {
public:
  /* 0004 */ CPacketQueue* m_recvQueue;

  CPacketHandler();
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

  void fn_00787(CZServer* in_pZServer);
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
  virtual void fn_02553(const char* in_pFileName, const int in_Line, const unsigned long in_Cnt, const unsigned long in_Time);
  virtual void Send(const int in_Length, const char* in_pData);

  void AddInstantMap(const int in_MapID, const std::string in_MapName, const int in_Type);
  void EnterMap(const std::string in_MapName);
  void OnClose();
  int GetZSID();
  // INLINED
  int GetHSID() const {
    return m_HSID;
  }
  void Init(const int in_SID, CAsyncStream* in_pStream);
  void SetConnectSeq();
  int fn_00588();
  void fn_00589(const long in_Time);
  void fn_00590(const long in_Time);
  void RemoveInstantMap(const std::string in_MapName);
  void LeaveMap(const std::string in_MapName);
  void SendInstantMapResult(const int in_MapID, const bool in_bSuccess, const std::string in_MapName);
  void fn_00596(const int in_ZSID, const unsigned long in_IPAddr);
};

static_assert(sizeof(CZServer) == 0x88, "");

namespace std {
template <>
template <>
pair<map<int, CZServer*>::iterator, bool> map<int, CZServer*>::_Try_emplace(const int& _Keyval);
}
