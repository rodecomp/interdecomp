#include <winsock2.h>
#include <windows.h>
#include <process.h>
#include <cstddef>
#include <cstring>

#include "RagnarokServer/NetLib/PacketQueue.h"

enum AsyncOperation {
  ASYNC_OPERATION_RECEIVE = 0,
  ASYNC_OPERATION_SEND = 1,
};

enum AsyncStreamError {
  ASYNC_STREAM_ERROR_RECEIVE_QUEUE_FULL = 1,
  ASYNC_STREAM_ERROR_SEND_QUEUE_FULL = 2,
};

class CAsyncStream;

class CAsyncStreamHandler {
public:
  virtual void Slot00() = 0;
  virtual void Slot04() = 0;
  virtual void Slot08() = 0;
  virtual void Slot0C() = 0;
  virtual void Slot10() = 0;
  virtual void OnClose(int error) = 0;
  virtual void OnError(int error) = 0;
  virtual void Slot1C() = 0;
  virtual void SetReceiveQueue(CPacketQueue* queue) = 0;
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

// GLOBAL: gl_00012
ULONG_PTR g_nextStreamId;

// GLOBAL: gl_00002
HANDLE g_completionPort;

// OFFSET: 0x0043763C
// FUNCTION: fn_01887
CAsyncStream::CAsyncStream() {
  InitializeCriticalSection(&this->m_criticalSection);
  this->m_socket = INVALID_SOCKET;
  this->m_handler = NULL;
  this->m_error = 0;
  this->m_receiveQueue.Init(0x5000);
  this->m_sendQueue.Init(0x19000);

  memset(&this->m_receiveData, 0, sizeof(this->m_receiveData));
  this->m_receiveData.wsaBuffer.len = sizeof(this->m_receiveData.buffer);
  this->m_receiveData.wsaBuffer.buf = this->m_receiveData.buffer;
  this->m_receiveData.operation = ASYNC_OPERATION_RECEIVE;
  this->m_receiveData.stream = this;

  memset(&this->m_sendData, 0, sizeof(this->m_sendData));
  this->m_sendData.operation = ASYNC_OPERATION_SEND;
  this->m_sendData.wsaBuffer.buf = this->m_sendData.buffer;
  this->m_sendData.stream = this;
}

// OFFSET: 0x0043770E
// FUNCTION: fn_01888
CAsyncStream::~CAsyncStream() {
  DeleteCriticalSection(&this->m_criticalSection);
}

// OFFSET: 0x00437774
// FUNCTION: fn_01889
int CAsyncStream::Close(const char* file, int line, bool silent) {
  int result = 1;
  if (this->m_socket == INVALID_SOCKET) {
    return 0;
  }

  EnterCriticalSection(&this->m_criticalSection);

  LINGER lingerOption;
  lingerOption.l_onoff = 1;
  lingerOption.l_linger = 0;
  setsockopt(this->m_socket, SOL_SOCKET, SO_LINGER, reinterpret_cast<const char*>(&lingerOption), sizeof(lingerOption));
  if (closesocket(this->m_socket) == SOCKET_ERROR) {
    result = 0;
  }
  this->m_socket = INVALID_SOCKET;

  if (!silent) {
    this->m_handler->OnClose(this->m_error);
  }

  LeaveCriticalSection(&this->m_criticalSection);
  return result;
}

// OFFSET: 0x004377F2
// FUNCTION: fn_01890
unsigned int WINAPI CompletionThread(void* completionPort) {
  while (true) {
    DWORD transferred;
    ULONG_PTR streamId;
    LPOVERLAPPED overlapped;
    BOOL success = GetQueuedCompletionStatus(completionPort, &transferred, &streamId, &overlapped, INFINITE);
    if (!overlapped) {
      continue;
    }

    AsyncIoData* ioData = reinterpret_cast<AsyncIoData*>(overlapped);
    CAsyncStream* stream = ioData->stream;
    if (stream && stream->m_id == streamId) {
      stream->OnCompletion(success, transferred, ioData);
    }
  }
}

// OFFSET: 0x00437838
// FUNCTION: fn_01891
ULONG_PTR AllocateStreamId() {
  return g_nextStreamId++;
}

// OFFSET: 0x00437847
// FUNCTION: fn_01892
ULONG CAsyncStream::GetPeerAddress() {
  sockaddr_in address;
  int length = sizeof(address);
  memset(&address, 0, sizeof(address));
  getpeername(this->m_socket, reinterpret_cast<sockaddr*>(&address), &length);
  return address.sin_addr.s_addr;
}

// OFFSET: 0x00437890
// FUNCTION: fn_01893
void CAsyncStream::Init(CAsyncStreamHandler* handler) {
  this->m_socket = INVALID_SOCKET;
  this->m_error = 0;
  this->m_receiveQueue.Reset();
  this->m_sendQueue.Reset();
  this->m_handler = handler;
  this->m_handler->SetReceiveQueue(&this->m_receiveQueue);
}

// OFFSET: 0x004378C9
// FUNCTION: fn_01894
void CAsyncStream::OnCompletion(BOOL success, DWORD transferred, AsyncIoData* ioData) {
  if (this->m_socket == INVALID_SOCKET) {
    return;
  }

  int result;
  if (success && transferred) {
    if (ioData->operation == ASYNC_OPERATION_SEND) {
      result = this->OnSend(transferred);
    } else {
      result = this->OnReceive(transferred);
    }
  } else {
    result = 0;
  }

  if (!result) {
    this->m_handler->OnError(this->m_error);
    this->Close("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\netlib\\asyncstream.cpp", 378, false);
  }
}

// OFFSET: 0x0043792C
// FUNCTION: fn_01895
int CAsyncStream::OnReceive(int size) {
  AsyncIoData* ioData = &this->m_receiveData;
  if (this->m_receiveQueue.InsertData(size, ioData->buffer) == -1) {
    this->m_error = ASYNC_STREAM_ERROR_RECEIVE_QUEUE_FULL;
    return 0;
  }

  DWORD received;
  DWORD flags = 0;
  if (WSARecv(this->m_socket, &ioData->wsaBuffer, 1, &received, &flags, &ioData->overlapped, NULL) == SOCKET_ERROR) {
    if (WSAGetLastError() != WSA_IO_PENDING) {
      this->m_error = WSAGetLastError();
      return 0;
    }
  }
  return 1;
}

// OFFSET: 0x0043799E
// FUNCTION: fn_01896
int CAsyncStream::OnSend(int size) {
  int remaining = this->m_sendQueue.RemoveData(size);
  if (remaining > 0) {
    return this->PostSend(remaining);
  }
  return 1;
}

// OFFSET: 0x00437A3B
// FUNCTION: fn_01898
void CAsyncStream::Send(int size, const char* data) {
  if (size <= 0) {
    return;
  }

  int queued = this->m_sendQueue.InsertData(size, data);
  if (queued < 0) {
    this->m_error = ASYNC_STREAM_ERROR_SEND_QUEUE_FULL;
    this->Close("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\netlib\\asyncstream.cpp", 231, false);
  } else if (queued <= size) {
    if (!this->PostSend(size)) {
      this->Close("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\netlib\\asyncstream.cpp", 240, false);
    }
  }
}

// OFFSET: 0x00437AFF
// FUNCTION: fn_01900
void CAsyncStream::SetReceiveQueueSize(int size) {
  this->m_receiveQueue.Init(size);
}

// OFFSET: 0x00437B0B
// FUNCTION: fn_01901
void CAsyncStream::SetSendQueueSize(int size) {
  this->m_sendQueue.Init(size);
}

// OFFSET: 0x00437B17
// FUNCTION: fn_01902
int StartCompletionThreads() {
  g_completionPort = CreateIoCompletionPort(INVALID_HANDLE_VALUE, NULL, 0, 0);
  if (!g_completionPort) {
    return 0;
  }
  g_nextStreamId = 0;

  SYSTEM_INFO systemInfo;
  GetSystemInfo(&systemInfo);

  for (int i = 0; i < 32; i++) {
    unsigned int threadId;
    HANDLE thread = reinterpret_cast<HANDLE>(_beginthreadex(NULL, 0, CompletionThread, g_completionPort, 0, &threadId));
    if (!thread) {
      return 0;
    }
    CloseHandle(thread);
  }
  return 1;
}
