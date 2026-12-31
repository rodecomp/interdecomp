#pragma once

#include <vector>

class NAsyncWorkPtr;
class NAsyncWorkRequestQueue;
class NAsyncWorkResponseQueue;
class NAsyncWorkThread;

class NAsyncWorkMgr {
private:
  /* 0004 */ NAsyncWorkResponseQueue* m_cpResponseQueue;
  /* 0008 */ bool m_bOK;
  /* 000C */ const unsigned int m_ThreadNum;
  /* 0010 */ NAsyncWorkRequestQueue* m_cpRequestQueue;
  /* 0014 */ std::vector<NAsyncWorkThread*> m_ThreadContainer;

public:
  NAsyncWorkMgr(const unsigned int in_ThreadNum);

  virtual void Process(const unsigned int in_MaxCnt);
  virtual ~NAsyncWorkMgr();

  // INLINED
  bool isOK() const {
    return m_bOK;
  }

  void Request(const NAsyncWorkPtr& in_Work);
  bool Start();
  void Stop();

private:
  bool Init(const unsigned int in_ThreadNum);
  void Destroy();
};

static_assert(sizeof(NAsyncWorkMgr) == 0x20, "");
