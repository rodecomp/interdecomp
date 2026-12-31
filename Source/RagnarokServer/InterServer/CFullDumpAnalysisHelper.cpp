#include "RagnarokServer/InterServer/CFullDumpAnalysisHelper.h"

#include <new>

// GLOBAL: gl_00057
CFullDumpAnalysisHelper* CFullDumpAnalysisHelper::m_cpSelf = NULL;

// OFFSET: 0x0040619D
// FUNCTION: fn_00300
CFullDumpAnalysisHelper::CFullDumpAnalysisHelper() : unknown_000C(0) {
  m_Time = time(NULL);
  m_ProcessThreadID = 0;
  m_bOK = true;
}

// OFFSET: 0x004061C4
// FUNCTION: fn_00301
CFullDumpAnalysisHelper::~CFullDumpAnalysisHelper() {
}

// OFFSET: 0x004061ED
// FUNCTION: fn_00303
bool CFullDumpAnalysisHelper::CreateInstance() {
  if (m_cpSelf != NULL)
    return false;

  m_cpSelf = new (std::nothrow) CFullDumpAnalysisHelper();
  if (m_cpSelf == NULL)
    return false;

  if (!m_cpSelf->isOK()) {
    delete m_cpSelf;
    m_cpSelf = NULL;
    return false;
  }
  return true;
}

// OFFSET: 0x00406257
// FUNCTION: fn_04778
void CFullDumpAnalysisHelper::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}

// OFFSET: 0x0040626F
// FUNCTION: fn_00304
void CFullDumpAnalysisHelper::fn_00304() {
  // GLOBAL: gl_00212
  static time_t lastCheckTime = time(NULL);

  m_Time = time(NULL);

  tm localTime;
  localtime_s(&localTime, &m_Time);
  localTime.tm_year += 1900;
  localTime.tm_mon += 1;
  m_LocalTime = localTime;

  if (lastCheckTime + 600 >= m_Time)
    lastCheckTime += 600;
}
