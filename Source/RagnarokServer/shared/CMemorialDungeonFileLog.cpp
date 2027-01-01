#include "RagnarokServer/shared/CMemorialDungeonFileLog.h"

#include <stdarg.h>
#include <stdio.h>
#include <new>

// GLOBAL: gl_00063
CMemorialDungeonFileLog* CMemorialDungeonFileLog::m_cpSelf = NULL;

// OFFSET: 0x00450AB3
// FUNCTION: fn_02610
CMemorialDungeonFileLog::CMemorialDungeonFileLog() : NFileLog("logs", "MemorialDungeon", true) {
  m_bOK = true;
}

// OFFSET: 0x00450AF2
// FUNCTION: fn_02611
CMemorialDungeonFileLog::~CMemorialDungeonFileLog() {
}

// OFFSET: 0x00450B59
// FUNCTION: fn_02613
bool CMemorialDungeonFileLog::CreateInstance() {
  if (m_cpSelf != NULL)
    return false;

  m_cpSelf = new (std::nothrow) CMemorialDungeonFileLog();
  if (m_cpSelf == NULL)
    return false;
  if (!m_cpSelf->isOK()) {
    delete m_cpSelf;
    m_cpSelf = NULL;
    return false;
  }
  return true;
}

// OFFSET: 0x00450BC9
// FUNCTION: fn_02614
void CMemorialDungeonFileLog::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}

// OFFSET: 0x00450BE1
// FUNCTION: fn_02615
void CMemorialDungeonFileLog::WriteLog(const char* in_pSourceFileName, int in_SourceLineNum, int in_Type, unsigned long in_hPartyID, const char* in_pFmt, ...) {
  if (this != NULL && this->GetOutput()) {
    char buffer[2048] = {0};
    va_list ap;
    va_start(ap, in_pFmt);
    _vsnprintf_s(buffer, sizeof(buffer), _TRUNCATE, in_pFmt, ap);
    va_end(ap);
    this->WriteFmt(in_pSourceFileName, in_SourceLineNum, "[%05d] [%d] %s", in_Type, in_hPartyID, buffer);
  }
}
