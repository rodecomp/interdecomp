#pragma once

#include <winsock2.h>
#include <windows.h>

#include "RagnarokServer/NetLib/AsyncStream.h"
#include "RagnarokServer/NetLib/MemoryMgr.h"

class CMsvrAcceptHandler {
private:
  static CMsvrAcceptHandler* m_cpSelf;

public:
  static bool CreateInstance();
  static void DestroyInstance();
  // INLINED
  static CMsvrAcceptHandler* GetObj() {
    return m_cpSelf;
  }

private:
  /* 0004 */ bool m_bOK;
  /* 0008 */ CMemoryMgr<CAsyncStream> m_streamMPool;

  CMsvrAcceptHandler();

public:
  virtual BOOL OnAccept(SOCKET socket, unsigned long ipAddr);
  virtual ~CMsvrAcceptHandler();

  // INLINED
  bool isOK() const {
    return m_bOK;
  }
  BOOL Init(int count);
  // INLINED
  void Free(CAsyncStream* stream) {
    m_streamMPool.Free(stream);
  }
};

static_assert(sizeof(CMsvrAcceptHandler) == 0x2C, "");
