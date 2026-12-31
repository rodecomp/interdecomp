#pragma once

struct FriendInfo {
  /* 0000 */ unsigned long AID;
  /* 0004 */ unsigned long GID;
};

static_assert(sizeof(FriendInfo) == 8, "");

class CFriendDB {
public:
  CFriendDB();
  virtual ~CFriendDB();

  bool InsertFriend(unsigned long GID, unsigned long friendGID, unsigned long friendAID);
  int DeleteFriend(unsigned long GID, unsigned long friendGID);
  void DeleteFriends(unsigned long GID);
  int GetFriends(unsigned long GID, FriendInfo* friends);
  int GetFriendsRebuild(unsigned long GID, FriendInfo* friends);
  int MigrateFriends(unsigned long GID, FriendInfo* friends);
  void SaveFriend(unsigned long GID, const FriendInfo* friends, int count);
};

static_assert(sizeof(CFriendDB) == 4, "");

extern CFriendDB g_friendDB;
