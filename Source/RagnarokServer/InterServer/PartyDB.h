#pragma once

struct PartyMemberRecord {
  /* 0000 */ int AID;
  /* 0004 */ int GID;
  /* 0008 */ int field_0008;
  /* 000C */ char name[24];
  /* 0024 */ int role;
  /* 0028 */ int job;
  /* 002C */ int level;
};

static_assert(sizeof(PartyMemberRecord) == 0x30, "");

struct PartyOption {
  /* 0000 */ unsigned int itemPickupRule : 1;
  /* 0000 */ unsigned int itemDivideRule : 1;
  /* 0000 */ unsigned int expOption : 2;
};

class CPartyDB {
private:
  static CPartyDB* m_cpSelf;

public:
  static bool CreateInstance();
  static void DestroyInstance();
  // INLINED
  static CPartyDB* GetObj() {
    return m_cpSelf;
  }

  CPartyDB();
  virtual ~CPartyDB();

  int GetGroupID(const char* groupName);
  void GetGroupInfo(unsigned long groupId, char* groupName, unsigned char* itemPickupRule, unsigned char* itemDivideRule, unsigned int* expOption);
  int GetGroupMembers(unsigned long groupId, PartyMemberRecord* members, int maxCount);
  void GetGroupName(unsigned long groupId, char* groupName);
  int InsertGroup(unsigned long accountId, unsigned long characterId, const char* groupName, unsigned char itemPickupRule, unsigned char itemDivideRule);
  int GetMember(unsigned long characterId);
};

static_assert(sizeof(CPartyDB) == 0x4, "");

extern const char* g_characterDSN;
