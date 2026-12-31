#pragma once

#include <winsock2.h>
#include <windows.h>
#include <cstddef>

#include "RagnarokServer/NetLib/PacketQueue.h"

class CAsyncStream;

class CAsyncStreamHandler {
public:
  virtual int OnProcess() = 0;
  virtual int OnRecvHook(int length, char* data) = 0;
  virtual void OnRecvOverflow(int length) = 0;
  virtual void OnRecv(int length) = 0;
  virtual void OnClose() = 0;
  virtual void OnCloseByReason(int reason) = 0;
  virtual void SetLastError(int error) = 0;
  virtual void AddSendBytes(int length) = 0;
  virtual void SetQueue(CPacketQueue* queue) = 0;
};

struct AsyncIoData {
  /* 0000 */ WSAOVERLAPPED overlapped;
  /* 0014 */ WSABUF wsaBuffer;
  /* 001C */ char buffer[0x2800];
  /* 281C */ int operation;
  /* 2820 */ int unknown_2820;
  /* 2824 */ CAsyncStream* stream;
};

class CAsyncStream {
public:
  /* 0004 */ ULONG_PTR m_id;
  /* 0008 */ SOCKET m_socket;
  /* 000C */ CPacketQueue m_sendQueue;
  /* 0038 */ CPacketQueue m_receiveQueue;
  /* 0064 */ CRITICAL_SECTION m_criticalSection;
  /* 007C */ AsyncIoData m_receiveData;
  /* 28A4 */ AsyncIoData m_sendData;
  /* 50CC */ CAsyncStreamHandler* m_handler;
  /* 50D0 */ int m_error;

  CAsyncStream();
  ~CAsyncStream();

  virtual void Init(CAsyncStreamHandler* handler);
  virtual bool Open(SOCKET socket);
  virtual int Close(const char* file, int line, bool silent);
  virtual void OnCompletion(BOOL success, DWORD transferred, AsyncIoData* ioData);
  virtual int PostSend(int size);
  virtual int OnReceive(int size);
  virtual int OnSend(int size);

  void Send(int size, const char* data);
  void SetReceiveQueueSize(int size);
  void SetSendQueueSize(int size);
  ULONG GetPeerAddress();
};

static_assert(sizeof(AsyncIoData) == 0x2828, "");
static_assert(offsetof(CAsyncStream, m_receiveData) == 0x7C, "");
static_assert(offsetof(CAsyncStream, m_error) == 0x50D0, "");

int StartCompletionThreads();
