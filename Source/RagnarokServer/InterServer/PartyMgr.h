#pragma once

#include <windows.h>
#include <cstddef>
#include <map>
#include <vector>

#include "RagnarokServer/NetLib/MemoryMgr.h"

class CUserData;

#pragma pack(push, 1)
struct CHARINFO_IN_GROUP {
  /* 0000 */ unsigned long m_AID;
  /* 0004 */ unsigned long m_GID;
  /* 0008 */ char m_characterName[24];
  /* 0020 */ unsigned char m_role;
  /* 0021 */ unsigned char m_state;
  /* 0022 */ short unknown_0022;
  /* 0024 */ short unknown_0024;
};
#pragma pack(pop)

static_assert(sizeof(CHARINFO_IN_GROUP) == 0x26, "");

struct CZSUnknown426 {
  /* 0000 */ int unknown_0000;
  /* 0004 */ short unknown_0004;
};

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

  void fn_00427();
  unsigned long fn_00433();
  void fn_00426(CZSUnknown426 unknown1);
  BOOL fn_00444();
  const char* fn_00435() const;
  unsigned long fn_00436() const;
  void fn_00445(unsigned long AID);
  void fn_00447(int unknown1, int unknown2);
  void fn_00450(int serverType, int length, void* data);
  void fn_00451(int serverType, int length, void* data);
  void fn_00456(int unknown1, char unknown2);
  void fn_00457(unsigned long AID, const char* mapName);
  BOOL fn_00458(unsigned long AID, unsigned char state);
};

static_assert(sizeof(CParty) == 0x58, "");

class CPartyMgr {
private:
  /* 0004 */ std::map<unsigned long, CParty*> m_parties;
  /* 000C */ CMemoryMgr<CParty> m_partyPool;

public:
  /* 0030 */ int m_maxMemberCount;

  CPartyMgr();
  virtual ~CPartyMgr();

  BOOL fn_00492(unsigned long partyID);
  bool fn_00493(unsigned long partyID, CUserData* user, int result);
  void fn_00494(unsigned long AID, unsigned long partyID, const char* characterName);
  BOOL FreeParty(unsigned long partyID);
  void fn_00496(unsigned long partyID, char* partyName);
  unsigned long fn_00497(unsigned long partyID);
  bool Init(int partyCount);
  int fn_00500(unsigned long AID, unsigned long partyID);
  int fn_00501(CParty* party, CUserData* user);
  bool fn_00502(unsigned long AID, unsigned long GID);
  void fn_00503(unsigned long AID, unsigned long partyID);
  void fn_00504(unsigned long AID, unsigned long partyID);
  int fn_00505(unsigned long AID, unsigned long GID, unsigned long* partyID, const char* partyName, unsigned char itemPickupRule,
               unsigned char itemDivideRule);
  void fn_00506(unsigned long partyID, unsigned long AID, const char* mapName);
  void fn_00507(unsigned long AID, unsigned long partyID);
  CParty* SearchParty(unsigned long partyID);
  CParty* SearchPartyByName(const char* partyName);
  int fn_00510(unsigned long GID);
  void fn_00511(int serverType, unsigned long partyID, int length, void* data);
  void fn_00512(int serverType, unsigned long partyID, int length, void* data);
  void fn_00513(unsigned long AID, unsigned long partyID);
};

static_assert(sizeof(CPartyMgr) == 0x34, "");

extern CPartyMgr g_partyMgr;
