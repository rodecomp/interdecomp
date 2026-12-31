#include "RagnarokServer/InterServer/Instant_Map/InstantMapMgr.h"

#include <new>

#include "RagnarokServer/InterServer/Instant_Map/InstantMap.h"
#include "RagnarokServer/InterServer/Instant_Map/InstantMapConfiguration.h"
#include "RagnarokServer/InterServer/Instant_Map/InstantMapIDGenerator.h"
#include "RagnarokServer/InterServer/Instant_Map/InstantMapPacket.h"
#include "RagnarokServer/shared/N3MessageMgr.h"

namespace std {
// OFFSET: 0x00403317
// FUNCTION: fn_00142
template <>
template <>
pair<string, unsigned int>::pair(string&& _Val1, unsigned int&& _Val2) : first(_Val1), second(_Val2) {
}
}

// GLOBAL: gl_00062
CInstantMapMgr* CInstantMapMgr::m_cpSelf = NULL;

// OFFSET: 0x0043475C
// FUNCTION: fn_01759
CInstantMapMgr::CInstantMapMgr() {
  m_bOK = false;
  if (Create())
    m_bOK = true;
}

// OFFSET: 0x004347AA
// FUNCTION: fn_01760
CInstantMapMgr::~CInstantMapMgr() {
  Destroy();
}

// OFFSET: 0x0043483C
// FUNCTION: fn_01762
bool CInstantMapMgr::Create() {
  if (!CInstantMapConfiguration::CreateInstance())
    return false;
  if (!CInstantMapIDGenerator::CreateInstance())
    return false;
  return true;
}

// OFFSET: 0x00434854
// FUNCTION: fn_01763
bool CInstantMapMgr::CreateInstance() {
  if (m_cpSelf != NULL)
    return false;

  m_cpSelf = new (std::nothrow) CInstantMapMgr();
  if (m_cpSelf == NULL)
    return false;
  if (!m_cpSelf->isOK()) {
    delete m_cpSelf;
    m_cpSelf = NULL;
    return false;
  }
  return true;
}

// OFFSET: 0x004348BE
// FUNCTION: fn_01764
void CInstantMapMgr::Destroy() {
  for (CONTAINERITOR itor = m_Container.begin(); itor != m_Container.end(); ++itor)
    delete itor->second;
  m_Container.clear();
  m_IndexMap.clear();
  CInstantMapIDGenerator::DestroyInstance();
  CInstantMapConfiguration::DestroyInstance();
}

// OFFSET: 0x0043490D
// FUNCTION: fn_01765
void CInstantMapMgr::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}

// OFFSET: 0x00434925
// FUNCTION: fn_01766
std::string CInstantMapMgr::GetMapName(const unsigned int in_ID) {
  CONTAINERITOR itor = m_Container.find(in_ID);
  if (itor == m_Container.end())
    return "";
  return itor->second->GetMapName();
}

// OFFSET: 0x004349C0
// FUNCTION: fn_01768
std::pair<bool, std::string> CInstantMapMgr::RequestCreate(const unsigned int in_ParentID, const int in_ZSID, const std::string in_MapName, const int in_MapType,
                                                           const unsigned int in_Param) {
  CInstantMap* cpInstantMap = new (std::nothrow) CInstantMap(in_ParentID, in_ZSID, in_MapName, in_MapType, in_Param);
  if (cpInstantMap == NULL)
    return std::make_pair(false, "(NULL == cpInstantMap)");
  if (!cpInstantMap->isOK()) {
    delete cpInstantMap;
    return std::make_pair(false, "cpInstantMap->isOK()");
  }

  std::pair<CONTAINERITOR, bool> result = m_Container.insert(CONTAINER::value_type(cpInstantMap->GetMyID(), cpInstantMap));
  if (!result.second) {
    delete cpInstantMap;
    return std::make_pair(false, "m_Container.insert()");
  }
  if (!m_IndexMap.insert(std::make_pair(cpInstantMap->GetMapName(), cpInstantMap->GetMyID())).second) {
    m_Container.erase(result.first);
    delete cpInstantMap;
    return std::make_pair(false, "m_IndexMap.insert()");
  }
  return std::make_pair(true, "good");
}

// OFFSET: 0x00434B8D
// FUNCTION: fn_01769
bool CInstantMapMgr::RequestDestroy(const unsigned int in_ParentID, const std::string in_MapName) {
  bool bResult = false;
  INDEXMAPITOR indexItor = m_IndexMap.find(in_MapName);
  if (indexItor != m_IndexMap.end()) {
    const unsigned int id = indexItor->second;
    CONTAINERITOR itor = m_Container.find(id);
    if (itor != m_Container.end()) {
      N3MessageMgr::GetObj()->Post(itor->second->GetMyID(), N3MSGID(N3Object::CInstantMap, 7), 0, 0);
      bResult = true;
    }
  }
  return bResult;
}

// OFFSET: 0x00434C13
// FUNCTION: fn_01770
void CInstantMapMgr::SendInstantMapList(const int in_ZSID, const unsigned int& in_CreateIndex) {
  for (CONTAINERITOR itor = m_Container.begin(); itor != m_Container.end(); ++itor) {
    CInstantMap* cpInstantMap = itor->second;
    if (cpInstantMap->isRun() && cpInstantMap->GetCreateIndex() != 0 && in_CreateIndex > cpInstantMap->GetCreateIndex())
      fn_01741(in_ZSID, cpInstantMap->GetZSID(), cpInstantMap->GetMapID(), cpInstantMap->GetMapType(), cpInstantMap->GetMapName(), true);
  }
}

// OFFSET: 0x00434C8D
// FUNCTION: fn_01771
void CInstantMapMgr::Process() {
  CONTAINERITOR itor = m_Container.begin();
  while (itor != m_Container.end()) {
    CInstantMap* cpInstantMap = itor->second;
    if (cpInstantMap->isDestroy()) {
      m_IndexMap.erase(cpInstantMap->GetMapName());
      delete cpInstantMap;
      itor = m_Container.erase(itor);
    } else {
      cpInstantMap->Process();
      ++itor;
    }
  }
}
