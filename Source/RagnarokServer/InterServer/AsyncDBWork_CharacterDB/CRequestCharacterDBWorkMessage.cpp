#include "RagnarokServer/InterServer/AsyncDBWork_CharacterDB/CRequestCharacterDBWorkMessage.h"

#include "RagnarokServer/shared/N3SyncObject.h"

namespace std {
typedef _List_node<int, void*> ProcessingKeyNode;
typedef _List_unchecked_iterator<_List_val<_List_simple_types<int> > > ProcessingKeyIt;

// OFFSET: 0x00405A17
// FUNCTION: fn_00271
template <>
inline void allocator<ProcessingKeyNode>::deallocate(ProcessingKeyNode* const _Ptr, const size_t _Count) {
  _Deallocate<_New_alignof<ProcessingKeyNode> >(_Ptr, sizeof(ProcessingKeyNode) * _Count);
}

// OFFSET: 0x004058C6
// FUNCTION: fn_00266
template <>
inline _List_alloc<_List_base_types<int, allocator<int> > >::_Nodeptr _List_alloc<_List_base_types<int, allocator<int> > >::_Buynode0(_Nodeptr _Next,
                                                                                                                              _Nodeptr _Prev) {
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

// OFFSET: 0x0040529A
// FUNCTION: fn_00248
template <>
inline _List_buy<CCharacterDBWorkPtr, allocator<CCharacterDBWorkPtr> >::_Nodeptr _List_buy<CCharacterDBWorkPtr, allocator<CCharacterDBWorkPtr> >::_Buynode<const CCharacterDBWorkPtr&>(
    _Nodeptr _Next, _Nodeptr _Prev, const CCharacterDBWorkPtr& _Val) {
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

// OFFSET: 0x004052ED
// FUNCTION: fn_00249
template <>
template <>
inline _List_buy<int, allocator<int> >::_Nodeptr _List_buy<int, allocator<int> >::_Buynode<const int&>(
    _Nodeptr _Next, _Nodeptr _Prev, const int& _Val) {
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

// OFFSET: 0x0040591C
// FUNCTION: fn_00267
inline void _List_buy<CCharacterDBWorkPtr, allocator<CCharacterDBWorkPtr> >::_Freenode(_Nodeptr _Pnode) {
  _Alnode& _Al = this->_Getal();
  _Alnode_traits::destroy(_Al, _STD addressof(_Pnode->_Myval));
  _Node::_Freenode0(_Al, _Pnode);
}

// OFFSET: 0x0040593A
// FUNCTION: fn_00268
template <>
inline void list<int>::_Incsize(size_type _Count) {
  if (max_size() - this->_Mysize() - 1 < _Count)
    _Xlength_error("list<T> too long");
  this->_Mysize() += _Count;
}

// OFFSET: 0x0040535F
// FUNCTION: fn_00251
template <>
template <>
inline void list<CCharacterDBWorkPtr>::_Insert<const CCharacterDBWorkPtr&>(_Unchecked_const_iterator _Where, const CCharacterDBWorkPtr& _Val) {
  const _Nodeptr _Rightnode = _Where._Ptr;
  const _Nodeptr _Leftnode = _Rightnode->_Prev;
  const _Nodeptr _Newnode = this->_Buynode(_Rightnode, _Leftnode, _Val);
  _Incsize(1);
  _Rightnode->_Prev = _Newnode;
  _Leftnode->_Next = _Newnode;
}

// OFFSET: 0x00405393
// FUNCTION: fn_00252
template <>
template <>
inline void list<int>::_Insert<const int&>(_Unchecked_const_iterator _Where, const int& _Val) {
  const _Nodeptr _Rightnode = _Where._Ptr;
  const _Nodeptr _Leftnode = _Rightnode->_Prev;
  const _Nodeptr _Newnode = this->_Buynode(_Rightnode, _Leftnode, _Val);
  _Incsize(1);
  _Rightnode->_Prev = _Newnode;
  _Leftnode->_Next = _Newnode;
}

// OFFSET: 0x00405965
// FUNCTION: fn_00269
template <>
inline void list<int>::clear() noexcept {
  _Nodeptr _Pnode = this->_Myhead()->_Next;
  this->_Myhead()->_Next = this->_Myhead();
  this->_Myhead()->_Prev = this->_Myhead();
  this->_Mysize() = 0;
  for (_Nodeptr _Pnext; _Pnode != this->_Myhead(); _Pnode = _Pnext) {
    _Pnext = _Pnode->_Next;
    this->_Freenode(_Pnode);
  }
}

// OFFSET: 0x004059BF
// FUNCTION: fn_00270
template <>
inline void list<CCharacterDBWorkPtr>::clear() noexcept {
  _Nodeptr _Pnode = this->_Myhead()->_Next;
  this->_Myhead()->_Next = this->_Myhead();
  this->_Myhead()->_Prev = this->_Myhead();
  this->_Mysize() = 0;
  for (_Nodeptr _Pnext; _Pnode != this->_Myhead(); _Pnode = _Pnext) {
    _Pnext = _Pnode->_Next;
    this->_Freenode(_Pnode);
  }
}

// OFFSET: 0x00405A2D
// FUNCTION: fn_00272
template <>
inline list<int>::iterator list<int>::erase(const_iterator _Where) {
  _Nodeptr _Pnode = this->_Unlinknode(_Where++);
  this->_Freenode(_Pnode);
  return (this->_Make_iter(_Where));
}

// OFFSET: 0x00405339
// FUNCTION: fn_00250
template <>
inline ProcessingKeyIt _Find_unchecked1<ProcessingKeyIt, int>(ProcessingKeyIt _First, const ProcessingKeyIt _Last, const int& _Val, false_type) {
  for (; _First != _Last; ++_First)
    if (*_First == _Val)
      break;
  return (_First);
}

template <>
list<CCharacterDBWorkPtr>::iterator list<CCharacterDBWorkPtr>::erase(const_iterator _Where);

// OFFSET: 0x00405A66
// FUNCTION: fn_00273
template <>
list<CCharacterDBWorkPtr>::iterator list<CCharacterDBWorkPtr>::erase(const_iterator _Where) {
  _Nodeptr _Pnode = this->_Unlinknode(_Where++);
  this->_Freenode(_Pnode);
  return (this->_Make_iter(_Where));
}

// OFFSET: 0x0040545A
// FUNCTION: fn_00255
template <>
_List_alloc<_List_base_types<int, allocator<int> > >::~_List_alloc() noexcept {
  _Freeheadnode(_Get_data()._Myhead);
}

// FOLDED: fn_00253
inline _List_buy<CCharacterDBWorkPtr, allocator<CCharacterDBWorkPtr> >::_List_buy() : _Mybase() {
}

// OFFSET: 0x00405494
// FUNCTION: fn_00256
inline _List_buy<CCharacterDBWorkPtr, allocator<CCharacterDBWorkPtr> >::~_List_buy() noexcept {
}

// OFFSET: 0x004053C7
// FUNCTION: fn_00253
template <>
inline _List_buy<int, allocator<int> >::_List_buy() : _Mybase() {
}

// OFFSET: 0x004054D6
// FUNCTION: fn_00257
template <>
list<int>::~list() noexcept {
  _Tidy();
}

// OFFSET: 0x00405525
// FUNCTION: fn_00258
template <>
list<CCharacterDBWorkPtr>::~list() noexcept {
  _Tidy();
}
}

// OFFSET: 0x004053F4
// FUNCTION: fn_00254
CRequestCharacterDBWorkMessage::CRequestCharacterDBWorkMessage() : m_WaitCnt(0), m_hSemaphore(NULL), m_bOK(false) {
  m_WorkList.clear();
  if (this->Init() == true)
    m_bOK = true;
}

// OFFSET: 0x00405574
// FUNCTION: fn_00259
CRequestCharacterDBWorkMessage::~CRequestCharacterDBWorkMessage() {
  this->Release();
}

// OFFSET: 0x004055F7
// FUNCTION: fn_00261
void CRequestCharacterDBWorkMessage::Complete(int in_Key) {
  N3SyncObject sync(m_CS);

  std::list<int>::iterator itor = std::find(m_ProcessingKeyList.begin(), m_ProcessingKeyList.end(), in_Key);
  if (m_ProcessingKeyList.end() != itor)
    m_ProcessingKeyList.erase(itor);

  if (m_WaitCnt > 0) {
    --m_WaitCnt;
    ::ReleaseSemaphore(m_hSemaphore, 1, NULL);
  }
}

// OFFSET: 0x00405672
// FUNCTION: fn_00262
bool CRequestCharacterDBWorkMessage::Init() {
  ::InitializeCriticalSection(&m_CS);
  m_hSemaphore = ::CreateSemaphoreA(NULL, 0, 0x7FFFFFFF, "");
  return m_hSemaphore != NULL;
}

// OFFSET: 0x0040569D
// FUNCTION: fn_00263
void CRequestCharacterDBWorkMessage::Release() {
  ::LeaveCriticalSection(&m_CS);
  if (m_hSemaphore != NULL) {
    ::CloseHandle(m_hSemaphore);
    m_hSemaphore = NULL;
  }
}

// OFFSET: 0x004056BF
// FUNCTION: fn_00264
CCharacterDBWorkPtr CRequestCharacterDBWorkMessage::Pop() {
  // GLOBAL: gl_00213
  static CCharacterDBWorkPtr emptyWork;

  N3SyncObject sync(m_CS);

  if (m_WorkList.empty())
    return emptyWork;

  int cnt = 1;
  for (std::list<CCharacterDBWorkPtr>::iterator itor = m_WorkList.begin(); itor != m_WorkList.end() && cnt <= 40; ++itor, ++cnt) {
    CCharacterDBWorkPtr work(*itor);
    if (work.Get()->m_nUnknown001C == 0 || !this->isProcessing(work.Get()->m_nUnknown001C)) {
      this->InsertProcessingKey(work.Get()->m_nUnknown001C);
      m_WorkList.erase(itor);
      return work;
    }
  }

  ++m_WaitCnt;
  return emptyWork;
}

// OFFSET: 0x00405869
// FUNCTION: fn_00265
void CRequestCharacterDBWorkMessage::Push(CCharacterDBWorkPtr in_Work) {
  N3SyncObject sync(m_CS);
  m_WorkList.push_back(in_Work);
  ::ReleaseSemaphore(m_hSemaphore, 1, NULL);
}
