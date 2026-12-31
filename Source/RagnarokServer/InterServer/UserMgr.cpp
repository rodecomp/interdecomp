#include <windows.h>
#include <cstring>

#include "RagnarokServer/InterServer/CClanMgr.h"
#include "RagnarokServer/InterServer/FriendDB.h"
#include "RagnarokServer/InterServer/IGuildMgr.h"
#include "RagnarokServer/InterServer/InterServer.h"
#include "RagnarokServer/InterServer/PartyMgr.h"
#include "RagnarokServer/shared/NCriticalErrorLog.h"
#include "RagnarokServer/InterServer/UserMgr.h"

namespace std {
typedef pair<const string, CUserData*> UserNamePair;
typedef _Tree_node<UserNamePair, void*> UserNameNode;
typedef _Tmap_traits<string, CUserData*, less<string>, allocator<UserNamePair>, 0> UserNameTraits;

template <>
template <>
UserNameNode* _Tree<UserNameTraits>::_Lbound(const string& _Keyval) const;

// OFFSET: 0x00408BF5
// FUNCTION: fn_00409
template <>
template <>
UserNameNode* _Tree<UserNameTraits>::_Lbound(const string& _Keyval) const {
  UserNameNode* _Wherenode = this->_Get_data()._Myhead;
  UserNameNode* _Pnode = _Wherenode->_Parent;
  while (!_Pnode->_Isnil) {
    if (_Compare(this->_Key(_Pnode), _Keyval)) {
      _Pnode = _Pnode->_Right;
    } else {
      _Wherenode = _Pnode;
      _Pnode = _Pnode->_Left;
    }
  }
  return (_Wherenode);
}

typedef _Tmap_traits<unsigned long, CUserData*, less<unsigned long>, allocator<pair<const unsigned long, CUserData*> >, 0> UserAIDTraits;

// OFFSET: 0x004295A1
// FUNCTION: fn_01360
template <>
_Tree<UserAIDTraits>::iterator _Tree<UserAIDTraits>::find(const unsigned long& _Keyval) {
  iterator _Where = lower_bound(_Keyval);
  return (_Where == end() || _DEBUG_LT_PRED(this->_Getcomp(), _Keyval, this->_Key(_Where._Ptr)) ? end() : _Where);
}

// OFFSET: 0x004051F4
// FUNCTION: fn_00246
template <>
void deque<CUserData*>::push_back(CUserData* const& _Val) {
  this->_Orphan_all();
  _PUSH_BACK_BEGIN;
  _Alty_traits::construct(this->_Getal(), _Unfancy(this->_Map()[_Block] + _Newoff % _DEQUESIZ), _Val);
  _PUSH_BACK_END;
}
}

#pragma pack(push, 1)
struct PACKET_IZ_ACK_ADD_FRIENDS {
  /* 0000 */ short header;
  /* 0002 */ short result;
  /* 0004 */ unsigned long AID;
  /* 0008 */ unsigned long friendAID;
  /* 000C */ unsigned long friendGID;
  /* 0010 */ char friendName[24];
};

struct PACKET_IZ_ACK_ADD_FRIENDS2 {
  /* 0000 */ short header;
  /* 0002 */ short result;
  /* 0004 */ unsigned long AID;
  /* 0008 */ unsigned long friendAID;
  /* 000C */ unsigned long friendGID;
  /* 0010 */ char friendName[24];
  /* 0028 */ int friendCount;
};

struct PACKET_IZ_DELETE_FRIENDS {
  /* 0000 */ short header;
  /* 0002 */ unsigned long AID;
  /* 0006 */ unsigned long friendAID;
  /* 000A */ unsigned long friendGID;
};

struct PACKET_IZ_FRIENDS_LIST {
  /* 0000 */ short header;
  /* 0002 */ short length;
  /* 0004 */ unsigned long AID;
};

struct PACKET_IZ_ADD_USER {
  /* 0000 */ short header;
  /* 0002 */ int unknown_0002;
  /* 0006 */ unsigned long AID;
  /* 000A */ unsigned long GID;
};

struct PACKET_IZ_ADD_USER_FAIL {
  /* 0000 */ short header;
  /* 0002 */ unsigned long AID;
};

struct PACKET_IZ_FRIENDS_STATE {
  /* 0000 */ short header;
  /* 0002 */ unsigned long AID;
  /* 0006 */ unsigned long friendAID;
  /* 000A */ unsigned long friendGID;
  /* 000E */ unsigned char state;
  /* 000F */ char friendName[24];
};
#pragma pack(pop)

static_assert(sizeof(PACKET_IZ_ACK_ADD_FRIENDS) == 0x28, "");
static_assert(sizeof(PACKET_IZ_ACK_ADD_FRIENDS2) == 0x2C, "");
static_assert(sizeof(PACKET_IZ_DELETE_FRIENDS) == 0x0E, "");
static_assert(sizeof(PACKET_IZ_FRIENDS_LIST) == 0x08, "");
static_assert(sizeof(PACKET_IZ_FRIENDS_STATE) == 0x27, "");
static_assert(sizeof(PACKET_IZ_ADD_USER) == 0x0E, "");
static_assert(sizeof(PACKET_IZ_ADD_USER_FAIL) == 0x06, "");

class CZsvrMgr {
  static CZsvrMgr* m_cpSelf;

public:
  // INLINED
  static CZsvrMgr* GetObj() {
    return m_cpSelf;
  }

  virtual ~CZsvrMgr();

  void fn_00622(short length, const char* data);
  void fn_00634(int zoneServerId, short length, const char* data);
  void fn_00635(int serverId, int zoneServerId, short length, const char* data);
};

// OFFSET: 0x0042878A
// FUNCTION: fn_01328
CUserMgr::CUserMgr() : CRecycleObjMgr<CUserData>(100) {
}

// OFFSET: 0x00428872
// FUNCTION: fn_01330
CUserMgr::~CUserMgr() {
}

// OFFSET: 0x00428928
// FUNCTION: fn_01333
void CUserMgr::fn_01333(unsigned long AID, unsigned long GID, unsigned long friendAID, unsigned long friendGID) {
  CUserData* user = SearchUser(AID, GID);
  if (user == NULL) {
    return;
  }
  CUserData* friendUser = SearchUser(friendAID, friendGID);
  if (friendUser == NULL) {
    return;
  }

  if (g_userMgr.fn_01345(AID, GID, friendGID) == true) {
    SendAddFriendResult(user->m_zoneServerID, AID, 6, friendAID, friendGID, friendUser->m_characterName);
    return;
  }
  if (user->m_friendCount >= CUserData::MAX_FRIENDS) {
    SendAddFriendResult(user->m_zoneServerID, AID, 2, friendAID, friendGID, friendUser->m_characterName);
    SendAddFriendResult(friendUser->m_zoneServerID, friendAID, 3, AID, GID, user->m_characterName);
    return;
  }
  if (friendUser->m_friendCount >= CUserData::MAX_FRIENDS) {
    SendAddFriendResult(user->m_zoneServerID, AID, 3, friendAID, friendGID, friendUser->m_characterName);
    SendAddFriendResult(friendUser->m_zoneServerID, friendAID, 2, AID, GID, user->m_characterName);
    return;
  }

  AddFriend(friendAID, friendGID, friendUser->m_characterName, user->m_friends, user->m_friendCount);
  g_friendDB.InsertFriend(GID, friendGID, friendAID);
  AddFriend(AID, GID, user->m_characterName, friendUser->m_friends, friendUser->m_friendCount);
  g_friendDB.InsertFriend(friendGID, GID, AID);
  SendAddFriendResult(user->m_zoneServerID, AID, 0, friendAID, friendGID, friendUser->m_characterName, user->m_friendCount);
  SendAddFriendResult(friendUser->m_zoneServerID, friendAID, 0, AID, GID, user->m_characterName, friendUser->m_friendCount);
}

// OFFSET: 0x00428A92
// FUNCTION: fn_01334
BOOL CUserMgr::AddFriend(unsigned long AID, unsigned long GID, const char* characterName, FriendInfo* friends, int& friendCount) {
  if (friendCount < 0) {
    return FALSE;
  }
  if (friendCount >= CUserData::MAX_FRIENDS) {
    return FALSE;
  }

  friends[friendCount].AID = AID;
  friends[friendCount].GID = GID;
  ++friendCount;
  return TRUE;
}

// OFFSET: 0x00428AC4
// FUNCTION: fn_01335
BOOL CUserMgr::fn_01335(int zoneServerID, const CUserData* user) {
  std::map<unsigned long, CUserData*>::iterator it = m_usersByAID.find(user->m_AID);
  if (it != m_usersByAID.end()) {
    PACKET_IZ_ADD_USER_FAIL packet;
    packet.header = 0x29B1;
    packet.AID = user->m_AID;
    CZsvrMgr::GetObj()->fn_00622(sizeof(packet), reinterpret_cast<const char*>(&packet));
    CUserData* existing = it->second;
    fn_01339(existing->m_zoneServerID, existing->m_characterName);
    return FALSE;
  }

  CUserData* newUser = AllocUser();
  if (newUser == NULL) {
    PACKET_IZ_ADD_USER_FAIL packet;
    packet.header = 0x29B1;
    packet.AID = user->m_AID;
    CZsvrMgr::GetObj()->fn_00634(zoneServerID, sizeof(packet), reinterpret_cast<const char*>(&packet));
    NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\usermgr.cpp", 155,
                                          "CUserMgr::AddUser() -> AllocUser");
    return FALSE;
  }

  memcpy(newUser, user, sizeof(CUserData));
  m_usersByName[newUser->m_characterName] = newUser;
  m_usersByAID[newUser->m_AID] = newUser;
  CIGuildMgr::GetObj()->EnterMember(zoneServerID, newUser->m_GID, newUser->m_AID);

  PACKET_IZ_ADD_USER packet;
  packet.header = 0x29B2;
  packet.unknown_0002 = 0;
  packet.AID = user->m_AID;
  packet.GID = user->m_GID;
  CZsvrMgr::GetObj()->fn_00634(zoneServerID, sizeof(packet), reinterpret_cast<const char*>(&packet));

  int userCount = GetUserCount();
  if (g_maxUserCount < userCount) {
    g_maxUserCount = userCount;
  }

  unsigned long partyID = g_partyMgr.fn_00510(user->m_GID);
  if (partyID != 0) {
    g_partyMgr.fn_00504(user->m_AID, partyID);
    CParty* party = g_partyMgr.SearchParty(partyID);
    if (party != NULL) {
      party->SendExpOption(newUser->m_AID, party->GetExpOption());
    }
    newUser->m_groupID = partyID;
  }

  CClanMgr::GetObj()->fn_01225(newUser->m_GID);

  newUser->m_friendCount = 0;
  newUser->m_friendCount = g_friendDB.GetFriendsRebuild(newUser->m_GID, newUser->m_friends);
  if (newUser->m_friendCount > 0) {
    SendFriendList(newUser->m_zoneServerID, newUser->m_AID, newUser->m_friends, newUser->m_friendCount);
    for (int i = 0; i < newUser->m_friendCount; ++i) {
      CUserData* friendUser = SearchUser(newUser->m_friends[i].AID, newUser->m_friends[i].GID);
      if (friendUser != NULL) {
        SendFriendState(newUser->m_zoneServerID, newUser->m_AID, friendUser->m_AID, friendUser->m_GID, 0, friendUser->m_characterName);
        SendFriendState(friendUser->m_zoneServerID, friendUser->m_AID, newUser->m_AID, newUser->m_GID, 0, newUser->m_characterName);
      }
    }
  }
  return TRUE;
}

// OFFSET: 0x00428D94
// FUNCTION: fn_04770
CUserData* CUserMgr::AllocUser() {
  return Alloc();
}

// OFFSET: 0x00428D99
// FUNCTION: fn_01337
void CUserMgr::fn_01337(unsigned long AID, unsigned long friendAID, unsigned long friendGID) {
  CUserData* user = SearchUser(AID, 0);
  CUserData* friendUser = SearchUser(friendAID, friendGID);
  if (user == NULL) {
    return;
  }

  g_friendDB.DeleteFriend(user->m_GID, friendGID);
  DeleteFriend(friendAID, friendGID, user->m_friends, user->m_friendCount);
  SendDeleteFriend(user->m_zoneServerID, user->m_AID, friendAID, friendGID);

  if (g_friendDB.DeleteFriend(friendGID, user->m_GID) == 0) {
    FriendInfo friends[CUserData::MAX_FRIENDS];
    memset(friends, 0, sizeof(friends));
    int friendCount = g_friendDB.GetFriends(friendGID, friends);
    if (friendCount > CUserData::MAX_FRIENDS) {
      friendCount = CUserData::MAX_FRIENDS;
    }
    DeleteFriend(user->m_AID, user->m_GID, friends, friendCount);
    g_friendDB.SaveFriend(friendGID, friends, friendCount);
  }

  if (friendUser != NULL) {
    DeleteFriend(user->m_AID, user->m_GID, friendUser->m_friends, friendUser->m_friendCount);
    SendDeleteFriend(friendUser->m_zoneServerID, friendAID, user->m_AID, user->m_GID);
  }
}

// OFFSET: 0x00428EFC
// FUNCTION: fn_01338
void CUserMgr::DeleteFriend(unsigned long AID, unsigned long GID, FriendInfo* friends, int& friendCount) {
  if (friendCount > CUserData::MAX_FRIENDS) {
    friendCount = CUserData::MAX_FRIENDS;
  }

  for (int i = 0; i < friendCount; ++i) {
    if (friends[i].AID == AID && friends[i].GID == GID) {
      if (i + 1 < CUserData::MAX_FRIENDS) {
        memmove(&friends[i], &friends[i + 1], sizeof(FriendInfo) * (friendCount - i - 1));
      }
      --friendCount;
      break;
    }
  }
}

// OFFSET: 0x00428F63
// FUNCTION: fn_01339
void CUserMgr::fn_01339(int zoneServerID, const char* characterName) {
  unsigned long AID;
  std::map<std::string, CUserData*>::iterator it;
  if ((it = m_usersByName.find(characterName)) != m_usersByName.end()) {
    CUserData* user = it->second;
    if (user == NULL || user->m_zoneServerID != zoneServerID) {
      return;
    }
    for (int i = 0; i < user->m_friendCount; ++i) {
      CUserData* friendUser = SearchUser(user->m_friends[i].AID, user->m_friends[i].GID);
      if (friendUser != NULL) {
        SendFriendState(friendUser->m_zoneServerID, friendUser->m_AID, user->m_AID, user->m_GID, 1, user->m_characterName);
      }
    }
    AID = it->second->m_AID;
    unsigned long groupID = it->second->m_groupID;
    CIGuildMgr::m_cpSelf->fn_01055(zoneServerID, AID, it->second->m_GID);
    FreeUser(it->second);
    m_usersByName.erase(it);
    g_partyMgr.fn_00513(AID, groupID);
  }

  std::map<unsigned long, CUserData*>::iterator itAID = m_usersByAID.find(AID);
  if (itAID != m_usersByAID.end()) {
    m_usersByAID.erase(itAID);
  }
}

// OFFSET: 0x004290C5
// FUNCTION: fn_01341
void CUserMgr::FreeUser(CUserData* user) {
  Free(user);
}

// OFFSET: 0x004290CE
// FUNCTION: fn_01342
int CUserMgr::GetFreeUserCount() {
  return static_cast<unsigned short>(m_freeObjects.size());
}

// OFFSET: 0x004290D3
// FUNCTION: fn_01343
int CUserMgr::GetUserCount() {
  return m_usersByName.size();
}

// OFFSET: 0x004290D7
// FUNCTION: fn_01344
void CUserData::Init() {
  m_AID = 0;
  m_GID = 0;
  m_zoneServerID = 0;
  m_groupID = 0;
  m_sex = 0;
  m_unknown0014 = 0;
  m_level = 0;
  m_job = 0;
  m_head = 0;
  m_headPalette = 0;
  m_friendCount = 0;
  SecureZeroMemory(m_accountName, sizeof(m_accountName));
  SecureZeroMemory(m_characterName, sizeof(m_characterName));
  SecureZeroMemory(m_mapName, sizeof(m_mapName));
  SecureZeroMemory(m_friends, sizeof(m_friends));
}

// OFFSET: 0x00429137
// FUNCTION: fn_01345
bool CUserMgr::fn_01345(unsigned long AID, unsigned long GID, unsigned long friendGID) {
  CUserData* user = g_userMgr.SearchUser(AID, GID);
  if (user == NULL) {
    return true;
  }
  for (int i = 0; i < user->m_friendCount; ++i) {
    if (friendGID == user->m_friends[i].GID) {
      return true;
    }
  }
  return false;
}

// OFFSET: 0x00429178
// FUNCTION: fn_01346
void CUserMgr::fn_01346(int zoneServerID, unsigned long AID, unsigned long GID, const char* characterName) {
  g_userMgr.fn_01339(zoneServerID, characterName);
}

// OFFSET: 0x0042918F
// FUNCTION: fn_01347
CUserData* CUserMgr::SearchUser(unsigned long AID, unsigned long GID) {
  std::map<unsigned long, CUserData*>::iterator it = m_usersByAID.find(AID);
  if (it != m_usersByAID.end()) {
    CUserData* user = it->second;
    if (GID == 0) {
      return user;
    }
    if (user != NULL && user->m_GID == GID) {
      return user;
    }
  }
  return NULL;
}

// OFFSET: 0x004291CD
// FUNCTION: fn_01348
CUserData* CUserMgr::SearchUserByAccountName(const char* accountName, unsigned long GID) {
  for (std::map<std::string, CUserData*>::iterator it = m_usersByName.begin(); it != m_usersByName.end(); ++it) {
    if (strcmp(it->second->m_accountName, accountName) == 0) {
      if (GID == 0) {
        return it->second;
      }
      if (it->second == NULL) {
        return NULL;
      }
      if (it->second->m_GID == GID) {
        return it->second;
      }
    }
  }
  return NULL;
}

// OFFSET: 0x00429228
// FUNCTION: fn_01349
CUserData* CUserMgr::SearchUserByName(const char* characterName, unsigned long GID) {
  std::map<std::string, CUserData*>::iterator it;
  if ((it = m_usersByName.find(characterName)) != m_usersByName.end()) {
    CUserData* user = it->second;
    if (GID == 0) {
      return user;
    }
    if (user != NULL && user->m_GID == GID) {
      return user;
    }
  }
  return NULL;
}

// OFFSET: 0x00429288
// FUNCTION: fn_01350
int CUserMgr::SearchZoneServerID(unsigned long AID) {
  std::map<unsigned long, CUserData*>::iterator it = m_usersByAID.find(AID);
  if (it != m_usersByAID.end()) {
    return it->second->m_zoneServerID;
  }
  return 0;
}

// OFFSET: 0x004292BB
// FUNCTION: fn_01351
int CUserMgr::SearchZoneServerID(unsigned long GID, unsigned long AID) {
  std::map<unsigned long, CUserData*>::iterator it = m_usersByAID.find(AID);
  if (it != m_usersByAID.end()) {
    CUserData* user = it->second;
    if (user->m_GID == GID) {
      return user->m_zoneServerID;
    }
  }
  return 0;
}

// OFFSET: 0x004292F6
// FUNCTION: fn_01352
int CUserMgr::SearchZoneServerID(const char* characterName, unsigned long* AID) {
  std::map<std::string, CUserData*>::iterator it;
  if ((it = m_usersByName.find(characterName)) != m_usersByName.end()) {
    *AID = it->second->m_AID;
    return it->second->m_zoneServerID;
  }
  return -1;
}

// OFFSET: 0x00429356
// FUNCTION: fn_01353
void CUserMgr::SendAddFriendResult(int zoneServerID, unsigned long AID, short result, unsigned long friendAID, unsigned long friendGID,
                                   const char* friendName) {
  PACKET_IZ_ACK_ADD_FRIENDS packet;
  packet.header = 0x299C;
  packet.result = result;
  packet.AID = AID;
  packet.friendAID = friendAID;
  packet.friendGID = friendGID;
  memcpy(packet.friendName, friendName, sizeof(packet.friendName));
  CZsvrMgr::GetObj()->fn_00634(zoneServerID, sizeof(packet), reinterpret_cast<const char*>(&packet));
}

// OFFSET: 0x004293BD
// FUNCTION: fn_01354
void CUserMgr::SendAddFriendResult(int zoneServerID, unsigned long AID, short result, unsigned long friendAID, unsigned long friendGID,
                                   const char* friendName, int friendCount) {
  PACKET_IZ_ACK_ADD_FRIENDS2 packet;
  packet.header = 0x2EED;
  packet.result = result;
  packet.AID = AID;
  packet.friendAID = friendAID;
  packet.friendGID = friendGID;
  memcpy(packet.friendName, friendName, sizeof(packet.friendName));
  packet.friendCount = friendCount;
  CZsvrMgr::GetObj()->fn_00634(zoneServerID, sizeof(packet), reinterpret_cast<const char*>(&packet));
}

// OFFSET: 0x0042942A
// FUNCTION: fn_01355
void CUserMgr::SendDeleteFriend(int zoneServerID, unsigned long AID, unsigned long friendAID, unsigned long friendGID) {
  PACKET_IZ_DELETE_FRIENDS packet;
  packet.header = 0x299E;
  packet.AID = AID;
  packet.friendAID = friendAID;
  packet.friendGID = friendGID;
  CZsvrMgr::GetObj()->fn_00634(zoneServerID, sizeof(packet), reinterpret_cast<const char*>(&packet));
}

// OFFSET: 0x00429477
// FUNCTION: fn_01356
void CUserMgr::SendFriendList(int zoneServerID, unsigned long AID, const FriendInfo* friends, int friendCount) {
  PACKET_IZ_FRIENDS_LIST packet;
  packet.header = 0x2999;
  packet.length = sizeof(packet) + sizeof(FriendInfo) * friendCount;
  packet.AID = AID;
  CZsvrMgr::GetObj()->fn_00634(zoneServerID, sizeof(packet), reinterpret_cast<const char*>(&packet));
  CZsvrMgr::GetObj()->fn_00634(zoneServerID, sizeof(FriendInfo) * friendCount, reinterpret_cast<const char*>(friends));
}

// OFFSET: 0x004294C4
// FUNCTION: fn_01357
void CUserMgr::SendFriendState(int zoneServerID, unsigned long AID, unsigned long friendAID, unsigned long friendGID, unsigned char state,
                               const char* friendName) {
  PACKET_IZ_FRIENDS_STATE packet = {};
  packet.header = 0x299A;
  packet.AID = AID;
  packet.friendAID = friendAID;
  packet.friendGID = friendGID;
  packet.state = state;
  memcpy_s(packet.friendName, sizeof(packet.friendName), friendName, sizeof(packet.friendName));
  CZsvrMgr::GetObj()->fn_00634(zoneServerID, sizeof(packet), reinterpret_cast<const char*>(&packet));
}

// OFFSET: 0x0042955C
// FUNCTION: fn_01358
void CUserMgr::SendToZoneServer(int serverID, unsigned long AID, short length, const char* data) {
  int zoneServerID = SearchZoneServerID(AID);
  CZsvrMgr::GetObj()->fn_00635(serverID, zoneServerID, length, data);
}

// OFFSET: 0x00429580
// FUNCTION: fn_01359
void CUserMgr::SendToZoneServer(unsigned long AID, short length, const char* data) {
  int zoneServerID = SearchZoneServerID(AID);
  CZsvrMgr::GetObj()->fn_00634(zoneServerID, length, data);
}
