#include <cstring>

#include "RagnarokServer/InterServer/AsyncWork/CAsyncWorkMgr.h"
#include "RagnarokServer/InterServer/Memorial_Dungeon/MemorialDungeonMgr.h"
#include "RagnarokServer/InterServer/PartyAsyncWork/CAsyncWorkDeleteGroup.h"
#include "RagnarokServer/InterServer/PartyAsyncWork/CAsyncWorkDeleteMember.h"
#include "RagnarokServer/InterServer/PartyAsyncWork/CAsyncWorkInsertMember.h"
#include "RagnarokServer/InterServer/PartyAsyncWork/CAsyncWorkUpdateGroupRole.h"
#include "RagnarokServer/InterServer/PartyDB.h"
#include "RagnarokServer/InterServer/PartyMgr.h"
#include "RagnarokServer/InterServer/UserMgr.h"

// OFFSET: 0x0040AB81
// FUNCTION: fn_00482
CPartyMgr::CPartyMgr() {
  CPartyDB::CreateInstance();
  m_maxMemberCount = 12;
}

// OFFSET: 0x0040AD0B
// FUNCTION: fn_00487
CPartyMgr::~CPartyMgr() {
  CPartyDB::DestroyInstance();
}

// OFFSET: 0x0040AE3E
// FUNCTION: fn_00492
BOOL CPartyMgr::DeleteParty(unsigned long partyID) {
  std::map<unsigned long, CParty*>::iterator it = m_parties.find(partyID);
  if (it != m_parties.end()) {
    m_partyPool.Free(it->second);
    m_parties.erase(it);
  }

  NAsyncWorkPtr workPtr(CAsyncWorkMgr::GetObj()->GetRecycleObjectPoolMgr(), CAsyncWorkDeleteGroup::m_cpWorkName);
  CAsyncWorkDeleteGroup* work = static_cast<CAsyncWorkDeleteGroup*>(workPtr.Get());
  if (work != NULL) {
    work->Set(partyID, NULL);
    CAsyncWorkMgr::GetObj()->Request(workPtr);
    return TRUE;
  }
  return FALSE;
}

// OFFSET: 0x0040AEF5
// FUNCTION: fn_00493
bool CPartyMgr::DeleteMember(unsigned long partyID, CUserData* user, int result) {
  if (user == NULL) {
    return false;
  }
  if (partyID != user->m_groupID) {
    return false;
  }

  CParty* party = SearchParty(partyID);
  if (party == NULL) {
    return false;
  }
  if (CMemorialDungeonMgr::GetObj()->Exist(partyID)) {
    return false;
  }

  bool isLastOnline = false;
  if (user->m_AID == party->GetMasterAID()) {
    if (result == 1) {
      return false;
    }
    if (CMemorialDungeonMgr::GetObj()->IsReserved(partyID) == true) {
      return false;
    }
    if (party->GetOnlineMemberCount() == 1) {
      isLastOnline = true;
    }
  }

  NAsyncWorkPtr workPtr(CAsyncWorkMgr::GetObj()->GetRecycleObjectPoolMgr(), CAsyncWorkDeleteMember::m_cpWorkName);
  CAsyncWorkDeleteMember* work = static_cast<CAsyncWorkDeleteMember*>(workPtr.Get());
  if (work != NULL) {
    work->Set(user->m_groupID, user->m_GID, NULL);
    CAsyncWorkMgr::GetObj()->Request(workPtr);
    party->SetExpOption(0, 1);
    party->DeleteMember(user->m_AID, user->m_GID, result);
    CMemorialDungeonMgr::GetObj()->PlayerKick(partyID, user->m_AID, user->m_GID);
    user->m_groupID = 0;
    if (party->GetMemberCount() <= 0 || isLastOnline == true) {
      DeleteParty(partyID);
      CMemorialDungeonMgr::GetObj()->RequestDestroy(partyID);
    }
    return true;
  }
  return false;
}

// OFFSET: 0x0040B03A
// FUNCTION: fn_00494
void CPartyMgr::ExpelMember(unsigned long AID, unsigned long partyID, const char* characterName) {
  CParty* party = SearchParty(partyID);
  if (party == NULL) {
    return;
  }

  unsigned long GID = party->SearchMemberGID(characterName);
  if (GID == 0) {
    return;
  }

  CUserData* user = g_userMgr.SearchUser(AID, GID);
  if (user != NULL) {
    DeleteMember(user->m_groupID, user, 1);
    return;
  }

  NAsyncWorkPtr workPtr(CAsyncWorkMgr::GetObj()->GetRecycleObjectPoolMgr(), CAsyncWorkDeleteMember::m_cpWorkName);
  CAsyncWorkDeleteMember* work = static_cast<CAsyncWorkDeleteMember*>(workPtr.Get());
  if (work != NULL) {
    work->Set(partyID, 0, characterName);
    CAsyncWorkMgr::GetObj()->Request(workPtr);
    party->DeleteMember(AID, GID, 1);
  }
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

// OFFSET: 0x0040B153
// FUNCTION: fn_00496
void CPartyMgr::GetPartyName(unsigned long partyID, char* partyName) {
  CPartyDB::GetObj()->GetGroupName(partyID, partyName);
}

// OFFSET: 0x0040B162
// FUNCTION: fn_00497
unsigned long CPartyMgr::GetMasterAID(unsigned long partyID) {
  CParty* party = SearchParty(partyID);
  if (party == NULL) {
    return 0;
  }

  return party->GetMasterAID();
}

// OFFSET: 0x0040B28C
// FUNCTION: fn_00499
bool CPartyMgr::Init(int partyCount) {
  return m_partyPool.Init(partyCount);
}

// OFFSET: 0x0040B298
// FUNCTION: fn_00500
int CPartyMgr::JoinParty(unsigned long AID, unsigned long partyID) {
  CParty* party = SearchParty(partyID);
  if (party != NULL) {
    if (party->GetMemberCount() >= GetMaxMemberCount()) {
      return 3;
    }
    if (party->IsMember(AID)) {
      return 4;
    }

    CUserData* user = g_userMgr.SearchUser(AID, 0);
    if (user != NULL) {
      CHARINFO_IN_GROUP member;
      member.m_AID = AID;
      member.m_GID = user->m_GID;
      member.m_role = 1;
      memcpy(member.m_characterName, user->m_characterName, sizeof(member.m_characterName));
      user->m_groupID = partyID;
      member.m_state = 0;
      int result = 1;
      if (party->AddMember(&member, 0)) {
        NAsyncWorkPtr workPtr(CAsyncWorkMgr::GetObj()->GetRecycleObjectPoolMgr(), CAsyncWorkInsertMember::m_cpWorkName);
        CAsyncWorkInsertMember* work = static_cast<CAsyncWorkInsertMember*>(workPtr.Get());
        if (work != NULL) {
          work->Set(user->m_GID, AID, partyID, user->m_job, user->m_level, user->m_characterName, member.m_role);
          CAsyncWorkMgr::GetObj()->Request(workPtr);
        } else {
          result = 0;
        }
      }
      return result;
    }
  }
  return 1;
}

// OFFSET: 0x0040B3C0
// FUNCTION: fn_00501
int CPartyMgr::JoinParty(CParty* party, CUserData* user) {
  if (party == NULL) {
    return 3;
  }
  if (user == NULL) {
    return 3;
  }
  if (CMemorialDungeonMgr::GetObj()->Exist(party->GetPartyID())) {
    return 5;
  }
  if (party->GetMemberCount() >= GetMaxMemberCount()) {
    return 1;
  }
  if (party->IsMember(user->m_AID)) {
    return 2;
  }

  CHARINFO_IN_GROUP member = CHARINFO_IN_GROUP();
  member.m_AID = user->m_AID;
  member.m_GID = user->m_GID;
  member.m_job = user->m_job;
  member.m_level = user->m_level;
  member.m_role = 1;
  memcpy(member.m_characterName, user->m_characterName, sizeof(member.m_characterName));
  member.m_state = 0;
  if (!party->AddMember(&member, 0)) {
    return 3;
  }

  NAsyncWorkPtr workPtr(CAsyncWorkMgr::GetObj()->GetRecycleObjectPoolMgr(), CAsyncWorkInsertMember::m_cpWorkName);
  CAsyncWorkInsertMember* work = static_cast<CAsyncWorkInsertMember*>(workPtr.Get());
  if (work != NULL) {
    work->Set(user->m_GID, user->m_AID, party->GetPartyID(), member.m_job, member.m_level, user->m_characterName, member.m_role);
    CAsyncWorkMgr::GetObj()->Request(workPtr);
  }
  user->m_groupID = party->GetPartyID();
  return 4;
}

// OFFSET: 0x0040B516
// FUNCTION: fn_00502
bool CPartyMgr::LeaveParty(unsigned long AID, unsigned long GID) {
  CUserData* user = g_userMgr.SearchUser(AID, GID);
  if (user == NULL) {
    return false;
  }

  return DeleteMember(user->m_groupID, user, 0);
}

// OFFSET: 0x0040B546
// FUNCTION: fn_00503
void CPartyMgr::LoadParty(unsigned long AID, unsigned long partyID) {
  PartyMemberRecord members[30];
  int count = CPartyDB::GetObj()->GetGroupMembers(partyID, members, 30);

  char partyName[24] = "unknown";
  unsigned char itemPickupRule = 0;
  unsigned char itemDivideRule = 0;
  unsigned int expOption = 0;
  CPartyDB::GetObj()->GetGroupInfo(partyID, partyName, &itemPickupRule, &itemDivideRule, &expOption);

  CParty* party = m_partyPool.Alloc();
  if (party == NULL) {
    return;
  }

  party->Init();
  party->SetPartyID(partyID);
  party->SetPartyName(partyName);
  m_parties[partyID] = party;
  party->SetItemRule(itemPickupRule, itemDivideRule);
  party->SetExpOption(expOption, 0);
  for (int i = 0; i < count; i++) {
    const PartyMemberRecord& record = members[i];
    CHARINFO_IN_GROUP member;
    member.m_AID = record.AID;
    member.m_GID = record.GID;
    member.m_role = record.role;
    member.m_job = record.job;
    member.m_level = record.level;
    member.m_state = 1;
    memcpy(member.m_characterName, record.name, sizeof(member.m_characterName));
    if (member.m_AID == AID) {
      member.m_state = 0;
    }
    party->AddMember(&member, 1);
  }
}

// OFFSET: 0x0040B6D7
// FUNCTION: fn_00504
void CPartyMgr::LoginMember(unsigned long AID, unsigned long partyID) {
  CParty* party = SearchParty(partyID);
  if (party != NULL) {
    SendGroupList(AID, partyID);
    party->UpdateMemberState(AID, 0);
    party->CheckExpOption();
  } else {
    LoadParty(AID, partyID);
    SendGroupList(AID, partyID);
  }
}

// OFFSET: 0x0040B726
// FUNCTION: fn_00505
int CPartyMgr::MakeParty(unsigned long AID, unsigned long GID, unsigned long* partyID, const char* partyName, unsigned char itemPickupRule,
                        unsigned char itemDivideRule) {
  int result = CPartyDB::GetObj()->InsertGroup(AID, GID, partyName, itemPickupRule, itemDivideRule);
  CParty* party = m_partyPool.Alloc();
  if (party == NULL) {
    return 1;
  }

  if (result == 0) {
    *partyID = CPartyDB::GetObj()->GetGroupID(partyName);
    if (*partyID == 0) {
      NAsyncWorkPtr workPtr(CAsyncWorkMgr::GetObj()->GetRecycleObjectPoolMgr(), CAsyncWorkDeleteGroup::m_cpWorkName);
      CAsyncWorkDeleteGroup* work = static_cast<CAsyncWorkDeleteGroup*>(workPtr.Get());
      if (work != NULL) {
        work->Set(0, partyName);
        CAsyncWorkMgr::GetObj()->Request(workPtr);
      }
      m_partyPool.Free(party);
      return 1;
    }

    party->Init();
    party->SetPartyID(*partyID);
    party->SetPartyName(partyName);
    party->SetItemRule(itemPickupRule, itemDivideRule);
    m_parties[*partyID] = party;

    CHARINFO_IN_GROUP member;
    member.m_AID = AID;
    member.m_GID = GID;
    member.m_role = 0;
    member.m_state = 0;
    CUserData* user = g_userMgr.SearchUser(AID, GID);
    if (user != NULL) {
      user->m_groupID = *partyID;
      memcpy(member.m_characterName, user->m_characterName, sizeof(member.m_characterName));
      member.m_job = user->m_job;
      member.m_level = user->m_level;
      party->AddMember(&member, 1);

      NAsyncWorkPtr workPtr(CAsyncWorkMgr::GetObj()->GetRecycleObjectPoolMgr(), CAsyncWorkInsertMember::m_cpWorkName);
      CAsyncWorkInsertMember* work = static_cast<CAsyncWorkInsertMember*>(workPtr.Get());
      if (work != NULL) {
        work->Set(GID, AID, *partyID, member.m_job, member.m_level, member.m_characterName, member.m_role);
        CAsyncWorkMgr::GetObj()->Request(workPtr);
      }
    } else {
      DeleteParty(*partyID);
      return 1;
    }
  } else {
    m_partyPool.Free(party);
  }
  return result;
}

// OFFSET: 0x0040B93A
// FUNCTION: fn_00506
void CPartyMgr::SendMemberMapName(unsigned long partyID, unsigned long AID, const char* mapName) {
  CParty* party = SearchParty(partyID);
  if (party != NULL) {
    party->SendMemberMapName(AID, mapName);
  }
}

// OFFSET: 0x0040B95A
// FUNCTION: fn_00507
void CPartyMgr::SendGroupList(unsigned long AID, unsigned long partyID) {
  CParty* party = SearchParty(partyID);
  if (party != NULL) {
    party->SendGroupList(AID);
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
    if (strcmp(partyName, party->GetPartyName()) == 0) {
      return party;
    }
  }

  return NULL;
}

// OFFSET: 0x0040B9F2
// FUNCTION: fn_00510
int CPartyMgr::SearchPartyID(unsigned long GID) {
  return CPartyDB::GetObj()->GetMember(GID);
}

// FOLDED: fn_00432
int CPartyMgr::GetPartyCount() {
  return static_cast<int>(m_parties.size());
}

// OFFSET: 0x0040BA01
// FUNCTION: fn_00511
void CPartyMgr::Broadcast(int serverType, unsigned long partyID, int length, void* data) {
  CParty* party = SearchParty(partyID);
  if (party != NULL) {
    party->SendFixedPacket(serverType, length, data);
  }
}

// OFFSET: 0x0040BA24
// FUNCTION: fn_00512
void CPartyMgr::BroadcastVar(int serverType, unsigned long partyID, int length, void* data) {
  CParty* party = SearchParty(partyID);
  if (party != NULL) {
    party->SendVariablePacket(serverType, length, data);
  }
}

// OFFSET: 0x0040BA47
// FUNCTION: fn_00513
void CPartyMgr::LogoutMember(unsigned long AID, unsigned long partyID) {
  CParty* party = SearchParty(partyID);
  if (party == NULL) {
    return;
  }

  party->UpdateMemberState(AID, 1);
  party->CheckExpOption();
  if (party->GetOnlineMemberCount() > 0) {
    return;
  }

  FreeParty(partyID);
  NAsyncWorkPtr workPtr(CAsyncWorkMgr::GetObj()->GetRecycleObjectPoolMgr(), CAsyncWorkUpdateGroupRole::m_cpWorkName);
  CAsyncWorkUpdateGroupRole* work = static_cast<CAsyncWorkUpdateGroupRole*>(workPtr.Get());
  if (work != NULL) {
    unsigned char itemDivideRule = party->m_itemDivideRule;
    unsigned char itemPickupRule = party->m_itemPickupRule;
    work->Set(partyID, itemPickupRule, itemDivideRule, party->GetExpOption());
    CAsyncWorkMgr::GetObj()->Request(workPtr);
  }
}

