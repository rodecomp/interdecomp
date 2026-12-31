#pragma once

#include <map>
#include <string>
#include <utility>

class CInstantMap;

class CInstantMapMgr {
private:
  typedef std::map<unsigned int, CInstantMap*> CONTAINER;
  typedef CONTAINER::iterator CONTAINERITOR;
  typedef std::map<std::string, unsigned int> INDEXMAP;
  typedef INDEXMAP::iterator INDEXMAPITOR;

  static CInstantMapMgr* m_cpSelf;
  /* 0004 */ bool m_bOK;
  /* 0008 */ CONTAINER m_Container;
  /* 0010 */ INDEXMAP m_IndexMap;

public:
  static bool CreateInstance();
  static void DestroyInstance();
  // INLINED
  static CInstantMapMgr* GetObj() {
    return m_cpSelf;
  }
  // INLINED
  bool isOK() const {
    return m_bOK;
  }
  std::string GetMapName(const unsigned int in_ID);
  std::pair<bool, std::string> RequestCreate(const unsigned int in_ParentID, const int in_ZSID, const std::string in_MapName, const int in_MapType,
                                             const unsigned int in_Param);
  bool RequestDestroy(const unsigned int in_ParentID, const std::string in_MapName);
  void SendInstantMapList(const int in_ZSID, const unsigned int& in_CreateIndex);
  void Process();

private:
  CInstantMapMgr();
  virtual ~CInstantMapMgr();

  bool Create();
  void Destroy();
};

static_assert(sizeof(CInstantMapMgr) == 0x18, "");
