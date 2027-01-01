#pragma once

#include "RagnarokServer/shared/N3MessageQueue.h"
#include "RagnarokServer/shared/N3SyncObject.h"

namespace std {
typedef deque<N3MessageQueue::lcData> N3MessageQueueDeque;

// OFFSET: 0x004382CF
// FUNCTION: fn_01936
template <>
void N3MessageQueueDeque::_Growmap(size_type _Count) {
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

// OFFSET: 0x004383C1
// FUNCTION: fn_01937
template <>
void N3MessageQueueDeque::_Tidy() {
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

// OFFSET: 0x00438113
// FUNCTION: fn_01931
template <>
N3MessageQueueDeque::~deque() noexcept {
  _Tidy();
}
}
