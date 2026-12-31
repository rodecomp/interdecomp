#include <cstring>

#include "RagnarokServer/InterServer/PartyMgr.h"
#include "RagnarokServer/InterServer/UserMgr.h"

bool fn_00467();
void fn_00468();

// OFFSET: 0x0040AB81
// FUNCTION: fn_00482
CPartyMgr::CPartyMgr() {
  fn_00467();
  m_maxMemberCount = 12;
}

// OFFSET: 0x0040AD0B
// FUNCTION: fn_00487
CPartyMgr::~CPartyMgr() {
  fn_00468();
}

// OFFSET: 0x0040B104
// FUNCTION: fn_00495
BOOL CPartyMgr::FreeParty(unsigned long partyID) {
  std::map<unsigned long, CParty*>::iterator it = m_parties.find(partyID);
  if (it != m_parties.end()) {
    m_partyPool.Free(it->second);
    m_parties.erase(it);
    return TRUE;
  }

  return FALSE;
}

// OFFSET: 0x0040B162
// FUNCTION: fn_00497
unsigned long CPartyMgr::fn_00497(unsigned long partyID) {
  CParty* party = SearchParty(partyID);
  if (party == NULL) {
    return 0;
  }

  return party->fn_00436();
}

// OFFSET: 0x0040B28C
// FUNCTION: fn_00499
bool CPartyMgr::Init(int partyCount) {
  return m_partyPool.Init(partyCount);
}

// OFFSET: 0x0040B516
// FUNCTION: fn_00502
bool CPartyMgr::fn_00502(unsigned long AID, unsigned long GID) {
  CUserData* user = g_userMgr.SearchUser(AID, GID);
  if (user == NULL) {
    return false;
  }

  return fn_00493(user->m_groupID, user, 0);
}

// OFFSET: 0x0040B6D7
// FUNCTION: fn_00504
void CPartyMgr::fn_00504(unsigned long AID, unsigned long partyID) {
  CParty* party = SearchParty(partyID);
  if (party != NULL) {
    fn_00507(AID, partyID);
    party->fn_00458(AID, 0);
    party->fn_00427();
  } else {
    fn_00503(AID, partyID);
    fn_00507(AID, partyID);
  }
}

// OFFSET: 0x0040B93A
// FUNCTION: fn_00506
void CPartyMgr::fn_00506(unsigned long partyID, unsigned long AID, const char* mapName) {
  CParty* party = SearchParty(partyID);
  if (party != NULL) {
    party->fn_00457(AID, mapName);
  }
}

// OFFSET: 0x0040B95A
// FUNCTION: fn_00507
void CPartyMgr::fn_00507(unsigned long AID, unsigned long partyID) {
  CParty* party = SearchParty(partyID);
  if (party != NULL) {
    party->fn_00445(AID);
  }
}

// OFFSET: 0x0040B977
// FUNCTION: fn_00508
CParty* CPartyMgr::SearchParty(unsigned long partyID) {
  std::map<unsigned long, CParty*>::iterator it = m_parties.find(partyID);
  if (it != m_parties.end()) {
    return it->second;
  }

  return NULL;
}

// OFFSET: 0x0040B9A9
// FUNCTION: fn_00509
CParty* CPartyMgr::SearchPartyByName(const char* partyName) {
  for (std::map<unsigned long, CParty*>::iterator it = m_parties.begin(); it != m_parties.end(); ++it) {
    CParty* party = it->second;
    if (strcmp(partyName, party->fn_00435()) == 0) {
      return party;
    }
  }

  return NULL;
}

// OFFSET: 0x0040BA01
// FUNCTION: fn_00511
void CPartyMgr::fn_00511(int serverType, unsigned long partyID, int length, void* data) {
  CParty* party = SearchParty(partyID);
  if (party != NULL) {
    party->fn_00450(serverType, length, data);
  }
}

// OFFSET: 0x0040BA24
// FUNCTION: fn_00512
void CPartyMgr::fn_00512(int serverType, unsigned long partyID, int length, void* data) {
  CParty* party = SearchParty(partyID);
  if (party != NULL) {
    party->fn_00451(serverType, length, data);
  }
}
