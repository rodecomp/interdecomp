#include "RagnarokServer/InterServer/Statistics/ZSvrStatisticLogMgr.h"
#include <winsock2.h>
#include <windows.h>
#include <cstddef>
#include <new>

#include "RagnarokServer/InterServer/InterServer.h"
#include "RagnarokServer/InterServer/Statistics/ZSvrStatisticLog.h"
#include "RagnarokServer/shared/N2System/DBLog/N2DBLogMgr.h"

// GLOBAL: gl_00137
CZSVRStatisticLogMgr* CZSVRStatisticLogMgr::m_cpSelf = NULL;

// OFFSET: 0x004356C4
// FUNCTION: fn_01799
CZSVRStatisticLogMgr::CZSVRStatisticLogMgr() : m_bOK(false), m_bReport(false) {
  if (GetPrivateProfileIntA("STATISTIC", "zone server report", 0, g_interServerConfigFile) != 0)
    m_bReport = true;
  m_bOK = true;
}

// OFFSET: 0x004356FA
// FUNCTION: fn_01800
CZSVRStatisticLogMgr::~CZSVRStatisticLogMgr() {
}

// OFFSET: 0x00435723
// FUNCTION: fn_01802
void CZSVRStatisticLogMgr::Add(long time, int zsid, int playerCount, int npcCount, int usedMemoryKBytes, int mapCount, int instantMapCount) {
  if (!m_bReport)
    return;

  CZSVRStatisticLog* log = new (std::nothrow) CZSVRStatisticLog(time, zsid, playerCount, npcCount, usedMemoryKBytes, mapCount, instantMapCount);
  if (log == NULL)
    return;
  if (!N2DBLogMgr::GetObj()->Push(log))
    delete log;
}

// OFFSET: 0x00435799
// FUNCTION: fn_01803
bool CZSVRStatisticLogMgr::CreateInstance() {
  if (m_cpSelf != NULL)
    return false;

  m_cpSelf = new (std::nothrow) CZSVRStatisticLogMgr();
  if (m_cpSelf == NULL)
    return false;
  if (!m_cpSelf->isOK()) {
    delete m_cpSelf;
    m_cpSelf = NULL;
    return false;
  }
  return true;
}

// OFFSET: 0x00435803
// FUNCTION: fn_01804
void CZSVRStatisticLogMgr::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}
