#include "RagnarokServer/InterServer/Statistics/MapStatisticLogMgr.h"
#include <winsock2.h>
#include <windows.h>
#include <cstddef>
#include <new>

#include "RagnarokServer/InterServer/InterServer.h"
#include "RagnarokServer/InterServer/Statistics/MapStatisticLog.h"
#include "RagnarokServer/shared/N2System/DBLog/N2DBLogMgr.h"

// GLOBAL: gl_00136
CMAPStatisticLogMgr* CMAPStatisticLogMgr::m_cpSelf = NULL;

// OFFSET: 0x0043512A
// FUNCTION: fn_01782
CMAPStatisticLogMgr::CMAPStatisticLogMgr() : m_bOK(false), m_bReport(false) {
  if (GetPrivateProfileIntA("STATISTIC", "map report", 0, g_interServerConfigFile) != 0)
    m_bReport = true;
  m_bOK = true;
}

// OFFSET: 0x00435160
// FUNCTION: fn_01783
CMAPStatisticLogMgr::~CMAPStatisticLogMgr() {
}

// OFFSET: 0x00435189
// FUNCTION: fn_01785
void CMAPStatisticLogMgr::fn_01785(long time, int value000C, const std::map<std::string, int>& value0010) {
  if (!m_bReport)
    return;

  CMAPStatisticLog* log = new (std::nothrow) CMAPStatisticLog(time, value000C, value0010);
  if (log == NULL)
    return;
  if (!N2DBLogMgr::GetObj()->Push(log))
    delete log;
}

// OFFSET: 0x004351F3
// FUNCTION: fn_01786
bool CMAPStatisticLogMgr::CreateInstance() {
  if (m_cpSelf != NULL)
    return false;

  m_cpSelf = new (std::nothrow) CMAPStatisticLogMgr();
  if (m_cpSelf == NULL)
    return false;
  if (!m_cpSelf->isOK()) {
    delete m_cpSelf;
    m_cpSelf = NULL;
    return false;
  }
  return true;
}

// OFFSET: 0x0043525D
// FUNCTION: fn_04774
void CMAPStatisticLogMgr::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}
