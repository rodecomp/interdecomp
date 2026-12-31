#pragma once

#include <windows.h>
#include <new>

#include "RagnarokServer/shared/N3SyncObject.h"

template <class T> class CMemoryMgr {
  class lcMemory {
  public:
    /* 0004 */ T* m_pObject;
    /* 0008 */ bool m_bUsed;

  public:
    // OFFSET: 0x0043CFAD
    // FUNCTION: fn_02163
    // OFFSET: 0x0043CF8B
    // FUNCTION: fn_02161
    // OFFSET: 0x0043CF7A
    // FUNCTION: fn_02160
    // OFFSET: 0x0043CF9C
    // FUNCTION: fn_02162
    // OFFSET: 0x00431486
    // FUNCTION: fn_01642
    // OFFSET: 0x00416D83
    // FUNCTION: fn_00860
    // OFFSET: 0x0041EAAB
    // FUNCTION: fn_01043
    // OFFSET: 0x00408D91
    // FUNCTION: fn_00415
    lcMemory() : m_pObject(NULL), m_bUsed(false) {
    }
    virtual ~lcMemory();
  };

private:
  /* 0004 */ lcMemory* m_MemoryPool;
  /* 0008 */ int m_MemoryCnt;
  /* 000C */ CRITICAL_SECTION m_cs;

public:
  CMemoryMgr();
  virtual ~CMemoryMgr();
  bool Init(int in_Cnt);
  T* Alloc();
  void Free(T* in_pObject);
  void Reset();
  int GetAllocSize();
  int GetFreeSize();
};

// OFFSET: 0x0043D313
// FUNCTION: fn_02172
// OFFSET: 0x0043D305
// FUNCTION: fn_02170
// OFFSET: 0x0043D2FE
// FUNCTION: fn_02169
// OFFSET: 0x0043D30C
// FUNCTION: fn_02171
// OFFSET: 0x0043158E
// FUNCTION: fn_01645
// OFFSET: 0x00416E9E
// FUNCTION: fn_00863
// OFFSET: 0x0041EBF9
// FUNCTION: fn_01046
template <class T> CMemoryMgr<T>::lcMemory::~lcMemory() {
}

// OFFSET: 0x0043CE71
// FUNCTION: fn_02158
// OFFSET: 0x0043CE33
// FUNCTION: fn_02156
// OFFSET: 0x0043CE14
// FUNCTION: fn_02155
// OFFSET: 0x0043CE52
// FUNCTION: fn_02157
template <class T> CMemoryMgr<T>::CMemoryMgr() : m_MemoryPool(NULL), m_MemoryCnt(0) {
  InitializeCriticalSection(&m_cs);
}

// OFFSET: 0x0043D1A4
// FUNCTION: fn_02167
// OFFSET: 0x0043D060
// FUNCTION: fn_02165
// OFFSET: 0x0043CFBE
// FUNCTION: fn_02164
// OFFSET: 0x0043D102
// FUNCTION: fn_02166
template <class T> CMemoryMgr<T>::~CMemoryMgr() {
  if (m_MemoryPool != NULL) {
    for (int i = 0; i < m_MemoryCnt; ++i) {
      if (m_MemoryPool[i].m_pObject != NULL) {
        delete m_MemoryPool[i].m_pObject;
        m_MemoryPool[i].m_pObject = NULL;
      }
    }
    delete[] m_MemoryPool;
    m_MemoryPool = NULL;
  }
  DeleteCriticalSection(&m_cs);
}

// OFFSET: 0x0043E053
// FUNCTION: fn_02220
// OFFSET: 0x0043DE65
// FUNCTION: fn_02218
// OFFSET: 0x0043DD6E
// FUNCTION: fn_02217
// OFFSET: 0x0043DF5C
// FUNCTION: fn_02219
// OFFSET: 0x0041F30A
// FUNCTION: fn_01063
template <class T> bool CMemoryMgr<T>::Init(int in_Cnt) {
  N3SyncObject sync(m_cs);

  if (m_MemoryPool != NULL) {
    delete[] m_MemoryPool;
    m_MemoryPool = NULL;
  }

  m_MemoryCnt = in_Cnt;
  m_MemoryPool = new (std::nothrow) lcMemory[m_MemoryCnt];
  if (m_MemoryPool == NULL) {
    m_MemoryCnt = 0;
    return false;
  }

  for (int i = 0; i < m_MemoryCnt; ++i) {
    m_MemoryPool[i].m_pObject = new (std::nothrow) T;
    if (m_MemoryPool[i].m_pObject == NULL)
      return false;
  }

  return true;
}

// OFFSET: 0x004090AF
// FUNCTION: fn_00424
template <class T> T* CMemoryMgr<T>::Alloc() {
  N3SyncObject sync(m_cs);

  for (int i = 0; i < m_MemoryCnt; ++i) {
    if (m_MemoryPool[i].m_bUsed != true) {
      m_MemoryPool[i].m_bUsed = true;
      return m_MemoryPool[i].m_pObject;
    }
  }

  return NULL;
}

// OFFSET: 0x004092F0
// FUNCTION: fn_00430
template <class T> void CMemoryMgr<T>::Free(T* in_pObject) {
  N3SyncObject sync(m_cs);

  for (int i = 0; i < m_MemoryCnt; ++i) {
    if (m_MemoryPool[i].m_pObject == in_pObject) {
      m_MemoryPool[i].m_bUsed = false;
      break;
    }
  }
}

// OFFSET: 0x0041B828
// FUNCTION: fn_00985
template <class T> void CMemoryMgr<T>::Reset() {
  N3SyncObject sync(m_cs);

  for (int i = 0; i < m_MemoryCnt; ++i)
    m_MemoryPool[i].m_bUsed = false;
}

// OFFSET: 0x00419FDE
// FUNCTION: fn_00961
template <class T> int CMemoryMgr<T>::GetAllocSize() {
  N3SyncObject sync(m_cs);

  int count = 0;
  for (int i = 0; i < m_MemoryCnt; ++i) {
    if (m_MemoryPool[i].m_bUsed) {
      ++count;
    }
  }

  return count;
}

// FOLDED: fn_01307
template <class T> int CMemoryMgr<T>::GetFreeSize() {
  N3SyncObject sync(m_cs);

  int count = 0;
  for (int i = 0; i < m_MemoryCnt; ++i) {
    if (!m_MemoryPool[i].m_bUsed) {
      ++count;
    }
  }

  return count;
}
