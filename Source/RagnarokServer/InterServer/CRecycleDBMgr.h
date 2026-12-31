#pragma once

#include <windows.h>
#include <deque>
#include <set>
#include <string>

class N3ODBCCtrl;

class CRecycleObject {
public:
  /* 0004 */ std::string m_strName;

  CRecycleObject();
  virtual void Reset() = 0;
  // INLINED
  virtual ~CRecycleObject() {
  }

  // INLINED
  void SetName(const std::string& in_Name) {
    m_strName = in_Name;
  }
};

class CCharacterDBWork : public CRecycleObject {
public:
  /* 001C */ int m_nUnknown001C;

  CCharacterDBWork();
  // INLINED
  virtual void Reset() {
  }
  // OFFSET: 0x004015F1
  // FUNCTION: fn_00042
  virtual int ExecQuery(N3ODBCCtrl& ctrl) {
    return 0;
  }
  // INLINED
  virtual void OnComplete() {
  }
};

class CAddClanMemberADBWork : public CCharacterDBWork {
public:
  /* 0020 */ int m_nUnknown0020;
  /* 0024 */ int m_nUnknown0024;
  /* 0028 */ int m_nUnknown0028;

  CAddClanMemberADBWork();
  virtual void Reset();
};

class CDeleteClanMemberADBWork : public CCharacterDBWork {
public:
  /* 0020 */ int m_nUnknown0020;
  /* 0024 */ int m_nUnknown0024;
  /* 0028 */ int m_nUnknown0028;

  CDeleteClanMemberADBWork();
  virtual void Reset();
};

class CRecycleObjectMemoryPoolInter {
public:
  virtual CRecycleObject* Alloc() = 0;
  virtual void Free(CRecycleObject* in_cpObject) = 0;
  // INLINED
  virtual ~CRecycleObjectMemoryPoolInter() {
  }
};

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
