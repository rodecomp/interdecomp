#include <winsock2.h>
#include <windows.h>
#include <string.h>
#include <algorithm>

#include "RagnarokServer/InterServer/AsyncWork/CAsyncWorkMgr.h"
#include "RagnarokServer/InterServer/CEntryQueueMgr.h"
#include "RagnarokServer/InterServer/Party.h"
#include "RagnarokServer/InterServer/PartyAsyncWork/CAsyncWorkUpdateMemberRole.h"
#include "RagnarokServer/InterServer/PartyMgr.h"
#include "RagnarokServer/InterServer/UserMgr.h"
#include "RagnarokServer/InterServer/ZSvr/CZsvrMgr.h"

#pragma pack(push, 1)
struct PACKET_ZS_PARTY_MEMBER {
  /* 0000 */ short header;
  /* 0002 */ unsigned long receiverAID;
  /* 0006 */ unsigned long AID;
  /* 000A */ int role;
  /* 000E */ unsigned char state;
  /* 000F */ short level;
  /* 0011 */ short job;
  /* 0013 */ char partyName[24];
  /* 002B */ char characterName[24];
  /* 0043 */ char mapName[16];
  /* 0053 */ unsigned char itemPickupRule;
  /* 0054 */ unsigned char itemDivideRule;
};

struct PACKET_ZS_PARTY_MEMBER_LEAVE {
  /* 0000 */ short header;
  /* 0002 */ unsigned long receiverAID;
  /* 0006 */ unsigned long AID;
  /* 000A */ char characterName[24];
  /* 0022 */ unsigned char result;
};

struct PARTY_LIST_MEMBER {
  /* 0000 */ unsigned long AID;
  /* 0004 */ char characterName[24];
  /* 001C */ char mapName[16];
  /* 002C */ unsigned char role;
  /* 002D */ unsigned char state;
  /* 002E */ short job;
  /* 0030 */ short level;
};

struct PACKET_ZS_PARTY_LIST {
  enum { MAX_MEMBERS = 30 };

  /* 0000 */ short header;
  /* 0002 */ short length;
  /* 0004 */ unsigned long AID;
  /* 0008 */ unsigned int expOption;
  /* 000C */ char partyName[24];
  /* 0024 */ PARTY_LIST_MEMBER members[MAX_MEMBERS];
};

struct PACKET_ZS_PARTY_EXP_OPTION {
  /* 0000 */ short header;
  /* 0002 */ unsigned long AID;
  /* 0006 */ unsigned long partyID;
  /* 000A */ unsigned int expOption;
};

struct PACKET_ZS_PARTY_CHAT {
  /* 0000 */ short header;
  /* 0002 */ short length;
  /* 0004 */ unsigned long receiverAID;
  /* 0008 */ unsigned long AID;
};

struct PACKET_ZS_PARTY_MASTER {
  /* 0000 */ short header;
  /* 0002 */ unsigned long receiverAID;
  /* 0006 */ unsigned long masterAID;
  /* 000A */ unsigned long newMasterAID;
};

struct PACKET_ZS_PARTY_RELAY {
  /* 0000 */ short header;
  /* 0002 */ unsigned long GID;
  /* 0006 */ unsigned long AID;
};

struct PACKET_ZS_PARTY_RELAY_VARIABLE {
  /* 0000 */ short header;
  /* 0002 */ short length;
  /* 0004 */ unsigned long GID;
  /* 0008 */ unsigned long AID;
};

struct PACKET_IZ_PARTY_OPTION {
  /* 0000 */ short PacketType;
  /* 0002 */ unsigned long AID;
  /* 0006 */ unsigned long partyID;
  /* 000A */ int expOption;
  /* 000E */ unsigned char itemPickupRule;
  /* 000F */ unsigned char itemDivideRule;
};

struct PACKET_IZ_ENTRY_QUEUE_PARTY {
  /* 0000 */ short header;
  /* 0002 */ unsigned short length;
  /* 0004 */ unsigned long AID;
  /* 0008 */ unsigned long GID;
  /* 000C */ char queueName[24];
  /* 0024 */ short entryType;
};
#pragma pack(pop)

static_assert(sizeof(PACKET_ZS_PARTY_MEMBER) == 0x55, "");
static_assert(sizeof(PACKET_ZS_PARTY_MEMBER_LEAVE) == 0x23, "");
static_assert(sizeof(PARTY_LIST_MEMBER) == 0x32, "");
static_assert(sizeof(PACKET_ZS_PARTY_LIST) == 0x600, "");
static_assert(sizeof(PACKET_ZS_PARTY_EXP_OPTION) == 0xE, "");
static_assert(sizeof(PACKET_ZS_PARTY_CHAT) == 0xC, "");
static_assert(sizeof(PACKET_ZS_PARTY_MASTER) == 0xE, "");
static_assert(sizeof(PACKET_IZ_ENTRY_QUEUE_PARTY) == 0x26, "");
static_assert(sizeof(PACKET_IZ_PARTY_OPTION) == 0x10, "");

namespace std {
// OFFSET: 0x00408C88
// FUNCTION: fn_00412
template <>
vector<unsigned char>::vector(size_type _Count, const allocator<unsigned char>& _Al) : _Mybase(_Al) {
  if (_Buy(_Count)) {
    _TRY_BEGIN
    this->_Mylast() = _Udefault(this->_Myfirst(), _Count);
    _CATCH_ALL
    _Tidy();
    _RERAISE;
    _CATCH_END
  }
}
}

struct lcPartyPacketBuffer {
  /* 0000 */ std::vector<unsigned char> m_buffer;

  lcPartyPacketBuffer();
  // OFFSET: 0x00408E44
  // FUNCTION: fn_00417
  ~lcPartyPacketBuffer() {
  }

  // INLINED
  PACKET_IZ_ENTRY_QUEUE_PARTY* GetHeader() {
    return reinterpret_cast<PACKET_IZ_ENTRY_QUEUE_PARTY*>(m_buffer.data());
  }
  // INLINED
  void AddEntry(const ENTRY_QUEUE_MEMBER& entry) {
    const unsigned char* data = reinterpret_cast<const unsigned char*>(&entry);
    m_buffer.insert(m_buffer.end(), data, data + sizeof(entry));
  }
  // INLINED
  size_t GetLength() const {
    return m_buffer.size();
  }
};

// OFFSET: 0x00408C46
// FUNCTION: fn_00411
lcPartyPacketBuffer::lcPartyPacketBuffer() : m_buffer(sizeof(PACKET_IZ_ENTRY_QUEUE_PARTY)) {
  m_buffer.reserve(sizeof(PACKET_IZ_ENTRY_QUEUE_PARTY) + sizeof(ENTRY_QUEUE_MEMBER) * 12);
}

// OFFSET: 0x00408D32
// FUNCTION: fn_00414
ENTRY_QUEUE_MEMBER::ENTRY_QUEUE_MEMBER(unsigned long AID, unsigned long GID, std::string characterName, short job, short level)
    : AID(AID), GID(GID), job(job), level(level) {
  strncpy_s(this->characterName, sizeof(this->characterName), characterName.c_str(), _TRUNCATE);
}

// OFFSET: 0x00408CE4
// FUNCTION: fn_00413
CParty::CParty() {
  m_memberPool.Init(g_partyMgr.m_maxMemberCount + 2);
}

// OFFSET: 0x00408E80
// FUNCTION: fn_00418
CParty::~CParty() {
}

// OFFSET: 0x00408FA0
// FUNCTION: fn_00423
BOOL CParty::AddMember(const CHARINFO_IN_GROUP* memberInfo, int unknown2) {
  CHARINFO_IN_GROUP* member = m_memberPool.Alloc();
  if (SearchMember(memberInfo->m_AID) != NULL)
    DeleteMember(memberInfo->m_AID, memberInfo->m_GID, 0);
  if (member != NULL) {
    memcpy(member, memberInfo, sizeof(CHARINFO_IN_GROUP));
    m_members.push_back(member);

    PACKET_ZS_PARTY_MEMBER packet;
    packet.header = 0x2EF2;
    packet.AID = memberInfo->m_AID;
    packet.state = memberInfo->m_state;
    packet.role = memberInfo->m_role;
    packet.job = memberInfo->m_job;
    packet.level = memberInfo->m_level;
    packet.itemPickupRule = m_itemPickupRule;
    packet.itemDivideRule = m_itemDivideRule;
    memcpy(packet.partyName, m_partyName, sizeof(packet.partyName));
    memcpy(packet.characterName, memberInfo->m_characterName, sizeof(packet.characterName));
    CUserData* user = g_userMgr.SearchUser(memberInfo->m_AID, memberInfo->m_GID);
    if (user != NULL)
      memcpy(packet.mapName, user->m_mapName, sizeof(packet.mapName));
    else
      packet.mapName[0] = 0;
    BroadCast(sizeof(packet), reinterpret_cast<char*>(&packet));
    CheckExpOption();
    return TRUE;
  }
  return FALSE;
}

// OFFSET: 0x0040910E
// FUNCTION: fn_00425
void CParty::BroadCast(int length, char* data) {
  for (std::vector<CHARINFO_IN_GROUP*>::iterator it = m_members.begin(); it != m_members.end(); ++it) {
    if ((*it)->m_state == 0) {
      memcpy(data + 2, &(*it)->m_AID, sizeof((*it)->m_AID));
      g_userMgr.SendToZoneServer((*it)->m_AID, length, data);
    }
  }
}

// OFFSET: 0x00409159
// FUNCTION: fn_00426
void CParty::ChangeOption(PARTY_OPTION option) {
  m_expOption = option.expOption;
  m_itemPickupRule = option.itemRule.pickup;
  m_itemDivideRule = option.itemRule.divide;

  PACKET_IZ_PARTY_OPTION packet;
  for (std::vector<CHARINFO_IN_GROUP*>::iterator it = m_members.begin(); it != m_members.end(); ++it) {
    if ((*it)->m_state == 0) {
      packet.PacketType = 0x29E9;
      packet.AID = (*it)->m_AID;
      packet.partyID = GetPartyID();
      packet.expOption = option.expOption;
      packet.itemPickupRule = option.itemRule.pickup;
      packet.itemDivideRule = option.itemRule.divide;
      g_userMgr.SendToZoneServer((*it)->m_AID, sizeof(packet), (const char*)&packet);
    }
  }
}

// OFFSET: 0x004091E4
// FUNCTION: fn_00427
void CParty::CheckExpOption() {
  if (m_expOption == 1 && !IsValidLevelRange()) {
    SetExpOption(0, 1);
  }
}

// OFFSET: 0x00409202
// FUNCTION: fn_00428
void CParty::DeleteAllMembers() {
  std::vector<CHARINFO_IN_GROUP*>::iterator it = m_members.begin();
  while (it != m_members.end()) {
    memset(*it, 0, sizeof(CHARINFO_IN_GROUP));
    m_memberPool.Free(*it);
    it = m_members.erase(it);
  }
}

// OFFSET: 0x00409241
// FUNCTION: fn_00429
BOOL CParty::DeleteMember(unsigned long AID, unsigned long GID, unsigned char result) {
  for (std::vector<CHARINFO_IN_GROUP*>::iterator it = m_members.begin(); it != m_members.end(); ++it) {
    if ((*it)->m_AID == AID && (*it)->m_GID == GID) {
      PACKET_ZS_PARTY_MEMBER_LEAVE packet;
      packet.header = 0x292A;
      packet.AID = AID;
      memcpy(packet.characterName, (*it)->m_characterName, sizeof(packet.characterName));
      packet.result = result;
      BroadCast(sizeof(packet), reinterpret_cast<char*>(&packet));
      memset(*it, 0, sizeof(CHARINFO_IN_GROUP));
      m_memberPool.Free(*it);
      m_members.erase(it);
      SetExpOption(0, 1);
      return TRUE;
    }
  }
  return FALSE;
}

// OFFSET: 0x0040934A
// FUNCTION: fn_00431
int CParty::GetOnlineMemberCount() {
  int count = 0;
  for (std::vector<CHARINFO_IN_GROUP*>::iterator it = m_members.begin(); it != m_members.end(); ++it) {
    if ((*it)->m_state == 0)
      count++;
  }
  return count;
}

// OFFSET: 0x00409387
// FUNCTION: fn_00432
unsigned int CParty::GetExpOption() {
  return m_expOption;
}

// OFFSET: 0x0040938B
// FUNCTION: fn_00433
unsigned long CParty::GetPartyID() {
  return m_partyID;
}

// OFFSET: 0x0040938F
// FUNCTION: fn_00434
CHARINFO_IN_GROUP* CParty::SearchMember(unsigned long AID) {
  for (std::vector<CHARINFO_IN_GROUP*>::iterator it = m_members.begin(); it != m_members.end(); ++it) {
    if ((*it)->m_AID == AID)
      return *it;
  }
  return NULL;
}

// OFFSET: 0x004093B8
// FUNCTION: fn_00435
const char* CParty::GetPartyName() const {
  return m_partyName;
}

// OFFSET: 0x004093BC
// FUNCTION: fn_00436
unsigned long CParty::GetMasterAID() const {
  for (std::vector<CHARINFO_IN_GROUP*>::const_iterator it = m_members.begin(); it != m_members.end(); ++it) {
    if ((*it)->m_role == 0)
      return (*it)->m_AID;
  }
  return 0;
}

// OFFSET: 0x004093D9
// FUNCTION: fn_00437
int CParty::GetMemberCount() {
  return m_members.size();
}

// OFFSET: 0x004093E3
// FUNCTION: fn_00438
void CParty::GetOnlineMembers(std::list<unsigned long>& GIDs) {
  for (std::vector<CHARINFO_IN_GROUP*>::iterator it = m_members.begin(); it != m_members.end(); ++it) {
    if ((*it)->m_state == 0) {
      CUserData* user = g_userMgr.SearchUser((*it)->m_AID, (*it)->m_GID);
      if (user != NULL)
        GIDs.push_back(user->m_GID);
    }
  }
}

// OFFSET: 0x00409524
// FUNCTION: fn_00440
void CParty::Init() {
  m_partyName[0] = 0;
  m_itemDivideRule = 0;
  m_itemPickupRule = 1;
  m_partyID = 0;
  m_expOption = 0;
  DeleteAllMembers();
}

// OFFSET: 0x00409576
// FUNCTION: fn_00442
bool CParty::IsAnyMemberInBattleField() {
  for (std::vector<CHARINFO_IN_GROUP*>::iterator it = m_members.begin(); it != m_members.end(); ++it) {
    if ((*it)->m_state == 0) {
      CUserData* user = g_userMgr.SearchUser((*it)->m_AID, (*it)->m_GID);
      if (user != NULL) {
        if (CEntryQueueMgr::GetObj()->IsBattleFieldMap(user->m_mapName) == true)
          return true;
      }
    }
  }
  return false;
}

// OFFSET: 0x004095E0
// FUNCTION: fn_00443
BOOL CParty::IsMember(unsigned long AID) {
  for (std::vector<CHARINFO_IN_GROUP*>::iterator it = m_members.begin(); it != m_members.end(); ++it) {
    if ((*it)->m_AID == AID)
      return TRUE;
  }
  return FALSE;
}

// OFFSET: 0x0040960A
// FUNCTION: fn_00444
BOOL CParty::IsValidLevelRange() {
  int maxLevel = 0;
  int minLevel = 1000;
  for (std::vector<CHARINFO_IN_GROUP*>::iterator it = m_members.begin(); it != m_members.end(); ++it) {
    if ((*it)->m_state == 0) {
      CUserData* user = g_userMgr.SearchUser((*it)->m_AID, (*it)->m_GID);
      if (user != NULL) {
        if (user->m_level < minLevel)
          minLevel = user->m_level;
        if (user->m_level > maxLevel)
          maxLevel = user->m_level;
      }
    }
  }
  return maxLevel - minLevel <= 15;
}

// OFFSET: 0x0040966A
// FUNCTION: fn_00445
void CParty::SendGroupList(unsigned long AID) {
  PACKET_ZS_PARTY_LIST packet;
  packet.header = 0x2EF3;
  packet.AID = AID;
  packet.expOption = m_expOption;
  memcpy_s(packet.partyName, sizeof(packet.partyName), m_partyName, sizeof(m_partyName));

  int count = 0;
  for (std::vector<CHARINFO_IN_GROUP*>::iterator it = m_members.begin(); it != m_members.end(); ++it) {
    if (count >= PACKET_ZS_PARTY_LIST::MAX_MEMBERS)
      break;
    CHARINFO_IN_GROUP* member = *it;
    count++;
    PARTY_LIST_MEMBER& info = packet.members[count - 1];
    info.AID = member->m_AID;
    memcpy_s(info.characterName, sizeof(info.characterName), member->m_characterName, sizeof(member->m_characterName));
    info.role = member->m_role;
    info.state = member->m_state;
    info.job = member->m_job;
    info.level = member->m_level;
    if (member->m_state == 0) {
      CUserData* user = g_userMgr.SearchUser(member->m_AID, member->m_GID);
      if (user != NULL) {
        memcpy_s(info.mapName, sizeof(info.mapName), user->m_mapName, sizeof(user->m_mapName));
        info.job = user->m_job;
        info.level = user->m_level;
      } else {
        info.state = 1;
        UpdateMemberState(member->m_AID, 1);
      }
    }
  }

  int length = offsetof(PACKET_ZS_PARTY_LIST, members) + sizeof(PARTY_LIST_MEMBER) * count;
  packet.length = length;
  g_userMgr.SendToZoneServer(AID, length, reinterpret_cast<char*>(&packet));
}

// OFFSET: 0x004097C5
// FUNCTION: fn_00446
void CParty::SendExpOption(unsigned long AID, unsigned int expOption) {
  PACKET_ZS_PARTY_EXP_OPTION packet;
  packet.header = 0x292C;
  packet.AID = AID;
  packet.partyID = GetPartyID();
  packet.expOption = expOption;
  g_userMgr.SendToZoneServer(AID, sizeof(packet), reinterpret_cast<char*>(&packet));
}

// OFFSET: 0x00409813
// FUNCTION: fn_00447
void CParty::ChangeGroupMaster(int masterAID, int newMasterAID) {
  CHARINFO_IN_GROUP* master = NULL;
  CHARINFO_IN_GROUP* newMaster = NULL;
  for (std::vector<CHARINFO_IN_GROUP*>::iterator it = m_members.begin(); it != m_members.end(); ++it) {
    if ((*it)->m_role == 0) {
      if ((*it)->m_AID != masterAID)
        return;
      master = *it;
      break;
    }
  }
  for (std::vector<CHARINFO_IN_GROUP*>::iterator it = m_members.begin(); it != m_members.end(); ++it) {
    if ((*it)->m_AID == newMasterAID) {
      newMaster = *it;
      break;
    }
  }
  if (master != NULL && newMaster != NULL) {
    master->m_role = 1;
    newMaster->m_role = 0;

    NAsyncWorkPtr workPtr(CAsyncWorkMgr::GetObj()->GetRecycleObjectPoolMgr(), CAsyncWorkUpdateMemberRole::m_cpWorkName);
    CAsyncWorkUpdateMemberRole* work = static_cast<CAsyncWorkUpdateMemberRole*>(workPtr.Get());
    if (work != NULL) {
      work->Set(GetPartyID(), master->m_GID, master->m_role, newMaster->m_GID, newMaster->m_role);
      CAsyncWorkMgr::GetObj()->Request(workPtr);
    }

    PACKET_ZS_PARTY_MASTER packet;
    packet.header = 0x2A15;
    packet.masterAID = masterAID;
    packet.newMasterAID = newMasterAID;
    BroadCast(sizeof(packet), reinterpret_cast<char*>(&packet));
  }
}

// OFFSET: 0x00409923
// FUNCTION: fn_00448
void CParty::SendChat(unsigned long AID, int length, const char* text) {
  PACKET_ZS_PARTY_CHAT packet;
  packet.header = 0x292E;
  packet.length = length + sizeof(packet);
  packet.AID = AID;
  for (std::vector<CHARINFO_IN_GROUP*>::iterator it = m_members.begin(); it != m_members.end(); ++it) {
    if ((*it)->m_state == 0) {
      packet.receiverAID = (*it)->m_AID;
      g_userMgr.SendToZoneServer((*it)->m_AID, sizeof(packet), reinterpret_cast<char*>(&packet));
      g_userMgr.SendToZoneServer((*it)->m_AID, length, text);
    }
  }
}

// OFFSET: 0x004099A8
// FUNCTION: fn_00449
unsigned long CParty::SearchMemberGID(const char* characterName) {
  for (std::vector<CHARINFO_IN_GROUP*>::iterator it = m_members.begin(); it != m_members.end(); ++it) {
    if (strcmp((*it)->m_characterName, characterName) == 0)
      return (*it)->m_GID;
  }
  return 0;
}

// OFFSET: 0x004099DF
// FUNCTION: fn_00450
void CParty::SendFixedPacket(int serverType, int length, void* data) {
  PACKET_ZS_PARTY_RELAY* packet = static_cast<PACKET_ZS_PARTY_RELAY*>(data);
  for (std::vector<CHARINFO_IN_GROUP*>::iterator it = m_members.begin(); it != m_members.end(); ++it) {
    CHARINFO_IN_GROUP* member = *it;
    if (member->m_state == 0) {
      packet->GID = member->m_GID;
      packet->AID = member->m_AID;
      g_userMgr.SendToZoneServer(serverType, packet->AID, length, static_cast<char*>(data));
    }
  }
}

// OFFSET: 0x00409A26
// FUNCTION: fn_00451
void CParty::SendVariablePacket(int serverType, int length, void* data) {
  PACKET_ZS_PARTY_RELAY_VARIABLE* packet = static_cast<PACKET_ZS_PARTY_RELAY_VARIABLE*>(data);
  for (std::vector<CHARINFO_IN_GROUP*>::iterator it = m_members.begin(); it != m_members.end(); ++it) {
    CHARINFO_IN_GROUP* member = *it;
    if (member->m_state == 0) {
      packet->GID = member->m_GID;
      packet->AID = member->m_AID;
      g_userMgr.SendToZoneServer(serverType, packet->AID, length, static_cast<char*>(data));
    }
  }
}

// OFFSET: 0x00409A6D
// FUNCTION: fn_00452
void CParty::EnterQueue(int zsid, unsigned long AID, unsigned long GID, std::string queueName, short entryType) {
  lcPartyPacketBuffer packet;
  packet.GetHeader()->header = 0x2A45;
  packet.GetHeader()->AID = AID;
  packet.GetHeader()->GID = GID;
  strncpy_s(packet.GetHeader()->queueName, sizeof(packet.GetHeader()->queueName), queueName.c_str(), _TRUNCATE);
  packet.GetHeader()->entryType = entryType;

  for (std::vector<CHARINFO_IN_GROUP*>::iterator it = m_members.begin(); it != m_members.end(); ++it) {
    CHARINFO_IN_GROUP* member = *it;
    if (member->m_state == 0) {
      CUserData* user = g_userMgr.SearchUser(member->m_AID, member->m_GID);
      if (user != NULL) {
        ENTRY_QUEUE_MEMBER entry(user->m_AID, user->m_GID, user->m_characterName, user->m_job, user->m_level);
        packet.AddEntry(entry);
        CEntryQueueMgr::GetObj()->InsertUser(member->m_GID, member->m_AID, queueName);
      }
    }
  }

  size_t length = packet.GetLength();
  if (length > sizeof(PACKET_IZ_ENTRY_QUEUE_PARTY)) {
    packet.GetHeader()->length = static_cast<unsigned short>(length);
    CZsvrMgr::GetObj()->Send(zsid, packet.GetHeader()->length, reinterpret_cast<const char*>(packet.GetHeader()));
  }
}

// OFFSET: 0x00409BDF
// FUNCTION: fn_00454
void CParty::SetPartyName(const char* partyName) {
  memcpy(m_partyName, partyName, sizeof(m_partyName));
}

// OFFSET: 0x00409BF7
// FUNCTION: fn_00455
void CParty::SetItemRule(unsigned char itemPickupRule, unsigned char itemDivideRule) {
  m_itemPickupRule = itemPickupRule;
  m_itemDivideRule = itemDivideRule;
}

// OFFSET: 0x00409C0A
// FUNCTION: fn_00456
void CParty::SetExpOption(int unknown1, char unknown2) {
  m_expOption = unknown1;
  if (unknown2) {
    for (std::vector<CHARINFO_IN_GROUP*>::iterator it = m_members.begin(); it != m_members.end(); ++it) {
      if ((*it)->m_state == 0)
        SendExpOption((*it)->m_AID, unknown1);
    }
  }
}

// OFFSET: 0x00409C44
// FUNCTION: fn_00457
void CParty::SendMemberMapName(unsigned long AID, const char* mapName) {
  CHARINFO_IN_GROUP* member = SearchMember(AID);
  if (member != NULL) {
    PACKET_ZS_PARTY_MEMBER packet;
    packet.header = 0x2EF2;
    packet.AID = member->m_AID;
    packet.state = member->m_state;
    packet.role = member->m_role;
    packet.job = member->m_job;
    packet.level = member->m_level;
    packet.itemPickupRule = m_itemPickupRule;
    packet.itemDivideRule = m_itemDivideRule;
    memcpy(packet.characterName, member->m_characterName, sizeof(packet.characterName));
    memcpy(packet.partyName, m_partyName, sizeof(packet.partyName));
    memcpy(packet.mapName, mapName, sizeof(packet.mapName));
    BroadCast(sizeof(packet), reinterpret_cast<char*>(&packet));
  }
}

// OFFSET: 0x00409CEB
// FUNCTION: fn_00458
BOOL CParty::UpdateMemberState(unsigned long AID, unsigned char state) {
  CHARINFO_IN_GROUP* member = SearchMember(AID);
  if (member != NULL) {
    member->m_state = state;
    PACKET_ZS_PARTY_MEMBER packet;
    packet.header = 0x2EF2;
    packet.AID = member->m_AID;
    packet.state = member->m_state;
    packet.role = member->m_role;
    packet.job = member->m_job;
    packet.level = member->m_level;
    memcpy(packet.characterName, member->m_characterName, sizeof(packet.characterName));
    memcpy(packet.partyName, m_partyName, sizeof(packet.partyName));
    packet.itemPickupRule = m_itemPickupRule;
    packet.itemDivideRule = m_itemDivideRule;
    CUserData* user = g_userMgr.SearchUser(member->m_AID, member->m_GID);
    if (user != NULL)
      memcpy(packet.mapName, user->m_mapName, sizeof(packet.mapName));
    else
      packet.mapName[0] = 0;
    BroadCast(sizeof(packet), reinterpret_cast<char*>(&packet));
    if (state == 0)
      CheckExpOption();
    return TRUE;
  }
  return FALSE;
}
