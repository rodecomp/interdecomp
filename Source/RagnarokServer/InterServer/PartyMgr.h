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

  BOOL DeleteParty(unsigned long partyID);
  bool DeleteMember(unsigned long partyID, CUserData* user, int result);
  void ExpelMember(unsigned long AID, unsigned long partyID, const char* characterName);
  BOOL FreeParty(unsigned long partyID);
  void GetPartyName(unsigned long partyID, char* partyName);
  unsigned long GetMasterAID(unsigned long partyID);
  bool Init(int partyCount);
  int JoinParty(unsigned long AID, unsigned long partyID);
  int JoinParty(CParty* party, CUserData* user);
  bool LeaveParty(unsigned long AID, unsigned long GID);
  void LoadParty(unsigned long AID, unsigned long partyID);
  void LoginMember(unsigned long AID, unsigned long partyID);
  int MakeParty(unsigned long AID, unsigned long GID, unsigned long* partyID, const char* partyName, unsigned char itemPickupRule,
               unsigned char itemDivideRule);
  void SendMemberMapName(unsigned long partyID, unsigned long AID, const char* mapName);
  void SendGroupList(unsigned long AID, unsigned long partyID);
  CParty* SearchParty(unsigned long partyID);
  CParty* SearchPartyByName(const char* partyName);
  int SearchPartyID(unsigned long GID);
  int GetPartyCount();
  void Broadcast(int serverType, unsigned long partyID, int length, void* data);
  void BroadcastVar(int serverType, unsigned long partyID, int length, void* data);
  void LogoutMember(unsigned long AID, unsigned long partyID);
};

static_assert(sizeof(CPartyMgr) == 0x34, "");

extern CPartyMgr g_partyMgr;
