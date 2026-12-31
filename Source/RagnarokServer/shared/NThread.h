#pragma once

#include <windows.h>
#include <string>

class NThread {
public:
  enum enumState {
    STATE_NONE = 0,
    STATE_RUN = 1,
    STATE_SUSPEND = 2,
    STATE_END = 3,
  };

private:
  /* 0004 */ unsigned long m_ThreadID;
  /* 0008 */ bool m_bOK;
  /* 000C */ enumState m_State;
  /* 0010 */ HANDLE m_hThread;
  /* 0014 */ const std::string m_Name;

public:
  NThread(const std::string in_Name);
  virtual ~NThread();

private:
  virtual unsigned int ThreadFunction() = 0;

public:
  virtual void PostThreadQuitMessage() = 0;

  bool Begin();
  void End();
  void Resume();

private:
  static unsigned int __stdcall ThreadFunctionCaller(void* in_pParam);
};
