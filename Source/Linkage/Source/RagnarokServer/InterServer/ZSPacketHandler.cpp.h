#pragma once

#include <windows.h>
#include <cstring>
#include <new>
#include <string>
#include <ctime>
#include <malloc.h>
#include <vector>
#include <list>
#include <utility>
#include <cstdio>
#include <memory>
#include "RagnarokServer/InterServer/AsyncWork/CAsyncWorkMgr.h"
#include "RagnarokServer/InterServer/CClanMgr.h"
#include "RagnarokServer/InterServer/CCommandBroadcaster.h"
#include "RagnarokServer/InterServer/CEntryQueueMgr.h"
#include "RagnarokServer/InterServer/CNpcProvideExpInfoMgr.h"
#include "RagnarokServer/InterServer/PartyAsyncWork/CAsyncWorkUpdatePartyMemberInfo.h"
#include "RagnarokServer/InterServer/PartyMgr.h"
#include "RagnarokServer/InterServer/Ranking/CRankingMgr.h"
#include "RagnarokServer/InterServer/UserMgr.h"
#include "RagnarokServer/NetLib/PacketQueue.h"
#include "RagnarokServer/shared/NCriticalErrorLog.h"
#include "RagnarokServer/shared/N3MessageMgr.h"
#include "RagnarokServer/shared/N3DataTransferMgr.h"
#include "RagnarokServer/shared/NMemoryHelper.h"
#include "RagnarokServer/InterServer/CIsvrSchedulerIdentity.h"
#include "RagnarokServer/InterServer/MClient.h"
#include "RagnarokServer/InterServer/ServerExpInfoMgr.h"
#include "RagnarokServer/shared/CPacketSizeMgr.h"
#include "RagnarokServer/shared/CServerInfoMgr.h"
#include "RagnarokServer/shared/NOutputTextMgr.h"

namespace std {
template <>
basic_string<char>& basic_string<char>::replace(const basic_string<char>::size_type, basic_string<char>::size_type, const char* const, const basic_string<char>::size_type);
template <>
void basic_string<char>::reserve(const basic_string<char>::size_type);
}

namespace std {

// OFFSET: 0x004157F4
// FUNCTION: fn_00801
template <>
basic_string<char>& basic_string<char>::replace(const size_type _Off, size_type _N0, const char* const _Ptr, const size_type _Count) {
  auto& _My_data = this->_Get_data();
  _My_data._Check_offset(_Off);
  _N0 = _My_data._Clamp_suffix_size(_Off, _N0);
  if (_N0 == _Count) {
    char_traits<char>::move(_My_data._Myptr() + _Off, _Ptr, _Count);
    return (*this);
  }
  const size_type _Old_size = _My_data._Mysize;
  const size_type _Suffix_size = _Old_size - _N0 - _Off + 1;
  if (_Count < _N0) {
    _My_data._Mysize = _Old_size - (_N0 - _Count);
    char* const _Old_ptr = _My_data._Myptr();
    char* const _Insert_at = _Old_ptr + _Off;
    char_traits<char>::move(_Insert_at, _Ptr, _Count);
    char_traits<char>::move(_Insert_at + _Count, _Insert_at + _N0, _Suffix_size);
    return (*this);
  }
  const size_type _Growth = static_cast<size_type>(_Count - _N0);
  if (_Growth <= _My_data._Myres - _Old_size) {
    _My_data._Mysize = _Old_size + _Growth;
    char* const _Old_ptr = _My_data._Myptr();
    char* const _Insert_at = _Old_ptr + _Off;
    char* const _Suffix_at = _Insert_at + _N0;
    size_type _Ptr_shifted_after;
    if (_Ptr + _Count <= _Insert_at || _Ptr > _Old_ptr + _Old_size) {
      _Ptr_shifted_after = _Count;
    } else if (_Suffix_at <= _Ptr) {
      _Ptr_shifted_after = 0;
    } else {
      _Ptr_shifted_after = static_cast<size_type>(_Suffix_at - _Ptr);
    }
    char_traits<char>::move(_Suffix_at + _Growth, _Suffix_at, _Suffix_size);
    char_traits<char>::move(_Insert_at, _Ptr, _Ptr_shifted_after);
    char_traits<char>::copy(_Insert_at + _Ptr_shifted_after, _Ptr + _Growth + _Ptr_shifted_after, _Count - _Ptr_shifted_after);
    return (*this);
  }
  return (_Reallocate_grow_by(_Growth,
                              [](char* const _New_ptr, const char* const _Old_ptr, const size_type _Old_size, const size_type _Off,
                                 const size_type _N0, const char* const _Ptr, const size_type _Count) {
                                char_traits<char>::copy(_New_ptr, _Old_ptr, _Off);
                                char_traits<char>::copy(_New_ptr + _Off, _Ptr, _Count);
                                char_traits<char>::copy(_New_ptr + _Off + _Count, _Old_ptr + _Off + _N0, _Old_size - _N0 - _Off + 1);
                              },
                              _Off, _N0, _Ptr, _Count));
}

// OFFSET: 0x0041593B
// FUNCTION: fn_00802
template <>
void basic_string<char>::reserve(const size_type _Newcap) {
  auto& _My_data = this->_Get_data();
  if (_My_data._Mysize > _Newcap) {
    return;
  }
  if (_My_data._Myres == _Newcap) {
    return;
  }
  if (_My_data._Myres < _Newcap) {
    const size_type _Old_size = _My_data._Mysize;
    _Reallocate_grow_by(_Newcap - _Old_size,
                        [](char* const _New_ptr, const char* const _Old_ptr, const size_type _Old_size) {
                          char_traits<char>::copy(_New_ptr, _Old_ptr, _Old_size + 1);
                        });
    _My_data._Mysize = _Old_size;
    return;
  }
  if (this->_BUF_SIZE > _Newcap && _My_data._Large_string_engaged()) {
    _Become_small();
    return;
  }
}
}

namespace std {
typedef _List_node<pair<int, int>, void*> IntPairNode;
typedef _List_node<MakerRankInfo, void*> MakerRankInfoNode;

// OFFSET: 0x0041570C
// FUNCTION: fn_00798
template <>
inline void allocator<IntPairNode>::deallocate(IntPairNode* const _Ptr, const size_t _Count) {
  _Deallocate<_New_alignof<IntPairNode> >(_Ptr, sizeof(IntPairNode) * _Count);
}

// OFFSET: 0x00415724
// FUNCTION: fn_00799
template <>
inline void allocator<MakerRankInfoNode>::deallocate(MakerRankInfoNode* const _Ptr, const size_t _Count) {
  _Deallocate<_New_alignof<MakerRankInfoNode> >(_Ptr, sizeof(MakerRankInfoNode) * _Count);
}

// OFFSET: 0x004154FE
// FUNCTION: fn_00791
template <>
IntPairNode* _List_alloc<_List_base_types<pair<int, int>, allocator<pair<int, int> > > >::_Buynode0(IntPairNode* _Next, IntPairNode* _Prev) {
  IntPairNode* _Pnode = _Getal().allocate(1);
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

// OFFSET: 0x00415554
// FUNCTION: fn_00792
template <>
MakerRankInfoNode* _List_alloc<_List_base_types<MakerRankInfo, allocator<MakerRankInfo> > >::_Buynode0(MakerRankInfoNode* _Next, MakerRankInfoNode* _Prev) {
  MakerRankInfoNode* _Pnode = _Getal().allocate(1);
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

// OFFSET: 0x004155AA
// FUNCTION: fn_00793
template <>
bool basic_string<char>::_Equal(const char* const _Ptr) const noexcept {
  auto& _My_data = this->_Get_data();
  return (_Traits_equal<char_traits<char> >(_My_data._Myptr(), _My_data._Mysize, _Ptr, char_traits<char>::length(_Ptr)));
}

// OFFSET: 0x00415602
// FUNCTION: fn_00794
template <>
void list<MakerRankInfo>::_Incsize(const size_type _Count) {
  if (max_size() - this->_Mysize() - 1 < _Count)
    _Xlength_error("list<T> too long");
  this->_Mysize() += _Count;
}

// OFFSET: 0x0041562D
// FUNCTION: fn_00795
template <>
inline void list<MakerRankInfo>::_Splice_same(const_iterator _Where, list<MakerRankInfo>& _Right, const_iterator _First, const_iterator _Last, size_type _Count) {
  if (this != addressof(_Right)) {
    _Incsize(_Count);
    _Right._Mysize() -= _Count;
  }
  _First._Ptr->_Prev->_Next = _Last._Ptr;
  _Last._Ptr->_Prev->_Next = _Where._Ptr;
  _Where._Ptr->_Prev->_Next = _First._Ptr;
  MakerRankInfoNode* _Pnode = _Where._Ptr->_Prev;
  _Where._Ptr->_Prev = _Last._Ptr->_Prev;
  _Last._Ptr->_Prev = _First._Ptr->_Prev;
  _First._Ptr->_Prev = _Pnode;
}

// OFFSET: 0x0041597D
// FUNCTION: fn_00803
template <>
void list<MakerRankInfo>::splice(const_iterator _Where, list<MakerRankInfo>& _Right, const_iterator _First) {
  if (_First != _Right.end()) {
    const_iterator _Last = _First;
    ++_Last;
    if (this != addressof(_Right) || (_Where != _First && _Where != _Last))
      _Splice(_Where, _Right, _First, _Last, 1);
  }
}

// OFFSET: 0x0041568D
// FUNCTION: fn_00796
template <>
char* vector<char>::_Ufill(char* _Dest, const size_type _Count, const char& _Val) {
  return (_Uninitialized_fill_n(_Dest, _Count, _Val, this->_Getal()));
}

// OFFSET: 0x004156B2
// FUNCTION: fn_00797
template <>
void list<pair<int, int> >::clear() noexcept {
  IntPairNode* _Pnode = this->_Myhead()->_Next;
  this->_Myhead()->_Next = this->_Myhead();
  this->_Myhead()->_Prev = this->_Myhead();
  this->_Mysize() = 0;
  for (IntPairNode* _Pnext; _Pnode != this->_Myhead(); _Pnode = _Pnext) {
    _Pnext = _Pnode->_Next;
    this->_Freenode(_Pnode);
  }
}

template class vector<char>;
template void list<MakerRankInfo>::push_back(const MakerRankInfo&);
template void list<MakerRankInfo>::splice(const_iterator, list<MakerRankInfo>&, const_iterator);
}
