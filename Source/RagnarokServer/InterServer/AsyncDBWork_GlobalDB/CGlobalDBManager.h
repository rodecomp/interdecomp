#pragma once

#include <windows.h>
#include <timeapi.h>
#include <memory>
#include <set>
#include <string>
#include <vector>

#include "RagnarokServer/InterServer/AsyncDBWork_GlobalDB/CGlobalDBThread.h"
#include "RagnarokServer/InterServer/AsyncDBWork_GlobalDB/CRecycleGlobalDBMgr.h"
#include "RagnarokServer/InterServer/AsyncDBWork_GlobalDB/CRequestDBWorkMessage.h"
#include "RagnarokServer/InterServer/AsyncDBWork_GlobalDB/CResponseDBWorkMessage.h"
#include "RagnarokServer/shared/N3Inter.h"
#include "RagnarokServer/shared/N3MessageQueue.h"
#include "RagnarokServer/shared/N3Object.h"
#include "RagnarokServer/shared/N3Scheduler.h"

class CGlobalDBManager : public N3Inter, public N3Object {
private:
  static CGlobalDBManager* m_cpSelf;

  /* 000C */ bool m_bOK;
  /* 0010 */ N3MessageQueue m_MessageQueue;
  /* 0048 */ N3Scheduler<CGlobalDBManager> m_scheduler;
  /* 0054 */ const int m_ThreadCnt;
  /* 0058 */ const std::string m_ConnectStr;
  /* 0070 */ CRequestDBWorkMessage m_Request;
  /* 00A8 */ CResponseDBWorkMessage m_Response;
  /* 00D8 */ std::vector<CGlobalDBThread*> m_Threads;
  /* 00E4 */ CRecycleGlobalDBMgr m_RecycleMgr;

public:
  static bool CreateInstance(const std::string& in_ConnectStr);
  static void DestroyInstance();
  // INLINED
  static __forceinline CGlobalDBManager* GetObj() {
    return m_cpSelf;
  }

  CGlobalDBManager(const int in_ThreadCnt, const std::string& in_ConnectStr);
  virtual ~CGlobalDBManager();

  // INLINED
  bool isOK() const {
    return m_bOK;
  }
  virtual void Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam);
  bool Begin();
  void End();
  void Connect();
  void Process();
  CGlobalDBWorkPtr AllocWork(const std::string& in_Name);
  void RequestWork(CGlobalDBWorkPtr in_Work);
  void Release();
  void ProcessMessage();
  void ProcessResponse();
  void OnConnectFail(unsigned int id);
  void OnConnectSuccess(unsigned int id);
  void OnDisconnect(unsigned int id);

private:
  bool Init();
};

static_assert(sizeof(CGlobalDBManager) == 0x124, "");
