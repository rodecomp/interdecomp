#include <winsock2.h>
#include <windows.h>
#include <string.h>
#include <new>

#include "RagnarokServer/InterServer/CEntryQueueMgr.h"
#include "RagnarokServer/InterServer/UserMgr.h"
#include "RagnarokServer/InterServer/ZSvr/CZsvrMgr.h"


namespace std {
typedef pair<const unsigned long, pair<unsigned long, string> > EntryQueueUserPair;
typedef _Tmap_traits<unsigned long, pair<unsigned long, string>, less<unsigned long>, allocator<EntryQueueUserPair>, false>
    EntryQueueUserTraits;
typedef _Tset_traits<string, less<string>, allocator<string>, false> BattleFieldMapTraits;

template <>
_Tree<EntryQueueUserTraits>::~_Tree() noexcept;
template <>
_Tree<BattleFieldMapTraits>::~_Tree() noexcept;
template <>
_Tree_comp_alloc<EntryQueueUserTraits>::~_Tree_comp_alloc() noexcept;
template <>
_Tree_comp_alloc<BattleFieldMapTraits>::~_Tree_comp_alloc() noexcept;

// OFFSET: 0x004226E3
// FUNCTION: fn_01163
template <>
_Tree<EntryQueueUserTraits>::~_Tree() noexcept {
  _Tidy();
}

// OFFSET: 0x0042273C
// FUNCTION: fn_01164
template <>
_Tree<BattleFieldMapTraits>::~_Tree() noexcept {
  _Tidy();
}

// OFFSET: 0x00422795
// FUNCTION: fn_01165
template <>
_Tree_comp_alloc<EntryQueueUserTraits>::~_Tree_comp_alloc() noexcept {
  _Freeheadnode(_Get_data()._Myhead);
}

// OFFSET: 0x004227CF
// FUNCTION: fn_01166
template <>
_Tree_comp_alloc<BattleFieldMapTraits>::~_Tree_comp_alloc() noexcept {
  _Freeheadnode(_Get_data()._Myhead);
}

}

#pragma pack(push, 1)
struct PACKET_IZ_ENTRY_QUEUE_RESULT {
  /* 0000 */ short m_PacketType;
  /* 0002 */ unsigned long m_GID;
  /* 0006 */ char m_Result;
  /* 0007 */ char m_QueueName[24];
};

struct PACKET_IZ_ENTRY_QUEUE_CANCEL {
  /* 0000 */ short m_PacketType;
  /* 0002 */ char m_QueueName[24];
  /* 001A */ unsigned long m_GID;
};
#pragma pack(pop)

static_assert(sizeof(PACKET_IZ_ENTRY_QUEUE_RESULT) == 0x1F, "");
static_assert(sizeof(PACKET_IZ_ENTRY_QUEUE_CANCEL) == 0x1E, "");

// GLOBAL: gl_00131
CEntryQueueMgr* CEntryQueueMgr::m_cpSelf = NULL;

// OFFSET: 0x00422691
// FUNCTION: fn_01162
CEntryQueueMgr::CEntryQueueMgr() {
  m_bOK = false;
  if (Init())
    m_bOK = true;
}

// OFFSET: 0x004228CA
// FUNCTION: fn_01170
CEntryQueueMgr::~CEntryQueueMgr() {
}

// OFFSET: 0x0042293E
// FUNCTION: fn_01171
bool CEntryQueueMgr::InsertUser(unsigned long GID, unsigned long AID, std::string queueName) {
  return m_Users.insert(std::pair<const unsigned long, std::pair<unsigned long, std::string>>(GID, std::make_pair(AID, queueName))).second;
}

// OFFSET: 0x004229BF
// FUNCTION: fn_01172
void CEntryQueueMgr::InsertQueue(std::string queueName, int zsid) {
  m_QueueZoneServers.insert(std::pair<const std::string, int>(queueName, zsid));
}

// OFFSET: 0x00422A15
// FUNCTION: fn_01173
bool CEntryQueueMgr::Init() {
  m_BattleFieldMaps.insert("bat_a01.gat");
  m_BattleFieldMaps.insert("bat_b01.gat");
  m_BattleFieldMaps.insert("bat_c01.gat");
  m_BattleFieldMaps.insert("bat_c02.gat");
  m_BattleFieldMaps.insert("bat_c03.gat");
  return true;
}

// OFFSET: 0x00422B29
// FUNCTION: fn_01174
bool CEntryQueueMgr::CreateInstance() {
  if (m_cpSelf != NULL)
    return false;

  m_cpSelf = new (std::nothrow) CEntryQueueMgr();
  if (m_cpSelf == NULL)
    return false;
  if (!m_cpSelf->isOK()) {
    delete m_cpSelf;
    m_cpSelf = NULL;
    return false;
  }
  return true;
}

// OFFSET: 0x00422B9D
// FUNCTION: fn_01175
void CEntryQueueMgr::RemoveUser(unsigned long GID) {
  std::map<unsigned long, std::pair<unsigned long, std::string>>::iterator user = m_Users.find(GID);
  if (user != m_Users.end())
    m_Users.erase(user);
}

// OFFSET: 0x00422BD2
// FUNCTION: fn_01176
void CEntryQueueMgr::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}

// OFFSET: 0x00422BF7
// FUNCTION: fn_01177
void CEntryQueueMgr::RemoveZoneServer(int zsid) {
  for (std::map<unsigned long, std::pair<unsigned long, std::string>>::iterator user = m_Users.begin(); user != m_Users.end();) {
    unsigned long AID = user->second.first;
    unsigned long GID = user->first;
    std::string queueName = user->second.second;
    if (zsid == CEntryQueueMgr::GetObj()->SearchZoneServerID(queueName)) {
      int userZoneServerID = g_userMgr.SearchZoneServerID(GID, AID);
      if (userZoneServerID != 0 && zsid != userZoneServerID) {
        PACKET_IZ_ENTRY_QUEUE_RESULT packet = {0};
        packet.m_PacketType = 0x2A4D;
        packet.m_GID = GID;
        packet.m_Result = 14;
        strncpy_s(packet.m_QueueName, sizeof(packet.m_QueueName), queueName.c_str(), _TRUNCATE);
        CZsvrMgr::GetObj()->Send(userZoneServerID, sizeof(packet), reinterpret_cast<const char*>(&packet));
      }
      user = m_Users.erase(user);
      continue;
    }
    ++user;
  }
}

// OFFSET: 0x00422D20
// FUNCTION: fn_01178
int CEntryQueueMgr::SearchZoneServerID(std::string queueName) {
  stdext::hash_map<std::string, int>::iterator queue = m_QueueZoneServers.find(queueName);
  if (queue == m_QueueZoneServers.end())
    return -1;
  return queue->second;
}

// OFFSET: 0x00422D68
// FUNCTION: fn_01179
bool CEntryQueueMgr::GetQueueName(unsigned long GID, std::string& queueName) {
  std::map<unsigned long, std::pair<unsigned long, std::string>>::iterator user = m_Users.find(GID);
  if (user != m_Users.end()) {
    queueName = user->second.second.c_str();
    return true;
  }
  return false;
}

// OFFSET: 0x00422DB3
// FUNCTION: fn_01180
void CEntryQueueMgr::CancelUser(unsigned long GID) {
  std::map<unsigned long, std::pair<unsigned long, std::string>>::iterator user = m_Users.find(GID);
  if (user == m_Users.end())
    return;

  std::string queueName = user->second.second;
  int zoneServerID = CEntryQueueMgr::GetObj()->SearchZoneServerID(queueName);
  if (zoneServerID != -1) {
    PACKET_IZ_ENTRY_QUEUE_CANCEL packet = {0};
    packet.m_PacketType = 0x2A62;
    strncpy_s(packet.m_QueueName, sizeof(packet.m_QueueName), queueName.c_str(), _TRUNCATE);
    packet.m_GID = GID;
    CZsvrMgr::GetObj()->Send(zoneServerID, sizeof(packet), reinterpret_cast<const char*>(&packet));
  }
  RemoveUser(GID);
}
