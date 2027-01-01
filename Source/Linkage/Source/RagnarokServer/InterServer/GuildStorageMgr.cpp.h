#pragma once

#include "RagnarokServer/InterServer/GuildStorageMgr.h"
#include <winsock2.h>
#include <windows.h>
#include <cstddef>
#include <new>
#include <string.h>
#include <utility>
#include "RagnarokServer/InterServer/IGuildInfo.h"
#include "RagnarokServer/InterServer/IGuildInfoDB.h"
#include "RagnarokServer/InterServer/IGuildMgr.h"
#include "RagnarokServer/InterServer/UserMgr.h"
#include "RagnarokServer/InterServer/ZSvr/CZsvrMgr.h"

namespace std {
typedef deque<CGuildStorageMgr::lcMessage> GuildStorageQueue;
typedef tuple<const unsigned int, const unsigned int, const unsigned int, const unsigned int, const unsigned int>
    GuildStorageResultTail;
typedef tuple<bool, const unsigned int, const unsigned int, const unsigned int, const unsigned int, const unsigned int>
    GuildStorageResult;

// OFFSET: 0x00407B62
// FUNCTION: fn_00372
template <>
template <>
GuildStorageResultTail::tuple(_Exact_args_t, const unsigned int& _Arg0, const unsigned int& _Arg1,
                              const unsigned int& _Arg2, const unsigned int& _Arg3, const unsigned int& _Arg4)
    : _Mybase(_Exact_args_t{}, _Arg1, _Arg2, _Arg3, _Arg4), _Myfirst(_Arg0) {
}

// OFFSET: 0x00407B92
// FUNCTION: fn_00373
template <>
template <>
GuildStorageResult::tuple(_Unpack_tuple_t, tuple<bool, int, int, int, int, int>&& _Right, index_sequence<0, 1, 2, 3, 4, 5>)
    : tuple(_Exact_args_t{}, _STD get<0>(_STD move(_Right)), _STD get<1>(_STD move(_Right)), _STD get<2>(_STD move(_Right)), _STD get<3>(_STD move(_Right)), _STD get<4>(_STD move(_Right)), _STD get<5>(_STD move(_Right))) {
}

// OFFSET: 0x0040828F
// FUNCTION: fn_00391
template <>
void GuildStorageQueue::_Growmap(size_type _Count) {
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

// OFFSET: 0x00408381
// FUNCTION: fn_00392
template <>
void GuildStorageQueue::_Tidy() {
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

// OFFSET: 0x00407C1C
// FUNCTION: fn_00375
template <>
GuildStorageQueue::~deque() noexcept {
  _Tidy();
}

// OFFSET: 0x004083DA
// FUNCTION: fn_00393
template <>
GuildStorageQueue::reference GuildStorageQueue::front() {
  return (*begin());
}

// OFFSET: 0x00408404
// FUNCTION: fn_00394
template <>
void GuildStorageQueue::push_back(CGuildStorageMgr::lcMessage&& _Val) {
  this->_Orphan_all();
  _PUSH_BACK_BEGIN;
  _Alty_traits::construct(this->_Getal(), _Unfancy(this->_Map()[_Block] + _Newoff % _DEQUESIZ), _STD move(_Val));
  _PUSH_BACK_END;
}
}
