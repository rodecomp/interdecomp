#pragma once

#include <map>
#include <set>
#include <string>
#include <vector>

extern const char* g_globalDSN;

class CServerInfo {
public:
  /* 0004 */ int m_SID;
  /* 0008 */ int m_Type;
  /* 000C */ unsigned long m_IP;
  /* 0010 */ std::string m_IPStr;
  /* 0028 */ int m_Port;
  /* 002C */ int m_DestinationOneSID;
  /* 0030 */ int m_DestinationTwoSID;
  /* 0034 */ char m_Name[20];
  /* 0048 */ unsigned long m_PrivateIP;
  /* 004C */ std::string m_PrivateIPStr;
  /* 0064 */ int m_PrivatePort;
  /* 0068 */ bool m_bReady;
  /* 0069 */ bool m_bOverpopulation;

  CServerInfo();
  virtual ~CServerInfo();
};

static_assert(sizeof(CServerInfo) == 0x6C, "");

class CServerInfoMgr {
public:
  enum {
    ZoneServerType = 3,
  };

  enum {
    TargetOneSID = 1,
    TargetTwoSID = 2,
  };

private:
  static CServerInfoMgr* m_cpSelf;

public:
  static bool CreateInstance();
  static void DestroyInstance();
  // INLINED
  static CServerInfoMgr* GetObj() {
    return m_cpSelf;
  }

private:
  typedef std::map<int, CServerInfo*> SERVERINFOMAP;

  /* 0004 */ bool m_bOK;
  /* 0008 */ int m_LocalServerType;
  /* 000C */ SERVERINFOMAP m_ServerInfoMap;

public:
  /* 0014 */ CServerInfo m_LocalServerInfo;

private:
  CServerInfoMgr();
  virtual ~CServerInfoMgr();

public:
  // INLINED
  bool isOK() const {
    return m_bOK;
  }
  // INLINED
  int GetLocalPort() const {
    return m_LocalServerInfo.m_Port;
  }
  int GetDestinationSID(const int in_SID, const int in_Target);
  unsigned long GetLocalIPAddr(const int in_Type);
  unsigned long GetServerIPAddr(const int in_SID);
  int GetServerPort(const int in_SID);
  unsigned long GetServerPrivateIPAddr(const int in_SID);
  int GetServerPrivatePort(const int in_SID);
  std::vector<int> GetZoneServerSIDs(const int in_DestinationTwoSID);
  std::set<unsigned long> GetZoneServerIPAddrs(const bool in_bIncludePrivate);
  bool Init(const int in_Type, const int in_SID);
  bool IsSameDestinationOne(const int in_SID1, const int in_SID2);
};

static_assert(sizeof(CServerInfoMgr) == 0x80, "");
