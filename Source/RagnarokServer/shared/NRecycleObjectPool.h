#pragma once

#include <windows.h>
#include <algorithm>
#include <deque>
#include <list>
#include <new>

#include "RagnarokServer/shared/NRecycleObjectPoolMgr.h"
#include "RagnarokServer/shared/NSF_nexus_server_framework/AsyncWork/NAsyncWork.h"
#include "RagnarokServer/shared/NSyncObject.h"

template <class T>
class NRecycleObjectPool : public NRecycleObjectPoolInter {
private:
  /* 0004 */ bool m_bOK;
  /* 0008 */ std::deque<NRecycleObject*> m_FreeQueue;
  /* 001C */ std::list<NRecycleObject*> m_ObjectList;
  /* 0024 */ const unsigned int m_ReserveCnt;
  /* 0028 */ CRITICAL_SECTION m_CS;

public:
  // OFFSET: 0x0042A704
  // FUNCTION: fn_01413
  // OFFSET: 0x0042A769
  // FUNCTION: fn_01414
  // OFFSET: 0x0042A7CE
  // FUNCTION: fn_01415
  // OFFSET: 0x0042A833
  // FUNCTION: fn_01416
  // OFFSET: 0x0042A898
  // FUNCTION: fn_01417
  // OFFSET: 0x0042A8FD
  // FUNCTION: fn_01418
  // OFFSET: 0x0042A962
  // FUNCTION: fn_01419
  NRecycleObjectPool(const unsigned int in_ReserveCnt) : m_ReserveCnt(in_ReserveCnt) {
    m_bOK = false;
    ::InitializeCriticalSection(&m_CS);
    m_bOK = true;
  }

  // OFFSET: 0x0042AA06
  // FUNCTION: fn_01421
  // OFFSET: 0x0042AA98
  // FUNCTION: fn_01422
  // OFFSET: 0x0042AB2A
  // FUNCTION: fn_01423
  // OFFSET: 0x0042ABBC
  // FUNCTION: fn_01424
  // OFFSET: 0x0042AC4E
  // FUNCTION: fn_01425
  // OFFSET: 0x0042ACE0
  // FUNCTION: fn_01426
  // OFFSET: 0x0042AD72
  // FUNCTION: fn_01427
  virtual ~NRecycleObjectPool() {
    for (std::list<NRecycleObject*>::iterator iter = m_ObjectList.begin(); iter != m_ObjectList.end(); ++iter)
      delete *iter;
    ::DeleteCriticalSection(&m_CS);
  }

  // OFFSET: 0x0042AF8F
  // FUNCTION: fn_01438
  // OFFSET: 0x0042B02A
  // FUNCTION: fn_01439
  // OFFSET: 0x0042B0C5
  // FUNCTION: fn_01440
  // OFFSET: 0x0042B160
  // FUNCTION: fn_01441
  // OFFSET: 0x0042B1FB
  // FUNCTION: fn_01442
  // OFFSET: 0x0042B296
  // FUNCTION: fn_01443
  // OFFSET: 0x0042B331
  // FUNCTION: fn_01444
  virtual NRecycleObject* Alloc() {
    NSyncObject sync(m_CS);

    if (m_FreeQueue.size() < m_ReserveCnt) {
      T* object = new (std::nothrow) T();
      if (object == NULL)
        return NULL;
      m_ObjectList.push_back(object);
      object->Reset();
      return object;
    }

    NRecycleObject* object = m_FreeQueue.front();
    m_FreeQueue.pop_front();
    object->Reset();
    return object;
  }

  // OFFSET: 0x0042B62C
  // FUNCTION: fn_01447
  virtual bool Free(NRecycleObject* in_pObject) {
    NSyncObject sync(m_CS);

    if (in_pObject == NULL)
      return false;
    if (std::find(m_ObjectList.begin(), m_ObjectList.end(), in_pObject) == m_ObjectList.end())
      return false;
    m_FreeQueue.push_back(in_pObject);
    return true;
  }
};
