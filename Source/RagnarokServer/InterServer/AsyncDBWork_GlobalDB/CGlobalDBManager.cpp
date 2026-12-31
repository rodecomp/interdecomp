#include <windows.h>
#include <timeapi.h>
#include <memory>
#include <new>
#include <set>
#include "RagnarokServer/InterServer/CIsvrSchedulerIdentity.h"
#include "RagnarokServer/shared/N3Inter.h"
#include "RagnarokServer/shared/N3MessageMgr.h"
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

  virtual ~N3Scheduler();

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
public:
  /* 000C */ char unknown_000C[0x3C];
  /* 0048 */ N3Scheduler<CGlobalDBManager> m_scheduler;

  void fn_01822();
  void Process();
  void ProcessResponse();
  void OnConnectFail(unsigned int id);
  void OnConnectSuccess(unsigned int id);
  void OnDisconnect(unsigned int id);
};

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
