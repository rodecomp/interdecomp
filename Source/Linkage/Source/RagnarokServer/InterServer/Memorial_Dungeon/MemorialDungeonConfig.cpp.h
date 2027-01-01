#pragma once

#include "RagnarokServer/InterServer/Memorial_Dungeon/MemorialDungeonConfig.h"
#include <windows.h>
#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <new>
#include "RagnarokServer/shared/NLuaState.h"

namespace std {
typedef pair<const string, CMemorialDungeonConfig::CInfo> InfoPair;
typedef pair<bool, CMemorialDungeonConfig::CInfo> BoolInfoPair;
typedef stdext::_Hmap_traits<string, CMemorialDungeonConfig::CInfo, stdext::hash_compare<string, less<string> >,
                             allocator<InfoPair>, 0>
    InfoTraits;
typedef _Hash<InfoTraits> InfoHash;
typedef _List_base_types<CMemorialDungeonConfig::CMap, allocator<CMemorialDungeonConfig::CMap> > MapListTypes;
typedef _List_node<InfoPair, void*> InfoNode;
typedef _List_buy<InfoPair, allocator<InfoPair> > InfoListBuy;
typedef list<InfoPair> InfoList;

template <>
void allocator<InfoNode>::deallocate(InfoNode* _Ptr, size_t _Count);
template <>
InfoNode* InfoListBuy::_Buynode0(InfoNode* _Next, InfoNode* _Prev);
template <>
void InfoList::_Incsize(size_type _Count);
template <>
void InfoHash::_Destroy_if_node(InfoHash::_Unchecked_iterator _Plist);
template <>
InfoHash::iterator InfoHash::erase(InfoHash::const_iterator _Plist);
}

namespace std {
// OFFSET: 0x00420642
// FUNCTION: fn_01101
template <>
list<CMemorialDungeonConfig::CMap>::list(const list<CMemorialDungeonConfig::CMap>& _Right)
    : _Mybase(_Alnode_traits::select_on_container_copy_construction(_Right._Getal())) {
  _TRY_BEGIN
  insert(begin(), _Right.begin(), _Right.end());
  _CATCH_ALL
  _Tidy();
  _RERAISE;
  _CATCH_END
}

}

namespace std {
// OFFSET: 0x004201A8
// FUNCTION: fn_01088
template <>
template <>
InfoPair::pair(const string& _Val1, const CMemorialDungeonConfig::CInfo& _Val2) : first(_Val1), second(_Val2) {
}

// OFFSET: 0x004201E6
// FUNCTION: fn_01089
template <>
template <>
BoolInfoPair::pair(const bool& _Val1, const CMemorialDungeonConfig::CInfo& _Val2) : first(_Val1), second(_Val2) {
}

// OFFSET: 0x004205EB
// FUNCTION: fn_01099
template <>
_List_buy<CMemorialDungeonConfig::CMap, allocator<CMemorialDungeonConfig::CMap> >::_List_buy() : _Mybase() {
}

// OFFSET: 0x00420995
// FUNCTION: fn_01112
template InfoListBuy::~_List_buy();

// OFFSET: 0x00420A16
// FUNCTION: fn_01114
template <>
list<InfoPair>::~list() noexcept {
  _Tidy();
}

// OFFSET: 0x0042055B
// FUNCTION: fn_01097
template <>
BoolInfoPair make_pair(bool&& _Val1, CMemorialDungeonConfig::CInfo&& _Val2) {
  return (BoolInfoPair(forward<bool>(_Val1), forward<CMemorialDungeonConfig::CInfo>(_Val2)));
}

// OFFSET: 0x00420179
// FUNCTION: fn_01087
template <>
template <>
InfoListBuy::_List_buy(const allocator<InfoPair>& _Al) : _Mybase(_Al) {
}

// OFFSET: 0x00420217
// FUNCTION: fn_01090
template <>
template <>
InfoNode* _List_buy<InfoPair, allocator<InfoPair> >::_Buynode(InfoNode* _Next, InfoNode* _Prev, InfoPair&& _Val) {
  InfoNode* _Pnode = this->_Buynode0(_Next, _Prev);
  _Alnode& _Al = this->_Getal();
  _TRY_BEGIN
  _Alnode_traits::construct(_Al, addressof(_Pnode->_Myval), forward<InfoPair>(_Val));
  _CATCH_ALL
  _Al.deallocate(_Pnode, 1);
  _RERAISE;
  _CATCH_END
  return (_Pnode);
}

// OFFSET: 0x0042036C
// FUNCTION: fn_01092
template <>
template <>
void list<InfoPair>::_Insert(_Unchecked_const_iterator _Where, InfoPair&& _Val) {
  const _Nodeptr _Rightnode = _Where._Ptr;
  const _Nodeptr _Leftnode = _Rightnode->_Prev;
  const _Nodeptr _Newnode = this->_Buynode(_Rightnode, _Leftnode, forward<InfoPair>(_Val));
  _Incsize(1);
  _Rightnode->_Prev = _Newnode;
  _Leftnode->_Next = _Newnode;
}

// OFFSET: 0x00421483
// FUNCTION: fn_01138
template <>
void list<CMemorialDungeonConfig::CMap>::_Unchecked_erase(_Unchecked_const_iterator _Where) {
  _Nodeptr _Pnode = _Where._Ptr;

  _Pnode->_Prev->_Next = _Pnode->_Next;
  _Pnode->_Next->_Prev = _Pnode->_Prev;

  this->_Freenode(_Pnode);
  --this->_Mysize();
}

// OFFSET: 0x00420498
// FUNCTION: fn_01094
template <>
template <>
void list<CMemorialDungeonConfig::CMap>::_Insert_range(_Unchecked_const_iterator _Where,
                                                      _Unchecked_const_iterator _First,
                                                      _Unchecked_const_iterator _Last, forward_iterator_tag) {
  auto _UFirst = _Get_unwrapped(_First);
  const auto _ULast = _Get_unwrapped(_Last);
  auto _UNext = _UFirst;
  _TRY_BEGIN
  for (; _UFirst != _ULast; ++_UFirst) {
    _Insert(_Where, *_UFirst);
  }
  _CATCH_ALL
  for (; _UNext != _UFirst; ++_UNext) {
    _Unchecked_const_iterator _Before = _Where;
    _Unchecked_erase(--_Before);
  }
  _RERAISE;
  _CATCH_END
}

// OFFSET: 0x00420517
// FUNCTION: fn_01096
template <>
template <>
list<CMemorialDungeonConfig::CMap>::iterator list<CMemorialDungeonConfig::CMap>::insert(
    const_iterator _Where, _Unchecked_const_iterator _First, _Unchecked_const_iterator _Last) {
  iterator _Prev = _Make_iter(_Where);
  if (_Prev == begin()) {
    _Insert_range(_Where._Unwrapped(), _First, _Last, _Iter_cat_t<_Unchecked_const_iterator>());
    return (begin());
  } else {
    --_Prev;
    _Insert_range(_Where._Unwrapped(), _First, _Last, _Iter_cat_t<_Unchecked_const_iterator>());
    return (++_Prev);
  }
}

// OFFSET: 0x00420502
// FUNCTION: fn_01095
template <>
template <>
InfoHash::iterator InfoHash::erase(InfoHash::iterator _Plist) {
  return (erase(const_iterator{_Plist}));
}

// OFFSET: 0x0042026A
// FUNCTION: fn_01091
template <>
template <>
InfoHash::_Pairib InfoHash::_Insert(InfoPair&& _Val, _Unchecked_iterator _Pnode) {
  size_type _Bucket;
  _Unchecked_iterator _Where;
  _TRY_BEGIN
  _Bucket = _Hashval(InfoTraits::_Kfn(_Val));
  _Where = _End(_Bucket);
  while (_Where != _Begin(_Bucket)) {
    if (!_Traitsobj(InfoTraits::_Kfn(_Val), InfoTraits::_Kfn(*--_Where))) {
      if (_Multi || (!InfoTraits::_Standard && _Traitsobj(InfoTraits::_Kfn(*_Where), InfoTraits::_Kfn(_Val)))) {
        ++_Where;
        break;
      }
      _Destroy_if_node(_Pnode);
      return (_Pairib(_Make_iter(_Where), false));
    }
  }
  _CATCH_ALL
  _Destroy_if_node(_Pnode);
  _RERAISE;
  _CATCH_END
  _Unchecked_iterator _Plist = _Buy_if_not_node(forward<InfoPair>(_Val), _Pnode);
  _Unchecked_iterator _Next = _Plist;
  if (_Where != ++_Next)
    _List._Unchecked_splice(_Where, _Plist, _Next);
  _Insert_bucket(_Plist, _Where, _Bucket);
  _TRY_BEGIN
  _Check_size();
  _CATCH_ALL
  erase(_Make_iter(_Plist));
  _RERAISE;
  _CATCH_END
  return (_Pairib(_Make_iter(_Plist), true));
}

// OFFSET: 0x004203A0
// FUNCTION: fn_01093
template <>
template <>
InfoHash::_Pairib InfoHash::_Insert(const InfoPair& _Val, _Not_a_node_tag _Pnode) {
  size_type _Bucket;
  _Unchecked_iterator _Where;
  _TRY_BEGIN
  _Bucket = _Hashval(InfoTraits::_Kfn(_Val));
  _Where = _End(_Bucket);
  while (_Where != _Begin(_Bucket)) {
    if (!_Traitsobj(InfoTraits::_Kfn(_Val), InfoTraits::_Kfn(*--_Where))) {
      if (_Multi || (!InfoTraits::_Standard && _Traitsobj(InfoTraits::_Kfn(*_Where), InfoTraits::_Kfn(_Val)))) {
        ++_Where;
        break;
      }
      _Destroy_if_node(_Pnode);
      return (_Pairib(_Make_iter(_Where), false));
    }
  }
  _CATCH_ALL
  _Destroy_if_node(_Pnode);
  _RERAISE;
  _CATCH_END
  _Unchecked_iterator _Plist = _Buy_if_not_node(_Val, _Pnode);
  _Unchecked_iterator _Next = _Plist;
  if (_Where != ++_Next)
    _List._Unchecked_splice(_Where, _Plist, _Next);
  _Insert_bucket(_Plist, _Where, _Bucket);
  _TRY_BEGIN
  _Check_size();
  _CATCH_ALL
  erase(_Make_iter(_Plist));
  _RERAISE;
  _CATCH_END
  return (_Pairib(_Make_iter(_Plist), true));
}

// OFFSET: 0x0042058D
// FUNCTION: fn_01098
template <>
InfoHash::_Hash(const key_compare& _Parg, const allocator_type& _Al)
    : _Traitsobj(_Parg), _List(_Al), _Vec(static_cast<_Aliter>(_Al)) {
  _Max_bucket_size() = _Bucket_size;
  _Init();
}

// OFFSET: 0x00421503
// FUNCTION: fn_01140
template <>
void allocator<InfoNode>::deallocate(InfoNode* _Ptr, size_t _Count) {
  _Deallocate<_New_alignof<InfoNode> >(_Ptr, sizeof(InfoNode) * _Count);
}

// OFFSET: 0x0042134C
// FUNCTION: fn_01132
template <>
InfoNode* InfoListBuy::_Buynode0(InfoNode* _Next, InfoNode* _Prev) {
  InfoNode* _Pnode = _Getal().allocate(1);
  if (_Next == nullptr) {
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

// OFFSET: 0x00421400
// FUNCTION: fn_01135
template <>
void InfoListBuy::_Freenode(InfoNode* _Pnode) {
  _Alnode& _Al = this->_Getal();
  _Alnode_traits::destroy(_Al, _STD addressof(_Pnode->_Myval));
  InfoNode::_Freenode0(_Al, _Pnode);
}

// OFFSET: 0x00421421
// FUNCTION: fn_01136
template <>
void InfoList::_Incsize(size_type _Count) {
  if (max_size() - this->_Mysize() - 1 < _Count)
    _Xlength_error("list<T> too long");
  this->_Mysize() += _Count;
}

// OFFSET: 0x00421551
// FUNCTION: fn_01142
template <>
InfoList::iterator InfoList::erase(const_iterator _Where) {
  InfoNode* _Pnode = _Unlinknode(_Where++);
  this->_Freenode(_Pnode);
  return (_Make_iter(_Where));
}

// OFFSET: 0x004214AB
// FUNCTION: fn_01139
template <>
void InfoList::clear() noexcept {
  InfoNode* _Pnode = this->_Myhead()->_Next;
  this->_Myhead()->_Next = this->_Myhead();
  this->_Myhead()->_Prev = this->_Myhead();
  this->_Mysize() = 0;
  for (InfoNode* _Pnext; _Pnode != this->_Myhead(); _Pnode = _Pnext) {
    _Pnext = _Pnode->_Next;
    this->_Freenode(_Pnode);
  }
}

// OFFSET: 0x0042144C
// FUNCTION: fn_01137
template <>
void InfoHash::_Reinsert() {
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

// OFFSET: 0x0042151B
// FUNCTION: fn_01141
template <>
InfoHash::iterator InfoHash::erase(const_iterator _Plist) {
  size_type _Bucket = _Hashval(_Plist->first);
  _Erase_bucket(_Make_iter(_Plist), _Bucket);
  return (_List.erase(_Plist));
}

// OFFSET: 0x004213E9
// FUNCTION: fn_01134
template <>
void InfoHash::_Destroy_if_node(_Unchecked_iterator _Plist) {
  _List.erase(_Make_iter(_Plist));
}
}

namespace stdext {
// OFFSET: 0x00420618
// FUNCTION: fn_01100
template <>
hash_map<std::string, CMemorialDungeonConfig::CInfo>::hash_map() : _Mybase(key_compare(), allocator_type()) {
}
}
