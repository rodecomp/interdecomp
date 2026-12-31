#pragma once

#include <windows.h>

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
