#pragma once

#include <windows.h>
#include <algorithm>
#include <list>

#include "RagnarokServer/InterServer/CRecycleDBMgr.h"

typedef CRecycleObjectPtr<CCharacterDBWork> CCharacterDBWorkPtr;

static_assert(sizeof(CCharacterDBWorkPtr) == 0x04, "");

namespace std {
template <>
class _List_buy<CCharacterDBWorkPtr, allocator<CCharacterDBWorkPtr> >
    : public _List_alloc<_List_base_types<CCharacterDBWorkPtr, allocator<CCharacterDBWorkPtr> > > {
public:
  using _Mybase = _List_alloc<_List_base_types<CCharacterDBWorkPtr, allocator<CCharacterDBWorkPtr> > >;
  _List_buy();
  ~_List_buy() noexcept;
  template <class... Args>
  _Nodeptr _Buynode(_Nodeptr _Next, _Nodeptr _Prev, Args&&... _Val);
  void _Freenode(_Nodeptr _Pnode);
};
}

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
