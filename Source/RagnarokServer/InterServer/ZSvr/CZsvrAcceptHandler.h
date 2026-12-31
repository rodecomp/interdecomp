#pragma once

#include <winsock2.h>
#include <windows.h>
#include <set>

#include "RagnarokServer/NetLib/AsyncStream.h"
#include "RagnarokServer/NetLib/MemoryMgr.h"

class CZsvrAcceptHandler {
private:
  static CZsvrAcceptHandler* m_cpSelf;

public:
  static bool CreateInstance();
  static void DestroyInstance();
  // INLINED
  static CZsvrAcceptHandler* GetObj() {
    return m_cpSelf;
  }

private:
  /* 0004 */ bool m_bOK;
  /* 0008 */ CMemoryMgr<CAsyncStream> m_streamMPool;
  /* 002C */ std::set<unsigned long> m_ZoneServerIPAddrs;

  CZsvrAcceptHandler();

public:
  virtual ~CZsvrAcceptHandler();

  // INLINED
  bool isOK() const {
    return m_bOK;
  }
  BOOL Init(const bool in_bIncludePrivate, int count);
  bool OnAccept(SOCKET socket, int zsid, unsigned long ipAddr);
  // INLINED
  void Free(CAsyncStream* stream) {
    m_streamMPool.Free(stream);
  }
};

static_assert(sizeof(CZsvrAcceptHandler) == 0x34, "");
