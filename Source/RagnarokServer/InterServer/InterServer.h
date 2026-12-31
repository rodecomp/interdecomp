#pragma once

class CExpParameter;

extern CExpParameter g_unknown4e3088;
extern const char* g_interServerConfigFile;
extern int g_maxUserCount;
extern int g_unknown4e2ee0;
extern int g_unknown4e2ee4;

struct FriendInfo;

class CFriendDB {
public:
  virtual ~CFriendDB();

  bool InsertFriend(unsigned long GID, unsigned long friendGID, unsigned long friendAID);
  int DeleteFriend(unsigned long GID, unsigned long friendGID);
  int GetFriends(unsigned long GID, FriendInfo* friends);
  int GetFriendsRebuild(unsigned long GID, FriendInfo* friends);
  void SaveFriend(unsigned long GID, const FriendInfo* friends, int count);
};

extern CFriendDB g_friendDB;
