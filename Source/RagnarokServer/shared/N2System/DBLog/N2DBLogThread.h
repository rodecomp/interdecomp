#pragma once

#include <windows.h>
#include <sql.h>
#include <sqlext.h>
#include <list>
#include <string>

#include "RagnarokServer/shared/N2SyncObject.h"

class N2Thread {
public:
  enum enumState {
    STATE_NONE = 0,
    STATE_RUN = 1,
    STATE_SUSPEND = 2,
  };

private:
  /* 0004 */ unsigned long m_ThreadID;
  /* 0008 */ bool m_bOK;
  /* 000C */ enumState m_State;
  /* 0010 */ HANDLE m_hThread;
  /* 0014 */ const std::string m_Name;

public:
  N2Thread(const std::string in_Name);
  virtual ~N2Thread();

private:
  virtual unsigned int ThreadFunction() = 0;

public:
  virtual void PostThreadQuitMessage() = 0;
};

static_assert(sizeof(N2Thread) == 0x2C, "");

class N2ODBCCtrl {
private:
  /* 0004 */ bool m_bOK;
  /* 0008 */ SQLHENV m_hEnv;
  /* 000C */ SQLHDBC m_hDbc;
  /* 0010 */ bool m_bConnect;

public:
  N2ODBCCtrl();
  virtual ~N2ODBCCtrl();

  // INLINED
  bool isConnect() const {
    return m_bConnect;
  }
  bool fn_02796(std::string in_ConnectStr);
  void fn_02003();

private:
  bool fn_02004();
};

static_assert(sizeof(N2ODBCCtrl) == 0x14, "");

class N2DBLog {
public:
  /* 0004 */ bool m_bOK;

  N2DBLog();
  virtual bool Process(N2ODBCCtrl& in_ODBCCtrl) = 0;
  virtual ~N2DBLog();
};

class N2DBLogRequestQueue {
private:
  /* 0004 */ std::list<N2DBLog*> m_Queue;
  /* 000C */ bool m_bOK;
  /* 0010 */ HANDLE m_hSemaphore;
  /* 0014 */ CRITICAL_SECTION m_CS;

public:
  N2DBLogRequestQueue();
  virtual ~N2DBLogRequestQueue();

  // INLINED
  HANDLE GetSemaphoreHandle() const {
    return m_hSemaphore;
  }
  bool Push(N2DBLog* in_pLog);
  N2DBLog* fn_02803();

private:
  bool Init();
  void Destroy();
};

static_assert(sizeof(N2DBLogRequestQueue) == 0x2C, "");

template <class T> class N2MessageQueue {
private:
  /* 0004 */ CRITICAL_SECTION m_CS;
  /* 001C */ std::list<T> m_Queue;
  /* 0024 */ bool m_bOK;

public:
  N2MessageQueue();
  virtual ~N2MessageQueue();

  bool Get(T& out_Message);
  void Put(T in_Message);
};

// OFFSET: 0x004636FD
// FUNCTION: fn_03281
template <class T> N2MessageQueue<T>::N2MessageQueue() {
  m_bOK = false;
  ::InitializeCriticalSection(&m_CS);
  m_bOK = true;
}

// OFFSET: 0x004637ED
// FUNCTION: fn_03283
template <class T> N2MessageQueue<T>::~N2MessageQueue() {
  ::DeleteCriticalSection(&m_CS);
}

// OFFSET: 0x0046395B
// FUNCTION: fn_03290
template <class T> bool N2MessageQueue<T>::Get(T& out_Message) {
  N2SyncObject sync(m_CS);

  if (m_Queue.empty())
    return false;

  out_Message = m_Queue.front();
  m_Queue.pop_front();
  return true;
}

// OFFSET: 0x00463A55
// FUNCTION: fn_03293
template <class T> void N2MessageQueue<T>::Put(T in_Message) {
  N2SyncObject sync(m_CS);

  m_Queue.push_back(in_Message);
}

class N2DBLogThread : public N2Thread, public N2MessageQueue<int> {
private:
  enum enumMessage {
    MESSAGE_NONE = 0,
    MESSAGE_CONNECT = 1,
    MESSAGE_QUIT = 2,
  };

  /* 0054 */ bool m_bOK;
  /* 0058 */ N2ODBCCtrl m_ODBCCtrl;
  /* 006C */ N2DBLogRequestQueue* m_pRequestQueue;
  /* 0070 */ HANDLE m_hSemaphore;
  /* 0074 */ std::string m_ConnectStr;

public:
  N2DBLogThread(N2DBLogRequestQueue* in_pRequestQueue, std::string in_ConnectStr);
  virtual ~N2DBLogThread();

private:
  bool Init();
  void Destroy();
  int GetThreadMessage();
  bool ProcessThreadMessage();
  void PostMessageToThread(int in_Message);
  virtual unsigned int ThreadFunction();

public:
  virtual void PostThreadQuitMessage();
};

static_assert(sizeof(N2DBLogThread) == 0x8C, "");
