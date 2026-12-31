#pragma once

#include <windows.h>

class CPacketQueue {
public:
  /* 0000 */ char* m_buf;
  /* 0004 */ int m_capacity;
  /* 0008 */ int m_front;
  /* 000C */ int m_rear;
  /* 0010 */ int m_size;
  /* 0014 */ CRITICAL_SECTION m_cs;

  CPacketQueue();
  ~CPacketQueue();

  void Init(int capacity);
  void Reset();
  int InsertData(int len, const char* src);
  int RemoveData(int len);
  void PeekData(int len, char* dst);
  int GetData(int len, char* dst);
  int GetSize();
  int GetFreeSize();
  int resetANDinsert(const int in_len, const char* in_src);
};

static_assert(sizeof(CPacketQueue) == 0x2C, "");
