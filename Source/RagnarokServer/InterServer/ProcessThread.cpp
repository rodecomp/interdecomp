#include <windows.h>
#include <sql.h>
#include <sqlext.h>
#include <new>
#include <string>
#include <utility>

#include "RagnarokServer/shared/N2Thread.h"
#include "RagnarokServer/shared/NCriticalErrorLog.h"
#include "RagnarokServer/shared/NOutputTextMgr.h"
#include "RagnarokServer/InterServer/CFullDumpAnalysisHelper.h"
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
  static void DestroyInstance();
};

class CAsyncWorkMgr {
private:
  static CAsyncWorkMgr* m_cpSelf;

public:
  static bool CreateInstance(int in_ThreadNum);
  static void DestroyInstance();
  // INLINED
  static CAsyncWorkMgr* GetObj() {
    return m_cpSelf;
  }
  bool fn_02255();
  void fn_02256();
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

class CProcessThread : public N2Thread {
private:
  static CProcessThread* m_cpSelf;
  /* 002C */ bool m_bOK;
  /* 002D */ bool m_bQuit;

public:
  static bool CreateInstance();
  static void DestroyInstance();
  // INLINED
  static CProcessThread* GetObj() {
    return m_cpSelf;
  }
  // INLINED
  bool isOK() const {
    return m_bOK;
  }

private:
  CProcessThread();
  virtual ~CProcessThread();
  virtual unsigned int ThreadFunction();

public:
  virtual void PostThreadQuitMessage();

  bool Begin();
  void End();
};

static_assert(sizeof(CProcessThread) == 0x30, "");

// GLOBAL: gl_00225
CProcessThread* CProcessThread::m_cpSelf = NULL;

// OFFSET: 0x004279FC
// FUNCTION: fn_01297
CProcessThread::CProcessThread() : N2Thread("ProcessThread") {
  m_bOK = true;
  m_bQuit = false;
}

// OFFSET: 0x00427B25
// FUNCTION: fn_01301
CProcessThread::~CProcessThread() {
}

// OFFSET: 0x00427B9A
// FUNCTION: fn_01304
void DestroyProcess() {
  InstanceCAsyncWorkMgr()->fn_02256();
  CAsyncWorkMgr::DestroyInstance();
  NMessageMgr::DestroyInstance();
}

// OFFSET: 0x00427BAF
// FUNCTION: fn_01305
bool CProcessThread::CreateInstance() {
  if (m_cpSelf != NULL)
    return false;

  m_cpSelf = new (std::nothrow) CProcessThread();
  if (m_cpSelf == NULL)
    return false;

  if (!m_cpSelf->isOK()) {
    delete m_cpSelf;
    m_cpSelf = NULL;
    return false;
  }
  return true;
}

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
void CProcessThread::PostThreadQuitMessage() {
  m_bQuit = true;
}

// OFFSET: 0x00427E78
// FUNCTION: fn_01311
bool CProcessThread::Begin() {
  NOutputTextMgr::GetObj()->InsertFmt("service start...");
  if (N2Thread::Begin() == true) {
    CFullDumpAnalysisHelper::GetObj()->SetProcessThreadID(GetThreadID());
    return true;
  }
  return false;
}

// OFFSET: 0x0042802F
// FUNCTION: fn_01313
void CProcessThread::End() {
  NOutputTextMgr::GetObj()->InsertFmt("service stop...");
  N2Thread::End();
}
