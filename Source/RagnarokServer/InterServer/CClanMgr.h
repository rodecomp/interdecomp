#pragma once

#include <list>
#include <map>
#include <utility>

class CClanMgr {
private:
  static CClanMgr* m_cpSelf;

public:
  static bool CreateInstance();
  static void DestroyInstance();
  // INLINED
  static CClanMgr* GetObj() {
    return m_cpSelf;
  }

private:
  /* 0000 */ bool m_bOK;
  /* 0004 */ std::map<unsigned long, std::list<std::pair<int, int>>> m_ClanMembers;
  /* 000C */ std::map<unsigned long, std::list<std::pair<int, int>>> m_OnlineClanMembers;

  CClanMgr();
  ~CClanMgr();

public:
  // INLINED
  bool isOK() const {
    return m_bOK;
  }
  void AddClanMember(int clanID, int AID, int GID);
  void DeleteClanMember(int AID, int clanID, int GID);
  void UpdateClanMember(int clanID, int AID, int GID, int type);
  void fn_01230(int zoneServerID);
  void SendClanMessage(unsigned long clanID, int GID, const char* message, int length);

private:
  void fn_01226(int GID);
  static void fn_01227(int clanID, int AID, int GID);
  static void fn_01228(int AID, int clanID, int GID);
  void fn_01229(int zoneServerID, int GID);
  static void fn_01231(int clanID, unsigned short onlineCount, unsigned short memberCount);

  unsigned short RemoveOnlineMember(unsigned long clanID, int GID);
  unsigned short RemoveMember(unsigned long clanID, int GID);
  unsigned short InsertOnlineMember(unsigned long clanID, int AID, int GID);
  unsigned short fn_01223(unsigned long clanID, int AID, int GID);
  void fn_01225(int GID);
  bool fn_01224();
};

static_assert(sizeof(CClanMgr) == 0x14, "");
