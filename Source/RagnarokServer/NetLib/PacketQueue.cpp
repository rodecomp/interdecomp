#include "RagnarokServer/NetLib/PacketQueue.h"

#include <string.h>

#include "RagnarokServer/shared/NSyncObject.h"

// OFFSET: 0x00437B9B
// FUNCTION: fn_01903
CPacketQueue::CPacketQueue() {
  InitializeCriticalSection(&this->m_cs);
  this->m_buf = NULL;
}

// OFFSET: 0x00437BAF
// FUNCTION: fn_01904
CPacketQueue::~CPacketQueue() {
  if (this->m_buf) {
    delete[] this->m_buf;
    this->m_buf = NULL;
  }
  DeleteCriticalSection(&this->m_cs);
}

// OFFSET: 0x00437CC9
// FUNCTION: fn_01908
void CPacketQueue::Init(int capacity) {
  EnterCriticalSection(&this->m_cs);
  this->m_front = 0;
  this->m_rear = 0;
  this->m_size = 0;
  this->m_capacity = capacity;

  if (this->m_buf)
    delete[] this->m_buf;
  this->m_buf = new char[this->m_capacity];
  LeaveCriticalSection(&this->m_cs);
}

// OFFSET: 0x00437E4D
// FUNCTION: fn_01912
void CPacketQueue::Reset() {
  EnterCriticalSection(&this->m_cs);
  this->m_front = 0;
  this->m_rear = 0;
  this->m_size = 0;
  LeaveCriticalSection(&this->m_cs);
}

// OFFSET: 0x00437CC5
// FUNCTION: fn_01907
int CPacketQueue::GetSize() {
  return this->m_size;
}

// OFFSET: 0x00437E70
// FUNCTION: fn_01913
int CPacketQueue::resetANDinsert(const int in_len, const char* in_src) {
  NSyncObject sync(this->m_cs);
  this->Reset();
  return this->InsertData(in_len, in_src);
}

// OFFSET: 0x00437D11
// FUNCTION: fn_01909
int CPacketQueue::InsertData(int len, const char* src) {
  EnterCriticalSection(&this->m_cs);

  if (this->m_size + len > this->m_capacity) {
    LeaveCriticalSection(&this->m_cs);
    return -1;
  }

  this->m_size += len;
  int space = this->m_capacity - this->m_rear;
  if (len <= space) {
    memcpy_s(this->m_buf + this->m_rear, len, src, len);

    this->m_rear += len;
    if (this->m_rear >= this->m_capacity)
      this->m_rear -= this->m_capacity;
  } else {
    memcpy_s(this->m_buf + this->m_rear, space, src, space);
    memcpy_s(this->m_buf, len - space, src + space, len - space);

    this->m_rear = len - space;
  }
  len = this->m_size;
  LeaveCriticalSection(&this->m_cs);

  return len;
}

// OFFSET: 0x00437BFC
// FUNCTION: fn_01905
int CPacketQueue::GetData(int len, char* dst) {
  EnterCriticalSection(&this->m_cs);

  if (len < 0 || len > this->m_size) {
    LeaveCriticalSection(&this->m_cs);
    return -1;
  }
  this->m_size -= len;
  if (this->m_front + len <= this->m_capacity) {
    memcpy_s(dst, len, this->m_buf + this->m_front, len);
    this->m_front += len;
    if (this->m_front >= this->m_capacity)
      this->m_front -= this->m_capacity;
  } else {
    int part = this->m_capacity - this->m_front;
    memcpy_s(dst, part, this->m_buf + this->m_front, part);
    memcpy_s(dst + part, len - part, this->m_buf, len - part);
    this->m_front = len - part;
  }

  LeaveCriticalSection(&this->m_cs);
  return len;
}

// OFFSET: 0x00437DA6
// FUNCTION: fn_01910
void CPacketQueue::PeekData(int len, char* dst) {
  EnterCriticalSection(&this->m_cs);

  if (this->m_front + len <= this->m_capacity) {
    memcpy_s(dst, len, this->m_buf + this->m_front, len);
  } else {
    int part = this->m_capacity - this->m_front;
    memcpy_s(dst, part, this->m_buf + this->m_front, part);
    memcpy_s(dst + part, len - part, this->m_buf, len - part);
  }

  LeaveCriticalSection(&this->m_cs);
}

// OFFSET: 0x00437E0F
// FUNCTION: fn_01911
int CPacketQueue::RemoveData(int len) {
  EnterCriticalSection(&this->m_cs);

  this->m_size -= len;
  this->m_front += len;
  if (this->m_front >= this->m_capacity)
    this->m_front -= this->m_capacity;

  len = this->m_size;
  LeaveCriticalSection(&this->m_cs);
  return len;
}

// OFFSET: 0x00437CA3
// FUNCTION: fn_01906
int CPacketQueue::GetFreeSize() {
  EnterCriticalSection(&this->m_cs);
  int result = this->m_capacity - this->m_size;
  LeaveCriticalSection(&this->m_cs);
  return result;
}
