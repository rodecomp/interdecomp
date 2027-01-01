#include "RagnarokServer/InterServer/AsyncDBWork_CharacterDB/CCharacterDBManager.h"

#include <new>

#include "RagnarokServer/InterServer/CIsvrSchedulerIdentity.h"
#include "RagnarokServer/shared/N3MessageMgr.h"
#include "RagnarokServer/shared/NCriticalErrorLog.h"
#include "RagnarokServer/shared/NOutputTextMgr.h"

namespace std {
typedef shared_ptr<N3SchedulerTask<CCharacterDBManager> > SchedTaskPtr;
typedef _Tree_node<SchedTaskPtr, void*> SchedNode;
typedef _Tset_traits<SchedTaskPtr, N3Scheduler<CCharacterDBManager>::TaskPriority, allocator<SchedTaskPtr>, true> SchedTraits;
typedef _Tree_val<_Tree_simple_types<SchedTaskPtr> > SchedTreeVal;

// OFFSET: 0x00401ACD
// FUNCTION: fn_00056
template <>
inline int _Traits_compare<char_traits<char> >(const char* const _Left, const size_t _Left_size, const char* const _Right,
                                               const size_t _Right_size) noexcept {
  const int _Ans = char_traits<char>::compare(_Left, _Right, _Min_value(_Left_size, _Right_size));
  if (_Ans != 0) {
    return (_Ans);
  }
  if (_Left_size < _Right_size) {
    return (-1);
  }
  if (_Left_size > _Right_size) {
    return (1);
  }
  return (0);
}

// OFFSET: 0x00402057
// FUNCTION: fn_00075
template <>
_Tree_unchecked_const_iterator<SchedTreeVal>& _Tree_unchecked_const_iterator<SchedTreeVal>::operator++() {
  if (_Ptr->_Right->_Isnil) {
    SchedNode* _Pnode;
    while (!(_Pnode = _Ptr->_Parent)->_Isnil && _Ptr == _Pnode->_Right) {
      _Ptr = _Pnode;
    }
    _Ptr = _Pnode;
  } else {
    _Ptr = SchedTreeVal::_Min(_Ptr->_Right);
  }
  return (*this);
}

// OFFSET: 0x00402E08
// FUNCTION: fn_00126
template <>
void allocator<SchedNode>::deallocate(SchedNode* _Ptr, size_t _Count) {
  _Deallocate<8, 0>(_Ptr, _Count * sizeof(SchedNode));
}

// OFFSET: 0x00402791
// FUNCTION: fn_00104
template <>
SchedNode* _Tree_comp_alloc<SchedTraits>::_Buyheadnode() {
  _Alnode& _Al = _Getal();
  SchedNode* _Pnode = _Al.allocate(1);
  _TRY_BEGIN
  _Alnode_traits::construct(_Al, addressof(_Pnode->_Left), _Pnode);
  _Alnode_traits::construct(_Al, addressof(_Pnode->_Parent), _Pnode);
  _Alnode_traits::construct(_Al, addressof(_Pnode->_Right), _Pnode);
  _CATCH_ALL
  _Al.deallocate(_Pnode, 1);
  _RERAISE;
  _CATCH_END
  _Pnode->_Color = _Black;
  _Pnode->_Isnil = true;
  return _Pnode;
}

// OFFSET: 0x004027DE
// FUNCTION: fn_00105
template <>
SchedNode* _Tree_comp_alloc<SchedTraits>::_Buynode0() {
  _Alnode& _Al = _Getal();
  SchedNode* _Pnode = _Al.allocate(1);
  SchedTreeVal& _My_data = _Get_data();
  _TRY_BEGIN
  _Alnode_traits::construct(_Al, addressof(_Pnode->_Left), _My_data._Myhead);
  _Alnode_traits::construct(_Al, addressof(_Pnode->_Parent), _My_data._Myhead);
  _Alnode_traits::construct(_Al, addressof(_Pnode->_Right), _My_data._Myhead);
  _CATCH_ALL
  _Al.deallocate(_Pnode, 1);
  _RERAISE;
  _CATCH_END
  return _Pnode;
}

// OFFSET: 0x00401E3C
// FUNCTION: fn_00068
template <>
_Tree_comp_alloc<SchedTraits>::~_Tree_comp_alloc() noexcept {
  _Freeheadnode(_Get_data()._Myhead);
}

// OFFSET: 0x00402C0C
// FUNCTION: fn_00115
template <>
void _Tree_comp_alloc<SchedTraits>::_Freenode0(SchedNode* _Pnode) {
  SchedNode::_Freenode0(_Getal(), _Pnode);
}

// OFFSET: 0x0040175C
// FUNCTION: fn_00049
template <>
template <>
SchedNode* _Tree_comp_alloc<SchedTraits>::_Buynode(const SchedTaskPtr& _Val) {
  SchedNode* _Pnode = _Buynode0();
  _Pnode->_Color = _Red;
  _Pnode->_Isnil = false;
  _TRY_BEGIN
  _Alnode_traits::construct(_Getal(), addressof(_Pnode->_Myval), _Val);
  _CATCH_ALL
  _Freenode0(_Pnode);
  _RERAISE;
  _CATCH_END
  return (_Pnode);
}

// OFFSET: 0x004017D0
// FUNCTION: fn_00051
template <>
CCharacterDBThread** _Copy_memmove<CCharacterDBThread**, CCharacterDBThread**>(CCharacterDBThread** _First, CCharacterDBThread** _Last,
                                                                               CCharacterDBThread** _Dest) {
  const char* const _First_ch = const_cast<const char*>(reinterpret_cast<const volatile char*>(_First));
  const char* const _Last_ch = const_cast<const char*>(reinterpret_cast<const volatile char*>(_Last));
  char* const _Dest_ch = const_cast<char*>(reinterpret_cast<volatile char*>(_Dest));
  const auto _Count = static_cast<size_t>(_Last_ch - _First_ch);
  _CSTD memmove(_Dest_ch, _First_ch, _Count);
  return (reinterpret_cast<CCharacterDBThread**>(_Dest_ch + _Count));
}

// OFFSET: 0x00402948
// FUNCTION: fn_00112
template <>
void _Tree<SchedTraits>::_Erase(SchedNode* _Rootnode) {
  for (SchedNode* _Pnode = _Rootnode; !_Pnode->_Isnil; _Rootnode = _Pnode) {
    _Erase(_Pnode->_Right);
    _Pnode = _Pnode->_Left;
    _Alnode& _Al = this->_Getal();
    _Alnode_traits::destroy(_Al, addressof(_Rootnode->_Myval));
    SchedNode::_Freenode0(_Al, _Rootnode);
  }
}

// OFFSET: 0x0040298A
// FUNCTION: fn_00113
template <>
SchedNode* SchedTreeVal::_Extract(_Tree_const_iterator<SchedTreeVal> _Where) {
    _Nodeptr _Erasednode = _Where._Ptr;
    ++_Where;

    _Nodeptr _Fixnode;
    _Nodeptr _Fixnodeparent;
    _Nodeptr _Pnode = _Erasednode;

    if (_Pnode->_Left->_Isnil)
      {
      _Fixnode = _Pnode->_Right;
      }
    else if (_Pnode->_Right->_Isnil)
      {
      _Fixnode = _Pnode->_Left;
      }
    else
      {
      _Pnode = _Where._Ptr;
      _Fixnode = _Pnode->_Right;
      }

    if (_Pnode == _Erasednode)
      {
      _Fixnodeparent = _Erasednode->_Parent;
      if (!_Fixnode->_Isnil)
        _Fixnode->_Parent = _Fixnodeparent;

      if (_Root() == _Erasednode)
        {
        _Root() = _Fixnode;
        }
      else if (_Fixnodeparent->_Left == _Erasednode)
        {
        _Fixnodeparent->_Left = _Fixnode;
        }
      else
        {
        _Fixnodeparent->_Right = _Fixnode;
        }

      if (_Lmost() == _Erasednode)
        {
        _Lmost() = _Fixnode->_Isnil
          ? _Fixnodeparent
          : _Min(_Fixnode);
        }

      if (_Rmost() == _Erasednode)
        {
        _Rmost() = _Fixnode->_Isnil
          ? _Fixnodeparent
          : _Max(_Fixnode);
        }
      }
    else
      {
      _Erasednode->_Left->_Parent = _Pnode;
      _Pnode->_Left = _Erasednode->_Left;

      if (_Pnode == _Erasednode->_Right)
        {
        _Fixnodeparent = _Pnode;
        }
      else
        {
        _Fixnodeparent = _Pnode->_Parent;
        if (!_Fixnode->_Isnil)
          {
          _Fixnode->_Parent = _Fixnodeparent;
          }

        _Fixnodeparent->_Left = _Fixnode;
        _Pnode->_Right = _Erasednode->_Right;
        _Erasednode->_Right->_Parent = _Pnode;
        }

      if (_Root() == _Erasednode)
        {
        _Root() = _Pnode;
        }
      else if (_Erasednode->_Parent->_Left == _Erasednode)
        {
        _Erasednode->_Parent->_Left = _Pnode;
        }
      else
        {
        _Erasednode->_Parent->_Right = _Pnode;
        }

      _Pnode->_Parent = _Erasednode->_Parent;
      _STD swap(_Pnode->_Color, _Erasednode->_Color);
      }

    if (_Erasednode->_Color == this->_Black)
      {
      for (; _Fixnode != _Root()
        && _Fixnode->_Color == this->_Black;
        _Fixnodeparent = _Fixnode->_Parent)
        if (_Fixnode == _Fixnodeparent->_Left)
          {
          _Pnode = _Fixnodeparent->_Right;
          if (_Pnode->_Color == this->_Red)
            {
            _Pnode->_Color = this->_Black;
            _Fixnodeparent->_Color = this->_Red;
            _Lrotate(_Fixnodeparent);
            _Pnode = _Fixnodeparent->_Right;
            }

          if (_Pnode->_Isnil)
            _Fixnode = _Fixnodeparent;
          else if (_Pnode->_Left->_Color == this->_Black
            && _Pnode->_Right->_Color == this->_Black)
            {
            _Pnode->_Color = this->_Red;
            _Fixnode = _Fixnodeparent;
            }
          else
            {
            if (_Pnode->_Right->_Color == this->_Black)
              {
              _Pnode->_Left->_Color = this->_Black;
              _Pnode->_Color = this->_Red;
              _Rrotate(_Pnode);
              _Pnode = _Fixnodeparent->_Right;
              }

            _Pnode->_Color = _Fixnodeparent->_Color;
            _Fixnodeparent->_Color = this->_Black;
            _Pnode->_Right->_Color = this->_Black;
            _Lrotate(_Fixnodeparent);
            break;
            }
          }
        else
          {
          _Pnode = _Fixnodeparent->_Left;
          if (_Pnode->_Color == this->_Red)
            {
            _Pnode->_Color = this->_Black;
            _Fixnodeparent->_Color = this->_Red;
            _Rrotate(_Fixnodeparent);
            _Pnode = _Fixnodeparent->_Left;
            }

          if (_Pnode->_Isnil)
            _Fixnode = _Fixnodeparent;
          else if (_Pnode->_Right->_Color == this->_Black
            && _Pnode->_Left->_Color == this->_Black)
            {
            _Pnode->_Color = this->_Red;
            _Fixnode = _Fixnodeparent;
            }
          else
            {
            if (_Pnode->_Left->_Color == this->_Black)
              {
              _Pnode->_Right->_Color = this->_Black;
              _Pnode->_Color = this->_Red;
              _Lrotate(_Pnode);
              _Pnode = _Fixnodeparent->_Left;
              }

            _Pnode->_Color = _Fixnodeparent->_Color;
            _Fixnodeparent->_Color = this->_Black;
            _Pnode->_Left->_Color = this->_Black;
            _Rrotate(_Fixnodeparent);
            break;
            }
          }

      _Fixnode->_Color = this->_Black;
      }

    if (0 < _Mysize)
      --_Mysize;

    return (_Erasednode);
}

// OFFSET: 0x00402D6F
// FUNCTION: fn_00123
template <>
void _Tree<SchedTraits>::clear() noexcept {
  SchedTreeVal& _My_data = this->_Get_data();
  SchedNode* _Head = _My_data._Myhead;
  _Erase(_My_data._Root());
  _My_data._Root() = _Head;
  _My_data._Lmost() = _Head;
  _My_data._Rmost() = _Head;
  _My_data._Mysize = 0;
}

// OFFSET: 0x00402E6B
// FUNCTION: fn_00128
template <>
_Tree<SchedTraits>::iterator _Tree<SchedTraits>::erase(const_iterator _Where) {
  auto& _My_data = this->_Get_data();
  const_iterator _Successor = _Where;
  ++_Successor;
  SchedNode* _Erasednode = _My_data._Extract(_Where);
  _Alnode& _Al = this->_Getal();
  _Alnode_traits::destroy(_Al, addressof(_Erasednode->_Myval));
  SchedNode::_Freenode0(_Al, _Erasednode);
  return iterator(_Successor._Ptr, addressof(_My_data));
}

// OFFSET: 0x00402E1E
// FUNCTION: fn_00127
template <>
_Tree<SchedTraits>::iterator _Tree<SchedTraits>::erase(const_iterator _First, const_iterator _Last) {
  if (_First == begin() && _Last == end()) {
    clear();
    return begin();
  }
  while (_First != _Last) {
    erase(_First++);
  }
  return iterator(_First._Ptr, addressof(this->_Get_data()));
}

// OFFSET: 0x00401DE3
// FUNCTION: fn_00067
template <>
_Tree<SchedTraits>::~_Tree() noexcept {
  _Tidy();
}

// OFFSET: 0x00401BEE
// FUNCTION: fn_00061
template <>
multiset<SchedTaskPtr, N3Scheduler<CCharacterDBManager>::TaskPriority>::multiset() : _Mybase(key_compare()) {
}

// OFFSET: 0x00402D4E
// FUNCTION: fn_00122
template <>
allocator<CCharacterDBThread*>::pointer allocator<CCharacterDBThread*>::allocate(const size_type _Count) {
  return (static_cast<pointer>(_Allocate<_New_alignof<value_type>>(_Get_size_of_n<sizeof(value_type)>(_Count))));
}

// OFFSET: 0x00402DF0
// FUNCTION: fn_00125
template <>
void allocator<CCharacterDBThread*>::deallocate(CCharacterDBThread** _Ptr, size_t _Count) {
  _Deallocate<8, 0>(_Ptr, _Count * sizeof(CCharacterDBThread*));
}

// OFFSET: 0x00402CC5
// FUNCTION: fn_00119
template <>
void vector<CCharacterDBThread*>::_Tidy() {
  this->_Orphan_all();
  if (this->_Myfirst() != pointer()) {
    _Destroy(this->_Myfirst(), this->_Mylast());
    this->_Getal().deallocate(this->_Myfirst(), capacity());
    this->_Myfirst() = pointer();
    this->_Mylast() = pointer();
    this->_Myend() = pointer();
  }
}

// OFFSET: 0x00401EFD
// FUNCTION: fn_00071
template <>
vector<CCharacterDBThread*>::~vector() noexcept {
  _Tidy();
}

// OFFSET: 0x00402831
// FUNCTION: fn_00106
template <>
vector<CCharacterDBThread*>::size_type vector<CCharacterDBThread*>::_Calculate_growth(const size_type _Newsize) const {
  const size_type _Oldcapacity = capacity();
  if (_Oldcapacity > max_size() - _Oldcapacity / 2) {
    return (_Newsize);
  }
  const size_type _Geometric = _Oldcapacity + _Oldcapacity / 2;
  if (_Geometric < _Newsize) {
    return (_Newsize);
  }
  return (_Geometric);
}

// OFFSET: 0x0040285A
// FUNCTION: fn_00107
template <>
void vector<CCharacterDBThread*>::_Change_array(const pointer _Newvec, const size_type _Newsize, const size_type _Newcapacity) {
  this->_Orphan_all();
  if (this->_Myfirst() != pointer()) {
    _Destroy(this->_Myfirst(), this->_Mylast());
    this->_Getal().deallocate(this->_Myfirst(), capacity());
  }
  this->_Myfirst() = _Newvec;
  this->_Mylast() = _Newvec + _Newsize;
  this->_Myend() = _Newvec + _Newcapacity;
}
}

namespace stdext {
// OFFSET: 0x00401B4F
// FUNCTION: fn_00058
template <>
inline size_t hash_value(const std::string& _Str) {
  return (std::_Hash_array_representation(_Str.c_str(), _Str.size()));
}
}

// GLOBAL: gl_00229
CCharacterDBManager* CCharacterDBManager::m_cpSelf = NULL;

namespace {
class lcCharacterinfoDBConnect : public N3SchedulerTask<CCharacterDBManager> {
public:
  /* 000C */ const unsigned int m_id;

  // OFFSET: 0x00401CF8
  // FUNCTION: fn_00063
  lcCharacterinfoDBConnect(unsigned int id, unsigned long delay)
      : N3SchedulerTask<CCharacterDBManager>(CIsvrSchedulerIdentity::GetObj()->Get(), timeGetTime() + delay), m_id(id) {
  }

  // OFFSET: 0x004020CB
  // FUNCTION: fn_00078
  virtual bool operator()(CCharacterDBManager* owner) {
    N3MessageMgr::GetObj()->Post(m_id, N3MSGID(N3Object::CharacterWorkThread, 1), 0, 0);
    return true;
  }
};

static_assert(sizeof(lcCharacterinfoDBConnect) == 0x10, "");
}

namespace std {
// OFFSET: 0x00402939
// FUNCTION: fn_00111
template <>
void _Ref_count<lcCharacterinfoDBConnect>::_Destroy() noexcept {
  delete _Ptr;
}

// OFFSET: 0x0040292D
// FUNCTION: fn_00110
template <>
void _Ref_count<lcCharacterinfoDBConnect>::_Delete_this() noexcept {
  delete this;
}
}

// OFFSET: 0x00401C19
// FUNCTION: fn_00062
CCharacterDBManager::CCharacterDBManager(const int in_ThreadCnt, const std::string& in_ConnectStr)
    : m_bOK(false), m_ThreadCnt(in_ThreadCnt), m_ConnectStr(in_ConnectStr) {
  if (m_Request.isOK()) {
    N3MessageMgr::GetObj()->Insert(this->GetMyID(), this);
    if (this->Init())
      m_bOK = true;
  }
}

// OFFSET: 0x00401F31
// FUNCTION: fn_00072
CCharacterDBManager::~CCharacterDBManager() {
  this->Release();
  N3MessageMgr::GetObj()->Remove(this->GetMyID(), this);
}

// OFFSET: 0x00402214
// FUNCTION: fn_00087
void CCharacterDBManager::ProcessResponse() {
  std::pair<bool, CCharacterDBWorkPtr> response = m_Response.Pop();
  if (response.first == true)
    response.second.Get()->OnComplete();
}

// OFFSET: 0x004022C4
// FUNCTION: fn_00089
void CCharacterDBManager::Connect() {
  for (std::vector<CCharacterDBThread*>::iterator itor = m_Threads.begin(); itor != m_Threads.end(); ++itor) {
    CCharacterDBThread* thread = *itor;
    m_scheduler.Insert(N3Scheduler<CCharacterDBManager>::TaskPtr(new (std::nothrow) lcCharacterinfoDBConnect(thread->GetMyID(), 1000)));
  }
}

// OFFSET: 0x00402354
// FUNCTION: fn_00090
bool CCharacterDBManager::Init() {
  for (int i = 0; i < m_ThreadCnt; ++i) {
    CCharacterDBThread* thread = new (std::nothrow) CCharacterDBThread(m_ConnectStr, &m_Request, &m_Response);
    if (thread == NULL)
      return false;

    if (!thread->N3Thread::isOK()) {
      delete thread;
      return false;
    }

    m_Threads.push_back(thread);
  }
  return true;
}

// OFFSET: 0x004023F7
// FUNCTION: fn_00091
bool CCharacterDBManager::CreateInstance(const std::string& in_ConnectStr) {
  m_cpSelf = new (std::nothrow) CCharacterDBManager(2, in_ConnectStr);
  if (m_cpSelf == NULL)
    return false;

  if (!m_cpSelf->isOK())
    return false;

  return true;
}

// OFFSET: 0x0040244A
// FUNCTION: fn_00092
void CCharacterDBManager::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}

// OFFSET: 0x00402463
// FUNCTION: fn_00093
void CCharacterDBManager::Release() {
  for (std::vector<CCharacterDBThread*>::iterator itor = m_Threads.begin(); itor != m_Threads.end(); ++itor) {
    delete *itor;
  }
}

// OFFSET: 0x004024AC
// FUNCTION: fn_00095
void CCharacterDBManager::ProcessMessage() {
  if (::WaitForSingleObject(m_MessageQueue.GetSemaphoreHandle(), 0) != WAIT_OBJECT_0)
    return;

  std::tr1::tuple<bool, const unsigned int, const unsigned int, const unsigned int> message = m_MessageQueue.Get();
  if (std::tr1::get<0>(message) == true) {
    switch (std::tr1::get<1>(message)) {
    case MSG_CONNECT_FAIL:
      this->OnConnectFail(std::tr1::get<2>(message));
      break;
    case MSG_DISCONNECT:
      this->OnDisconnect(std::tr1::get<2>(message));
      break;
    case MSG_CONNECT_SUCCESS:
      this->OnConnectSuccess(std::tr1::get<2>(message));
      break;
    }
  }
}

// OFFSET: 0x0040250F
// FUNCTION: fn_00096
void CCharacterDBManager::OnConnectFail(unsigned int id) {
  NOutputTextMgr::GetObj()->InsertFmt("[CharacterDB (%d) ] connect faid", id);
  NCriticalErrorLog::GetObj()->WriteFmt(
      "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\asyncdbwork(characterdb)\\ccharacterdbmanager.cpp", 175,
      "[CharacterDB (%d) ] connect fail", id);

  m_scheduler.Insert(N3Scheduler<CCharacterDBManager>::TaskPtr(new (std::nothrow) lcCharacterinfoDBConnect(id, 1000)));
}

// OFFSET: 0x004025BD
// FUNCTION: fn_00097
void CCharacterDBManager::OnConnectSuccess(unsigned int id) {
  NCriticalErrorLog::GetObj()->WriteFmt(
      "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\asyncdbwork(characterdb)\\ccharacterdbmanager.cpp", 167,
      "CCharacter(0x%X) database connect success", id);
  NOutputTextMgr::GetObj()->InsertFmt("CCharacter(0x%X) database connect success", id);
}

// OFFSET: 0x004025F6
// FUNCTION: fn_00098
void CCharacterDBManager::OnDisconnect(unsigned int id) {
  NOutputTextMgr::GetObj()->InsertFmt("[CharacterDB (%d) ] disconnect", id);
  NCriticalErrorLog::GetObj()->WriteFmt(
      "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\asyncdbwork(characterdb)\\ccharacterdbmanager.cpp", 185,
      "[CharacterDB (%d) ] disconnect", id);

  m_scheduler.Insert(N3Scheduler<CCharacterDBManager>::TaskPtr(new (std::nothrow) lcCharacterinfoDBConnect(id, 1000)));
}

// OFFSET: 0x0040271C
// FUNCTION: fn_00100
void CCharacterDBManager::Process() {
  this->ProcessMessage();
  m_scheduler.Process(this);
  this->ProcessResponse();
}

// OFFSET: 0x00402735
// FUNCTION: fn_00101
void CCharacterDBManager::Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam) {
  m_MessageQueue.Put(in_Msg, in_wParam, in_lParam);
}

// OFFSET: 0x00402741
// FUNCTION: fn_00102
bool CCharacterDBManager::Begin() {
  for (std::vector<CCharacterDBThread*>::iterator itor = m_Threads.begin(); itor != m_Threads.end(); ++itor) {
    if (!(*itor)->Begin())
      return false;
  }
  return true;
}

// OFFSET: 0x0040276C
// FUNCTION: fn_00103
void CCharacterDBManager::End() {
  for (std::vector<CCharacterDBThread*>::iterator itor = m_Threads.begin(); itor != m_Threads.end(); ++itor) {
    if (*itor != NULL)
      (*itor)->End();
  }
}

// FOLDED: fn_00121
CCharacterDBWorkPtr CCharacterDBManager::AllocWork(const std::string& in_Name) {
  return CCharacterDBWorkPtr(m_RecycleMgr.Alloc(in_Name), &m_RecycleMgr);
}

// FOLDED: fn_00818
void CCharacterDBManager::RequestWork(CCharacterDBWorkPtr in_Work) {
  m_Request.Push(in_Work);
}
