#pragma once

#include <windows.h>
#include <cstddef>
#include <list>
#include <string>
#include <vector>

#include "RagnarokServer/NetLib/MemoryMgr.h"

#pragma pack(push, 1)
struct CHARINFO_IN_GROUP {
  /* 0000 */ unsigned long m_AID;
  /* 0004 */ unsigned long m_GID;
  /* 0008 */ char m_characterName[24];
  /* 0020 */ unsigned char m_role;
  /* 0021 */ unsigned char m_state;
  /* 0022 */ short m_job;
  /* 0024 */ short m_level;
};

struct ENTRY_QUEUE_MEMBER {
  /* 0000 */ unsigned long AID;
  /* 0004 */ unsigned long GID;
  /* 0008 */ char characterName[24];
  /* 0020 */ short job;
  /* 0022 */ short level;

  ENTRY_QUEUE_MEMBER(unsigned long AID, unsigned long GID, std::string characterName, short job, short level);
};

struct PARTY_ITEM_RULE {
  /* 0000 */ unsigned char pickup;
  /* 0001 */ unsigned char divide;
};

struct PARTY_OPTION {
  /* 0000 */ int expOption;
  /* 0004 */ PARTY_ITEM_RULE itemRule;
};
#pragma pack(pop)

static_assert(sizeof(CHARINFO_IN_GROUP) == 0x26, "");
static_assert(sizeof(ENTRY_QUEUE_MEMBER) == 0x24, "");
static_assert(sizeof(PARTY_OPTION) == 6, "");

class CParty {
public:
  /* 0004 */ unsigned long m_partyID;
  /* 0008 */ unsigned int m_expOption;
  /* 000C */ unsigned char m_itemPickupRule;
  /* 000D */ unsigned char m_itemDivideRule;
  /* 000E */ char m_partyName[24];
  /* 0028 */ std::vector<CHARINFO_IN_GROUP*> m_members;
  /* 0034 */ CMemoryMgr<CHARINFO_IN_GROUP> m_memberPool;

  CParty();
  virtual ~CParty();

  BOOL AddMember(const CHARINFO_IN_GROUP* memberInfo, int unused);
  void BroadCast(int length, char* data);
  void ChangeOption(PARTY_OPTION option);
  void CheckExpOption();
  void DeleteAllMembers();
  BOOL DeleteMember(unsigned long AID, unsigned long GID, unsigned char result);
  int GetOnlineMemberCount();
  unsigned int GetExpOption();
  unsigned long GetPartyID();
  CHARINFO_IN_GROUP* SearchMember(unsigned long AID);
  const char* GetPartyName() const;
  unsigned long GetMasterAID() const;
  int GetMemberCount();
  void GetOnlineMembers(std::list<unsigned long>& GIDs);
  void Init();
  bool IsAnyMemberInBattleField();
  BOOL IsMember(unsigned long AID);
  BOOL IsValidLevelRange();
  void SendGroupList(unsigned long AID);
  void SendExpOption(unsigned long AID, unsigned int expOption);
  void ChangeGroupMaster(int masterAID, int newMasterAID);
  void SendChat(unsigned long AID, int length, const char* text);
  unsigned long SearchMemberGID(const char* characterName);
  void SendFixedPacket(int serverType, int length, void* data);
  void SendVariablePacket(int serverType, int length, void* data);
  void EnterQueue(int zsid, unsigned long AID, unsigned long GID, std::string queueName, short entryType);
  void SetPartyID(unsigned long partyID);
  void SetPartyName(const char* partyName);
  void SetItemRule(unsigned char itemPickupRule, unsigned char itemDivideRule);
  void SetExpOption(int expOption, char isBroadcast);
  void SendMemberMapName(unsigned long AID, const char* mapName);
  BOOL UpdateMemberState(unsigned long AID, unsigned char state);
};

static_assert(sizeof(CParty) == 0x58, "");
