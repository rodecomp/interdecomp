#pragma once

#include <windows.h>
#include <string>

class N3Thread {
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
  // INLINED
  bool isOK() const {
    return m_bOK;
  }
  bool Begin();
  void End();
  void Resume();
  // INLINED
  unsigned long GetThreadID() const {
    return m_ThreadID;
  }
  N3Thread(const std::string in_Name);
  virtual ~N3Thread();

private:
  static unsigned int __stdcall ThreadFunctionCaller(void* in_pParam);
  virtual unsigned int ThreadFunction() = 0;

public:
  virtual void PostThreadQuitMessage() = 0;
};
