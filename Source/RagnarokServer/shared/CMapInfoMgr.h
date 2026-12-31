#pragma once

#include <map>
#include <string>
#include <utility>
#include <vector>

class CMapInfo {
public:
  /* 0004 */ int MapID;
  /* 0008 */ char Name[24];
  /* 0020 */ int type;
  /* 0024 */ bool bPlayerEnter;
  /* 0028 */ int ZSID;

  // INLINED
  CMapInfo() : MapID(0), type(0), bPlayerEnter(true), ZSID(0) {}
  // OFFSET: 0x0040D586
  // FUNCTION: fn_00569
  virtual ~CMapInfo() {}
};

static_assert(sizeof(CMapInfo) == 0x2C, "");

class CMapInfoMgr {
private:
  static CMapInfoMgr* m_cpSelf;
  /* 0004 */ bool m_bOK;
  /* 0008 */ std::map<unsigned int, CMapInfo> m_MapInfoTbl;
  /* 0010 */ std::map<std::string, unsigned int> m_MappingTbl;

public:
  static bool CreateInstance(std::string in_ConnectStr);
  static void DestroyInstance();
  // INLINED
  static CMapInfoMgr* GetObj() {
    return m_cpSelf;
  }
  // INLINED
  bool isOK() const {
    return m_bOK;
  }
  std::vector<int> GetMapIDList() const;
  std::pair<bool, CMapInfo> GetMapInfo(int in_MapID) const;
  int GetServerID(std::string in_MapName) const;
  bool InstantMapAdd(const CMapInfo& in_MapInfo);
  void InstantMapRemove(std::string in_MapName);

private:
  CMapInfoMgr(std::string in_ConnectStr);
  virtual ~CMapInfoMgr();

  bool Create(std::string in_ConnectStr);
  std::pair<bool, std::string> LoadMapInfo(std::string in_ConnectStr);
};

static_assert(sizeof(CMapInfoMgr) == 0x18, "");
