#include "RagnarokServer/InterServer/ITPMgr.h"

namespace std {
typedef _Tree_node<pair<const int, string>, void*> ITPNameNode;
typedef _Tmap_traits<int, string, less<int>, allocator<pair<const int, string> >, 0> ITPNameTraits;
typedef _Tree_val<_Tree_simple_types<pair<const int, string> > > ITPNameTreeVal;
typedef _Tree_node<pair<const int, vector<int> >, void*> ITPListNode;
typedef _Tmap_traits<int, vector<int>, less<int>, allocator<pair<const int, vector<int> > >, 0> ITPListTraits;
typedef _Tree_val<_Tree_simple_types<pair<const int, vector<int> > > > ITPListTreeVal;

// OFFSET: 0x0042B8DA
// FUNCTION: fn_01459
template <>
_Tree_comp_alloc<ITPListTraits>::~_Tree_comp_alloc() noexcept {
  _Freeheadnode(_Get_data()._Myhead);
}

// OFFSET: 0x0042B828
// FUNCTION: fn_01457
template <>
_Tree<ITPNameTraits>::~_Tree() noexcept {
  _Tidy();
}

// OFFSET: 0x0042B881
// FUNCTION: fn_01458
template <>
_Tree<ITPListTraits>::~_Tree() noexcept {
  _Tidy();
}

// OFFSET: 0x0042B76B
// FUNCTION: fn_01454
template <>
map<int, string>::map() : _Mybase(key_compare()) {
}

// OFFSET: 0x0042B796
// FUNCTION: fn_01455
template <>
map<int, vector<int> >::map() : _Mybase(key_compare()) {
}
}

// GLOBAL: gl_00209
CITPMgr g_itpMgr;

// OFFSET: 0x0042B7C1
// FUNCTION: fn_01456
CITPMgr::CITPMgr() {
}

// OFFSET: 0x0042B98C
// FUNCTION: fn_01462
CITPMgr::~CITPMgr() {
  std::map<int, ITPInfo*>::iterator it = unknown_0004.begin();
  while (it != unknown_0004.end()) {
    delete it->second;
    it = unknown_0004.erase(it);
  }

  unknown_0014.erase(unknown_0014.begin(), unknown_0014.end());
  unknown_000C.erase(unknown_000C.begin(), unknown_000C.end());
}

namespace std {
// OFFSET: 0x0042BCD2
// FUNCTION: fn_01471
template <>
void allocator<ITPListNode>::deallocate(ITPListNode* _Ptr, size_t _Count) {
  _Deallocate<8, 0>(_Ptr, _Count * sizeof(ITPListNode));
}

// OFFSET: 0x0042BB5F
// FUNCTION: fn_01466
template <>
ITPListNode* _Tree_comp_alloc<ITPListTraits>::_Buyheadnode() {
  _Alnode& _Al = _Getal();
  ITPListNode* _Pnode = _Al.allocate(1);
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

// OFFSET: 0x0042BBAC
// FUNCTION: fn_01467
template <>
void _Tree<ITPNameTraits>::_Erase(ITPNameNode* _Rootnode) {
  for (ITPNameNode* _Pnode = _Rootnode; !_Pnode->_Isnil; _Rootnode = _Pnode) {
    _Erase(_Pnode->_Right);
    _Pnode = _Pnode->_Left;
    _Alnode& _Al = this->_Getal();
    _Alnode_traits::destroy(_Al, addressof(_Rootnode->_Myval));
    ITPNameNode::_Freenode0(_Al, _Rootnode);
  }
}

// OFFSET: 0x0042BBEE
// FUNCTION: fn_01468
template <>
void _Tree<ITPListTraits>::_Erase(ITPListNode* _Rootnode) {
  for (ITPListNode* _Pnode = _Rootnode; !_Pnode->_Isnil; _Rootnode = _Pnode) {
    _Erase(_Pnode->_Right);
    _Pnode = _Pnode->_Left;
    _Alnode& _Al = this->_Getal();
    _Alnode_traits::destroy(_Al, addressof(_Rootnode->_Myval));
    ITPListNode::_Freenode0(_Al, _Rootnode);
  }
}

// OFFSET: 0x0042BC30
// FUNCTION: fn_01469
template <>
void _Tree<ITPNameTraits>::clear() noexcept {
  ITPNameTreeVal& _My_data = this->_Get_data();
  ITPNameNode* _Head = _My_data._Myhead;
  _Erase(_My_data._Root());
  _My_data._Root() = _Head;
  _My_data._Lmost() = _Head;
  _My_data._Rmost() = _Head;
  _My_data._Mysize = 0;
}

// OFFSET: 0x0042BC81
// FUNCTION: fn_01470
template <>
void _Tree<ITPListTraits>::clear() noexcept {
  ITPListTreeVal& _My_data = this->_Get_data();
  ITPListNode* _Head = _My_data._Myhead;
  _Erase(_My_data._Root());
  _My_data._Root() = _Head;
  _My_data._Lmost() = _Head;
  _My_data._Rmost() = _Head;
  _My_data._Mysize = 0;
}

// OFFSET: 0x0042BD37
// FUNCTION: fn_01473
template <>
_Tree<ITPNameTraits>::iterator _Tree<ITPNameTraits>::erase(const_iterator _Where) {
  auto& _My_data = this->_Get_data();
  const_iterator _Successor = _Where;
  ++_Successor;
  ITPNameNode* _Erasednode = _My_data._Extract(_Where);
  _Alnode& _Al = this->_Getal();
  _Alnode_traits::destroy(_Al, addressof(_Erasednode->_Myval));
  ITPNameNode::_Freenode0(_Al, _Erasednode);
  return iterator(_Successor._Ptr, addressof(_My_data));
}

// OFFSET: 0x0042BCEA
// FUNCTION: fn_01472
template <>
_Tree<ITPNameTraits>::iterator _Tree<ITPNameTraits>::erase(const_iterator _First, const_iterator _Last) {
  if (_First == begin() && _Last == end()) {
    clear();
    return begin();
  }
  while (_First != _Last) {
    erase(_First++);
  }
  return iterator(_First._Ptr, addressof(this->_Get_data()));
}

// OFFSET: 0x0042BDC6
// FUNCTION: fn_01475
template <>
_Tree<ITPListTraits>::iterator _Tree<ITPListTraits>::erase(const_iterator _Where) {
  auto& _My_data = this->_Get_data();
  const_iterator _Successor = _Where;
  ++_Successor;
  ITPListNode* _Erasednode = _My_data._Extract(_Where);
  _Alnode& _Al = this->_Getal();
  _Alnode_traits::destroy(_Al, addressof(_Erasednode->_Myval));
  ITPListNode::_Freenode0(_Al, _Erasednode);
  return iterator(_Successor._Ptr, addressof(_My_data));
}

// OFFSET: 0x0042BD79
// FUNCTION: fn_01474
template <>
_Tree<ITPListTraits>::iterator _Tree<ITPListTraits>::erase(const_iterator _First, const_iterator _Last) {
  if (_First == begin() && _Last == end()) {
    clear();
    return begin();
  }
  while (_First != _Last) {
    erase(_First++);
  }
  return iterator(_First._Ptr, addressof(this->_Get_data()));
}
}
