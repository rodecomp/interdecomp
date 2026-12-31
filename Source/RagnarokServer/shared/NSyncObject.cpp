#include "RagnarokServer/shared/NSyncObject.h"

// OFFSET: 0x00447308
// FUNCTION: fn_02590
NSyncObject::NSyncObject(CRITICAL_SECTION& in_CS) : m_CS(in_CS) {
  EnterCriticalSection(&this->m_CS);
}

// OFFSET: 0x00447328
// FUNCTION: fn_02591
NSyncObject::~NSyncObject() {
  LeaveCriticalSection(&this->m_CS);
}

#include <map>

namespace {
struct _Mutex_count_pair {
  /* 0000 */ void* _Mtx;
  /* 0004 */ int _Count;
  /* 0008 */ int _Owner;
};
}

namespace std {
typedef _Tree_node<pair<void* const, ::_Mutex_count_pair>, void*> MutexNode;
typedef _Tmap_traits<void*, ::_Mutex_count_pair, less<void*>,
                     allocator<pair<void* const, ::_Mutex_count_pair> >, 0>
    MutexTraits;
typedef _Tree_val<_Tree_simple_types<pair<void* const, ::_Mutex_count_pair> > > MutexTreeVal;

// OFFSET: 0x00447388
// FUNCTION: fn_02593
template <>
template <>
MutexNode* _Tree_comp_alloc<MutexTraits>::_Buynode<pair<void* const, ::_Mutex_count_pair>&>(
    pair<void* const, ::_Mutex_count_pair>& _Val) {
  MutexNode* _Pnode = _Buynode0();
  _Pnode->_Color = _Red;
  _Pnode->_Isnil = false;
  _TRY_BEGIN
  _Alnode_traits::construct(_Getal(), addressof(_Pnode->_Myval), forward<pair<void* const, ::_Mutex_count_pair>&>(_Val));
  _CATCH_ALL
  _Freenode0(_Pnode);
  _RERAISE;
  _CATCH_END
  return _Pnode;
}

// OFFSET: 0x004473DE
// FUNCTION: fn_02594
template <>
template <>
_Tree_iterator<MutexTreeVal> _Tree<MutexTraits>::_Insert_at<pair<void* const, ::_Mutex_count_pair>&, MutexNode*>(
    bool _Addleft, MutexNode* _Wherenode, pair<void* const, ::_Mutex_count_pair>& _Val, MutexNode* _Node) {
  MutexTreeVal& _My_data = this->_Get_data();
  if (max_size() - 1 <= _My_data._Mysize) {
    _Destroy_if_node(_Node);
    _Xlength_error("map/set<T> too long");
  }
  MutexNode* _Newnode = _Buy_if_not_node(_Node, forward<pair<void* const, ::_Mutex_count_pair>&>(_Val));
  ++_My_data._Mysize;
  _Newnode->_Parent = _Wherenode;
  if (_Wherenode == _My_data._Myhead) {
    _My_data._Root() = _Newnode;
    _My_data._Lmost() = _Newnode;
    _My_data._Rmost() = _Newnode;
  } else if (_Addleft) {
    _Wherenode->_Left = _Newnode;
    if (_Wherenode == _My_data._Lmost()) {
      _My_data._Lmost() = _Newnode;
    }
  } else {
    _Wherenode->_Right = _Newnode;
    if (_Wherenode == _My_data._Rmost()) {
      _My_data._Rmost() = _Newnode;
    }
  }
  for (MutexNode* _Pnode = _Newnode; _Pnode->_Parent->_Color == this->_Red;) {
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
  return _Tree_iterator<MutexTreeVal>(_Newnode, addressof(_My_data));
}


}
