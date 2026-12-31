#include "RagnarokServer/InterServer/CCommandBroadcaster.h"
#include <winsock2.h>
#include <windows.h>
#include <cstddef>
#include <new>
#include <vector>

namespace std {
template <>
void vector<unsigned char>::_Tidy();

// OFFSET: 0x00407934
// FUNCTION: fn_00362
template <>
vector<unsigned char>::~vector() noexcept {
  _Tidy();
}
}

#include "RagnarokServer/InterServer/ZSvr/CZsvrMgr.h"
#include "RagnarokServer/shared/N3DataTransferMgr.h"

namespace std {
typedef vector<unsigned char> CCBBuffer;
typedef _Vector_alloc<_Vec_base_types<unsigned char, allocator<unsigned char> > > CCBBufferAlloc;

// OFFSET: 0x00407B0F
// FUNCTION: fn_00368
template <>
inline unsigned char*& CCBBufferAlloc::_Mylast() noexcept {
  return (_Get_data()._Mylast);
}

// OFFSET: 0x0040770D
// FUNCTION: fn_00358
template <>
inline unsigned char* _Copy_backward_memmove<unsigned char*, unsigned char*>(unsigned char* _First, unsigned char* _Last,
                                                                     unsigned char* _Dest) {
  const char* const _First_ch = const_cast<const char*>(reinterpret_cast<const volatile char*>(_First));
  const char* const _Last_ch = const_cast<const char*>(reinterpret_cast<const volatile char*>(_Last));
  char* const _Dest_ch = const_cast<char*>(reinterpret_cast<volatile char*>(_Dest));
  const auto _Count = static_cast<size_t>(_Last_ch - _First_ch);
  return (static_cast<unsigned char*>(_CSTD memmove(_Dest_ch - _Count, _First_ch, _Count)));
}

// OFFSET: 0x00407925
// FUNCTION: fn_00360
template <>
inline unsigned char* _Move_unchecked<unsigned char*, unsigned char*>(unsigned char* _First, unsigned char* _Last, unsigned char* _Dest) {
  return (_Move_unchecked1(_First, _Last, _Dest, _Ptr_move_cat(_First, _Dest)));
}

// OFFSET: 0x00407AB5
// FUNCTION: fn_00366
template <>
inline CCBBuffer::size_type CCBBuffer::_Calculate_growth(const size_type _Newsize) const {
  const size_type _Oldcapacity = capacity();
  if (_Oldcapacity > max_size() - _Oldcapacity / 2) {
    return (_Newsize);
  }
  const size_type _Geometric = _Oldcapacity + _Oldcapacity / 2;
  if (_Geometric < _Newsize) {
    return (_Newsize);
  }
  return (_Geometric);
}

// OFFSET: 0x00407ADB
// FUNCTION: fn_00367
template <>
inline void CCBBuffer::_Change_array(const pointer _Newvec, const size_type _Newsize, const size_type _Newcapacity) {
  this->_Orphan_all();
  if (this->_Myfirst() != pointer()) {
    _Destroy(this->_Myfirst(), this->_Mylast());
    this->_Getal().deallocate(this->_Myfirst(), capacity());
  }
  this->_Myfirst() = _Newvec;
  this->_Mylast() = _Newvec + _Newsize;
  this->_Myend() = _Newvec + _Newcapacity;
}

// OFFSET: 0x00407B13
// FUNCTION: fn_00369
template <>
inline void CCBBuffer::_Tidy() {
  this->_Orphan_all();
  if (this->_Myfirst() != pointer()) {
    _Destroy(this->_Myfirst(), this->_Mylast());
    this->_Getal().deallocate(this->_Myfirst(), capacity());
    this->_Myfirst() = pointer();
    this->_Mylast() = pointer();
    this->_Myend() = pointer();
  }
}

// OFFSET: 0x00407B36
// FUNCTION: fn_00370
template <>
template <>
inline unsigned char* CCBBuffer::_Ucopy<unsigned char*>(unsigned char* _First, unsigned char* _Last, pointer _Dest) {
  return (_Uninitialized_copy(_First, _Last, _Dest, this->_Getal()));
}

template unsigned char* _Copy_backward_memmove<unsigned char*, unsigned char*>(unsigned char*, unsigned char*,
                                                                                unsigned char*);
template CCBBuffer::size_type CCBBuffer::_Calculate_growth(const size_type) const;
template void CCBBuffer::_Change_array(const pointer, const size_type, const size_type);
template unsigned char*& CCBBufferAlloc::_Mylast() noexcept;
template void CCBBuffer::_Tidy();
template unsigned char* CCBBuffer::_Ucopy<unsigned char*>(unsigned char*, unsigned char*, pointer);
}

enum { HEADER_IZ_COMMAND = 0x2ABC };

#pragma pack(push, 1)
struct PACKET_IZ_COMMAND {
  /* 0000 */ short header;
  /* 0002 */ short length;
  /* 0004 */ int command;
};
#pragma pack(pop)

static_assert(sizeof(PACKET_IZ_COMMAND) == 0x8, "");

// GLOBAL: gl_00143
CCommandBroadcaster* CCommandBroadcaster::m_cpSelf = NULL;

// OFFSET: 0x0040792E
// FUNCTION: fn_00361
CCommandBroadcaster::CCommandBroadcaster() : m_bOK(true) {
}

// OFFSET: 0x00407968
// FUNCTION: fn_00363
bool CCommandBroadcaster::Broadcast(const int in_Command, const unsigned int in_DataKey) {
  PACKET_IZ_COMMAND packet;
  packet.header = HEADER_IZ_COMMAND;
  packet.length = sizeof(packet);
  packet.command = in_Command;
  if (in_DataKey != -1) {
    std::vector<unsigned char> buffer;
    std::vector<unsigned char> data = N3DataTransferMgr::GetObj()->Get(in_DataKey);
    buffer.insert(buffer.end(), reinterpret_cast<unsigned char*>(&packet), reinterpret_cast<unsigned char*>(&packet) + sizeof(packet));
    buffer.insert(buffer.end(), data.data(), data.data() + data.size());
    PACKET_IZ_COMMAND* header = reinterpret_cast<PACKET_IZ_COMMAND*>(buffer.data());
    header->length = static_cast<short>(buffer.size());
    CZsvrMgr::GetObj()->SendAll(header->length, reinterpret_cast<const char*>(buffer.data()));
    return true;
  }
  CZsvrMgr::GetObj()->SendAll(sizeof(packet), reinterpret_cast<const char*>(&packet));
  return true;
}

// OFFSET: 0x00407A30
// FUNCTION: fn_00364
bool CCommandBroadcaster::CreateInstance() {
  if (m_cpSelf != NULL)
    return false;

  m_cpSelf = new (std::nothrow) CCommandBroadcaster();
  if (m_cpSelf != NULL && !m_cpSelf->isOK()) {
    delete m_cpSelf;
    m_cpSelf = NULL;
    return false;
  }
  return true;
}

// OFFSET: 0x00407A9A
// FUNCTION: fn_00365
void CCommandBroadcaster::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}
