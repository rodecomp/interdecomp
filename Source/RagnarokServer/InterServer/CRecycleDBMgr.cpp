#include "RagnarokServer/InterServer/CRecycleDBMgr.h"

#include "RagnarokServer/InterServer/AsyncDBWork_CharacterDB/CAddClanMemberADBWork.h"
#include "RagnarokServer/InterServer/AsyncDBWork_CharacterDB/CDeleteClanMemberADBWork.h"
#include "RagnarokServer/InterServer/AsyncDBWork_CharacterDB/CUpdateClanMemberADBWork.h"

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
