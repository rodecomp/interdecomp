#include "RagnarokServer/shared/NSF_nexus_server_framework/AsyncWork/NAsyncWorkRequestQueue.h"

#include "RagnarokServer/shared/NSF_nexus_server_framework/AsyncWork/NAsyncWork.h"
#include "RagnarokServer/shared/NSyncObject.h"

namespace std {
typedef _List_simple_types<NAsyncWorkPtr> _WorkListTypes;
typedef _List_alloc<_List_base_types<NAsyncWorkPtr, allocator<NAsyncWorkPtr>>> _WorkListAlloc;
typedef _List_buy<NAsyncWorkPtr, allocator<NAsyncWorkPtr>> _WorkListBuy;
typedef list<NAsyncWorkPtr, allocator<NAsyncWorkPtr>> _WorkList;
typedef pair<bool, NAsyncWorkPtr> _BoolWorkPair;
typedef _List_unchecked_iterator<_List_val<_List_simple_types<unsigned long long>>> _ProcessingKeyIterator;

template <>
typename _WorkListAlloc::_Nodeptr _WorkListAlloc::_Buynode0(_Nodeptr _Next, _Nodeptr _Prev);
template <>
template <>
_WorkListBuy::_Nodeptr _WorkListBuy::_Buynode<const NAsyncWorkPtr&>(_Nodeptr _Next, _Nodeptr _Prev, const NAsyncWorkPtr& _Val);
template <>
void _WorkListBuy::_Freenode(_Nodeptr _Pnode);
template <>
void _WorkList::_Incsize(size_type _Count);
template <>
void _WorkList::clear() noexcept;
template <>
_WorkList::iterator _WorkList::erase(const_iterator _Where);
template <>
template <>
_BoolWorkPair::pair(const bool& _Val1, const NAsyncWorkPtr& _Val2);

// OFFSET: 0x00462653
// FUNCTION: fn_03224
template <>
_WorkListBuy::_List_buy() : _Mybase() {
}

// OFFSET: 0x004625F1
// FUNCTION: fn_03222
template <>
inline _ProcessingKeyIterator _Find_unchecked1(_ProcessingKeyIterator _First, const _ProcessingKeyIterator _Last, const unsigned long long& _Val, false_type) {
  for (; _First != _Last; ++_First)
    if (*_First == _Val)
      break;
  return (_First);
}

// OFFSET: 0x00462738
// FUNCTION: fn_03227
template <>
_WorkList::~list() noexcept {
  _Tidy();
}

// OFFSET: 0x00462A84
// FUNCTION: fn_03234
template <>
typename _WorkListAlloc::_Nodeptr _WorkListAlloc::_Buynode0(_Nodeptr _Next, _Nodeptr _Prev) {
  _Nodeptr _Pnode = _Getal().allocate(1);
  if (_Next == _Nodeptr()) {
    _Next = _Pnode;
    _Prev = _Pnode;
  }
  _Alnode& _Al = _Getal();
  _TRY_BEGIN
  _Alnode_traits::construct(_Al, _STD addressof(_Pnode->_Next), _Next);
  _Alnode_traits::construct(_Al, _STD addressof(_Pnode->_Prev), _Prev);
  _CATCH_ALL
  _Al.deallocate(_Pnode, 1);
  _RERAISE;
  _CATCH_END
  return (_Pnode);
}

// OFFSET: 0x0046259E
// FUNCTION: fn_03221
template <>
template <>
inline _WorkListBuy::_Nodeptr _WorkListBuy::_Buynode<const NAsyncWorkPtr&>(_Nodeptr _Next, _Nodeptr _Prev, const NAsyncWorkPtr& _Val) {
  _Nodeptr _Pnode = this->_Buynode0(_Next, _Prev);
  _Alnode& _Al = this->_Getal();
  _TRY_BEGIN
  _Alnode_traits::construct(_Al, _STD addressof(_Pnode->_Myval), _Val);
  _CATCH_ALL
  _Al.deallocate(_Pnode, 1);
  _RERAISE;
  _CATCH_END
  return (_Pnode);
}

// OFFSET: 0x00462ADA
// FUNCTION: fn_03235
template <>
void _WorkListBuy::_Freenode(_Nodeptr _Pnode) {
  _Alnode& _Al = this->_Getal();
  _Alnode_traits::destroy(_Al, _STD addressof(_Pnode->_Myval));
  _Node::_Freenode0(_Al, _Pnode);
}

// OFFSET: 0x00462AF9
// FUNCTION: fn_03236
template <>
void _WorkList::_Incsize(size_type _Count) {
  if (max_size() - this->_Mysize() - 1 < _Count)
    _Xlength_error("list<T> too long");
  this->_Mysize() += _Count;
}

// OFFSET: 0x00462B24
// FUNCTION: fn_03237
template <>
void _WorkList::clear() noexcept {
  _Nodeptr _Pnode = this->_Myhead()->_Next;
  this->_Myhead()->_Next = this->_Myhead();
  this->_Myhead()->_Prev = this->_Myhead();
  this->_Mysize() = 0;
  for (_Nodeptr _Pnext; _Pnode != this->_Myhead(); _Pnode = _Pnext) {
    _Pnext = _Pnode->_Next;
    this->_Freenode(_Pnode);
  }
}

// OFFSET: 0x00462B7C
// FUNCTION: fn_03238
template <>
_WorkList::iterator _WorkList::erase(const_iterator _Where) {
  _Nodeptr _Pnode = _Unlinknode(_Where++);
  this->_Freenode(_Pnode);
  return (_Make_iter(_Where));
}

// OFFSET: 0x00462BB3
// FUNCTION: fn_03239
template <>
template <>
_BoolWorkPair::pair(const bool& _Val1, const NAsyncWorkPtr& _Val2) : first(_Val1), second(_Val2) {
}
}


// OFFSET: 0x00462680
// FUNCTION: fn_03225
NAsyncWorkRequestQueue::NAsyncWorkRequestQueue() : m_WaitCnt(0), m_hSemaphore(NULL) {
  m_bOK = false;
  ::InitializeCriticalSection(&m_CS);
  m_hSemaphore = ::CreateSemaphoreA(NULL, 0, 0x7FFFFFFF, "");
  if (m_hSemaphore == NULL)
    return;
  m_bOK = true;
}

// OFFSET: 0x00462787
// FUNCTION: fn_03228
NAsyncWorkRequestQueue::~NAsyncWorkRequestQueue() {
  if (m_hSemaphore != NULL) {
    ::CloseHandle(m_hSemaphore);
    m_hSemaphore = NULL;
  }
  ::DeleteCriticalSection(&m_CS);
}

// OFFSET: 0x00462822
// FUNCTION: fn_03230
void NAsyncWorkRequestQueue::Complete(unsigned long long in_Key) {
  NSyncObject sync(m_CS);

  std::list<unsigned long long>::iterator itor = std::find(m_ProcessingKeyList.begin(), m_ProcessingKeyList.end(), in_Key);
  if (itor != m_ProcessingKeyList.end())
    m_ProcessingKeyList.erase(itor);

  if (m_WaitCnt > 0) {
    --m_WaitCnt;
    ::ReleaseSemaphore(m_hSemaphore, 1, NULL);
  }
}

// OFFSET: 0x0046289D
// FUNCTION: fn_03231
NAsyncWorkPtr NAsyncWorkRequestQueue::Pop() {
  NSyncObject sync(m_CS);

  if (m_WorkList.empty())
    return NAsyncWorkPtr(NULL, "");

  int cnt = 1;
  for (std::list<NAsyncWorkPtr>::iterator itor = m_WorkList.begin(); itor != m_WorkList.end() && cnt <= 40; ++itor, ++cnt) {
    unsigned long long key = itor->Get()->GetKey();
    if (!this->isProcessing(key)) {
      this->InsertProcessingKey(key);
      NAsyncWorkPtr work(*itor);
      m_WorkList.erase(itor);
      return work;
    }
  }

  ++m_WaitCnt;
  return NAsyncWorkPtr(NULL, "");
}

// OFFSET: 0x004629EA
// FUNCTION: fn_03232
void NAsyncWorkRequestQueue::PushBack(const NAsyncWorkPtr& in_Work) {
  NSyncObject sync(m_CS);
  m_WorkList.push_back(in_Work);
  ::ReleaseSemaphore(m_hSemaphore, 1, NULL);
}

// OFFSET: 0x00462A36
// FUNCTION: fn_03233
void NAsyncWorkRequestQueue::PushFront(const NAsyncWorkPtr& in_Work) {
  NSyncObject sync(m_CS);
  m_WorkList.push_front(in_Work);
  ::ReleaseSemaphore(m_hSemaphore, 1, NULL);
}
