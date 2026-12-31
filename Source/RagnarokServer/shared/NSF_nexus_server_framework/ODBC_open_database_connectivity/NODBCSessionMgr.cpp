#include "RagnarokServer/shared/NSF_nexus_server_framework/ODBC_open_database_connectivity/NODBCSessionMgr.h"

#include <stdio.h>
#include <string.h>
#include <algorithm>
#include <new>

#include "RagnarokServer/shared/N3MessageMgr.h"
#include "RagnarokServer/shared/N3SyncObject.h"
#include "RagnarokServer/shared/NSF_nexus_server_framework/ODBC_open_database_connectivity/NODBCSessionObject.h"
#include "RagnarokServer/shared/NSF_nexus_server_framework/ODBC_open_database_connectivity/NODBCSessionThread.h"


namespace std {
typedef pair<const string, NODBCSessionMgr::lcSession> _SessionPair;
typedef _List_simple_types<_SessionPair> _SessionListTypes;
typedef _List_val<_SessionListTypes> _SessionListVal;
typedef _List_alloc<_List_base_types<_SessionPair, allocator<_SessionPair>>> _SessionListAlloc;
typedef _List_buy<_SessionPair, allocator<_SessionPair>> _SessionListBuy;
typedef list<_SessionPair, allocator<_SessionPair>> _SessionList;

using _SessionHash = _Hash<stdext::_Hmap_traits<string, NODBCSessionMgr::lcSession, stdext::hash_compare<string, less<string>>, allocator<_SessionPair>, false>>;
typedef _Deque_alloc<_Deque_base_types<NODBCSessionObject*, allocator<NODBCSessionObject*>>> _SessionDequeAlloc;
typedef deque<NODBCSessionObject*, allocator<NODBCSessionObject*>> _SessionDeque;

// OFFSET: 0x00454345
// FUNCTION: fn_02708
template <>
_SessionListAlloc::~_List_alloc() {
  _Freeheadnode(_Myhead());
}

// OFFSET: 0x00454EF0
// FUNCTION: fn_02731
template <>
void _List_buy<_SessionPair, allocator<_SessionPair>>::_Freenode(_Nodeptr _Pnode) {
  _Alnode& _Al = this->_Getal();
  _Alnode_traits::destroy(_Al, _STD addressof(_Pnode->_Myval));
  _Node::_Freenode0(_Al, _Pnode);
}

// OFFSET: 0x00454F6E
// FUNCTION: fn_02734
template <>
void _SessionList::clear() noexcept {
  _Nodeptr _Pnode = this->_Myhead()->_Next;
  this->_Myhead()->_Next = this->_Myhead();
  this->_Myhead()->_Prev = this->_Myhead();
  this->_Mysize() = 0;
  for (_Nodeptr _Pnext; _Pnode != this->_Myhead(); _Pnode = _Pnext) {
    _Pnext = _Pnode->_Next;
    this->_Freenode(_Pnode);
  }
}

// OFFSET: 0x004543C6
// FUNCTION: fn_02710
template <>
_SessionList::~list() noexcept {
  clear();
}

// OFFSET: 0x00454FC6
// FUNCTION: fn_02735
template <>
void allocator<_List_node<_SessionPair, void*>>::deallocate(_List_node<_SessionPair, void*>* _Ptr, size_t _Count) {
  _Deallocate<8, 0>(_Ptr, _Count * sizeof(_List_node<_SessionPair, void*>));
}

// OFFSET: 0x00454E3C
// FUNCTION: fn_02728
template <>
typename _List_alloc<_List_base_types<_SessionPair, allocator<_SessionPair>>>::_Nodeptr _List_alloc<_List_base_types<_SessionPair, allocator<_SessionPair>>>::_Buynode0(_Nodeptr _Next, _Nodeptr _Prev) {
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



// OFFSET: 0x00453D2F
// FUNCTION: fn_02690
template <>
template <>
_SessionPair::pair(const string& _Val1, const NODBCSessionMgr::lcSession& _Val2) : first(_Val1), second(_Val2) {
}

// OFFSET: 0x00453D00
// FUNCTION: fn_02689
template <>
template <>
_SessionListBuy::_List_buy(const allocator<_SessionPair>& _Al) : _Mybase(_STD forward<const allocator<_SessionPair>&>(_Al)) {
}

// OFFSET: 0x0045401B
// FUNCTION: fn_02700
template <>
_SessionHash::_Hash(const key_compare& _Parg, const allocator_type& _Al) : _Traitsobj(_Parg), _List(_Al), _Vec(static_cast<_Aliter>(_Al)) {
  _Max_bucket_size() = _Bucket_size;
  _Init();
}

// OFFSET: 0x00453D6D
// FUNCTION: fn_02691
template <>
template <>
_SessionDequeAlloc::_Deque_alloc(allocator<NODBCSessionObject*>&& _Al) : _Mypair(_One_then_variadic_args_t(), _STD forward<allocator<NODBCSessionObject*>>(_Al)) {
  _Alloc_proxy();
}

// OFFSET: 0x00453E16
// FUNCTION: fn_02694
template <>
template <>
void _SessionDeque::_Construct(_SessionDeque::const_iterator _First, _SessionDeque::const_iterator _Last) {
  _TRY_BEGIN
  for (; _First != _Last; ++_First) {
    emplace_back(*_First);
  }
  _CATCH_ALL
  _Tidy();
  _RERAISE;
  _CATCH_END
}

// OFFSET: 0x00454079
// FUNCTION: fn_02701
template <>
_SessionDeque::deque(const _SessionDeque& _Right) : _Mybase(_Alty_traits::select_on_container_copy_construction(_Right._Getal())) {
  _Construct(_Right.begin(), _Right.end());
}

// OFFSET: 0x00454F11
// FUNCTION: fn_02732
template <>
void _SessionList::_Incsize(size_type _Count) {
  if (max_size() - this->_Mysize() - 1 < _Count)
    _Xlength_error("list<T> too long");
  this->_Mysize() += _Count;
}

// OFFSET: 0x00455015
// FUNCTION: fn_02737
template <>
_SessionList::iterator _SessionList::erase(const_iterator _Where) {
  _Nodeptr _Pnode = _Unlinknode(_Where++);
  this->_Freenode(_Pnode);
  return (_Make_iter(_Where));
}

// OFFSET: 0x00454ED9
// FUNCTION: fn_02730
template <>
void _SessionHash::_Destroy_if_node(_Unchecked_iterator _Plist) {
  _List.erase(_Make_iter(_Plist));
}

// OFFSET: 0x00454FDF
// FUNCTION: fn_02736
template <>
_SessionHash::iterator _SessionHash::erase(const_iterator _Plist) {
  size_type _Bucket = _Hashval(_Plist->first);
  _Erase_bucket(_Make_iter(_Plist), _Bucket);
  return (_List.erase(_Plist));
}

// OFFSET: 0x00453FD4
// FUNCTION: fn_02698
template <>
template <>
_SessionHash::iterator _SessionHash::erase(_SessionHash::iterator _Plist) {
  return erase(const_iterator{_Plist});
}

// OFFSET: 0x00454F3C
// FUNCTION: fn_02733
template <>
void _SessionHash::_Reinsert() {
  _Unchecked_iterator _Last = _Unchecked_end();
  if (_Unchecked_begin() != _Last)
    for (--_Last;;) {
      _Unchecked_iterator _First = _Unchecked_begin();
      bool _Done = _First == _Last;
      _Insert(*_First, _First);
      if (_Done)
        break;
    }
}

// OFFSET: 0x00454E95
// FUNCTION: fn_02729
template <>
void _SessionHash::_Check_size() {
  if (max_load_factor() < load_factor()) {
    size_type _Newsize = bucket_count();
    if (_Newsize < 512)
      _Newsize *= 8;
    else if (_Newsize < _Vec.max_size() / 2)
      _Newsize *= 2;
    _Init(_Newsize);
    _Reinsert();
  }
}
// OFFSET: 0x00453DC3
// FUNCTION: fn_02693
template <>
template <>
_SessionListBuy::_Nodeptr _SessionListBuy::_Buynode<pair<string, NODBCSessionMgr::lcSession>>(_Nodeptr _Next, _Nodeptr _Prev, pair<string, NODBCSessionMgr::lcSession>&& _Val) {
  _Nodeptr _Pnode = this->_Buynode0(_Next, _Prev);
  _Alnode& _Al = this->_Getal();
  _TRY_BEGIN
  _Alnode_traits::construct(_Al, _STD addressof(_Pnode->_Myval), _STD forward<pair<string, NODBCSessionMgr::lcSession>>(_Val));
  _CATCH_ALL
  _Al.deallocate(_Pnode, 1);
  _RERAISE;
  _CATCH_END
  return (_Pnode);
}
// OFFSET: 0x00453F6C
// FUNCTION: fn_02696
template <>
template <>
void _SessionList::_Insert<pair<string, NODBCSessionMgr::lcSession>>(_Unchecked_const_iterator _Where, pair<string, NODBCSessionMgr::lcSession>&& _Val) {
  const _Nodeptr _Rightnode = _Where._Ptr;
  const _Nodeptr _Leftnode = _Rightnode->_Prev;
  const _Nodeptr _Newnode = this->_Buynode(_Rightnode, _Leftnode, _STD forward<pair<string, NODBCSessionMgr::lcSession>>(_Val));
  _Incsize(1);
  _Rightnode->_Prev = _Newnode;
  _Leftnode->_Next = _Newnode;
}
template class _List_alloc<_List_base_types<_SessionPair, allocator<_SessionPair>>>;
}

namespace stdext {
typedef hash_map<std::string, NODBCSessionMgr::lcSession> _SessionMap;

// OFFSET: 0x004540E1
// FUNCTION: fn_02702
template <>
_SessionMap::hash_map() : _Mybase(key_compare(), allocator_type()) {
}
}

// GLOBAL: gl_00147
NODBCSessionMgr* NODBCSessionMgr::m_cpSelf = NULL;

// OFFSET: 0x0045410B
// FUNCTION: fn_02703
NODBCSessionMgr::NODBCSessionMgr() : m_cpThread(NULL) {
  m_bOK = false;
  ::InitializeCriticalSection(&m_CS);
  N3MessageMgr::GetObj()->Insert(GetMyID(), this);
  if (this->Init(10))
    m_bOK = true;
}

// OFFSET: 0x0045421E
// FUNCTION: fn_02705
NODBCSessionMgr::lcSession::lcSession(std::string in_Name, std::string in_ConnectStr, unsigned int in_SessionCnt)
    : m_Name(in_Name), m_ConnectStr(in_ConnectStr), m_SessionCnt(in_SessionCnt) {
}

// OFFSET: 0x00454197
// FUNCTION: fn_02704
NODBCSessionMgr::lcSession::lcSession(const lcSession& in_Session)
    : m_Name(in_Session.m_Name), m_ConnectStr(in_Session.m_ConnectStr), m_SessionCnt(in_Session.m_SessionCnt), m_SessionList(in_Session.m_SessionList),
      m_DisconnectList(in_Session.m_DisconnectList), m_ReadyQueue(in_Session.m_ReadyQueue) {
}

// OFFSET: 0x00454466
// FUNCTION: fn_02712
NODBCSessionMgr::~NODBCSessionMgr() {
  this->Destroy();
  N3MessageMgr::GetObj()->Remove(GetMyID(), this);
  ::DeleteCriticalSection(&m_CS);
}

// OFFSET: 0x00454508
// FUNCTION: fn_02713
NODBCSessionMgr::lcSession::~lcSession() {
}

// OFFSET: 0x004545D3
// FUNCTION: fn_02717
bool NODBCSessionMgr::Init(int in_ThreadCnt) {
  m_cpThread = new (std::nothrow) NODBCSessionThread();
  if (m_cpThread == NULL)
    return false;
  if (!m_cpThread->isOK()) {
    delete m_cpThread;
    m_cpThread = NULL;
    return false;
  }
  return true;
}

// OFFSET: 0x00454638
// FUNCTION: fn_02718
bool NODBCSessionMgr::CreateInstance() {
  if (m_cpSelf != NULL)
    return false;
  m_cpSelf = new (std::nothrow) NODBCSessionMgr();
  if (m_cpSelf == NULL)
    return false;
  if (!m_cpSelf->isOK()) {
    delete m_cpSelf;
    m_cpSelf = NULL;
    return false;
  }
  return true;
}

// OFFSET: 0x004546A5
// FUNCTION: fn_02719
void NODBCSessionMgr::Destroy() {
  if (m_cpThread != NULL)
    m_cpThread->End();

  for (SESSIONMAPITOR itor = m_SessionMap.begin(); itor != m_SessionMap.end(); ++itor) {
    lcSession& session = itor->second;
    for (std::vector<NODBCSessionObject*>::iterator object = session.m_SessionList.begin(); object != session.m_SessionList.end(); ++object)
      (*object)->Disconnect();
  }

  for (SESSIONMAPITOR itor = m_SessionMap.begin(); itor != m_SessionMap.end(); ++itor) {
    lcSession& session = itor->second;
    for (std::vector<NODBCSessionObject*>::iterator object = session.m_SessionList.begin(); object != session.m_SessionList.end(); ++object)
      delete *object;
  }

  if (m_cpThread != NULL) {
    delete m_cpThread;
    m_cpThread = NULL;
  }
}

// OFFSET: 0x00454720
// FUNCTION: fn_02720
void NODBCSessionMgr::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}

// OFFSET: 0x00454738
// FUNCTION: fn_02721
void NODBCSessionMgr::ProcessMessage() {
  std::tr1::tuple<bool, const unsigned int, const unsigned int, const unsigned int> message = m_MessageQueue.Get();
  if (std::tr1::get<0>(message) != true)
    return;
  if (std::tr1::get<1>(message) != MSG_CONNECT_COMPLETE)
    return;

  NODBCSessionObject* cpSessionObject = reinterpret_cast<NODBCSessionObject*>(std::tr1::get<2>(message));
  if (cpSessionObject == NULL)
    return;

  SESSIONMAPITOR itor = m_SessionMap.find(cpSessionObject->GetName());
  if (itor == m_SessionMap.end())
    return;

  lcSession& session = itor->second;
  std::vector<NODBCSessionObject*>::iterator object = std::find(session.m_DisconnectList.begin(), session.m_DisconnectList.end(), cpSessionObject);
  if (object == session.m_DisconnectList.end())
    return;

  if (cpSessionObject->isConnect()) {
    session.m_ReadyQueue.push_back(cpSessionObject);
    session.m_DisconnectList.erase(object);
  } else {
    N3MessageMgr::GetObj()->Post(m_cpThread->GetMyID(), NODBCSessionThread::MSG_REQUEST_CONNECT, reinterpret_cast<unsigned int>(cpSessionObject), 0);
  }
}

// OFFSET: 0x0045480B
// FUNCTION: fn_02722
NODBCSessionObject* NODBCSessionMgr::GetSession(std::string in_Name) {
  N3SyncObject sync(m_CS);

  SESSIONMAPITOR itor = m_SessionMap.find(in_Name);
  if (itor == m_SessionMap.end())
    return NULL;

  lcSession& session = itor->second;
  if (!session.m_ReadyQueue.empty()) {
    NODBCSessionObject* cpSessionObject = session.m_ReadyQueue.front();
    session.m_ReadyQueue.pop_front();
    return cpSessionObject;
  }

  this->ProcessMessage();

  if (session.m_DisconnectList.empty()) {
    NODBCSessionObject* cpSessionObject = new (std::nothrow) NODBCSessionObject(session.m_Name, session.m_ConnectStr);
    if (cpSessionObject == NULL)
      return NULL;
    if (!cpSessionObject->isOK()) {
      delete cpSessionObject;
      return NULL;
    }
    session.m_SessionList.push_back(cpSessionObject);
    session.m_DisconnectList.push_back(cpSessionObject);
    N3MessageMgr::GetObj()->Post(m_cpThread->GetMyID(), NODBCSessionThread::MSG_REQUEST_CONNECT, reinterpret_cast<unsigned int>(cpSessionObject), 0);
  }
  return NULL;
}

// OFFSET: 0x00454967
// FUNCTION: fn_02723
void NODBCSessionMgr::ReturnSession(NODBCSessionObject* in_cpSessionObject) {
  N3SyncObject sync(m_CS);
  if (in_cpSessionObject == NULL)
    return;

  SESSIONMAPITOR itor = m_SessionMap.find(in_cpSessionObject->GetName());
  if (itor == m_SessionMap.end())
    return;

  lcSession& session = itor->second;
  if (std::find(session.m_SessionList.begin(), session.m_SessionList.end(), in_cpSessionObject) == session.m_SessionList.end())
    return;

  if (in_cpSessionObject->isConnect()) {
    session.m_ReadyQueue.push_back(in_cpSessionObject);
  } else {
    session.m_DisconnectList.push_back(in_cpSessionObject);
    N3MessageMgr::GetObj()->Post(m_cpThread->GetMyID(), NODBCSessionThread::MSG_REQUEST_CONNECT, reinterpret_cast<unsigned int>(in_cpSessionObject), 0);
  }
}

// OFFSET: 0x00454A2A
// FUNCTION: fn_02724
void NODBCSessionMgr::Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam) {
  m_MessageQueue.Put(in_Msg, in_wParam, in_lParam);
}

// OFFSET: 0x00454A36
// FUNCTION: fn_02725
std::pair<bool, std::string> NODBCSessionMgr::InsertSession(std::string in_Name, std::string in_ConnectStr, unsigned int in_SessionCnt) {
  N3SyncObject sync(m_CS);

  std::pair<SESSIONMAPITOR, bool> ret = m_SessionMap.insert(std::make_pair(in_Name, lcSession(in_Name, in_ConnectStr, in_SessionCnt)));
  if (!ret.second)
    return std::make_pair(false, "m_SessionMap.insert()");

  lcSession& session = ret.first->second;
  for (unsigned int i = 1; i <= session.m_SessionCnt; ++i) {
    char text[1024];
    memset(text, 0, sizeof(text));
    _snprintf_s(text, sizeof(text), _TRUNCATE, "-%02d;", i);

    NODBCSessionObject* cpSessionObject = new (std::nothrow) NODBCSessionObject(session.m_Name, session.m_ConnectStr + std::string(text));
    if (cpSessionObject == NULL)
      return std::make_pair(false, "new( nothrow ) NODBCSessionObject()");
    if (!cpSessionObject->isOK()) {
      delete cpSessionObject;
      return std::make_pair(false, "cpSessionObject->isOK()");
    }
    session.m_SessionList.push_back(cpSessionObject);
  }

  for (std::vector<NODBCSessionObject*>::iterator itor = session.m_SessionList.begin(); itor != session.m_SessionList.end(); ++itor) {
    NODBCSessionObject* cpSessionObject = *itor;
    if (!cpSessionObject->Connect())
      return std::make_pair(false, fn_02418("cpSessionObject->Connect()\n%s", fn_02419(in_ConnectStr).c_str()));
    session.m_ReadyQueue.push_back(cpSessionObject);
  }

  return std::make_pair(true, "good");
}

// OFFSET: 0x00454DBF
// FUNCTION: fn_02726
bool NODBCSessionMgr::Begin() {
  N3SyncObject sync(m_CS);
  if (!m_cpThread->Begin())
    return false;
  return true;
}

// OFFSET: 0x00454E01
// FUNCTION: fn_02727
void NODBCSessionMgr::End() {
  N3SyncObject sync(m_CS);
  m_cpThread->End();
}
