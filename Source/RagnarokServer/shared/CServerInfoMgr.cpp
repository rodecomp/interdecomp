#include "RagnarokServer/shared/CServerInfoMgr.h"

#include <windows.h>
#include <sql.h>
#include <sqlext.h>
#include <cstdio>
#include <new>

#include "RagnarokServer/shared/NIPAddr.h"

class NODBCSessionHandler {
public:
  /* 0004 */ bool m_isReady;
  /* 0008 */ void* m_session;
  /* 000C */ SQLHSTMT m_statement;

  virtual ~NODBCSessionHandler();

  NODBCSessionHandler(std::string dsn);
  void fn_02260();
  void fn_02263(const char* file, int line, const char* message);
  SQLRETURN fn_01920(SQLUSMALLINT column, SQLSMALLINT targetType, SQLPOINTER value, SQLLEN bufferLength, SQLLEN* indicator);
  SQLRETURN fn_01922(std::string query);
  SQLRETURN fn_01923();
};

const char* fn_02420(const NIPAddr& in_IPAddr);
unsigned long fn_04719(int in_Type);

// GLOBAL: gl_00056
const char* g_globalDSN = "global";

// GLOBAL: gl_00055
CServerInfoMgr* CServerInfoMgr::m_cpSelf = NULL;

// OFFSET: 0x00445687
// FUNCTION: fn_02532
CServerInfo::CServerInfo() : m_bReady(false), m_bOverpopulation(false) {
}

// OFFSET: 0x004456CA
// FUNCTION: fn_02533
CServerInfoMgr::CServerInfoMgr() {
  m_LocalServerInfo.m_IP = 0;
  m_LocalServerInfo.m_SID = -1;
  m_bOK = true;
}

// OFFSET: 0x00445711
// FUNCTION: fn_02534
CServerInfo::~CServerInfo() {
}

// OFFSET: 0x00445766
// FUNCTION: fn_02535
CServerInfoMgr::~CServerInfoMgr() {
  for (SERVERINFOMAP::iterator iter = m_ServerInfoMap.begin(); iter != m_ServerInfoMap.end(); ++iter)
    delete iter->second;
  m_ServerInfoMap.clear();
}

// OFFSET: 0x00445843
// FUNCTION: fn_02538
bool CServerInfoMgr::CreateInstance() {
  if (m_cpSelf != NULL)
    return false;

  m_cpSelf = new (std::nothrow) CServerInfoMgr();
  if (m_cpSelf == NULL)
    return false;
  if (!m_cpSelf->isOK()) {
    delete m_cpSelf;
    m_cpSelf = NULL;
    return false;
  }
  return true;
}

// OFFSET: 0x004458B0
// FUNCTION: fn_02539
void CServerInfoMgr::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}

// OFFSET: 0x004458C8
// FUNCTION: fn_02540
int CServerInfoMgr::GetDestinationSID(const int in_SID, const int in_Target) {
  SERVERINFOMAP::iterator iter = m_ServerInfoMap.find(in_SID);
  if (iter != m_ServerInfoMap.end()) {
    CServerInfo* info = iter->second;
    if (in_Target == TargetOneSID)
      return info->m_DestinationOneSID;
    if (in_Target == TargetTwoSID)
      return info->m_DestinationTwoSID;
  }
  return 0;
}

// OFFSET: 0x0044590C
// FUNCTION: fn_02541
unsigned long CServerInfoMgr::GetLocalIPAddr(const int in_Type) {
  return fn_04719(in_Type);
}

// OFFSET: 0x0044591C
// FUNCTION: fn_02542
unsigned long CServerInfoMgr::GetServerIPAddr(const int in_SID) {
  SERVERINFOMAP::iterator iter = m_ServerInfoMap.find(in_SID);
  if (iter != m_ServerInfoMap.end())
    return iter->second->m_IP;
  return 0;
}

// OFFSET: 0x0044594F
// FUNCTION: fn_02543
int CServerInfoMgr::GetServerPort(const int in_SID) {
  SERVERINFOMAP::iterator iter = m_ServerInfoMap.find(in_SID);
  if (iter != m_ServerInfoMap.end())
    return iter->second->m_Port;
  return 0;
}

// OFFSET: 0x00445982
// FUNCTION: fn_02544
unsigned long CServerInfoMgr::GetServerPrivateIPAddr(const int in_SID) {
  SERVERINFOMAP::iterator iter = m_ServerInfoMap.find(in_SID);
  if (iter != m_ServerInfoMap.end())
    return iter->second->m_PrivateIP;
  return 0;
}

// OFFSET: 0x004459B5
// FUNCTION: fn_02545
int CServerInfoMgr::GetServerPrivatePort(const int in_SID) {
  SERVERINFOMAP::iterator iter = m_ServerInfoMap.find(in_SID);
  if (iter != m_ServerInfoMap.end())
    return iter->second->m_PrivatePort;
  return 0;
}

// OFFSET: 0x004459E8
// FUNCTION: fn_02546
std::vector<int> CServerInfoMgr::GetZoneServerSIDs(const int in_DestinationTwoSID) {
  std::vector<int> result;
  for (SERVERINFOMAP::iterator iter = m_ServerInfoMap.begin(); iter != m_ServerInfoMap.end(); ++iter) {
    if (iter->second->m_Type == ZoneServerType && iter->second->m_DestinationTwoSID == in_DestinationTwoSID)
      result.push_back(iter->second->m_SID);
  }
  return result;
}

// OFFSET: 0x00445A55
// FUNCTION: fn_02547
std::set<unsigned long> CServerInfoMgr::GetZoneServerIPAddrs(const bool in_bIncludePrivate) {
  std::set<unsigned long> result;
  for (SERVERINFOMAP::iterator iter = m_ServerInfoMap.begin(); iter != m_ServerInfoMap.end(); ++iter) {
    CServerInfo* info = iter->second;
    if (info->m_Type == ZoneServerType) {
      result.insert(info->m_IP);
      if (in_bIncludePrivate)
        result.insert(info->m_PrivateIP);
    }
  }
  return result;
}

// OFFSET: 0x00445ADD
// FUNCTION: fn_02548
bool CServerInfoMgr::Init(const int in_Type, const int in_SID) {
  m_LocalServerInfo.m_IP = GetLocalIPAddr(0);
  m_LocalServerInfo.m_IPStr = fn_02420(NIPAddr(m_LocalServerInfo.m_IP));

  NODBCSessionHandler handler(g_globalDSN);
  SQLRETURN ret = handler.fn_01922("{call GetServerInfo2}");
  if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret) {
    if (SQL_NO_DATA != ret) {
      handler.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\shared\\cserverinfomgr.cpp", 367, NULL);
      handler.fn_02260();
    }
    return false;
  }

  struct {
    /* 0000 */ int SID;
    /* 0004 */ int Type;
    /* 0008 */ int DestinationOneSID;
    /* 000C */ int DestinationTwoSID;
    /* 0010 */ int Port;
    /* 0014 */ int PrivatePort;
    /* 0018 */ char IP[16];
    /* 0028 */ char Name[24];
    /* 0040 */ char PrivateIP[16];
  } row;
  SQLLEN lengthInt = 0;
  SQLLEN lengthString = SQL_NTS;
  SQLLEN lengthDestinationOne = SQL_NULL_DATA;
  SQLLEN lengthDestinationTwo = SQL_NULL_DATA;
  handler.fn_01920(1, SQL_C_SLONG, &row.SID, 0, &lengthInt);
  handler.fn_01920(2, SQL_C_SLONG, &row.Type, 0, &lengthInt);
  handler.fn_01920(3, SQL_C_CHAR, row.IP, sizeof(row.IP), &lengthString);
  handler.fn_01920(4, SQL_C_SLONG, &row.Port, 0, &lengthInt);
  handler.fn_01920(5, SQL_C_SLONG, &row.DestinationOneSID, 0, &lengthDestinationOne);
  handler.fn_01920(6, SQL_C_SLONG, &row.DestinationTwoSID, 0, &lengthDestinationTwo);
  handler.fn_01920(7, SQL_C_CHAR, row.Name, 20, &lengthString);
  handler.fn_01920(8, SQL_C_CHAR, row.PrivateIP, sizeof(row.PrivateIP), &lengthString);
  handler.fn_01920(9, SQL_C_SLONG, &row.PrivatePort, 0, &lengthInt);

  for (;;) {
    SecureZeroMemory(&row, sizeof(row));
    ret = handler.fn_01923();
    if (SQL_NO_DATA == ret)
      break;

    if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret) {
      handler.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\shared\\cserverinfomgr.cpp", 411, NULL);
      handler.fn_02260();
      return false;
    }

    CServerInfo* info = new (std::nothrow) CServerInfo();
    if (info == NULL)
      return false;

    info->m_SID = row.SID;
    info->m_Type = row.Type;
    info->m_IP = NIPAddr(row.IP).m_IPAddr;
    info->m_IPStr = fn_02420(NIPAddr(row.IP));
    info->m_Port = row.Port;
    info->m_DestinationOneSID = row.DestinationOneSID;
    info->m_DestinationTwoSID = row.DestinationTwoSID;
    _snprintf_s(info->m_Name, sizeof(info->m_Name), _TRUNCATE, "%s", row.Name);
    info->m_PrivateIP = NIPAddr(row.PrivateIP).m_IPAddr;
    info->m_PrivateIPStr = fn_02420(NIPAddr(row.PrivateIP));
    info->m_PrivatePort = row.PrivatePort;
    m_ServerInfoMap[row.SID] = info;

    if (in_SID != -1) {
      if (in_SID == row.SID && in_Type == row.Type && (m_LocalServerInfo.m_IP == info->m_IP || m_LocalServerInfo.m_IP == info->m_PrivateIP)) {
        m_LocalServerInfo.m_SID = row.SID;
        m_LocalServerInfo.m_Type = row.Type;
        m_LocalServerInfo.m_Port = row.Port;
        m_LocalServerInfo.m_DestinationOneSID = row.DestinationOneSID;
        m_LocalServerInfo.m_DestinationTwoSID = row.DestinationTwoSID;
        _snprintf_s(m_LocalServerInfo.m_Name, sizeof(m_LocalServerInfo.m_Name), _TRUNCATE, "%s", row.Name);
      }
    } else {
      if (in_Type == row.Type && (m_LocalServerInfo.m_IP == info->m_IP || m_LocalServerInfo.m_IP == info->m_PrivateIP)) {
        m_LocalServerInfo.m_SID = row.SID;
        m_LocalServerInfo.m_Type = row.Type;
        m_LocalServerInfo.m_Port = row.Port;
        m_LocalServerInfo.m_DestinationOneSID = row.DestinationOneSID;
        m_LocalServerInfo.m_DestinationTwoSID = row.DestinationTwoSID;
        _snprintf_s(m_LocalServerInfo.m_Name, sizeof(m_LocalServerInfo.m_Name), _TRUNCATE, "%s", row.Name);
      }
    }
  }
  return true;
}

// OFFSET: 0x00445F38
// FUNCTION: fn_02549
bool CServerInfoMgr::IsSameDestinationOne(const int in_SID1, const int in_SID2) {
  SERVERINFOMAP::iterator iter1 = m_ServerInfoMap.find(in_SID1);
  if (iter1 == m_ServerInfoMap.end())
    return false;
  SERVERINFOMAP::iterator iter2 = m_ServerInfoMap.find(in_SID2);
  if (iter2 == m_ServerInfoMap.end())
    return false;
  return iter1->second->m_DestinationOneSID == iter2->second->m_DestinationOneSID;
}
