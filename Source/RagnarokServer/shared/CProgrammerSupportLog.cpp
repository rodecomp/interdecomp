#include "RagnarokServer/shared/CProgrammerSupportLog.h"

#include <new>

// GLOBAL: gl_00141
CProgrammerSupportLog* CProgrammerSupportLog::m_cpSelf = NULL;

// OFFSET: 0x004539A6
// FUNCTION: fn_02679
CProgrammerSupportLog::CProgrammerSupportLog() : NFileLog("logs", "ps", true), m_bOK(false) {
  if (NFileLog::isOK())
    m_bOK = true;
}

// OFFSET: 0x004539F2
// FUNCTION: fn_02680
CProgrammerSupportLog::~CProgrammerSupportLog() {
}

// OFFSET: 0x00453A59
// FUNCTION: fn_02682
bool CProgrammerSupportLog::CreateInstance() {
  if (m_cpSelf != NULL)
    return false;

  m_cpSelf = new (std::nothrow) CProgrammerSupportLog();
  if (m_cpSelf == NULL)
    return false;
  if (!m_cpSelf->isOK()) {
    delete m_cpSelf;
    m_cpSelf = NULL;
    return false;
  }
  return true;
}

// OFFSET: 0x00453AC9
// FUNCTION: fn_02683
void CProgrammerSupportLog::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}
