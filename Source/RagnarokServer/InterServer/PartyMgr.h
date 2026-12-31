#pragma once

#include <windows.h>
#include <cstddef>
#include <map>

#include "RagnarokServer/InterServer/Party.h"
#include "RagnarokServer/NetLib/MemoryMgr.h"

class CUserData;

class CPartyMgr {
private:
  /* 0004 */ std::map<unsigned long, CParty*> m_parties;
public:
  /* 000C */ CMemoryMgr<CParty> m_partyPool;

public:
  /* 0030 */ int m_maxMemberCount;

  CPartyMgr();
  virtual ~CPartyMgr();

  // INLINED
  int GetMaxMemberCount() const {
    return m_maxMemberCount;
  }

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
  int GetPartyCount();
  void fn_00511(int serverType, unsigned long partyID, int length, void* data);
  void fn_00512(int serverType, unsigned long partyID, int length, void* data);
  void fn_00513(unsigned long AID, unsigned long partyID);
};

static_assert(sizeof(CPartyMgr) == 0x34, "");

extern CPartyMgr g_partyMgr;
