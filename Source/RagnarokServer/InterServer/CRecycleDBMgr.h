#pragma once

#include <windows.h>
#include <deque>
#include <hash_map>
#include <new>
#include <set>
#include <string>
#include <utility>

#include "RagnarokServer/shared/N2SyncObject.h"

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
  // FOLDED: fn_00205
  std::string GetName() const {
    return m_strName;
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

template <class T> class CRecycleObjectMemoryPool : public CRecycleObjectMemoryPoolInter {
private:
  /* 0004 */ std::set<T*> m_setObject;
  /* 000C */ std::deque<T*> m_dequeObject;
  /* 0020 */ CRITICAL_SECTION m_CS;

public:
  CRecycleObjectMemoryPool(int in_Count);
  virtual CRecycleObject* Alloc();
  virtual void Free(CRecycleObject* in_cpObject);
  virtual ~CRecycleObjectMemoryPool();

private:
  void Create(int in_Count);
  void Clear();
};

template <class T> class CRecycleObjectMgr : public CRecycleObjectMgrInter {
private:
  /* 0004 */ stdext::hash_map<std::string, CRecycleObjectMemoryPoolInter*> m_PoolContainer;
  /* 0028 */ CRITICAL_SECTION m_CS;

public:
  CRecycleObjectMgr();
  virtual void Free(CRecycleObject* in_cpObject);
  virtual ~CRecycleObjectMgr();

protected:
  void Insert(std::string in_Name, CRecycleObjectMemoryPoolInter* in_cpPool);
};

// OFFSET: 0x0043642B
// FUNCTION: fn_01838
// OFFSET: 0x004363CD
// FUNCTION: fn_01837
// OFFSET: 0x0043636F
// FUNCTION: fn_01836
template <class T> CRecycleObjectMemoryPool<T>::CRecycleObjectMemoryPool(int in_Count) {
  ::InitializeCriticalSection(&m_CS);
  this->Create(in_Count);
}

// OFFSET: 0x004365F9
// FUNCTION: fn_01843
// OFFSET: 0x0043657C
// FUNCTION: fn_01842
// OFFSET: 0x004364FF
// FUNCTION: fn_01841
template <class T> CRecycleObjectMemoryPool<T>::~CRecycleObjectMemoryPool() {
  this->Clear();
  ::DeleteCriticalSection(&m_CS);
}

// OFFSET: 0x0043693A
// FUNCTION: fn_01853
// OFFSET: 0x00436894
// FUNCTION: fn_01852
// OFFSET: 0x004367EE
// FUNCTION: fn_01851
template <class T> CRecycleObject* CRecycleObjectMemoryPool<T>::Alloc() {
  N2SyncObject sync(m_CS);

  if (m_dequeObject.empty()) {
    T* object = new (std::nothrow) T;
    if (object != NULL) {
      m_setObject.insert(object);
      return object;
    }
  } else {
    T* object = m_dequeObject.front();
    if (object != NULL) {
      m_dequeObject.pop_front();
      m_setObject.insert(object);
      return object;
    }
  }
  return NULL;
}

// FOLDED: fn_00203
template <class T> void CRecycleObjectMemoryPool<T>::Free(CRecycleObject* in_cpObject) {
  N2SyncObject sync(m_CS);

  if (in_cpObject == NULL)
    return;

  in_cpObject->Reset();
  typename std::set<T*>::iterator itor = m_setObject.find(static_cast<T*>(in_cpObject));
  if (itor != m_setObject.end()) {
    T* object = *itor;
    m_setObject.erase(itor);
    m_dequeObject.push_back(object);
  }
}

// OFFSET: 0x00436BC2
// FUNCTION: fn_01857
// OFFSET: 0x00436B48
// FUNCTION: fn_01856
// OFFSET: 0x00436ACE
// FUNCTION: fn_01855
template <class T> void CRecycleObjectMemoryPool<T>::Create(int in_Count) {
  N2SyncObject sync(m_CS);

  for (int i = 0; i < in_Count; ++i) {
    T* object = new (std::nothrow) T;
    if (object == NULL)
      break;
    m_dequeObject.push_back(object);
  }
}

// FOLDED: fn_00198
template <class T> void CRecycleObjectMemoryPool<T>::Clear() {
  for (typename std::set<T*>::const_iterator itor = m_setObject.begin(); itor != m_setObject.end(); ++itor) {
    delete *itor;
  }
  m_setObject.clear();

  for (typename std::deque<T*>::const_iterator itor = m_dequeObject.begin(); itor != m_dequeObject.end(); ++itor) {
    delete *itor;
  }
  m_dequeObject.clear();
}

// OFFSET: 0x00436489
// FUNCTION: fn_01839
template <class T> CRecycleObjectMgr<T>::CRecycleObjectMgr() {
  ::InitializeCriticalSection(&m_CS);
}

// OFFSET: 0x00436676
// FUNCTION: fn_01844
template <class T> CRecycleObjectMgr<T>::~CRecycleObjectMgr() {
  for (stdext::hash_map<std::string, CRecycleObjectMemoryPoolInter*>::iterator itor = m_PoolContainer.begin(); itor != m_PoolContainer.end(); ++itor) {
    if (itor->second != NULL)
      delete itor->second;
  }
  ::DeleteCriticalSection(&m_CS);
}

// FOLDED: fn_00204
template <class T> void CRecycleObjectMgr<T>::Free(CRecycleObject* in_cpObject) {
  N2SyncObject sync(m_CS);

  stdext::hash_map<std::string, CRecycleObjectMemoryPoolInter*>::iterator itor = m_PoolContainer.find(in_cpObject->GetName());
  if (itor != m_PoolContainer.end())
    itor->second->Free(in_cpObject);
}

// FOLDED: fn_00209
template <class T> void CRecycleObjectMgr<T>::Insert(std::string in_Name, CRecycleObjectMemoryPoolInter* in_cpPool) {
  N2SyncObject sync(m_CS);
  m_PoolContainer.insert(std::make_pair(in_Name, in_cpPool));
}
