#include <winsock2.h>
#include <windows.h>
#include <malloc.h>
#include <string.h>
#include <new>
#include <tuple>
#include <vector>

#include "RagnarokServer/InterServer/CClanMgr.h"
#include "RagnarokServer/InterServer/UserMgr.h"
#include "RagnarokServer/InterServer/ZSvr/CZsvrMgr.h"

#pragma pack(push, 1)
struct PACKET_IZ_CLAN_MEMBER {
  /* 0000 */ short m_PacketType;
  /* 0002 */ int m_ClanID;
  /* 0006 */ int m_GID;
};
#pragma pack(pop)

static_assert(sizeof(PACKET_IZ_CLAN_MEMBER) == 0xA, "");

struct PACKET_IZ_CLAN_MESSAGE {
  /* 0000 */ short m_PacketType;
  /* 0002 */ short m_PacketLength;
  /* 0004 */ unsigned long m_ClanID;
};

static_assert(sizeof(PACKET_IZ_CLAN_MESSAGE) == 0x8, "");


namespace std {
typedef pair<const unsigned long, list<pair<int, int> > > ClanMembersPair;
typedef _Tree_node<ClanMembersPair, void*> ClanMembersNode;
typedef _Tmap_traits<unsigned long, list<pair<int, int> >, less<unsigned long>, allocator<ClanMembersPair>, 0>
    ClanMembersTraits;
typedef _List_node<pair<int, int>, void*> ClanMemberNode;

// OFFSET: 0x0040F425
// FUNCTION: fn_00666
template <>
_List_alloc<_List_base_types<pair<int, int>, allocator<pair<int, int> > > >::~_List_alloc() noexcept {
  _Freeheadnode(_Myhead());
}

// OFFSET: 0x0040F241
// FUNCTION: fn_00659
template <>
_List_buy<pair<int, int>, allocator<pair<int, int> > >::_List_buy() : _Mybase() {
}

// OFFSET: 0x0040F4E7
// FUNCTION: fn_00669
template <>
list<pair<int, int> >::~list() noexcept {
  _Tidy();
}

// OFFSET: 0x00423253
// FUNCTION: fn_01196
template <>
template <>
ClanMembersNode* _Tree_comp_alloc<ClanMembersTraits>::_Buynode(piecewise_construct_t&& _Piecewise,
                                                               tuple<const unsigned long&>&& _KeyTuple,
                                                               tuple<>&& _ValueTuple) {
  ClanMembersNode* _Pnode = _Buynode0();
  _Pnode->_Color = _Red;
  _Pnode->_Isnil = false;
  _TRY_BEGIN
  _Alnode_traits::construct(_Getal(), addressof(_Pnode->_Myval), _STD forward<piecewise_construct_t>(_Piecewise),
                            _STD forward<tuple<const unsigned long&> >(_KeyTuple),
                            _STD forward<tuple<> >(_ValueTuple));
  _CATCH_ALL
  _Freenode0(_Pnode);
  _RERAISE;
  _CATCH_END
  return (_Pnode);
}

// OFFSET: 0x004232B0
// FUNCTION: fn_01197
template <>
template <>
ClanMemberNode* _List_buy<pair<int, int>, allocator<pair<int, int> > >::_Buynode(ClanMemberNode* _Next,
                                                                                 ClanMemberNode* _Prev,
                                                                                 const pair<int, int>& _Val) {
  ClanMemberNode* _Pnode = this->_Buynode0(_Next, _Prev);
  _Alnode& _Al = this->_Getal();
  _TRY_BEGIN
  _Alnode_traits::construct(_Al, addressof(_Pnode->_Myval), _Val);
  _CATCH_ALL
  _Al.deallocate(_Pnode, 1);
  _RERAISE;
  _CATCH_END
  return (_Pnode);
}

}

// GLOBAL: gl_00142
CClanMgr* CClanMgr::m_cpSelf = NULL;

// OFFSET: 0x004237EF
// FUNCTION: fn_01207
CClanMgr::CClanMgr() : m_bOK(false) {
  m_bOK = true;
}

// OFFSET: 0x00423932
// FUNCTION: fn_01212
CClanMgr::~CClanMgr() {
}

// OFFSET: 0x004239E4
// FUNCTION: fn_01214
void CClanMgr::AddClanMember(int clanID, int AID, int GID) {
  unsigned short memberCount = fn_01223(clanID, AID, GID);
  unsigned short onlineCount = InsertOnlineMember(clanID, AID, GID);

  PACKET_IZ_CLAN_MEMBER packet;
  packet.m_PacketType = 0x2AA8;
  packet.m_ClanID = clanID;
  packet.m_GID = GID;
  int zoneServerID = g_userMgr.SearchZoneServerID(GID, AID);
  CZsvrMgr::GetObj()->Send(zoneServerID, sizeof(packet), reinterpret_cast<const char*>(&packet));
  fn_01231(clanID, onlineCount, memberCount);
}

// OFFSET: 0x00423A6C
// FUNCTION: fn_01215
void CClanMgr::DeleteClanMember(int AID, int clanID, int GID) {
  unsigned short memberCount = RemoveMember(clanID, GID);
  unsigned short onlineCount = RemoveOnlineMember(clanID, GID);

  PACKET_IZ_CLAN_MEMBER packet;
  packet.m_PacketType = 0x2AA9;
  packet.m_ClanID = clanID;
  packet.m_GID = GID;
  int zoneServerID = g_userMgr.SearchZoneServerID(GID, AID);
  CZsvrMgr::GetObj()->Send(zoneServerID, sizeof(packet), reinterpret_cast<const char*>(&packet));
  fn_01231(clanID, onlineCount, memberCount);
}

// OFFSET: 0x00423AEE
// FUNCTION: fn_01216
void CClanMgr::UpdateClanMember(int clanID, int AID, int GID, int type) {
  std::map<unsigned long, std::list<std::pair<int, int>>>& clans = m_ClanMembers;
  if (type == 0) {
    unsigned short onlineCount = InsertOnlineMember(clanID, AID, GID);
    fn_01231(clanID, onlineCount, clans[clanID].size());
  } else if (type == 1) {
    unsigned short onlineCount = RemoveOnlineMember(clanID, GID);
    fn_01231(clanID, onlineCount, clans[clanID].size());
  }
}

// OFFSET: 0x00423B50
// FUNCTION: fn_01217
void CClanMgr::SendClanMessage(unsigned long clanID, int GID, const char* message, int length) {
  if (m_OnlineClanMembers.find(clanID) == m_OnlineClanMembers.end())
    return;

  int packetLength = sizeof(PACKET_IZ_CLAN_MESSAGE) + length;
  PACKET_IZ_CLAN_MESSAGE* packet = static_cast<PACKET_IZ_CLAN_MESSAGE*>(_malloca(packetLength));
  if (packet == NULL)
    return;

  packet->m_PacketType = 0x2AA7;
  packet->m_ClanID = clanID;
  memcpy_s(packet + 1, length, message, length);
  packet->m_PacketLength = packetLength;
  CZsvrMgr::GetObj()->SendAll(packet->m_PacketLength, reinterpret_cast<const char*>(packet));
  _freea(packet);
}

// OFFSET: 0x00423C1C
// FUNCTION: fn_01218
bool CClanMgr::CreateInstance() {
  if (m_cpSelf != NULL)
    return false;

  m_cpSelf = new (std::nothrow) CClanMgr();
  if (m_cpSelf == NULL)
    return false;
  if (m_cpSelf->isOK() && m_cpSelf->fn_01224())
    return true;

  delete m_cpSelf;
  m_cpSelf = NULL;
  return false;
}

// OFFSET: 0x00423CA3
// FUNCTION: fn_01219
unsigned short CClanMgr::RemoveOnlineMember(unsigned long clanID, int GID) {
  std::map<unsigned long, std::list<std::pair<int, int>>>::iterator clan = m_OnlineClanMembers.find(clanID);
  if (clan != m_OnlineClanMembers.end()) {
    std::list<std::pair<int, int>>& members = clan->second;
    for (std::list<std::pair<int, int>>::iterator member = members.begin(); member != members.end(); ++member) {
      if (member->second == GID) {
        members.erase(member);
        break;
      }
    }
    return members.size();
  }
  return 0;
}

// OFFSET: 0x00423CFB
// FUNCTION: fn_01220
unsigned short CClanMgr::RemoveMember(unsigned long clanID, int GID) {
  std::map<unsigned long, std::list<std::pair<int, int>>>::iterator clan = m_ClanMembers.find(clanID);
  if (clan != m_ClanMembers.end()) {
    std::list<std::pair<int, int>>& members = clan->second;
    for (std::list<std::pair<int, int>>::iterator member = members.begin(); member != members.end(); ++member) {
      if (member->second == GID) {
        members.erase(member);
        break;
      }
    }
    return members.size();
  }
  return 0;
}

// OFFSET: 0x00423D53
// FUNCTION: fn_01221
void CClanMgr::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}

// OFFSET: 0x00423D78
// FUNCTION: fn_01222
unsigned short CClanMgr::InsertOnlineMember(unsigned long clanID, int AID, int GID) {
  if (m_ClanMembers.find(clanID) != m_ClanMembers.end()) {
    std::map<unsigned long, std::list<std::pair<int, int>>>::iterator clan = m_OnlineClanMembers.find(clanID);
    if (clan != m_OnlineClanMembers.end()) {
      std::list<std::pair<int, int>>& members = clan->second;
      for (std::list<std::pair<int, int>>::iterator member = members.begin(); member != members.end(); ++member) {
        if (member->second == GID)
          return members.size();
      }
      members.push_back(std::pair<int, int>(AID, GID));
      return members.size();
    }

    m_OnlineClanMembers[clanID].push_back(std::pair<int, int>(AID, GID));
    return m_OnlineClanMembers[clanID].size();
  }
  return 0;
}
