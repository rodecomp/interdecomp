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
