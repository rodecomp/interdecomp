#pragma once

#include <hash_map>
#include <map>
#include <set>
#include <string>
#include <utility>

class CEntryQueueMgr {
private:
  static CEntryQueueMgr* m_cpSelf;

public:
  static bool CreateInstance();
  static void DestroyInstance();
  // INLINED
  static CEntryQueueMgr* GetObj() {
    return m_cpSelf;
  }

private:
  /* 0000 */ bool m_bOK;
  /* 0004 */ stdext::hash_map<std::string, int> m_QueueZoneServers;
  /* 0028 */ std::map<unsigned long, std::pair<unsigned long, std::string>> m_Users;
  /* 0030 */ std::set<std::string> m_BattleFieldMaps;

  CEntryQueueMgr();
  ~CEntryQueueMgr();

public:
  // INLINED
  bool isOK() const {
    return m_bOK;
  }
  bool InsertUser(unsigned long GID, unsigned long AID, std::string queueName);
  void InsertQueue(std::string queueName, int zsid);
  void RemoveUser(unsigned long GID);
  void RemoveZoneServer(int zsid);
  int SearchZoneServerID(std::string queueName);
  bool GetQueueName(unsigned long GID, std::string& queueName);
  void CancelUser(unsigned long GID);
  // OFFSET: 0x00409539
  // FUNCTION: fn_00441
  bool IsBattleFieldMap(std::string mapName) const {
    return m_BattleFieldMaps.find(mapName) != m_BattleFieldMaps.end();
  }

private:
  bool Init();
};

static_assert(sizeof(CEntryQueueMgr) == 0x38, "");
