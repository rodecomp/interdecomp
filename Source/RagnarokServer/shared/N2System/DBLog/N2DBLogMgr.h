#pragma once

#include <string>
#include <vector>

#include "RagnarokServer/shared/N2System/DBLog/N2DBLogThread.h"

class N2DBLogMgr {
private:
  static N2DBLogMgr* m_cpSelf;
  /* 0004 */ bool m_bOK;
  /* 0008 */ std::vector<N2DBLogThread*> m_ThreadContainer;
  /* 0014 */ N2DBLogRequestQueue m_RequestQueue;

public:
  // INLINED
  bool isOK() const {
    return m_bOK;
  }
  // INLINED
  bool Push(N2DBLog* in_pLog) {
    return m_RequestQueue.Push(in_pLog);
  }
  bool Start();
  void Stop();

public:
  static bool CreateInstance(const int in_ThreadNum, const std::string in_ConnectStr);
  static void DestroyInstance();
  // INLINED
  static __forceinline N2DBLogMgr* GetObj() {
    return m_cpSelf;
  }

private:
  N2DBLogMgr(const int in_ThreadNum, const std::string in_ConnectStr);
  virtual ~N2DBLogMgr();

  bool Init(const int in_ThreadNum, const std::string in_ConnectStr);
  void Destroy();
};

static_assert(sizeof(N2DBLogMgr) == 0x40, "");
