#include <cstring>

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
