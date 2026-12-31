#pragma once

#include <windows.h>
#include <algorithm>
#include <list>

#include "RagnarokServer/InterServer/CRecycleDBMgr.h"

class CRecycleObjectMgrInter {
public:
  virtual void Free(CRecycleObject* in_cpObject) = 0;
  // INLINED
  virtual ~CRecycleObjectMgrInter() {
  }
};

template <class T> class CRecycleObjectPtr {
private:
  class lcReference {
  public:
    /* 0000 */ long m_RefCnt;
    /* 0004 */ T* m_cpObject;
    /* 0008 */ CRecycleObjectMgrInter* m_cpMgr;

    // FOLDED: fn_00074
    ~lcReference() {
      if (m_cpObject != NULL && m_cpMgr != NULL) {
        m_cpMgr->Free(m_cpObject);
        m_cpObject = NULL;
      }
    }
  };

  /* 0000 */ lcReference* m_cpReference;

public:
  // INLINED
  CRecycleObjectPtr() : m_cpReference(NULL) {
  }
  CRecycleObjectPtr(const CRecycleObjectPtr& in_Other);
  ~CRecycleObjectPtr();

  // INLINED
  T* Get() const {
    return m_cpReference != NULL ? m_cpReference->m_cpObject : NULL;
  }
};

// FOLDED: fn_00130
template <class T> CRecycleObjectPtr<T>::CRecycleObjectPtr(const CRecycleObjectPtr& in_Other) : m_cpReference(in_Other.m_cpReference) {
  if (in_Other.m_cpReference != NULL)
    ::InterlockedIncrement(&m_cpReference->m_RefCnt);
}

// FOLDED: fn_00064
template <class T> CRecycleObjectPtr<T>::~CRecycleObjectPtr() {
  if (m_cpReference != NULL) {
    long refCnt = ::InterlockedDecrement(&m_cpReference->m_RefCnt);
    if (refCnt == 0) {
      delete m_cpReference;
      m_cpReference = NULL;
    }
  }
}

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
