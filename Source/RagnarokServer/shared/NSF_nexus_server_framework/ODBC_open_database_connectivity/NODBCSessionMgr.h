#pragma once

#include <windows.h>
#include <deque>
#include <hash_map>
#include <string>
#include <utility>
#include <vector>

#include "RagnarokServer/shared/N3Inter.h"
#include "RagnarokServer/shared/N3MessageQueue.h"
#include "RagnarokServer/shared/N3Object.h"

class NODBCSessionObject;
class NODBCSessionThread;

class NODBCSessionMgr : public N3Object, public N3Inter {
public:
  enum {
    MSG_CONNECT_COMPLETE = N3MSGID(113, 0),
  };

public:
  class lcSession {
  public:
    /* 0004 */ std::string m_Name;
    /* 001C */ std::string m_ConnectStr;
    /* 0034 */ unsigned int m_SessionCnt;
    /* 0038 */ std::vector<NODBCSessionObject*> m_SessionList;
    /* 0044 */ std::vector<NODBCSessionObject*> m_DisconnectList;
    /* 0050 */ std::deque<NODBCSessionObject*> m_ReadyQueue;

    lcSession(std::string in_Name, std::string in_ConnectStr, unsigned int in_SessionCnt);
    lcSession(const lcSession& in_Session);
    virtual ~lcSession();
  };

  static_assert(sizeof(lcSession) == 0x64, "");

private:

  typedef stdext::hash_map<std::string, lcSession> SESSIONMAP;
  typedef SESSIONMAP::iterator SESSIONMAPITOR;

  static NODBCSessionMgr* m_cpSelf;
  /* 000C */ SESSIONMAP m_SessionMap;
  /* 0030 */ bool m_bOK;
  /* 0034 */ CRITICAL_SECTION m_CS;
  /* 004C */ N3MessageQueue m_MessageQueue;
  /* 0084 */ NODBCSessionThread* m_cpThread;

public:
  static bool CreateInstance();
  static void DestroyInstance();
  // INLINED
  static NODBCSessionMgr* GetObj() {
    return m_cpSelf;
  }
  // INLINED
  bool isOK() const {
    return m_bOK;
  }
  NODBCSessionObject* GetSession(std::string in_Name);
  void ReturnSession(NODBCSessionObject* in_cpSessionObject);
  virtual void Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam);
  std::pair<bool, std::string> InsertSession(std::string in_Name, std::string in_ConnectStr, unsigned int in_SessionCnt);
  bool Begin();
  void End();

private:
  NODBCSessionMgr();
  virtual ~NODBCSessionMgr();
  bool Init(int in_ThreadCnt);
  void Destroy();
  void ProcessMessage();
};

static_assert(sizeof(NODBCSessionMgr) == 0x88, "");

const char* GetFormatString(const char* in_pFmt, ...);
