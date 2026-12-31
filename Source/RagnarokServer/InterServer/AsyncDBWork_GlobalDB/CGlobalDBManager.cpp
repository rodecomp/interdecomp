#include <windows.h>
#include <timeapi.h>
#include <memory>
#include <new>
#include <set>
#include <string>
#include <tuple>
#include <vector>
#include "RagnarokServer/InterServer/AsyncDBWork_GlobalDB/CGlobalDBThread.h"
#include "RagnarokServer/InterServer/AsyncDBWork_GlobalDB/CRecycleGlobalDBMgr.h"
#include "RagnarokServer/InterServer/AsyncDBWork_GlobalDB/CRequestDBWorkMessage.h"
#include "RagnarokServer/InterServer/AsyncDBWork_GlobalDB/CResponseDBWorkMessage.h"
#include "RagnarokServer/InterServer/CIsvrSchedulerIdentity.h"
#include "RagnarokServer/shared/N3Inter.h"
#include "RagnarokServer/shared/N3MessageMgr.h"
#include "RagnarokServer/shared/N3MessageQueue.h"
#include "RagnarokServer/shared/N3Object.h"
#include "RagnarokServer/shared/NCriticalErrorLog.h"
#include "RagnarokServer/shared/NOutputTextMgr.h"

template <class T> class N3SchedulerTask {
public:
  /* 0004 */ const unsigned long m_Identity;
  /* 0008 */ unsigned long m_Time;

  // FOLDED: fn_00076
  virtual bool operator()(T* owner) {
    return true;
  }
  // OFFSET: 0x00435A40
  // FUNCTION: fn_01810
  virtual ~N3SchedulerTask() {
  }

  // INLINED
  N3SchedulerTask(unsigned long identity, unsigned long time) : m_Identity(identity), m_Time(time) {
  }

  // INLINED
  unsigned long GetExecuteTime() const {
    return m_Time;
  }
};

template <class T> class N3Scheduler {
public:
  typedef std::shared_ptr<N3SchedulerTask<T>> TaskPtr;

  struct TaskPriority {
    // INLINED
    bool operator()(const TaskPtr& left, const TaskPtr& right) const {
      return left->GetExecuteTime() < right->GetExecuteTime();
    }
  };

  /* 0004 */ std::multiset<TaskPtr, TaskPriority> m_Tasks;

  // OFFSET: 0x00435888
  // FUNCTION: fn_01806
  N3Scheduler() {
  }

  // OFFSET: 0x004359E5
  // FUNCTION: fn_01809
  virtual ~N3Scheduler() {
    m_Tasks.clear();
  }

  // FOLDED: fn_00094
  void Insert(const TaskPtr& task) {
    if (task.get() == NULL) {
      return;
    }
    m_Tasks.insert(task);
  }

  // FOLDED: fn_00099
  void Process(T* owner) {
    typename std::multiset<TaskPtr, TaskPriority>::iterator itor = m_Tasks.begin();
    if (itor == m_Tasks.end())
      return;

    TaskPtr task(*itor);
    if (task->GetExecuteTime() <= timeGetTime()) {
      m_Tasks.erase(itor);
      if (!(*task)(owner))
        this->Insert(task);
    }
  }
};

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
  CGlobalDBManager(const int in_ThreadCnt, const std::string& in_ConnectStr);
  virtual ~CGlobalDBManager();

  // INLINED
  bool isOK() const {
    return m_bOK;
  }
  void Release();

  static bool CreateInstance(const std::string& in_ConnectStr);
  static void DestroyInstance();
  void fn_01818();

  virtual void Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam);
  void fn_01822();
  void Process();
  void ProcessResponse();
  void OnConnectFail(unsigned int id);
  void OnConnectSuccess(unsigned int id);
  void OnDisconnect(unsigned int id);

private:
  bool Init();
};

static_assert(sizeof(CGlobalDBManager) == 0x124, "");

// OFFSET: 0x004358B3
// FUNCTION: fn_01807
CGlobalDBManager::CGlobalDBManager(const int in_ThreadCnt, const std::string& in_ConnectStr)
    : m_bOK(false), m_ThreadCnt(in_ThreadCnt), m_ConnectStr(in_ConnectStr) {
  if (m_Request.isOK()) {
    N3MessageMgr::GetObj()->Insert(this->GetMyID(), this);
    if (this->Init())
      m_bOK = true;
  }
}

namespace {
class lcGlobalinfoDBConnect : public N3SchedulerTask<CGlobalDBManager> {
public:
  /* 000C */ const unsigned int m_id;

  // OFFSET: 0x00435992
  // FUNCTION: fn_01808
  lcGlobalinfoDBConnect(unsigned int id, unsigned long delay)
      : N3SchedulerTask<CGlobalDBManager>(CIsvrSchedulerIdentity::GetObj()->Get(), timeGetTime() + delay), m_id(id) {
  }

  // OFFSET: 0x00435B1B
  // FUNCTION: fn_01812
  virtual bool operator()(CGlobalDBManager* owner) {
    N3MessageMgr::GetObj()->Post(m_id, N3MSGID(N3Object::GlobalWorkThread, 1), 0, 0);
    return true;
  }
};

static_assert(sizeof(lcGlobalinfoDBConnect) == 0x10, "");
}

// OFFSET: 0x00435DFD
// FUNCTION: fn_01823
void CGlobalDBManager::OnConnectFail(unsigned int id) {
  NOutputTextMgr::GetObj()->InsertFmt("[GLobalDB (%d) ] connect faid", id);
  NCriticalErrorLog::GetObj()->WriteFmt(
      "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\asyncdbwork(globaldb)\\cglobaldbmanager.cpp", 175,
      "[GLobalDB (%d) ] connect fail", id);

  m_scheduler.Insert(N3Scheduler<CGlobalDBManager>::TaskPtr(new (std::nothrow) lcGlobalinfoDBConnect(id, 1000)));
}

// OFFSET: 0x00435EAB
// FUNCTION: fn_01824
void CGlobalDBManager::OnConnectSuccess(unsigned int id) {
  NOutputTextMgr::GetObj()->InsertFmt("[CGlobal (0x%X) ] database connect success", id);
  NCriticalErrorLog::GetObj()->WriteFmt(
      "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\asyncdbwork(globaldb)\\cglobaldbmanager.cpp", 168,
      "CGlobal(0x%X) database connect success", id);
}

// OFFSET: 0x00435EE5
// FUNCTION: fn_01825
void CGlobalDBManager::OnDisconnect(unsigned int id) {
  NOutputTextMgr::GetObj()->InsertFmt("[GLobalDB (%d) ] disconnect", id);
  NCriticalErrorLog::GetObj()->WriteFmt(
      "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\asyncdbwork(globaldb)\\cglobaldbmanager.cpp", 185,
      "[GLobalDB (%d) ] disconnect", id);

  m_scheduler.Insert(N3Scheduler<CGlobalDBManager>::TaskPtr(new (std::nothrow) lcGlobalinfoDBConnect(id, 1000)));
}

// OFFSET: 0x00435F8F
// FUNCTION: fn_01826
void CGlobalDBManager::Process() {
  fn_01822();
  m_scheduler.Process(this);
  ProcessResponse();
}

// OFFSET: 0x00435A47
// FUNCTION: fn_01811
CGlobalDBManager::~CGlobalDBManager() {
  this->Release();
  N3MessageMgr::GetObj()->Remove(this->GetMyID(), this);
}

// FOLDED: fn_00093
void CGlobalDBManager::Release() {
  for (std::vector<CGlobalDBThread*>::iterator itor = m_Threads.begin(); itor != m_Threads.end(); ++itor) {
    delete *itor;
  }
}

// OFFSET: 0x00435BFB
// FUNCTION: fn_01818
void CGlobalDBManager::fn_01818() {
  for (std::vector<CGlobalDBThread*>::iterator it = m_Threads.begin(); it != m_Threads.end(); ++it) {
    CGlobalDBThread* thread = *it;
    m_scheduler.Insert(N3Scheduler<CGlobalDBManager>::TaskPtr(new (std::nothrow) lcGlobalinfoDBConnect(thread->GetMyID(), 1000)));
  }
}

// OFFSET: 0x00435C8B
// FUNCTION: fn_01819
bool CGlobalDBManager::Init() {
  for (int i = 0; i < m_ThreadCnt; ++i) {
    CGlobalDBThread* thread = new (std::nothrow) CGlobalDBThread(m_ConnectStr, &m_Request, &m_Response);
    if (thread == NULL)
      return false;
    if (!thread->N3Thread::isOK()) {
      delete thread;
      return false;
    }
    m_Threads.push_back(thread);
  }
  return true;
}

// OFFSET: 0x00435D2E
// FUNCTION: fn_01820
bool CGlobalDBManager::CreateInstance(const std::string& in_ConnectStr) {
  m_cpSelf = new (std::nothrow) CGlobalDBManager(2, in_ConnectStr);
  if (m_cpSelf == NULL)
    return false;

  if (!m_cpSelf->isOK())
    return false;

  return true;
}

// OFFSET: 0x00435D81
// FUNCTION: fn_01821
void CGlobalDBManager::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}

// OFFSET: 0x00435D9A
// FUNCTION: fn_01822
void CGlobalDBManager::fn_01822() {
  if (::WaitForSingleObject(m_MessageQueue.GetSemaphoreHandle(), 0) != WAIT_OBJECT_0)
    return;

  std::tr1::tuple<bool, const unsigned int, const unsigned int, const unsigned int> message = m_MessageQueue.Get();
  if (std::tr1::get<0>(message) != true)
    return;

  switch (std::tr1::get<1>(message)) {
  case N3MSGID(N3Object::GlobalDBMgr, 0):
    OnConnectFail(std::tr1::get<2>(message));
    break;
  case N3MSGID(N3Object::GlobalDBMgr, 1):
    OnDisconnect(std::tr1::get<2>(message));
    break;
  case N3MSGID(N3Object::GlobalDBMgr, 2):
    OnConnectSuccess(std::tr1::get<2>(message));
    break;
  }
}
