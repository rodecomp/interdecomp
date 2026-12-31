#include <winsock2.h>
#include <windows.h>
#include <cstddef>
#include <new>
#include <time.h>

#include "RagnarokServer/InterServer/InterServer.h"
#include "RagnarokServer/InterServer/Statistics/MapStatisticLogMgr.h"
#include "RagnarokServer/InterServer/Statistics/StatisticsMgr.h"
#include "RagnarokServer/InterServer/Statistics/ZSvrStatisticLogMgr.h"
#include "RagnarokServer/InterServer/ZSvr/CZsvrMgr.h"

// GLOBAL: gl_00226
CStatisticsMgr* CStatisticsMgr::m_cpSelf = NULL;

// OFFSET: 0x00435275
// FUNCTION: fn_01787
CStatisticsMgr::CStatisticsMgr() : m_ReportMinute(60) {
  m_bOK = false;
  if (Init())
    m_bOK = true;
}

// OFFSET: 0x004352BE
// FUNCTION: fn_01788
CStatisticsMgr::~CStatisticsMgr() {
  Destroy();
}

// OFFSET: 0x00435332
// FUNCTION: fn_01790
bool CStatisticsMgr::Init() {
  if (!CZSVRStatisticLogMgr::CreateInstance())
    return false;
  if (!CMAPStatisticLogMgr::CreateInstance())
    return false;

  m_ReportMinute = GetPrivateProfileIntA("STATISTIC", "report per minute", 60, g_interServerConfigFile);

  SYSTEMTIME localTime;
  GetLocalTime(&localTime);
  m_ReportTime.fn_02627(localTime.wYear, localTime.wMonth, localTime.wDay, localTime.wHour);
  m_ReportTime.fn_02626(0, 0, m_ReportMinute);

  long currentTime = _time32(NULL);
  while (currentTime >= m_ReportTime.m_time)
    m_ReportTime.fn_02626(0, 0, m_ReportMinute);
  return true;
}

// OFFSET: 0x004353D4
// FUNCTION: fn_01791
bool CStatisticsMgr::CreateInstance() {
  if (m_cpSelf != NULL)
    return false;

  m_cpSelf = new (std::nothrow) CStatisticsMgr();
  if (m_cpSelf == NULL)
    return false;
  if (!m_cpSelf->isOK()) {
    delete m_cpSelf;
    m_cpSelf = NULL;
    return false;
  }
  return true;
}

// OFFSET: 0x0043543E
// FUNCTION: fn_01792
void CStatisticsMgr::Destroy() {
  CZSVRStatisticLogMgr::DestroyInstance();
  CMAPStatisticLogMgr::DestroyInstance();
}

// OFFSET: 0x00435448
// FUNCTION: fn_01793
void CStatisticsMgr::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}

// OFFSET: 0x00435460
// FUNCTION: fn_01794
void CStatisticsMgr::Process() {
  long currentTime = _time32(NULL);
  if (currentTime >= m_ReportTime.m_time) {
    m_ReportTime.fn_02626(0, 0, m_ReportMinute);
    CZsvrMgr::GetObj()->WriteZSvrStatistic(m_ReportTime.m_time);
    CZsvrMgr::GetObj()->WriteMapStatistic(m_ReportTime.m_time);
  }
}
