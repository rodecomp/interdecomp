#pragma once

#include <windows.h>
#include <cstddef>
#include <deque>
#include <map>
#include <new>
#include <set>
#include <string>

struct FriendInfo {
  /* 0000 */ unsigned long AID;
  /* 0004 */ unsigned long GID;
};

static_assert(sizeof(FriendInfo) == 8, "");

#pragma pack(push, 1)
class CUserData {
public:
  enum { MAX_FRIENDS = 40 };

  /* 0000 */ unsigned long m_AID;
  /* 0004 */ unsigned long m_GID;
  /* 0008 */ int m_zoneServerID;
  /* 000C */ unsigned long m_groupID;
  /* 0010 */ int m_sex;
  /* 0014 */ short m_unknown0014;
  /* 0016 */ short m_level;
  /* 0018 */ short m_job;
  /* 001A */ short m_head;
  /* 001C */ short m_headPalette;
  /* 001E */ char m_accountName[24];
  /* 0036 */ char m_characterName[24];
  /* 004E */ char m_mapName[16];
  /* 005E */ FriendInfo m_friends[MAX_FRIENDS];
  /* 019E */ int m_friendCount;

  // INLINED
  CUserData() {
  }

  void Init();
};
#pragma pack(pop)

static_assert(sizeof(CUserData) == 0x1A2, "");

template <class T> class CRecycleObjMgr {
protected:
  /* 0004 */ std::deque<T*> m_freeObjects;
  /* 0018 */ std::set<T*> m_objects;
  /* 0020 */ size_t m_recycleCount;

public:
  CRecycleObjMgr(size_t recycleCount);
  virtual ~CRecycleObjMgr();

  T* Alloc();
  void Free(T* object);
};

// OFFSET: 0x00428741
// FUNCTION: fn_01327
template <class T> CRecycleObjMgr<T>::CRecycleObjMgr(size_t recycleCount) : m_recycleCount(recycleCount) {
}

// OFFSET: 0x004287CC
// FUNCTION: fn_01329
template <class T> CRecycleObjMgr<T>::~CRecycleObjMgr() {
  for (typename std::set<T*>::iterator it = m_objects.begin(); it != m_objects.end(); ++it) {
    if (*it != NULL) {
      delete *it;
    }
  }

  m_objects.clear();
  m_freeObjects.clear();
}

// OFFSET: 0x00428D13
// FUNCTION: fn_01336
template <class T> T* CRecycleObjMgr<T>::Alloc() {
  T* object;
  if (m_freeObjects.empty() || m_freeObjects.size() < m_recycleCount) {
    object = new (std::nothrow) T;
    if (object == NULL) {
      return NULL;
    }
    m_objects.insert(object);
  } else {
    object = m_freeObjects.front();
    m_freeObjects.pop_front();
  }

  object->Init();
  return object;
}

// OFFSET: 0x0042908C
// FUNCTION: fn_01340
template <class T> void CRecycleObjMgr<T>::Free(T* object) {
  if (m_objects.end() != m_objects.find(object)) {
    m_freeObjects.push_back(object);
  }
}

class CUserMgr : public CRecycleObjMgr<CUserData> {
private:
  /* 0024 */ std::map<std::string, CUserData*> m_usersByName;
  /* 002C */ std::map<unsigned long, CUserData*> m_usersByAID;

public:
  CUserMgr();
  virtual ~CUserMgr();

  void fn_01333(unsigned long AID, unsigned long GID, unsigned long friendAID, unsigned long friendGID);
  BOOL AddFriend(unsigned long AID, unsigned long GID, const char* characterName, FriendInfo* friends, int& friendCount);
  BOOL fn_01335(int zoneServerID, const CUserData* user);
  CUserData* AllocUser();
  void fn_01337(unsigned long AID, unsigned long friendAID, unsigned long friendGID);
  void DeleteFriend(unsigned long AID, unsigned long GID, FriendInfo* friends, int& friendCount);
  void fn_01339(int zoneServerID, const char* characterName);
  void FreeUser(CUserData* user);
  int GetFreeUserCount();
  int GetUserCount();
  bool fn_01345(unsigned long AID, unsigned long GID, unsigned long friendGID);
  void fn_01346(int zoneServerID, unsigned long AID, unsigned long GID, const char* characterName);
  CUserData* SearchUser(unsigned long AID, unsigned long GID);
  CUserData* SearchUserByAccountName(const char* accountName, unsigned long GID);
  CUserData* SearchUserByName(const char* characterName, unsigned long GID);
  int SearchZoneServerID(unsigned long AID);
  int SearchZoneServerID(unsigned long GID, unsigned long AID);
  int SearchZoneServerID(const char* characterName, unsigned long* AID);
  void fn_00784(int zoneServerID, short result, unsigned long AID, unsigned long friendAID, unsigned long friendGID, const char* friendName);
  void SendAddFriendResult(int zoneServerID, unsigned long AID, short result, unsigned long friendAID, unsigned long friendGID, const char* friendName);
  void SendAddFriendResult(int zoneServerID, unsigned long AID, short result, unsigned long friendAID, unsigned long friendGID, const char* friendName,
                           int friendCount);
  void SendDeleteFriend(int zoneServerID, unsigned long AID, unsigned long friendAID, unsigned long friendGID);
  void SendFriendList(int zoneServerID, unsigned long AID, const FriendInfo* friends, int friendCount);
  void SendFriendState(int zoneServerID, unsigned long AID, unsigned long friendAID, unsigned long friendGID, unsigned char state, const char* friendName);
  void SendToZoneServer(int serverID, unsigned long AID, short length, const char* data);
  void SendToZoneServer(unsigned long AID, short length, const char* data);
};

static_assert(sizeof(CUserMgr) == 0x34, "");

extern CUserMgr g_userMgr;
