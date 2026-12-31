#include "RagnarokServer/InterServer/Statistics/ZSvrStatisticLogMgr.h"
#include <winsock2.h>
#include <windows.h>
#include <cstddef>
#include <new>

#include "RagnarokServer/InterServer/InterServer.h"
#include "RagnarokServer/shared/N2System/DBLog/N2DBLogMgr.h"

class CZSVRStatisticLog : public N2DBLog {
public:
  /* 0008 */ long m_time;
  /* 000C */ int unknown_000C;
  /* 0010 */ int unknown_0010;
  /* 0014 */ int unknown_0014;
  /* 0018 */ int unknown_0018;
  /* 001C */ int unknown_001C;
  /* 0020 */ int unknown_0020;

  CZSVRStatisticLog(long time, int value000C, int value0010, int value0014, int value0018, int value001C, int value0020);
  virtual bool Process(N2ODBCCtrl& in_ODBCCtrl);
  virtual ~CZSVRStatisticLog();
};

static_assert(sizeof(CZSVRStatisticLog) == 0x24, "");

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
void CZSVRStatisticLogMgr::fn_01802(long time, int value000C, int value0010, int value0014, int value0018, int value001C, int value0020) {
  if (!m_bReport)
    return;

  CZSVRStatisticLog* log = new (std::nothrow) CZSVRStatisticLog(time, value000C, value0010, value0014, value0018, value001C, value0020);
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
