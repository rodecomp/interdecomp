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

  // OFFSET: 0x0040208B
  // FUNCTION: fn_00076
  virtual bool operator()(T* owner) {
    return true;
  }
  // INLINED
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

  // OFFSET: 0x00402489
  // FUNCTION: fn_00094
  void Insert(const TaskPtr& task) {
    if (task.get() == NULL) {
      return;
    }
    m_Tasks.insert(task);
  }
};

class CCharacterDBManager : public N3Inter, public N3Object {
public:
  /* 000C */ char unknown_000C[0x3C];
  /* 0048 */ N3Scheduler<CCharacterDBManager> m_scheduler;

  void OnConnectFail(unsigned int id);
  void OnConnectSuccess(unsigned int id);
  void OnDisconnect(unsigned int id);
};

namespace {
class lcCharacterinfoDBConnect : public N3SchedulerTask<CCharacterDBManager> {
public:
  /* 000C */ const unsigned int m_id;

  // OFFSET: 0x00401CF8
  // FUNCTION: fn_00063
  lcCharacterinfoDBConnect(unsigned int id, unsigned long delay)
      : N3SchedulerTask<CCharacterDBManager>(CIsvrSchedulerIdentity::GetObj()->Get(), timeGetTime() + delay), m_id(id) {
  }

  // OFFSET: 0x004020CB
  // FUNCTION: fn_00078
  virtual bool operator()(CCharacterDBManager* owner) {
    N3MessageMgr::GetObj()->Post(m_id, N3MSGID(N3Object::CharacterWorkThread, 1), 0, 0);
    return true;
  }
};

static_assert(sizeof(lcCharacterinfoDBConnect) == 0x10, "");
}

// OFFSET: 0x0040250F
// FUNCTION: fn_00096
void CCharacterDBManager::OnConnectFail(unsigned int id) {
  NOutputTextMgr::GetObj()->InsertFmt("[CharacterDB (%d) ] connect faid", id);
  NCriticalErrorLog::GetObj()->WriteFmt(
      "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\asyncdbwork(characterdb)\\ccharacterdbmanager.cpp", 175,
      "[CharacterDB (%d) ] connect fail", id);

  m_scheduler.Insert(N3Scheduler<CCharacterDBManager>::TaskPtr(new (std::nothrow) lcCharacterinfoDBConnect(id, 1000)));
}

// OFFSET: 0x004025BD
// FUNCTION: fn_00097
void CCharacterDBManager::OnConnectSuccess(unsigned int id) {
  NCriticalErrorLog::GetObj()->WriteFmt(
      "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\asyncdbwork(characterdb)\\ccharacterdbmanager.cpp", 167,
      "CCharacter(0x%X) database connect success", id);
  NOutputTextMgr::GetObj()->InsertFmt("CCharacter(0x%X) database connect success", id);
}

// OFFSET: 0x004025F6
// FUNCTION: fn_00098
void CCharacterDBManager::OnDisconnect(unsigned int id) {
  NOutputTextMgr::GetObj()->InsertFmt("[CharacterDB (%d) ] disconnect", id);
  NCriticalErrorLog::GetObj()->WriteFmt(
      "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\asyncdbwork(characterdb)\\ccharacterdbmanager.cpp", 185,
      "[CharacterDB (%d) ] disconnect", id);

  m_scheduler.Insert(N3Scheduler<CCharacterDBManager>::TaskPtr(new (std::nothrow) lcCharacterinfoDBConnect(id, 1000)));
}
