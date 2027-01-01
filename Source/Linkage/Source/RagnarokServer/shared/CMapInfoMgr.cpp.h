#pragma once

#include "RagnarokServer/shared/CMapInfoMgr.h"
#include <stdio.h>
#include <string.h>
#include <windows.h>
#include <new>
#include "RagnarokServer/shared/N3ODBCCtrl.h"
#include "RagnarokServer/shared/N3ODBCHandler.h"

namespace std {
typedef pair<const unsigned int, CMapInfo> CMapInfoPair;
typedef _Tmap_traits<unsigned int, CMapInfo, less<unsigned int>, allocator<CMapInfoPair>, 0> CMapInfoTraits;

// OFFSET: 0x004460D1
// FUNCTION: fn_02556
template <>
inline string operator+<char, char_traits<char>, allocator<char> >(string&& _Left, const string& _Right) {
  return (_STD move(_Left.append(_Right)));
}

// OFFSET: 0x0044604D
// FUNCTION: fn_02554
template <>
template <>
inline pair<const string, unsigned int>::pair(const char (&_Val1)[24], const int& _Val2)
    : first(_STD forward<const char (&)[24]>(_Val1)), second(_STD forward<const int&>(_Val2)) {
}

// OFFSET: 0x00446080
// FUNCTION: fn_02555
template <>
template <>
inline pair<bool, CMapInfo>::pair(bool&& _Val1, const CMapInfo& _Val2) noexcept
    : first(_STD forward<bool>(_Val1)), second(_STD forward<const CMapInfo&>(_Val2)) {
}

// OFFSET: 0x004466E6
// FUNCTION: fn_02568
template <>
_Tree_comp_alloc<CMapInfoTraits>::~_Tree_comp_alloc() noexcept {
  _Freeheadnode(_Get_data()._Myhead);
}
}

namespace std {
typedef _Tree_node<pair<const unsigned int, CMapInfo>, void*> CMapInfoNode;
typedef _Tmap_traits<unsigned int, CMapInfo, less<unsigned int>,
                     allocator<pair<const unsigned int, CMapInfo> >, 0>
    CMapInfoTraits;
typedef _Tree_val<_Tree_simple_types<pair<const unsigned int, CMapInfo> > > CMapInfoTreeVal;
typedef _Tree_node<pair<const string, unsigned int>, void*> CMapNameNode;
typedef _Tmap_traits<string, unsigned int, less<string>, allocator<pair<const string, unsigned int> >, 0> CMapNameTraits;
typedef _Tree_val<_Tree_simple_types<pair<const string, unsigned int> > > CMapNameTreeVal;
template <>
template <>
CMapInfoNode* _Tree_comp_alloc<CMapInfoTraits>::_Buynode(const pair<const unsigned int, CMapInfo>&);
template <>
template <>
_Tree_iterator<CMapInfoTreeVal> _Tree<CMapInfoTraits>::_Insert_at(bool, CMapInfoNode*,
                                                                   pair<const unsigned int, CMapInfo>&&, _Not_a_node_tag);
template <>
template <>
_Tree_iterator<CMapNameTreeVal> _Tree<CMapNameTraits>::_Insert_at(bool, CMapNameNode*,
                                                                   pair<const string, unsigned int>&&, _Not_a_node_tag);

// OFFSET: 0x00447261
// FUNCTION: fn_02587
template <>
void allocator<CMapInfoNode>::deallocate(CMapInfoNode* _Ptr, size_t _Count) {
  _Deallocate<8, 0>(_Ptr, _Count * sizeof(CMapInfoNode));
}

// OFFSET: 0x0044711B
// FUNCTION: fn_02582
template <>
CMapInfoNode* _Tree_comp_alloc<CMapInfoTraits>::_Buyheadnode() {
  _Alnode& _Al = _Getal();
  CMapInfoNode* _Pnode = _Al.allocate(1);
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

// OFFSET: 0x00447168
// FUNCTION: fn_02583
template <>
CMapInfoNode* _Tree_comp_alloc<CMapInfoTraits>::_Buynode0() {
  _Alnode& _Al = _Getal();
  CMapInfoNode* _Pnode = _Al.allocate(1);
  CMapInfoTreeVal& _My_data = _Get_data();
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

// OFFSET: 0x004471BB
// FUNCTION: fn_02584
template <>
void _Tree<CMapInfoTraits>::_Erase(CMapInfoNode* _Rootnode) {
  for (CMapInfoNode* _Pnode = _Rootnode; !_Pnode->_Isnil; _Rootnode = _Pnode) {
    _Erase(_Pnode->_Right);
    _Pnode = _Pnode->_Left;
    _Alnode& _Al = this->_Getal();
    _Alnode_traits::destroy(_Al, addressof(_Rootnode->_Myval));
    CMapInfoNode::_Freenode0(_Al, _Rootnode);
  }
}

// OFFSET: 0x004471FD
// FUNCTION: fn_02585
template <>
void _Tree_comp_alloc<CMapInfoTraits>::_Freenode0(CMapInfoNode* _Pnode) {
  CMapInfoNode::_Freenode0(_Getal(), _Pnode);
}

// OFFSET: 0x00447210
// FUNCTION: fn_02586
template <>
void _Tree<CMapInfoTraits>::clear() noexcept {
  CMapInfoTreeVal& _My_data = this->_Get_data();
  CMapInfoNode* _Head = _My_data._Myhead;
  _Erase(_My_data._Root());
  _My_data._Root() = _Head;
  _My_data._Lmost() = _Head;
  _My_data._Rmost() = _Head;
  _My_data._Mysize = 0;
}

// OFFSET: 0x00447279
// FUNCTION: fn_02588
template <>
_Tree_iterator<CMapInfoTreeVal> _Tree<CMapInfoTraits>::erase(
    _Tree_const_iterator<CMapInfoTreeVal> _First, _Tree_const_iterator<CMapInfoTreeVal> _Last) {
  if (_First == begin() && _Last == end()) {
    clear();
    return begin();
  }
  while (_First != _Last) {
    erase(_First++);
  }
  return _Tree_iterator<CMapInfoTreeVal>(_First._Ptr, addressof(this->_Get_data()));
}

// OFFSET: 0x00446109
// FUNCTION: fn_02557
template <>
template <>
CMapInfoNode* _Tree_comp_alloc<CMapInfoTraits>::_Buynode(const pair<const unsigned int, CMapInfo>& _Val) {
  CMapInfoNode* _Pnode = _Buynode0();
  _Pnode->_Color = _Red;
  _Pnode->_Isnil = false;
  _TRY_BEGIN
  _Alnode_traits::construct(_Getal(), addressof(_Pnode->_Myval), _STD forward<const pair<const unsigned int, CMapInfo>&>(_Val));
  _CATCH_ALL
  _Freenode0(_Pnode);
  _RERAISE;
  _CATCH_END
  return (_Pnode);
}

// OFFSET: 0x00446159
// FUNCTION: fn_02558
template <>
template <>
_Tree_iterator<CMapInfoTreeVal> _Tree<CMapInfoTraits>::_Insert_at(bool _Addleft, CMapInfoNode* _Wherenode,
                                                                    pair<const unsigned int, CMapInfo>&& _Val, _Not_a_node_tag _Node) {
  CMapInfoTreeVal& _My_data = this->_Get_data();
  if (max_size() - 1 <= _My_data._Mysize) {
    _Destroy_if_node(_Node);
    _Xlength_error("map/set<T> too long");
  }
  CMapInfoNode* _Newnode = _Buy_if_not_node(_Node, _STD forward<pair<const unsigned int, CMapInfo>>(_Val));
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
  for (CMapInfoNode* _Pnode = _Newnode; _Pnode->_Parent->_Color == this->_Red;) {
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
  return (_Tree_iterator<CMapInfoTreeVal>(_Newnode, addressof(_My_data)));
}

// OFFSET: 0x0044627B
// FUNCTION: fn_02559
template <>
template <>
_Tree_iterator<CMapNameTreeVal> _Tree<CMapNameTraits>::_Insert_at(bool _Addleft, CMapNameNode* _Wherenode,
                                                                    pair<const string, unsigned int>&& _Val, _Not_a_node_tag _Node) {
  CMapNameTreeVal& _My_data = this->_Get_data();
  if (max_size() - 1 <= _My_data._Mysize) {
    _Destroy_if_node(_Node);
    _Xlength_error("map/set<T> too long");
  }
  CMapNameNode* _Newnode = _Buy_if_not_node(_Node, _STD forward<pair<const string, unsigned int>>(_Val));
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
  for (CMapNameNode* _Pnode = _Newnode; _Pnode->_Parent->_Color == this->_Red;) {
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
  return (_Tree_iterator<CMapNameTreeVal>(_Newnode, addressof(_My_data)));
}

}
