#include "RagnarokServer/InterServer/CRecycleDBMgr.h"

#include "RagnarokServer/InterServer/AsyncDBWork_CharacterDB/CAddClanMemberADBWork.h"
#include "RagnarokServer/InterServer/AsyncDBWork_CharacterDB/CDeleteClanMemberADBWork.h"
#include "RagnarokServer/InterServer/AsyncDBWork_CharacterDB/CUpdateClanMemberADBWork.h"

#include <map>
#include <vector>

namespace std {
typedef pair<const string, CRecycleObjectMemoryPoolInter*> _PoolPair;
struct _Mutex_count_pair {
  /* 0000 */ int _Count;
  _Mutex_count_pair() : _Count(0) {
  }
};
typedef pair<void* const, _Mutex_count_pair> _MutexPair;
typedef _Tree_node<_MutexPair, void*> _MutexNode;
typedef _Tmap_traits<void*, _Mutex_count_pair, less<void*>, allocator<_MutexPair>, 0> _MutexTraits;
typedef _Tree_val<_Tree_simple_types<_MutexPair> > _MutexTreeVal;
typedef _List_unchecked_iterator<_List_val<_List_simple_types<_PoolPair> > > _PoolUncheckedIter;
template <>
inline void vector<_PoolUncheckedIter>::_Umove_if_noexcept(pointer _First, pointer _Last, pointer _Dest);
template <>
inline void _Fill_unchecked<_PoolUncheckedIter*, _PoolUncheckedIter>(_PoolUncheckedIter* _First, _PoolUncheckedIter* _Last,
                                                                     const _PoolUncheckedIter& _Val);



// OFFSET: 0x00404981
// FUNCTION: fn_00212
template <>
bool vector<_PoolUncheckedIter>::_Buy(const size_type _Newcapacity) {
  this->_Myfirst() = pointer();
  this->_Mylast() = pointer();
  this->_Myend() = pointer();
  if (_Newcapacity == 0) {
    return (false);
  }
  if (_Newcapacity > max_size()) {
    _Xlength();
  }
  this->_Myfirst() = this->_Getal().allocate(_Newcapacity);
  this->_Mylast() = this->_Myfirst();
  this->_Myend() = this->_Myfirst() + _Newcapacity;
  return (true);
}

// OFFSET: 0x00404DB0
// FUNCTION: fn_00229
template <>
void vector<_PoolUncheckedIter>::_Reallocate_exactly(const size_type _Newcapacity) {
  const size_type _Size = size();
  const pointer _Newvec = this->_Getal().allocate(_Newcapacity);
  _TRY_BEGIN
  _Umove_if_noexcept(this->_Myfirst(), this->_Mylast(), _Newvec);
  _CATCH_ALL
  this->_Getal().deallocate(_Newvec, _Newcapacity);
  _RERAISE;
  _CATCH_END
  _Change_array(_Newvec, _Size, _Newcapacity);
}

// OFFSET: 0x00404F1B
// FUNCTION: fn_00235
template <>
void vector<_PoolUncheckedIter>::assign(const size_type _Newsize, const _PoolUncheckedIter& _Val) {
  this->_Orphan_all();
  const size_type _Oldsize = size();
  const size_type _Oldcapacity = capacity();
  if (_Newsize > _Oldcapacity) {
    if (_Newsize > max_size()) {
      _Xlength();
    }
    const size_type _Newcapacity = _Calculate_growth(_Newsize);
    if (this->_Myfirst() != pointer()) {
      _Destroy(this->_Myfirst(), this->_Mylast());
      this->_Getal().deallocate(this->_Myfirst(), _Oldcapacity);
    }
    _Buy(_Newcapacity);
    this->_Mylast() = _Ufill(this->_Myfirst(), _Newsize, _Val);
  } else if (_Newsize > _Oldsize) {
    _Fill_unchecked(this->_Myfirst(), this->_Mylast(), _Val);
    this->_Mylast() = _Ufill(this->_Mylast(), _Newsize - _Oldsize, _Val);
  } else {
    const pointer _Newlast = this->_Myfirst() + _Newsize;
    _Fill_unchecked(this->_Myfirst(), _Newlast, _Val);
    _Destroy(_Newlast, this->_Mylast());
    this->_Mylast() = _Newlast;
  }
}

// OFFSET: 0x00404BF6
// FUNCTION: fn_00224
template <>
void deque<CCharacterDBWork*>::_Growmap(size_type _Count) {
  _Alpty _Almap(this->_Getal());
  size_type _Newsize = 0 < this->_Mapsize() ? this->_Mapsize() : 1;
  while (_Newsize - this->_Mapsize() < _Count || _Newsize < _DEQUEMAPSIZ) {
    if (max_size() / _DEQUESIZ - _Newsize < _Newsize) {
      _Xlen();
    }
    _Newsize *= 2;
  }
  _Count = _Newsize - this->_Mapsize();
  size_type _Myboff = this->_Myoff() / _DEQUESIZ;
  _Mapptr _Newmap = _Almap.allocate(this->_Mapsize() + _Count);
  _Mapptr _Myptr = _Newmap + _Myboff;
  _Myptr = _Uninitialized_copy(this->_Map() + _Myboff, this->_Map() + this->_Mapsize(), _Myptr, _Almap);
  if (_Myboff <= _Count) {
    _Myptr = _Uninitialized_copy(this->_Map(), this->_Map() + _Myboff, _Myptr, _Almap);
    _Uninitialized_value_construct_n(_Myptr, _Count - _Myboff, _Almap);
    _Uninitialized_value_construct_n(_Newmap, _Myboff, _Almap);
  } else {
    _Uninitialized_copy(this->_Map(), this->_Map() + _Count, _Myptr, _Almap);
    _Myptr = _Uninitialized_copy(this->_Map() + _Count, this->_Map() + _Myboff, _Newmap, _Almap);
    _Uninitialized_value_construct_n(_Myptr, _Count, _Almap);
  }
  _Destroy_range(this->_Map() + _Myboff, this->_Map() + this->_Mapsize(), _Almap);
  if (this->_Map() != _Mapptr()) {
    _Almap.deallocate(this->_Map(), this->_Mapsize());
  }
  this->_Map() = _Newmap;
  this->_Mapsize() += _Count;
}
}

// OFFSET: 0x0040131B
// FUNCTION: fn_00028
CCharacterDBWork::CCharacterDBWork() {
  m_nUnknown001C = 0;
}

// OFFSET: 0x0040134B
// FUNCTION: fn_00029
CRecycleObject::CRecycleObject() : m_strName("") {
}

// OFFSET: 0x0040141A
// FUNCTION: fn_00032
CCharacterDBWork::~CCharacterDBWork() {
}

namespace std {
typedef pair<const string, CRecycleObjectMemoryPoolInter*> PoolContainerPair;
typedef _List_unchecked_iterator<_List_val<_List_simple_types<PoolContainerPair> > > PoolContainerIt;
typedef stdext::_Hmap_traits<string, CRecycleObjectMemoryPoolInter*, stdext::hash_compare<string, less<string> >, allocator<PoolContainerPair>, false>
    PoolContainerTraits;

typedef _Tset_traits<CAddClanMemberADBWork*, less<CAddClanMemberADBWork*>, allocator<CAddClanMemberADBWork*>, false> UsedObjectTraits;
typedef _Deque_base_types<CAddClanMemberADBWork*, allocator<CAddClanMemberADBWork*> > FreeObjectTypes;
typedef _Deque_val<_Deque_simple_types<CAddClanMemberADBWork*> > FreeObjectVal;
typedef _Tree_val<_Tree_simple_types<CAddClanMemberADBWork*> > UsedObjectVal;
template <>
inline void _List_buy<PoolContainerPair, allocator<PoolContainerPair> >::_Freenode(_List_node<PoolContainerPair, void*>* _Pnode);
template <>
inline void _Hash<PoolContainerTraits>::_Erase_bucket(iterator _Plist_arg, size_type _Bucket);

// OFFSET: 0x0040410B
// FUNCTION: fn_00189
template <>
inline _Deque_const_iterator<FreeObjectVal>::reference _Deque_const_iterator<FreeObjectVal>::operator*() const {
  const auto _Mycont = static_cast<const FreeObjectVal*>(this->_Getcont());
  _Size_type _Block = _Mycont->_Getblock(_Myoff);
  _Size_type _Off = _Myoff % _DEQUESIZ;
  return (_Mycont->_Map[_Block][_Off]);
}

// OFFSET: 0x0040508A
// FUNCTION: fn_00239
template <>
inline void allocator<_Tree_node<CAddClanMemberADBWork*, void*> >::deallocate(_Tree_node<CAddClanMemberADBWork*, void*>* const _Ptr, const size_t _Count) {
  _Deallocate<_New_alignof<_Tree_node<CAddClanMemberADBWork*, void*> > >(_Ptr, sizeof(_Tree_node<CAddClanMemberADBWork*, void*>) * _Count);
}

// OFFSET: 0x00405123
// FUNCTION: fn_00242
template <>
inline _Tree<UsedObjectTraits>::iterator _Tree<UsedObjectTraits>::erase(const_iterator _Where) {
  auto& _My_data = this->_Get_data();
  const_iterator _Successor = _Where;
  ++_Successor;
  _Nodeptr _Erasednode = _My_data._Extract(_Where);
  _Alnode& _Al = this->_Getal();
  _Alnode_traits::destroy(_Al, _STD addressof(_Erasednode->_Myval));
  _Node::_Freenode0(_Al, _Erasednode);
  return (iterator(_Successor._Ptr, _STD addressof(_My_data)));
}

// OFFSET: 0x004050D6
// FUNCTION: fn_00241
template <>
inline _Tree<UsedObjectTraits>::iterator _Tree<UsedObjectTraits>::erase(const_iterator _First, const_iterator _Last) {
  if (_First == begin() && _Last == end()) {
    clear();
    return (begin());
  } else {
    while (_First != _Last)
      erase(_First++);
    return (iterator(_First._Ptr, _STD addressof(this->_Get_data())));
  }
}

// OFFSET: 0x00404E50
// FUNCTION: fn_00231
template <>
inline void deque<CAddClanMemberADBWork*>::_Tidy() {
  _Alpty _Almap(this->_Getal());
  while (!empty()) {
    pop_back();
  }
  for (size_type _Block = this->_Mapsize(); 0 < _Block;) {
    if (this->_Map()[--_Block] != pointer()) {
      this->_Getal().deallocate(this->_Map()[_Block], _DEQUESIZ);
      _Alpty_traits::destroy(_Almap, _STD addressof(this->_Map()[_Block]));
    }
  }
  if (this->_Map() != _Mapptr()) {
    _Almap.deallocate(this->_Map(), this->_Mapsize());
  }
  this->_Mapsize() = 0;
  this->_Map() = _Mapptr();
}

// OFFSET: 0x00404DA1
// FUNCTION: fn_00228
template <>
inline list<PoolContainerPair>::iterator list<PoolContainerPair>::_Make_iter(_Unchecked_const_iterator _Where) const {
  return (iterator(_Where._Ptr, _STD addressof(this->_Get_data())));
}

// OFFSET: 0x00404EC7
// FUNCTION: fn_00233
template <>
inline void list<PoolContainerPair>::_Unchecked_splice(_Unchecked_const_iterator _Where, _Unchecked_const_iterator _First,
                                                       _Unchecked_const_iterator _Last) {
  _First._Ptr->_Prev->_Next = _Last._Ptr;
  _Last._Ptr->_Prev->_Next = _Where._Ptr;
  _Where._Ptr->_Prev->_Next = _First._Ptr;
  _Nodeptr _Pnode = _Where._Ptr->_Prev;
  _Where._Ptr->_Prev = _Last._Ptr->_Prev;
  _Last._Ptr->_Prev = _First._Ptr->_Prev;
  _First._Ptr->_Prev = _Pnode;
}

// OFFSET: 0x00405159
// FUNCTION: fn_00243
template <>
inline list<PoolContainerPair>::iterator list<PoolContainerPair>::erase(const_iterator _Where) {
  _Nodeptr _Pnode = _Unlinknode(_Where++);
  this->_Freenode(_Pnode);
  return (_Make_iter(_Where));
}

// OFFSET: 0x00404EA9
// FUNCTION: fn_00232
template <>
inline void vector<PoolContainerIt>::_Umove_if_noexcept(pointer _First, pointer _Last, pointer _Dest) {
  _Umove_if_noexcept1(_First, _Last, _Dest,
                      bool_constant<disjunction_v<is_nothrow_move_constructible<PoolContainerIt>, negation<is_copy_constructible<PoolContainerIt> > > >{});
}

// OFFSET: 0x00405271
// FUNCTION: fn_00247
template <>
inline void vector<PoolContainerIt>::reserve(const size_type _Newcapacity) {
  if (_Newcapacity > capacity()) {
    if (_Newcapacity > max_size()) {
      _Xlength();
    }
    _Reallocate_exactly(_Newcapacity);
  }
}

// OFFSET: 0x00405190
// FUNCTION: fn_00244
template <>
inline deque<CAddClanMemberADBWork*>::reference deque<CAddClanMemberADBWork*>::front() {
  return (*begin());
}

// OFFSET: 0x00404AFE
// FUNCTION: fn_00217
template <>
inline void _Hash<PoolContainerTraits>::_Destroy_if_node(_Unchecked_iterator _Plist) {
  _List.erase(_Make_iter(_Plist));
}

// OFFSET: 0x004050A0
// FUNCTION: fn_00240
template <>
inline _Hash<PoolContainerTraits>::iterator _Hash<PoolContainerTraits>::erase(const_iterator _Plist) {
  size_type _Bucket = _Hashval(PoolContainerTraits::_Kfn(*_Plist));
  _Erase_bucket(_Make_iter(_Plist), _Bucket);
  return (_List.erase(_Plist));
}

// OFFSET: 0x004051AC
// FUNCTION: fn_00245
template <>
inline float _Hash<PoolContainerTraits>::load_factor() const noexcept {
  return ((float)size() / (float)bucket_count());
}

// OFFSET: 0x00403DC7
// FUNCTION: fn_00175
template <>
inline _Deque_alloc<FreeObjectTypes>::~_Deque_alloc() noexcept {
  _Free_proxy();
}

// OFFSET: 0x00403E57
// FUNCTION: fn_00177
template <>
inline _List_alloc<_List_base_types<PoolContainerPair, allocator<PoolContainerPair> > >::~_List_alloc() noexcept {
  _Freeheadnode(_Myhead());
}

// OFFSET: 0x00403F2C
// FUNCTION: fn_00180
template <>
inline _Tree_comp_alloc<UsedObjectTraits>::~_Tree_comp_alloc() noexcept {
  _Freeheadnode(_Get_data()._Myhead);
}

// OFFSET: 0x00403ED3
// FUNCTION: fn_00179
template <>
inline _Tree<UsedObjectTraits>::~_Tree() noexcept {
  _Tidy();
}

// OFFSET: 0x00403F66
// FUNCTION: fn_00181
template <>
inline deque<CAddClanMemberADBWork*>::~deque() noexcept {
  _Tidy();
}

// OFFSET: 0x00403FF4
// FUNCTION: fn_00183
template <>
inline list<PoolContainerPair>::~list() noexcept {
  _Tidy();
}

// OFFSET: 0x00404134
// FUNCTION: fn_00190
template <>
inline _Tree_unchecked_const_iterator<UsedObjectVal>& _Tree_unchecked_const_iterator<UsedObjectVal>::operator--() {
  if (_Ptr->_Isnil) {
    _Ptr = _Ptr->_Right;
  } else if (_Ptr->_Left->_Isnil) {
    _Nodeptr _Pnode;
    while (!(_Pnode = _Ptr->_Parent)->_Isnil && _Ptr == _Pnode->_Left) {
      _Ptr = _Pnode;
    }
    if (!_Ptr->_Isnil) {
      _Ptr = _Pnode;
    }
  } else {
    _Ptr = UsedObjectVal::_Max(_Ptr->_Left);
  }
  return (*this);
}

// OFFSET: 0x00403352
// FUNCTION: fn_00143
template <>
template <>
inline PoolContainerPair::pair(pair<string, CRecycleObjectMemoryPoolInter*>&& _Right) noexcept
    : first(_STD forward<string>(_Right.first)), second(_STD forward<CRecycleObjectMemoryPoolInter*>(_Right.second)) {
}

// OFFSET: 0x004032E8
// FUNCTION: fn_00141
template <>
template <>
inline _List_buy<PoolContainerPair, allocator<PoolContainerPair> >::_List_buy(const allocator<PoolContainerPair>& _Al) : _Mybase(_Al) {
}

// OFFSET: 0x00403446
// FUNCTION: fn_00146
template <>
inline void _Fill_unchecked1<PoolContainerIt*, PoolContainerIt>(PoolContainerIt* _First, PoolContainerIt* _Last, const PoolContainerIt& _Val, false_type) {
  for (; _First != _Last; ++_First)
    *_First = _Val;
}

// OFFSET: 0x004034B6
// FUNCTION: fn_00147
template <>
inline void _Fill_unchecked<PoolContainerIt*, PoolContainerIt>(PoolContainerIt* _First, PoolContainerIt* _Last, const PoolContainerIt& _Val) {
  _Fill_unchecked1(_First, _Last, _Val, _Fill_memset_is_safe(_First, _Val));
}

// OFFSET: 0x00403811
// FUNCTION: fn_00153
template <>
inline PoolContainerIt* _Uninit_alloc_fill_n1<PoolContainerIt*, unsigned int, allocator<PoolContainerIt> >(PoolContainerIt* const _First, unsigned int _Count,
                                                                                                const PoolContainerIt& _Val,
                                                                                                allocator<PoolContainerIt>& _Al, false_type) {
  _Uninitialized_backout_al<PoolContainerIt*, allocator<PoolContainerIt> > _Backout{_First, _Al};
  for (; 0 < _Count; --_Count) {
    _Backout._Emplace_back(_Val);
  }
  return (_Backout._Release());
}

// OFFSET: 0x00403831
// FUNCTION: fn_00154
template <>
inline PoolContainerIt* _Uninitialized_fill_n<PoolContainerIt*, unsigned int, allocator<PoolContainerIt> >(PoolContainerIt* const _First,
                                                                                                const unsigned int _Count,
                                                                                                const PoolContainerIt& _Val,
                                                                                                allocator<PoolContainerIt>& _Al) {
  return (_Uninit_alloc_fill_n1(_First, _Count, _Val, _Al, false_type{}));
}

// OFFSET: 0x00403852
// FUNCTION: fn_00155
template <>
inline PoolContainerIt* _Uninitialized_move_al_unchecked<PoolContainerIt*, PoolContainerIt*, allocator<PoolContainerIt> >(
    PoolContainerIt* _First, PoolContainerIt* const _Last, PoolContainerIt* const _Dest, allocator<PoolContainerIt>& _Al, _General_ptr_iterator_tag,
    _Any_tag) {
  _Uninitialized_backout_al<PoolContainerIt*, allocator<PoolContainerIt> > _Backout{_Dest, _Al};
  for (; _First != _Last; ++_First) {
    _Backout._Emplace_back(_STD move(*_First));
  }
  return (_Backout._Release());
}

// OFFSET: 0x00403889
// FUNCTION: fn_00156
template <>
inline CAddClanMemberADBWork*** _Zero_range<CAddClanMemberADBWork***>(CAddClanMemberADBWork*** const _First, CAddClanMemberADBWork*** const _Last) {
  char* const _First_ch = reinterpret_cast<char*>(_First);
  char* const _Last_ch = reinterpret_cast<char*>(_Last);
  _CSTD memset(_First_ch, 0, static_cast<size_t>(_Last_ch - _First_ch));
  return (_Last);
}

// OFFSET: 0x004038D9
// FUNCTION: fn_00158
template <>
template <>
inline _Hash<PoolContainerTraits>::iterator _Hash<PoolContainerTraits>::erase<_Hash<PoolContainerTraits>::iterator, void>(iterator _Plist) {
  return (erase(const_iterator{_Plist}));
}

typedef _List_node<PoolContainerPair, void*> PoolContainerNode;
typedef pair<string, CRecycleObjectMemoryPoolInter*> PoolContainerValue;

// OFFSET: 0x00405074
// FUNCTION: fn_00238
template <>
inline void allocator<PoolContainerNode>::deallocate(PoolContainerNode* const _Ptr, const size_t _Count) {
  _Deallocate<_New_alignof<PoolContainerNode> >(_Ptr, sizeof(PoolContainerNode) * _Count);
}

// OFFSET: 0x00404A11
// FUNCTION: fn_00214
template <>
inline PoolContainerNode* _List_alloc<_List_base_types<PoolContainerPair, allocator<PoolContainerPair> > >::_Buynode0(PoolContainerNode* _Next,
                                                                                                                   PoolContainerNode* _Prev) {
  PoolContainerNode* _Pnode = _Getal().allocate(1);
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

// OFFSET: 0x004033F3
// FUNCTION: fn_00145
template <>
template <>
inline PoolContainerNode* _List_buy<PoolContainerPair, allocator<PoolContainerPair> >::_Buynode(PoolContainerNode* _Next, PoolContainerNode* _Prev,
                                                                                              PoolContainerValue&& _Val) {
  PoolContainerNode* _Pnode = this->_Buynode0(_Next, _Prev);
  _Alnode& _Al = this->_Getal();
  _TRY_BEGIN
  _Alnode_traits::construct(_Al, _STD addressof(_Pnode->_Myval), _STD forward<PoolContainerValue>(_Val));
  _CATCH_ALL
  _Al.deallocate(_Pnode, 1);
  _RERAISE;
  _CATCH_END
  return (_Pnode);
}

// OFFSET: 0x00404CE2
// FUNCTION: fn_00225
template <>
inline void list<PoolContainerPair>::_Incsize(size_type _Count) {
  if (max_size() - this->_Mysize() - 1 < _Count) {
    _Xlength_error("list<T> too long");
  }
  this->_Mysize() += _Count;
}

// OFFSET: 0x004035D6
// FUNCTION: fn_00149
template <>
template <>
inline void list<PoolContainerPair>::_Insert(_Unchecked_const_iterator _Where, PoolContainerValue&& _Val) {
  _Nodeptr _Rightnode = _Where._Ptr;
  _Nodeptr _Leftnode = _Rightnode->_Prev;
  _Nodeptr _Newnode = this->_Buynode(_Rightnode, _Leftnode, _STD forward<PoolContainerValue>(_Val));
  _Incsize(1);
  _Rightnode->_Prev = _Newnode;
  _Leftnode->_Next = _Newnode;
}

// OFFSET: 0x00404BC6
// FUNCTION: fn_00222
template <>
inline void _List_buy<PoolContainerPair, allocator<PoolContainerPair> >::_Freenode(PoolContainerNode* _Pnode) {
  _Alnode& _Al = this->_Getal();
  _Alnode_traits::destroy(_Al, _STD addressof(_Pnode->_Myval));
  PoolContainerNode::_Freenode0(_Al, _Pnode);
}

// OFFSET: 0x00404B15
// FUNCTION: fn_00218
template <>
inline _Hash<PoolContainerTraits>::_Unchecked_iterator _Hash<PoolContainerTraits>::_End(size_type _Bucket) {
  if (_Vec_lo(_Bucket) == _Unchecked_end()) {
    return (_Unchecked_end());
  } else {
    _Unchecked_iterator _Ans = _Vec_hi(_Bucket);
    return (++_Ans);
  }
}

// OFFSET: 0x00404B6D
// FUNCTION: fn_00220
template <>
inline void _Hash<PoolContainerTraits>::_Erase_bucket(iterator _Plist_arg, size_type _Bucket) {
  _Unchecked_iterator _Plist = _Plist_arg._Unwrapped();
  if (_Vec_hi(_Bucket) == _Plist) {
    if (_Vec_lo(_Bucket) == _Plist) {
      _Vec_lo(_Bucket) = _Unchecked_end();
      _Vec_hi(_Bucket) = _Unchecked_end();
    } else {
      _Vec_hi(_Bucket) = --_Plist;
    }
  } else if (_Vec_lo(_Bucket) == _Plist) {
    _Vec_lo(_Bucket) = ++_Plist;
  }
}

// OFFSET: 0x00404D52
// FUNCTION: fn_00227
template <>
inline void _Hash<PoolContainerTraits>::_Insert_bucket(_Unchecked_iterator _Plist, _Unchecked_iterator _Where, size_type _Bucket) {
  if (_Vec_lo(_Bucket) == _Unchecked_end()) {
    _Vec_lo(_Bucket) = _Plist;
    _Vec_hi(_Bucket) = _Plist;
  } else if (_Vec_lo(_Bucket) == _Where) {
    _Vec_lo(_Bucket) = _Plist;
  } else if (++_Vec_hi(_Bucket) != _Plist) {
    --_Vec_hi(_Bucket);
  }
}

// OFFSET: 0x00404D0D
// FUNCTION: fn_00226
template <>
inline void _Hash<PoolContainerTraits>::_Init(size_type _Buckets) {
  _Vec.reserve(2 * _Buckets);
  _Vec.assign(2 * _Buckets, _Unchecked_end());
  _Mask = _Buckets - 1;
  _Maxidx = _Buckets;
}

// OFFSET: 0x00404E1E
// FUNCTION: fn_00230
template <>
inline void _Hash<PoolContainerTraits>::_Reinsert() {
  _Unchecked_iterator _Last = _Unchecked_end();
  if (_Unchecked_begin() != _Last) {
    for (--_Last;;) {
      _Unchecked_iterator _First = _Unchecked_begin();
      bool _Done = _First == _Last;
      _Insert(*_First, _First);
      if (_Done) {
        break;
      }
    }
  }
}

// OFFSET: 0x00403ABA
// FUNCTION: fn_00166
template <>
inline _Hash<PoolContainerTraits>::_Hash(const key_compare& _Parg, const allocator_type& _Al)
    : _Traitsobj(_Parg), _List(_Al), _Vec(static_cast<_Aliter>(_Al)) {
  _Max_bucket_size() = _Bucket_size;
  _Init();
}
}

namespace stdext {
// OFFSET: 0x00403B3C
// FUNCTION: fn_00168
template <>
inline hash_map<std::string, CRecycleObjectMemoryPoolInter*>::hash_map() : _Mybase(key_compare(), allocator_type()) {
}
}

// OFFSET: 0x00403B91
// FUNCTION: fn_00170
CRecycleDBMgr::CRecycleDBMgr() {
  this->Init();
}

// OFFSET: 0x004040BB
// FUNCTION: fn_00186
CRecycleDBMgr::~CRecycleDBMgr() {
}

// OFFSET: 0x0040451E
// FUNCTION: fn_00202
void CRecycleDBMgr::Init() {
  this->Insert("CDeleteClanMemberADBWork", new CRecycleObjectMemoryPool<CDeleteClanMemberADBWork>(0));
  this->Insert("CAddClanMemberADBWork", new CRecycleObjectMemoryPool<CAddClanMemberADBWork>(0));
  this->Insert("CUpdateClanMemberADBWork", new CRecycleObjectMemoryPool<CUpdateClanMemberADBWork>(0));
}
template class std::deque<CCharacterDBWork*>;
