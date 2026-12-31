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

namespace std {
typedef pair<const unsigned long, CParty*> PartyMgrPair;
typedef _Tmap_traits<unsigned long, CParty*, less<unsigned long>, allocator<PartyMgrPair>, 0> PartyMgrTraits;

// OFFSET: 0x0040AC76
// FUNCTION: fn_00485
template <>
_Tree<PartyMgrTraits>::~_Tree() noexcept {
  _Tidy();
}
}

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
BOOL CPartyMgr::fn_00492(unsigned long partyID) {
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
bool CPartyMgr::fn_00493(unsigned long partyID, CUserData* user, int result) {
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
  if (user->m_AID == party->fn_00436()) {
    if (result == 1) {
      return false;
    }
    if (CMemorialDungeonMgr::GetObj()->fn_01637(partyID) == true) {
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
    party->fn_00456(0, 1);
    party->fn_00429(user->m_AID, user->m_GID, result);
    CMemorialDungeonMgr::GetObj()->fn_01610(partyID, user->m_AID, user->m_GID);
    user->m_groupID = 0;
    if (party->GetMemberCount() <= 0 || isLastOnline == true) {
      fn_00492(partyID);
      CMemorialDungeonMgr::GetObj()->fn_01609(partyID);
    }
    return true;
  }
  return false;
}

// OFFSET: 0x0040B03A
// FUNCTION: fn_00494
void CPartyMgr::fn_00494(unsigned long AID, unsigned long partyID, const char* characterName) {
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
    fn_00493(user->m_groupID, user, 1);
    return;
  }

  NAsyncWorkPtr workPtr(CAsyncWorkMgr::GetObj()->GetRecycleObjectPoolMgr(), CAsyncWorkDeleteMember::m_cpWorkName);
  CAsyncWorkDeleteMember* work = static_cast<CAsyncWorkDeleteMember*>(workPtr.Get());
  if (work != NULL) {
    work->Set(partyID, 0, characterName);
    CAsyncWorkMgr::GetObj()->Request(workPtr);
    party->fn_00429(AID, GID, 1);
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
void CPartyMgr::fn_00496(unsigned long partyID, char* partyName) {
  CPartyDB::GetObj()->GetGroupName(partyID, partyName);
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

// OFFSET: 0x0040B298
// FUNCTION: fn_00500
int CPartyMgr::fn_00500(unsigned long AID, unsigned long partyID) {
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
int CPartyMgr::fn_00501(CParty* party, CUserData* user) {
  if (party == NULL) {
    return 3;
  }
  if (user == NULL) {
    return 3;
  }
  if (CMemorialDungeonMgr::GetObj()->Exist(party->fn_00433())) {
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
    work->Set(user->m_GID, user->m_AID, party->fn_00433(), member.m_job, member.m_level, user->m_characterName, member.m_role);
    CAsyncWorkMgr::GetObj()->Request(workPtr);
  }
  user->m_groupID = party->fn_00433();
  return 4;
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

// OFFSET: 0x0040B546
// FUNCTION: fn_00503
void CPartyMgr::fn_00503(unsigned long AID, unsigned long partyID) {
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
  party->fn_00453(partyID);
  party->SetPartyName(partyName);
  m_parties[partyID] = party;
  party->SetItemRule(itemPickupRule, itemDivideRule);
  party->fn_00456(expOption, 0);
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

// OFFSET: 0x0040B726
// FUNCTION: fn_00505
int CPartyMgr::fn_00505(unsigned long AID, unsigned long GID, unsigned long* partyID, const char* partyName, unsigned char itemPickupRule,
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
    party->fn_00453(*partyID);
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
      fn_00492(*partyID);
      return 1;
    }
  } else {
    m_partyPool.Free(party);
  }
  return result;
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

// OFFSET: 0x0040B9F2
// FUNCTION: fn_00510
int CPartyMgr::fn_00510(unsigned long GID) {
  return CPartyDB::GetObj()->GetMember(GID);
}

// FOLDED: fn_00432
int CPartyMgr::GetPartyCount() {
  return static_cast<int>(m_parties.size());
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

// OFFSET: 0x0040BA47
// FUNCTION: fn_00513
void CPartyMgr::fn_00513(unsigned long AID, unsigned long partyID) {
  CParty* party = SearchParty(partyID);
  if (party == NULL) {
    return;
  }

  party->fn_00458(AID, 1);
  party->fn_00427();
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

namespace std {
using _PartyTree = _Tree<_Tmap_traits<unsigned long, CParty*, less<unsigned long>, allocator<pair<const unsigned long, CParty*>>, false>>;

// OFFSET: 0x0040BB14
// FUNCTION: fn_00514
template <>
void _PartyTree::_Erase(
    _Tree_node<pair<const unsigned long, CParty*>, void*>* _Rootnode) {
  for (_Tree_node<pair<const unsigned long, CParty*>, void*>* _Pnode = _Rootnode; !_Pnode->_Isnil; _Rootnode = _Pnode) {
    _Erase(_Pnode->_Right);
    _Pnode = _Pnode->_Left;
    _Alnode& _Al = this->_Getal();
    _Alnode_traits::destroy(_Al, _STD addressof(_Rootnode->_Myval));
    _Node::_Freenode0(_Al, _Rootnode);
  }
}

// OFFSET: 0x0040BBEA
// FUNCTION: fn_00517
template <>
_PartyTree::iterator _PartyTree::erase(
    const_iterator _Where) {
  auto& _My_data = this->_Get_data();
  const_iterator _Successor = _Where;
  ++_Successor;
  _Nodeptr _Erasednode = _My_data._Extract(_Where);
  _Alnode& _Al = this->_Getal();
  _Alnode_traits::destroy(_Al, _STD addressof(_Erasednode->_Myval));
  _Node::_Freenode0(_Al, _Erasednode);
  return (iterator(_Successor._Ptr, _STD addressof(_My_data)));
}
// OFFSET: 0x0040BB4C
// FUNCTION: fn_00515
template <>
void _PartyTree::clear() noexcept {
  auto& _My_data = this->_Get_data();
  auto _Head = _My_data._Myhead;
  _Erase(_My_data._Root());
  _My_data._Root() = _Head;
  _My_data._Lmost() = _Head;
  _My_data._Rmost() = _Head;
  _My_data._Mysize = 0;
}
// OFFSET: 0x0040BB9D
// FUNCTION: fn_00516
template <>
_PartyTree::iterator _PartyTree::erase(
    const_iterator _First, const_iterator _Last) {
  if (_First == begin() && _Last == end()) {
    clear();
    return (begin());
  } else {
    while (_First != _Last)
      erase(_First++);
    return (iterator(_First._Ptr, _STD addressof(this->_Get_data())));
  }
}
}
