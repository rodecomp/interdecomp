#pragma once

#include <windows.h>

class CAsyncStream;

class CClient {
public:
  /* 0004 */ CAsyncStream* m_stream;
  /* 0008 */ CRITICAL_SECTION m_cs;
  /* 0020 */ unsigned long m_count;
  /* 0024 */ unsigned long m_time;

  CClient();
  virtual ~CClient();
  virtual int GetType();
  virtual int GetClientType();
  virtual void AddErrorCnt(const char* fileName, int line, unsigned long in_Cnt, unsigned long in_Time);
  virtual void Init();
  virtual void Send(int length, const char* data);
};

static_assert(sizeof(CClient) == 0x28, "");
