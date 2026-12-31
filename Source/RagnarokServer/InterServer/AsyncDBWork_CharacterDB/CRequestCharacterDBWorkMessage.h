#pragma once

#include <windows.h>
#include <algorithm>
#include <list>

#include "RagnarokServer/InterServer/CRecycleDBMgr.h"

typedef CRecycleObjectPtr<CCharacterDBWork> CCharacterDBWorkPtr;

static_assert(sizeof(CCharacterDBWorkPtr) == 0x04, "");

class CRequestCharacterDBWorkMessage {
private:
  /* 0004 */ std::list<int> m_ProcessingKeyList;
  /* 000C */ std::list<CCharacterDBWorkPtr> m_WorkList;
  /* 0014 */ int m_WaitCnt;
  /* 0018 */ HANDLE m_hSemaphore;
  /* 001C */ CRITICAL_SECTION m_CS;
  /* 0034 */ bool m_bOK;

public:
  CRequestCharacterDBWorkMessage();
  virtual ~CRequestCharacterDBWorkMessage();

  // INLINED
  bool isOK() const {
    return m_bOK;
  }
  // INLINED
  HANDLE GetSemaphoreHandle() const {
    return m_hSemaphore;
  }
  void Complete(int in_Key);
  CCharacterDBWorkPtr Pop();
  void Push(CCharacterDBWorkPtr in_Work);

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

static_assert(sizeof(CRequestCharacterDBWorkMessage) == 0x38, "");
