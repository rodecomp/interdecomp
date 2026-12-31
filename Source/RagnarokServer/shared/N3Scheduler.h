#pragma once

#include <windows.h>
#include <timeapi.h>
#include <algorithm>
#include <memory>
#include <set>

template <class T> class N3SchedulerTask {
public:
  /* 0004 */ const unsigned long m_Identity;
  /* 0008 */ unsigned long m_Time;

  // INLINED
  N3SchedulerTask(unsigned long identity, unsigned long time) : m_Identity(identity), m_Time(time) {
  }

  // OFFSET: 0x0040208B
  // FUNCTION: fn_00076
  virtual bool operator()(T* owner) {
    return true;
  }
  // OFFSET: 0x00401DDC
  // FUNCTION: fn_00066
  // OFFSET: 0x0040D472
  // FUNCTION: fn_00564
  // OFFSET: 0x00435A40
  // FUNCTION: fn_01810
  virtual ~N3SchedulerTask() {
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

  // OFFSET: 0x00401BC3
  // FUNCTION: fn_00060
  // OFFSET: 0x0040D351
  // FUNCTION: fn_00560
  // OFFSET: 0x00435888
  // FUNCTION: fn_01806
  N3Scheduler() {
  }

  // OFFSET: 0x00401D81
  // FUNCTION: fn_00065
  // OFFSET: 0x0040D417
  // FUNCTION: fn_00563
  // OFFSET: 0x004359E5
  // FUNCTION: fn_01809
  virtual ~N3Scheduler() {
    m_Tasks.clear();
  }

  // OFFSET: 0x00402489
  // FUNCTION: fn_00094
  void Insert(const TaskPtr& task) {
    if (task.get() == NULL) {
      return;
    }
    m_Tasks.insert(task);
  }

  // OFFSET: 0x004026A0
  // FUNCTION: fn_00099
  void Process(T* owner) {
    typename std::multiset<TaskPtr, TaskPriority>::iterator iter = m_Tasks.begin();
    if (iter == m_Tasks.end())
      return;

    TaskPtr task(*iter);
    if (task->GetExecuteTime() <= timeGetTime()) {
      m_Tasks.erase(iter);
      if (!(*task)(owner))
        this->Insert(task);
    }
  }

  void Remove(const int in_ID);
  void Reset();
};

// OFFSET: 0x0040D8B4
// FUNCTION: fn_00581
template <class T> void N3Scheduler<T>::Remove(const int in_ID) {
  typename std::multiset<TaskPtr, TaskPriority>::iterator iter = m_Tasks.begin();
  do {
    iter = std::find_if(iter, m_Tasks.end(), [in_ID](const TaskPtr& task) { return task->m_Identity == in_ID; });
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
