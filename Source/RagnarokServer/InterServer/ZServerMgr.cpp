#include "RagnarokServer/InterServer/ZServerMgr.h"
#include <cstddef>

#include "RagnarokServer/shared/CMapInfoMgr.h"
#include "RagnarokServer/shared/N2SyncObject.h"
#include "RagnarokServer/shared/NSyncObject.h"

// OFFSET: 0x0040E2E5
// FUNCTION: fn_00611
CZServerMgr::CZServerMgr() {
  unknown_0040 = 0;
  unknown_0044 = 0;
  InitializeCriticalSection(&m_cs);
}

// OFFSET: 0x0040E3E0
// FUNCTION: fn_00614
CZServerMgr::~CZServerMgr() {
  DeleteCriticalSection(&m_cs);
}

// OFFSET: 0x0040E519
// FUNCTION: fn_00619
void CZServerMgr::AddInstantMap(int zsid, const int mapID, const std::string mapName, const int type) {
  N2SyncObject sync(m_cs);

  std::map<int, CZServer*>::iterator it = m_zsvrs.find(zsid);
  if (it != m_zsvrs.end()) {
    it->second->AddInstantMap(mapID, mapName, type);
  }
}

// OFFSET: 0x0040E5AB
// FUNCTION: fn_00620
void CZServerMgr::Add(int zsid, CZServer* zsvr, unsigned long ipAddr) {
  EnterCriticalSection(&m_cs);
  m_zsvrs[zsid] = zsvr;
  zsvr->fn_00596(zsid, ipAddr);
  zsvr->SetConnectSeq();
  LeaveCriticalSection(&m_cs);
}

// OFFSET: 0x0040E5F8
// FUNCTION: fn_00621
CZServer* CZServerMgr::Alloc() {
  return m_zsvrMPool.Alloc();
}

// OFFSET: 0x0040E600
// FUNCTION: fn_00622
void CZServerMgr::SendAll(short length, const char* data) {
  EnterCriticalSection(&m_cs);
  for (std::map<int, CZServer*>::iterator it = m_zsvrs.begin(); it != m_zsvrs.end(); ++it) {
    it->second->Send(length, data);
  }
  LeaveCriticalSection(&m_cs);
}

// OFFSET: 0x0040E64D
// FUNCTION: fn_00623
void CZServerMgr::SendAll(int hsid, int length, const char* data) {
  NSyncObject sync(m_cs);

  for (std::map<int, CZServer*>::iterator it = m_zsvrs.begin(); it != m_zsvrs.end(); ++it) {
    if (hsid == it->second->m_HSID) {
      it->second->Send(length, data);
    }
  }
}

// OFFSET: 0x0040E6B1
// FUNCTION: fn_00624
CAsyncStream* CZServerMgr::GetStream(int zsid) {
  std::map<int, CZServer*>::iterator it = m_zsvrs.find(zsid);
  if (it != m_zsvrs.end()) {
    return it->second->m_stream;
  }
  return NULL;
}

// OFFSET: 0x0040E6F0
// FUNCTION: fn_00626
int CZServerMgr::GetCount() {
  if (this == NULL) {
    return 0;
  }

  NSyncObject sync(m_cs);
  return m_zsvrs.size();
}

// OFFSET: 0x0040E840
// FUNCTION: fn_00628
bool CZServerMgr::InitPool(int count) {
  return m_zsvrMPool.Init(count);
}

// OFFSET: 0x0040E84C
// FUNCTION: fn_00629
BOOL CZServerMgr::IsExist(int zsid) {
  EnterCriticalSection(&m_cs);
  std::map<int, CZServer*>::iterator it = m_zsvrs.find(zsid);
  if (it != m_zsvrs.end()) {
    LeaveCriticalSection(&m_cs);
    return TRUE;
  }
  LeaveCriticalSection(&m_cs);
  return FALSE;
}

// OFFSET: 0x0040E894
// FUNCTION: fn_00630
void CZServerMgr::WriteMapStatistic(long time) {
  for (std::map<int, CZServer*>::iterator it = m_zsvrs.begin(); it != m_zsvrs.end(); ++it) {
    it->second->fn_00589(time);
  }
}

// OFFSET: 0x0040E8C7
// FUNCTION: fn_00631
void CZServerMgr::WriteZSvrStatistic(long time) {
  for (std::map<int, CZServer*>::iterator it = m_zsvrs.begin(); it != m_zsvrs.end(); ++it) {
    it->second->fn_00590(time);
  }
}

// OFFSET: 0x0040E8FA
// FUNCTION: fn_00632
void CZServerMgr::RemoveInstantMap(int zsid, const std::string mapName) {
  N2SyncObject sync(m_cs);

  CMapInfoMgr::GetObj()->InstantMapRemove(mapName);

  std::map<int, CZServer*>::iterator it = m_zsvrs.find(zsid);
  if (it != m_zsvrs.end()) {
    it->second->RemoveInstantMap(mapName);
  }
}

// OFFSET: 0x0040EB7C
// FUNCTION: fn_00634
void CZServerMgr::Send(int zsid, short length, const char* data) {
  EnterCriticalSection(&m_cs);
  std::map<int, CZServer*>::iterator it = m_zsvrs.find(zsid);
  if (it != m_zsvrs.end()) {
    it->second->Send(length, data);
  }
  LeaveCriticalSection(&m_cs);
}

// OFFSET: 0x0040EBCB
// FUNCTION: fn_00635
void CZServerMgr::Send(int hsid, int zsid, int length, const char* data) {
  NSyncObject sync(m_cs);

  std::map<int, CZServer*>::iterator it = m_zsvrs.find(zsid);
  if (it != m_zsvrs.end()) {
    if (hsid == it->second->GetHSID()) {
      it->second->Send(length, data);
    }
  }
}
