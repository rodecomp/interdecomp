#pragma once

#include <windows.h>
#include <algorithm>
#include <deque>
#include <list>
#include <new>
#include <string>
#include "RagnarokServer/shared/NSyncObject.h"

class NRecycleObject {
public:
  /* 0004 */ std::string m_name;

  NRecycleObject(const std::string in_Name);
  virtual void Reset() = 0;
  // INLINED
  virtual ~NRecycleObject() {
  }
};

class NAsyncWork : public NRecycleObject {
public:
  /* 0020 */ unsigned long long unknown_0020;

  NAsyncWork(const std::string in_Name);
  virtual bool Process();
};

class NRecycleObjectPoolInter {
public:
  virtual NRecycleObject* Alloc() = 0;
  virtual bool Free(NRecycleObject* in_pObject) = 0;
  // INLINED
  virtual ~NRecycleObjectPoolInter() {
  }
};

template <typename T>
class NRecycleObjectPool : public NRecycleObjectPoolInter {
public:
  /* 0004 */ bool m_bOK;
  /* 0008 */ std::deque<NRecycleObject*> m_FreeList;
  /* 001C */ std::list<NRecycleObject*> m_List;
  /* 0024 */ const unsigned int m_Max;
  /* 0028 */ CRITICAL_SECTION m_CS;

  // INLINED
  NRecycleObjectPool(const unsigned int in_Max) : m_Max(in_Max) {
    m_bOK = false;
    InitializeCriticalSection(&m_CS);
    m_bOK = true;
  }

  // OFFSET: 0x0042B02A
  // FUNCTION: fn_01439
  // OFFSET: 0x0042B0C5
  // FUNCTION: fn_01440
  virtual NRecycleObject* Alloc() {
    NSyncObject sync(m_CS);
    if (m_FreeList.size() < m_Max) {
      T* object = new (std::nothrow) T;
      if (object == NULL) {
        return NULL;
      }
      m_List.push_back(object);
      object->Reset();
      return object;
    }
    NRecycleObject* object = m_FreeList.front();
    m_FreeList.pop_front();
    object->Reset();
    return object;
  }

  // INLINED
  virtual bool Free(NRecycleObject* in_pObject) {
    NSyncObject sync(m_CS);
    if (in_pObject == NULL) {
      return false;
    }
    if (std::find(m_List.begin(), m_List.end(), in_pObject) == m_List.end()) {
      return false;
    }
    m_FreeList.push_back(in_pObject);
    return true;
  }

  // OFFSET: 0x0042AA98
  // FUNCTION: fn_01422
  // OFFSET: 0x0042AB2A
  // FUNCTION: fn_01423
  virtual ~NRecycleObjectPool() {
    for (std::list<NRecycleObject*>::iterator iter = m_List.begin(); iter != m_List.end(); ++iter) {
      delete *iter;
    }
    DeleteCriticalSection(&m_CS);
  }
};
