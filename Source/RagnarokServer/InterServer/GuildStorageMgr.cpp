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

enum {
  HEADER_IZ_ACK_GUILDSTORAGE_PERMISSION = 0x2AC7,
  HEADER_IZ_ACK_GUILDSTORAGE_CLOSE = 0x2AC9,
  HEADER_IZ_ACK_GUILDSTORAGE_CHECK = 0x2EEC,
};

#pragma pack(push, 1)
struct PACKET_IZ_ACK_GUILDSTORAGE_PERMISSION {
  /* 0000 */ short header;
  /* 0002 */ short result;
  /* 0004 */ short right;
  /* 0006 */ unsigned long GID;
};

struct PACKET_IZ_ACK_GUILDSTORAGE_CLOSE {
  /* 0000 */ short header;
  /* 0002 */ short result;
  /* 0004 */ unsigned long GID;
  /* 0008 */ bool flag;
};

struct PACKET_IZ_ACK_GUILDSTORAGE_CHECK {
  /* 0000 */ short header;
  /* 0002 */ char result;
  /* 0003 */ unsigned long GID;
  /* 0007 */ unsigned long AID;
};
#pragma pack(pop)

static_assert(sizeof(PACKET_IZ_ACK_GUILDSTORAGE_PERMISSION) == 0xA, "");
static_assert(sizeof(PACKET_IZ_ACK_GUILDSTORAGE_CLOSE) == 0x9, "");
static_assert(sizeof(PACKET_IZ_ACK_GUILDSTORAGE_CHECK) == 0xB, "");

// GLOBAL: gl_00129
CGuildStorageMgr* CGuildStorageMgr::m_cpSelf = NULL;

// OFFSET: 0x00407BC8
// FUNCTION: fn_00374
CGuildStorageMgr::CGuildStorageMgr() {
  m_bOK = true;
}

// OFFSET: 0x00407CAA
// FUNCTION: fn_00377
CGuildStorageMgr::~CGuildStorageMgr() {
}

// OFFSET: 0x00407D45
// FUNCTION: fn_00380
bool CGuildStorageMgr::CreateInstance() {
  if (m_cpSelf != NULL)
    return false;

  m_cpSelf = new (std::nothrow) CGuildStorageMgr();
  if (m_cpSelf == NULL)
    return false;
  if (!m_cpSelf->isOK()) {
    delete m_cpSelf;
    m_cpSelf = NULL;
    return false;
  }
  return true;
}

// OFFSET: 0x00407DAF
// FUNCTION: fn_00381
void CGuildStorageMgr::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}

// OFFSET: 0x00407DC7
// FUNCTION: fn_00382
CGuildStorageMgr::lcResult CGuildStorageMgr::PopMessage() {
  if (m_Queue.empty())
    return std::make_tuple(false, 0, 0, 0, 0, 0);

  lcMessage message = m_Queue.front();
  m_Queue.pop();
  return lcResult(true, message.m_Message, message.m_Param1, message.m_Param2, message.m_Param3, message.m_Param4);
}

// OFFSET: 0x00407E52
// FUNCTION: fn_00383
void CGuildStorageMgr::OnAckPermission(unsigned long GID, short right, int zsid) {
  PACKET_IZ_ACK_GUILDSTORAGE_PERMISSION packet;
  packet.header = HEADER_IZ_ACK_GUILDSTORAGE_PERMISSION;
  packet.result = 1;
  packet.GID = GID;
  packet.right = right;
  CZsvrMgr::GetObj()->Send(zsid, sizeof(packet), reinterpret_cast<const char*>(&packet));
}

// OFFSET: 0x00407EA2
// FUNCTION: fn_00384
void CGuildStorageMgr::OnCheckPermission(unsigned long GDID, unsigned long AID, unsigned long GID) {
  if (g_userMgr.SearchUser(AID, GID) == NULL)
    return;

  int zsid = g_userMgr.SearchZoneServerID(GID, AID);
  PACKET_IZ_ACK_GUILDSTORAGE_CHECK packet = {};
  packet.header = HEADER_IZ_ACK_GUILDSTORAGE_CHECK;
  packet.result = 0;
  packet.AID = AID;

  CIGuildInfo* guild = CIGuildMgr::GetObj()->SearchGuild(GDID);
  if (guild == NULL) {
    packet.result = 1;
    CZsvrMgr::GetObj()->Send(zsid, sizeof(packet), reinterpret_cast<const char*>(&packet));
    return;
  }

  std::pair<bool, unsigned long> permission = g_guildInfoDB.GetGuildStorePermission(GDID);
  if (!permission.first) {
    packet.result = 1;
    CZsvrMgr::GetObj()->Send(zsid, sizeof(packet), reinterpret_cast<const char*>(&packet));
    return;
  }

  if (permission.second != 0 && GID != permission.second) {
    GUILD_MEMBER_INFO member;
    memset(&member, 0, sizeof(member));
    guild->GetMemberInfo(permission.second, &member);
    if (member.AID != 0) {
      if (g_userMgr.SearchUser(member.AID, member.GID) == NULL) {
        g_guildInfoDB.UpdateGuildStorePermission(GDID, 0, 0);
        packet.GID = 0;
      } else {
        packet.GID = permission.second;
      }
    }
  } else if (GID == permission.second) {
    g_guildInfoDB.UpdateGuildStorePermission(GDID, 0, 0);
    packet.GID = 0;
  } else {
    packet.GID = 0;
  }
  CZsvrMgr::GetObj()->Send(zsid, sizeof(packet), reinterpret_cast<const char*>(&packet));
}

// OFFSET: 0x00407FB3
// FUNCTION: fn_00385
void CGuildStorageMgr::OnRefusePermission(unsigned long GID, int zsid, short result) {
  PACKET_IZ_ACK_GUILDSTORAGE_PERMISSION packet;
  packet.right = 0;
  packet.header = HEADER_IZ_ACK_GUILDSTORAGE_PERMISSION;
  packet.result = result;
  packet.GID = GID;
  CZsvrMgr::GetObj()->Send(zsid, sizeof(packet), reinterpret_cast<const char*>(&packet));
}

// OFFSET: 0x00408002
// FUNCTION: fn_00386
void CGuildStorageMgr::OnClose(unsigned long GDID, unsigned long GID, int zsid, int flag) {
  if (GDID == 0 || GID == 0 || zsid == 0)
    return;

  PACKET_IZ_ACK_GUILDSTORAGE_CLOSE packet;
  packet.header = HEADER_IZ_ACK_GUILDSTORAGE_CLOSE;
  packet.result = 1;
  packet.GID = GID;
  packet.flag = flag == 1;

  std::pair<bool, unsigned long> permission = g_guildInfoDB.GetGuildStorePermission(GDID);
  if (!permission.first) {
    packet.result = 0;
    CZsvrMgr::GetObj()->Send(zsid, sizeof(packet), reinterpret_cast<const char*>(&packet));
    return;
  }

  if (GID == permission.second)
    g_guildInfoDB.UpdateGuildStorePermission(GDID, 0, 0);
  CZsvrMgr::GetObj()->Send(zsid, sizeof(packet), reinterpret_cast<const char*>(&packet));
}

// OFFSET: 0x00408098
// FUNCTION: fn_00387
void CGuildStorageMgr::OnReqPermission(unsigned long GDID, unsigned long GID, int zsid) {
  CIGuildInfo* guild = CIGuildMgr::GetObj()->SearchGuild(GDID);
  if (guild == NULL) {
    CGuildStorageMgr::GetObj()->PushMessage(MESSAGE_REFUSE_PERMISSION, GID, zsid, 2, 0);
    return;
  }
  if (guild->FindMember(GID) == 0) {
    CGuildStorageMgr::GetObj()->PushMessage(MESSAGE_REFUSE_PERMISSION, GID, zsid, 2, 0);
    return;
  }
  if (guild->GetPosStorageRight(guild->GetGuildPosID(GID)) == 0) {
    CGuildStorageMgr::GetObj()->PushMessage(MESSAGE_ACK_PERMISSION, GID, 0, zsid, 0);
    return;
  }

  std::pair<bool, unsigned long> permission = g_guildInfoDB.GetGuildStorePermission(GDID);
  if (!permission.first) {
    CGuildStorageMgr::GetObj()->PushMessage(MESSAGE_REFUSE_PERMISSION, GID, zsid, 0, 0);
    return;
  }
  if (permission.second != 0 && GID != permission.second) {
    GUILD_MEMBER_INFO member;
    memset(&member, 0, sizeof(member));
    guild->GetMemberInfo(permission.second, &member);
    if (member.AID != 0 && g_userMgr.SearchUser(member.AID, member.GID) != NULL) {
      CGuildStorageMgr::GetObj()->PushMessage(MESSAGE_REFUSE_PERMISSION, GID, zsid, 3, 0);
      return;
    }
  }
  if (!g_guildInfoDB.UpdateGuildStorePermission(GDID, GID, zsid)) {
    CGuildStorageMgr::GetObj()->PushMessage(MESSAGE_REFUSE_PERMISSION, GID, zsid, 0, 0);
    return;
  }
  CGuildStorageMgr::GetObj()->PushMessage(MESSAGE_ACK_PERMISSION, GID, 1, zsid, 0);
}

// OFFSET: 0x004081BE
// FUNCTION: fn_00388
void CGuildStorageMgr::Process() {
  lcResult message = CGuildStorageMgr::GetObj()->PopMessage();
  if (std::get<0>(message) != true)
    return;

  switch (std::get<1>(message)) {
  case MESSAGE_REQ_PERMISSION:
    OnReqPermission(std::get<2>(message), std::get<3>(message), std::get<4>(message));
    break;
  case MESSAGE_ACK_PERMISSION:
    OnAckPermission(std::get<2>(message), std::get<3>(message), std::get<4>(message));
    break;
  case MESSAGE_CLOSE:
    OnClose(std::get<2>(message), std::get<3>(message), std::get<4>(message), std::get<5>(message));
    break;
  case MESSAGE_REFUSE_PERMISSION:
    OnRefusePermission(std::get<2>(message), std::get<3>(message), std::get<4>(message));
    break;
  case MESSAGE_CHECK_PERMISSION:
    OnCheckPermission(std::get<2>(message), std::get<3>(message), std::get<4>(message));
    break;
  }
}

// OFFSET: 0x00408258
// FUNCTION: fn_00389
void CGuildStorageMgr::PushMessage(const unsigned int in_Message, const unsigned int in_Param1, const unsigned int in_Param2, const unsigned int in_Param3,
                                const unsigned int in_Param4) {
  m_Queue.push(lcMessage(in_Message, in_Param1, in_Param2, in_Param3, in_Param4));
}

// OFFSET: 0x0040828C
// FUNCTION: fn_00390
void CGuildStorageMgr::Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam) {
}
