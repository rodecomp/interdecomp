#include "RagnarokServer/shared/NCriticalErrorLog.h"

#include <new>

// GLOBAL: gl_00026
NCriticalErrorLog* NCriticalErrorLog::m_cpSelf = NULL;

// OFFSET: 0x00439CD2
// FUNCTION: fn_01987
NCriticalErrorLog::NCriticalErrorLog() : NFileLog("logs", "CriticalError", false), m_bOK(false) {
  if (NFileLog::isOK())
    m_bOK = true;
}

// OFFSET: 0x00439D1E
// FUNCTION: fn_01988
NCriticalErrorLog::~NCriticalErrorLog() {
}

// OFFSET: 0x00439D85
// FUNCTION: fn_01990
bool NCriticalErrorLog::CreateInstance() {
  if (m_cpSelf != NULL)
    return false;

  m_cpSelf = new (std::nothrow) NCriticalErrorLog();
  if (m_cpSelf == NULL)
    return false;
  if (!m_cpSelf->isOK()) {
    delete m_cpSelf;
    m_cpSelf = NULL;
    return false;
  }
  return true;
}

// OFFSET: 0x00439DF5
// FUNCTION: fn_01991
void NCriticalErrorLog::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}
