#include "RagnarokServer/shared/ThreadSafeBuffer.h"
#include <winsock2.h>
#include <windows.h>
#include <stdarg.h>
#include <stdio.h>

#include <map>
#include <regex>

#include "RagnarokServer/shared/NIPAddr.h"
#include "RagnarokServer/shared/NSyncObject.h"

namespace {

struct lCBuffer {
  /* 0000 */ char m_Text[2048];
};

static_assert(sizeof(lCBuffer) == 0x800, "");

}

namespace std {
typedef _Tree_node<pair<const int, lCBuffer>, void*> RxBufNode;
typedef _Tmap_traits<int, lCBuffer, less<int>, allocator<pair<const int, lCBuffer> >, 0> RxBufTraits;
typedef pair<const int, lCBuffer> RxBufPair;
typedef _Tree_val<_Tree_simple_types<RxBufPair> > RxBufTreeVal;

template <>
template <>
RxBufNode* _Tree_comp_alloc<RxBufTraits>::_Buynode(piecewise_construct_t&&, tuple<const int&>&&, tuple<>&&);
template <>
template <>
_Tree_iterator<RxBufTreeVal> _Tree<RxBufTraits>::_Insert_at(bool _Addleft, RxBufNode* _Wherenode, RxBufPair& _Val,
                                                            RxBufNode* _Newnode);
template <>
template <>
_Tree_iterator<RxBufTreeVal> _Tree<RxBufTraits>::_Insert_hint(_Tree_const_iterator<RxBufTreeVal> _Where, RxBufPair& _Val,
                                                              RxBufNode* _Newnode);
template <>
template <>
pair<_Tree_iterator<RxBufTreeVal>, bool> _Tree<RxBufTraits>::_Insert_nohint(bool _Leftish, RxBufPair& _Val,
                                                                            RxBufNode* _Newnode);

template <>
void _Tree<RxBufTraits>::_Erase(RxBufNode* _Rootnode);
template <>
_Tree<RxBufTraits>::~_Tree() noexcept;
template <>
_Tree<RxBufTraits>::iterator _Tree<RxBufTraits>::lower_bound(const int& _Keyval);
template <>
lCBuffer& map<int, lCBuffer>::operator[](const int& _Keyval);

// OFFSET: 0x00441760
// FUNCTION: fn_02365
template <>
_Tree<RxBufTraits>::~_Tree() noexcept {
  _Tidy();
}

// OFFSET: 0x004453C8
// FUNCTION: fn_02523
template <>
_Tree<RxBufTraits>::iterator _Tree<RxBufTraits>::lower_bound(const int& _Keyval) {
  return (iterator(_Lbound(_Keyval), _STD addressof(this->_Get_data())));
}

// OFFSET: 0x00441ECB
// FUNCTION: fn_02391
template <>
lCBuffer& map<int, lCBuffer>::operator[](const int& _Keyval) {
  return (try_emplace(_Keyval).first->second);
}

template <>
void allocator<RxBufNode>::deallocate(RxBufNode* _Ptr, size_t _Count);

// OFFSET: 0x00445097
// FUNCTION: fn_02507
template <>
void allocator<RxBufNode>::deallocate(RxBufNode* _Ptr, size_t _Count) {
  _Deallocate<8, 0>(_Ptr, _Count * sizeof(RxBufNode));
}

// OFFSET: 0x004441BA
// FUNCTION: fn_02474
template <>
void _Tree<RxBufTraits>::_Erase(RxBufNode* _Rootnode) {
  for (RxBufNode* _Pnode = _Rootnode; !_Pnode->_Isnil; _Rootnode = _Pnode) {
    _Erase(_Pnode->_Right);
    _Pnode = _Pnode->_Left;
    _Alnode& _Al = this->_Getal();
    _Alnode_traits::destroy(_Al, addressof(_Rootnode->_Myval));
    RxBufNode::_Freenode0(_Al, _Rootnode);
  }
}

// OFFSET: 0x00443939
// FUNCTION: fn_02456
template <>
void _Tree_comp_alloc<RxBufTraits>::_Freenode0(RxBufNode* _Pnode) {
  RxBufNode::_Freenode0(_Getal(), _Pnode);
}

// OFFSET: 0x0044325C
// FUNCTION: fn_02440
template <>
RxBufNode* _Tree_comp_alloc<RxBufTraits>::_Buyheadnode() {
  _Alnode& _Al = _Getal();
  RxBufNode* _Pnode = _Al.allocate(1);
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

// OFFSET: 0x004432AC
// FUNCTION: fn_02441
template <>
RxBufNode* _Tree_comp_alloc<RxBufTraits>::_Buynode0() {
  _Alnode& _Al = _Getal();
  RxBufNode* _Pnode = _Al.allocate(1);
  auto& _My_data = _Get_data();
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

// OFFSET: 0x0043F328
// FUNCTION: fn_02270
template <>
template <>
RxBufNode* _Tree_comp_alloc<RxBufTraits>::_Buynode(piecewise_construct_t&& _Piecewise, tuple<const int&>&& _KeyTuple,
                                                   tuple<>&& _ValueTuple) {
  RxBufNode* _Pnode = _Buynode0();
  _Pnode->_Color = _Red;
  _Pnode->_Isnil = false;
  _TRY_BEGIN
  _Alnode_traits::construct(_Getal(), addressof(_Pnode->_Myval), _STD forward<piecewise_construct_t>(_Piecewise),
                            _STD forward<tuple<const int&> >(_KeyTuple), _STD forward<tuple<> >(_ValueTuple));
  _CATCH_ALL
  _Freenode0(_Pnode);
  _RERAISE;
  _CATCH_END
  return (_Pnode);
}

// OFFSET: 0x0043F9EF
// FUNCTION: fn_02290
template <>
template <>
_Tree_iterator<RxBufTreeVal> _Tree<RxBufTraits>::_Insert_at(bool _Addleft, RxBufNode* _Wherenode, RxBufPair& _Val,
                                                            RxBufNode* _Newnode) {
  RxBufTreeVal& _My_data = this->_Get_data();
  if (max_size() - 1 <= _My_data._Mysize) {
    _Destroy_if_node(_Newnode);
    _Xlength_error("map/set<T> too long");
  }
  RxBufNode* _Newnode2 = _Buy_if_not_node(_Newnode, _STD forward<RxBufPair&>(_Val));
  ++_My_data._Mysize;
  _Newnode2->_Parent = _Wherenode;
  if (_Wherenode == _My_data._Myhead) {
    _My_data._Root() = _Newnode2;
    _My_data._Lmost() = _Newnode2;
    _My_data._Rmost() = _Newnode2;
  } else if (_Addleft) {
    _Wherenode->_Left = _Newnode2;
    if (_Wherenode == _My_data._Lmost()) {
      _My_data._Lmost() = _Newnode2;
    }
  } else {
    _Wherenode->_Right = _Newnode2;
    if (_Wherenode == _My_data._Rmost()) {
      _My_data._Rmost() = _Newnode2;
    }
  }
  for (RxBufNode* _Pnode = _Newnode2; _Pnode->_Parent->_Color == this->_Red;) {
    if (_Pnode->_Parent == _Pnode->_Parent->_Parent->_Left) {
      _Wherenode = _Pnode->_Parent->_Parent->_Right;
      if (_Wherenode->_Color == this->_Red) {
        _Pnode->_Parent->_Color = this->_Black;
        _Wherenode->_Color = this->_Black;
        _Pnode->_Parent->_Parent->_Color = this->_Red;
        _Pnode = _Pnode->_Parent->_Parent;
      } else {
        if (_Pnode == _Pnode->_Parent->_Right) {
          _Pnode = _Pnode->_Parent;
          _My_data._Lrotate(_Pnode);
        }
        _Pnode->_Parent->_Color = this->_Black;
        _Pnode->_Parent->_Parent->_Color = this->_Red;
        _My_data._Rrotate(_Pnode->_Parent->_Parent);
      }
    } else {
      _Wherenode = _Pnode->_Parent->_Parent->_Left;
      if (_Wherenode->_Color == this->_Red) {
        _Pnode->_Parent->_Color = this->_Black;
        _Wherenode->_Color = this->_Black;
        _Pnode->_Parent->_Parent->_Color = this->_Red;
        _Pnode = _Pnode->_Parent->_Parent;
      } else {
        if (_Pnode == _Pnode->_Parent->_Left) {
          _Pnode = _Pnode->_Parent;
          _My_data._Rrotate(_Pnode);
        }
        _Pnode->_Parent->_Color = this->_Black;
        _Pnode->_Parent->_Parent->_Color = this->_Red;
        _My_data._Lrotate(_Pnode->_Parent->_Parent);
      }
    }
  }
  _My_data._Root()->_Color = this->_Black;
  return (_Tree_iterator<RxBufTreeVal>(_Newnode2, _STD addressof(_My_data)));
}

// OFFSET: 0x0043FB0F
// FUNCTION: fn_02291
template <>
template <>
_Tree_iterator<RxBufTreeVal> _Tree<RxBufTraits>::_Insert_hint(_Tree_const_iterator<RxBufTreeVal> _Where, RxBufPair& _Val,
                                                              RxBufNode* _Newnode) {
  _Tree_const_iterator<RxBufTreeVal> _Next;
  bool _Leftish = false;
  RxBufTreeVal& _My_data = this->_Get_data();
  _TRY_BEGIN
  if (size() == 0) {
    return (_Insert_at(true, _My_data._Myhead, _STD forward<RxBufPair&>(_Val), _Newnode));
  } else {
    if (_Where == begin()) {
      if (_DEBUG_LT_PRED(this->_Getcomp(), this->_Kfn(_Val), this->_Key(_Where._Ptr))) {
        return (_Insert_at(true, _Where._Ptr, _STD forward<RxBufPair&>(_Val), _Newnode));
      }
    } else if (_Where == end()) {
      if (_DEBUG_LT_PRED(this->_Getcomp(), this->_Key(_My_data._Rmost()), this->_Kfn(_Val))) {
        return (_Insert_at(false, _My_data._Rmost(), _STD forward<RxBufPair&>(_Val), _Newnode));
      }
    } else if (_DEBUG_LT_PRED(this->_Getcomp(), this->_Kfn(_Val), this->_Key(_Where._Ptr)) &&
               _DEBUG_LT_PRED(this->_Getcomp(), this->_Key((--(_Next = _Where))._Ptr), this->_Kfn(_Val))) {
      if (_Next._Ptr->_Right->_Isnil) {
        return (_Insert_at(false, _Next._Ptr, _STD forward<RxBufPair&>(_Val), _Newnode));
      } else {
        return (_Insert_at(true, _Where._Ptr, _STD forward<RxBufPair&>(_Val), _Newnode));
      }
    } else if (_DEBUG_LT_PRED(this->_Getcomp(), this->_Key(_Where._Ptr), this->_Kfn(_Val)) &&
               (++(_Next = _Where) == end() ||
                _DEBUG_LT_PRED(this->_Getcomp(), this->_Kfn(_Val), this->_Key(_Next._Ptr)))) {
      if (_Where._Ptr->_Right->_Isnil) {
        return (_Insert_at(false, _Where._Ptr, _STD forward<RxBufPair&>(_Val), _Newnode));
      } else {
        return (_Insert_at(true, _Next._Ptr, _STD forward<RxBufPair&>(_Val), _Newnode));
      }
    }
  }
  _CATCH_ALL
  _Destroy_if_node(_Newnode);
  _RERAISE;
  _CATCH_END
  return (_Insert_nohint(_Leftish, _STD forward<RxBufPair&>(_Val), _Newnode).first);
}

// OFFSET: 0x0043FC34
// FUNCTION: fn_02292
template <>
template <>
pair<_Tree_iterator<RxBufTreeVal>, bool> _Tree<RxBufTraits>::_Insert_nohint(bool _Leftish, RxBufPair& _Val,
                                                                            RxBufNode* _Newnode) {
  RxBufTreeVal& _My_data = this->_Get_data();
  _TRY_BEGIN
  RxBufNode* _Wherenode = _My_data._Myhead;
  RxBufNode* _Trynode = _Wherenode->_Parent;
  bool _Addleft = true;
  while (!_Trynode->_Isnil) {
    _Wherenode = _Trynode;
    if (_Leftish) {
      _Addleft = !_DEBUG_LT_PRED(this->_Getcomp(), this->_Key(_Trynode), this->_Kfn(_Val));
    } else {
      _Addleft = _DEBUG_LT_PRED(this->_Getcomp(), this->_Kfn(_Val), this->_Key(_Trynode));
    }
    _Trynode = _Addleft ? _Trynode->_Left : _Trynode->_Right;
  }
  _Tree_iterator<RxBufTreeVal> _Where = _Tree_iterator<RxBufTreeVal>(_Wherenode, addressof(_My_data));
  if (!_Addleft) {
  } else if (_Where == begin()) {
    return (pair<_Tree_iterator<RxBufTreeVal>, bool>(
        _Insert_at(true, _Wherenode, _STD forward<RxBufPair&>(_Val), _Newnode), true));
  } else {
    --_Where;
  }
  if (_DEBUG_LT_PRED(this->_Getcomp(), this->_Key(_Where._Ptr), this->_Kfn(_Val))) {
    return (pair<_Tree_iterator<RxBufTreeVal>, bool>(
        _Insert_at(_Addleft, _Wherenode, _STD forward<RxBufPair&>(_Val), _Newnode), true));
  } else {
    _Destroy_if_node(_Newnode);
    return (pair<_Tree_iterator<RxBufTreeVal>, bool>(_Where, false));
  }
  _CATCH_ALL
  _Destroy_if_node(_Newnode);
  _RERAISE;
  _CATCH_END
}

}

namespace {

class ThreadSafeBuffer {
private:
  /* 0004 */ CRITICAL_SECTION m_CS;
  /* 001C */ std::map<int, lCBuffer> m_Buffers;

public:
  ThreadSafeBuffer();
  virtual ~ThreadSafeBuffer();

  char* GetBuffer();
};

static_assert(sizeof(ThreadSafeBuffer) == 0x24, "");

// OFFSET: 0x00440F51
// FUNCTION: fn_02339
ThreadSafeBuffer::ThreadSafeBuffer() {
  InitializeCriticalSection(&this->m_CS);
}

// OFFSET: 0x00441AD6
// FUNCTION: fn_02377
ThreadSafeBuffer::~ThreadSafeBuffer() {
  DeleteCriticalSection(&this->m_CS);
}

// OFFSET: 0x004424AC
// FUNCTION: fn_02417
char* ThreadSafeBuffer::GetBuffer() {
  NSyncObject sync(this->m_CS);
  int threadHandle = reinterpret_cast<int>(GetCurrentThread());

  if (this->m_Buffers.find(threadHandle) == this->m_Buffers.end())
    this->m_Buffers[threadHandle] = lCBuffer();

  return this->m_Buffers[threadHandle].m_Text;
}

}

// OFFSET: 0x00442558
// FUNCTION: fn_02418
const char* GetFormatString(const char* in_pFmt, ...) {
  // GLOBAL: gl_00161
  static ThreadSafeBuffer formatBuffer;

  va_list ap;
  va_start(ap, in_pFmt);
  _vsnprintf(formatBuffer.GetBuffer(), sizeof(lCBuffer), in_pFmt, ap);
  va_end(ap);
  return formatBuffer.GetBuffer();
}

// OFFSET: 0x004425E9
// FUNCTION: fn_02419
std::string MaskODBCConnectionPassword(std::string in_ConnectStr) {
  std::regex pattern("PWD=.*?;");
  return std::regex_replace(in_ConnectStr, pattern, std::string("PWD=XXX;"));
}

// OFFSET: 0x0044266A
// FUNCTION: fn_02420
const char* NIPAddapter(const NIPAddr& in_IPAddr) {
  // GLOBAL: gl_00162
  static ThreadSafeBuffer buffer;

  in_addr addr;
  addr.s_addr = in_IPAddr.m_IPAddr;
  _snprintf_s(buffer.GetBuffer(), sizeof(lCBuffer), _TRUNCATE, "%s", inet_ntoa(addr));
  return buffer.GetBuffer();
}
