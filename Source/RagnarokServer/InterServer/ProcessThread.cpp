#include <windows.h>
#include <sql.h>
#include <sqlext.h>
#include <string>
#include <utility>

#include "RagnarokServer/shared/N3Thread.h"
#include "RagnarokServer/shared/NCriticalErrorLog.h"
#include "RagnarokServer/shared/NOutputTextMgr.h"
#include "RagnarokServer/InterServer/PartyDB.h"
#include "RagnarokServer/InterServer/ProcessThread.h"


class NODBCSessionHandler {
public:
  /* 0004 */ bool m_ready;
  /* 0008 */ void* m_session;
  /* 000C */ SQLHSTMT m_statement;

  NODBCSessionHandler(std::string databaseName);
  virtual ~NODBCSessionHandler();

  SQLRETURN fn_01922(std::string query);
  std::string GetErrorString();
  void fn_02260();
};

class NMessageMgr {
public:
  static bool CreateInstance();
};

class CAsyncWorkMgr {
private:
  static CAsyncWorkMgr* m_cpSelf;

public:
  static bool CreateInstance(int in_ThreadNum);
  // INLINED
  static CAsyncWorkMgr* GetObj() {
    return m_cpSelf;
  }
  bool fn_02255();
  void fn_01406();
};

// INLINED
inline CAsyncWorkMgr* InstanceCAsyncWorkMgr() {
  return CAsyncWorkMgr::GetObj();
}

struct CProcessResult {
  /* 0000 */ int m_Line;
  /* 0004 */ std::string m_File;
  /* 001C */ std::string m_Message;
  /* 0034 */ bool m_bOK;

  CProcessResult(bool in_bOK, const char* in_pMessage, const char* in_pFile, const int& in_Line);
  CProcessResult(bool in_bOK, const std::string& in_Message, const char* in_pFile, const int& in_Line);
};

// GLOBAL: gl_00056
const char* g_globalDSN = "global";

// GLOBAL: gl_00057
CThreadIDHolder* g_threadIDHolder;

class CProcessThread : public N3Thread {
private:
  static CProcessThread* m_cpSelf;
  /* 002C */ bool m_bUnknown002C;
  /* 002D */ bool m_bUnknown002D;

public:
  static void DestroyInstance();
  // INLINED
  static CProcessThread* GetObj() {
    return m_cpSelf;
  }
  void fn_01310();
  bool Begin();
};

// GLOBAL: gl_00225
CProcessThread* CProcessThread::m_cpSelf = NULL;

// OFFSET: 0x00427C19
// FUNCTION: fn_01306
void CProcessThread::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}

// OFFSET: 0x00427C84
// FUNCTION: fn_01308
CProcessThread* fn_01308() {
  return CProcessThread::GetObj();
}

// OFFSET: 0x00427E73
// FUNCTION: fn_01310
void CProcessThread::fn_01310() {
  m_bUnknown002D = true;
}

// OFFSET: 0x00427E78
// FUNCTION: fn_01311
bool CProcessThread::Begin() {
  NOutputTextMgr::GetObj()->InsertFmt("service start...");
  if (N3Thread::Begin() == true) {
    g_threadIDHolder->m_ProcessThreadID = GetThreadID();
    return true;
  }
  return false;
}

