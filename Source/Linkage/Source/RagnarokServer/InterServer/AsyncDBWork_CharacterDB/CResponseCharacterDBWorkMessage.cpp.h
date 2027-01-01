#pragma once

#include "RagnarokServer/InterServer/AsyncDBWork_CharacterDB/CResponseCharacterDBWorkMessage.h"
#include "RagnarokServer/shared/N3SyncObject.h"

namespace std {
typedef pair<bool, CCharacterDBWorkPtr> ResponsePair;

template <>
template <>
ResponsePair::pair(bool&& _Val1, CCharacterDBWorkPtr&& _Val2);
template <>
template <>
void allocator_traits<allocator<ResponsePair> >::construct(allocator<ResponsePair>&, ResponsePair* _Ptr,
                                                            bool&& _Val1, CCharacterDBWorkPtr&& _Val2);
template <>
void deque<CCharacterDBWorkPtr>::_Tidy();
template <>
void deque<CCharacterDBWorkPtr>::pop_back();
template <>
void deque<CCharacterDBWorkPtr>::pop_front();
template <>
void deque<CCharacterDBWorkPtr>::push_back(const CCharacterDBWorkPtr& _Val);

// OFFSET: 0x00405A9D
// FUNCTION: fn_00274
template <>
template <>
ResponsePair::pair(bool&& _Val1, CCharacterDBWorkPtr&& _Val2) : first(_STD move(_Val1)), second(_STD move(_Val2)) {
}

// OFFSET: 0x00405ACE
// FUNCTION: fn_00275
template <>
inline ResponsePair make_pair(bool&& _Val1, CCharacterDBWorkPtr&& _Val2) {
  return (ResponsePair(_STD forward<bool>(_Val1), _STD forward<CCharacterDBWorkPtr>(_Val2)));
}

// OFFSET: 0x00405D16
// FUNCTION: fn_00284
template <>
void deque<CCharacterDBWorkPtr>::_Tidy() {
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

// OFFSET: 0x00405D69
// FUNCTION: fn_00285
template <>
void deque<CCharacterDBWorkPtr>::pop_back() {
  size_type _Newoff = this->_Myoff() + this->_Mysize() - 1;
  size_type _Block = this->_Getblock(_Newoff);
  _Alty_traits::destroy(this->_Getal(), _Unfancy(this->_Map()[_Block] + _Newoff % _DEQUESIZ));
  if (--this->_Mysize() == 0) {
    this->_Myoff() = 0;
  }
}

// OFFSET: 0x00405D9F
// FUNCTION: fn_00286
template <>
void deque<CCharacterDBWorkPtr>::pop_front() {
  size_type _Block = this->_Getblock(this->_Myoff());
  _Alty_traits::destroy(this->_Getal(), _Unfancy(this->_Map()[_Block] + this->_Myoff() % _DEQUESIZ));
  if (--this->_Mysize() == 0) {
    this->_Myoff() = 0;
  } else {
    ++this->_Myoff();
  }
}

// OFFSET: 0x00405DD4
// FUNCTION: fn_00287
template <>
void deque<CCharacterDBWorkPtr>::push_back(const CCharacterDBWorkPtr& _Val) {
  this->_Orphan_all();
  _PUSH_BACK_BEGIN;
  _Alty_traits::construct(this->_Getal(), _Unfancy(this->_Map()[_Block] + _Newoff % _DEQUESIZ), _Val);
  _PUSH_BACK_END;
}

// OFFSET: 0x00405B45
// FUNCTION: fn_00277
template <>
deque<CCharacterDBWorkPtr>::~deque() noexcept {
  _Tidy();
}
}
