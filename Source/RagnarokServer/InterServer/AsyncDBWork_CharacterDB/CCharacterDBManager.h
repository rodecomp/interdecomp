#pragma once

#include <windows.h>
#include <timeapi.h>
#include <memory>
#include <set>
#include <string>
#include <vector>

#include "RagnarokServer/InterServer/AsyncDBWork_CharacterDB/CCharacterDBThread.h"
#include "RagnarokServer/InterServer/AsyncDBWork_CharacterDB/CRequestCharacterDBWorkMessage.h"
#include "RagnarokServer/InterServer/AsyncDBWork_CharacterDB/CResponseCharacterDBWorkMessage.h"
#include "RagnarokServer/InterServer/CRecycleDBMgr.h"
#include "RagnarokServer/shared/N3Inter.h"
#include "RagnarokServer/shared/N3MessageQueue.h"
#include "RagnarokServer/shared/N3Object.h"
#include "RagnarokServer/shared/N3Scheduler.h"

class CCharacterDBManager : public N3Inter, public N3Object {
private:
  enum enumMessage {
    MSG_CONNECT_FAIL = N3MSGID(N3Object::CharacterDBMgr, 0),
    MSG_DISCONNECT = N3MSGID(N3Object::CharacterDBMgr, 1),
    MSG_CONNECT_SUCCESS = N3MSGID(N3Object::CharacterDBMgr, 2),
  };

  static CCharacterDBManager* m_cpSelf;

  /* 000C */ bool m_bOK;
  /* 0010 */ N3MessageQueue m_MessageQueue;
  /* 0048 */ N3Scheduler<CCharacterDBManager> m_scheduler;
  /* 0054 */ const int m_ThreadCnt;
  /* 0058 */ const std::string m_ConnectStr;
  /* 0070 */ CRequestCharacterDBWorkMessage m_Request;
  /* 00A8 */ CResponseCharacterDBWorkMessage m_Response;
  /* 00D8 */ std::vector<CCharacterDBThread*> m_Threads;
  /* 00E4 */ CRecycleDBMgr m_RecycleMgr;

public:
  static bool CreateInstance(const std::string& in_ConnectStr);
  static void DestroyInstance();
  // INLINED
  static CCharacterDBManager* GetObj() {
    return m_cpSelf;
  }

  CCharacterDBManager(const int in_ThreadCnt, const std::string& in_ConnectStr);
  virtual ~CCharacterDBManager();

  // INLINED
  bool isOK() const {
    return m_bOK;
  }
  virtual void Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam);
  bool Begin();
  void End();
  void Connect();
  void Process();
  CCharacterDBWorkPtr AllocWork(const std::string& in_Name);
  void RequestWork(CCharacterDBWorkPtr in_Work);

private:
  bool Init();
  void Release();
  void ProcessMessage();
  void ProcessResponse();
  void OnConnectFail(unsigned int id);
  void OnConnectSuccess(unsigned int id);
  void OnDisconnect(unsigned int id);
};

static_assert(sizeof(CCharacterDBManager) == 0x124, "");
