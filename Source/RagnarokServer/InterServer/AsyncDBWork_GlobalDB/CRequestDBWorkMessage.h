#pragma once

#include <windows.h>
#include <algorithm>
#include <list>

#include "RagnarokServer/InterServer/AsyncDBWork_GlobalDB/CGlobalDBWork.h"
#include "RagnarokServer/InterServer/AsyncDBWork_GlobalDB/CRecycleGlobalDBMgr.h"

typedef CRecycleObjectPtr<CGlobalDBWork> CGlobalDBWorkPtr;

static_assert(sizeof(CGlobalDBWorkPtr) == 0x04, "");

class CRequestDBWorkMessage {
private:
  /* 0004 */ std::list<int> m_ProcessingKeyList;
  /* 000C */ std::list<CGlobalDBWorkPtr> m_WorkList;
  /* 0014 */ int m_WaitCnt;
  /* 0018 */ HANDLE m_hSemaphore;
  /* 001C */ CRITICAL_SECTION m_CS;
  /* 0034 */ bool m_bOK;

public:
  CRequestDBWorkMessage();
  virtual ~CRequestDBWorkMessage();

  // INLINED
  bool isOK() const {
    return m_bOK;
  }
  // INLINED
  HANDLE GetSemaphoreHandle() const {
    return m_hSemaphore;
  }
  void Complete(int in_Key);
  CGlobalDBWorkPtr Pop();
  void Push(CGlobalDBWorkPtr in_Work);

private:
  bool Init();
  void Release();
  // INLINED
  __forceinline bool isProcessing(int in_Key) {
    return m_ProcessingKeyList.end() != std::find(m_ProcessingKeyList.begin(), m_ProcessingKeyList.end(), in_Key);
  }
  // INLINED
  void InsertProcessingKey(int in_Key) {
    m_ProcessingKeyList.push_back(in_Key);
  }
};

static_assert(sizeof(CRequestDBWorkMessage) == 0x38, "");
