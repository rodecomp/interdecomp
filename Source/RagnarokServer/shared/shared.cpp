#include "RagnarokServer/shared/shared.h"

#include <stdarg.h>
#include <stdio.h>

#include <new>

// GLOBAL: gl_00067
void (*Trace)(const char* in_pFmt, ...) = TraceO;

// GLOBAL: gl_00068
NTraceLog* NTraceLog::m_cpSelf = NULL;

// OFFSET: 0x00451197
// FUNCTION: fn_02636
void TraceO(const char* in_pFmt, ...) {
  char buffer[1024 + 1] = {0};
  va_list ap;
  va_start(ap, in_pFmt);
  _vsnprintf(buffer, 1024, in_pFmt, ap);
  va_end(ap);
  OutputDebugStringA(buffer);
}

// OFFSET: 0x004511F3
// FUNCTION: fn_02637
void InitializeSharedLib(int in_InstallFilter, int in_TraceMode) {
  switch (in_TraceMode) {
  case 0:
    Trace = TraceN;
    break;
  case 1:
    Trace = TraceF;
    break;
  case 2:
    Trace = TraceO;
    break;
  default:
    Trace = TraceN;
    break;
  }
}

// OFFSET: 0x00451222
// FUNCTION: fn_02638
void TraceF(const char* in_pFmt, ...) {
  char buffer[1024];
  va_list ap;
  va_start(ap, in_pFmt);
  _vsnprintf_s(buffer, sizeof(buffer), _TRUNCATE, in_pFmt, ap);
  va_end(ap);
  NTraceLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\shared\\shared.cpp", 212, buffer);
}

// FOLDED: fn_00038
void TraceN(const char* in_pFmt, ...) {
}

// OFFSET: 0x0045127C
// FUNCTION: fn_02639
NTraceLog::NTraceLog() : NFileLog("logs", "Trace", false), m_bOK(false) {
  if (NFileLog::isOK())
    m_bOK = true;
}

// OFFSET: 0x004512C8
// FUNCTION: fn_02640
NTraceLog::~NTraceLog() {
}

// OFFSET: 0x0045132F
// FUNCTION: fn_02642
bool NTraceLog::CreateInstance() {
  if (m_cpSelf != NULL)
    return false;

  m_cpSelf = new (std::nothrow) NTraceLog();
  if (m_cpSelf == NULL)
    return false;
  if (!m_cpSelf->isOK()) {
    delete m_cpSelf;
    m_cpSelf = NULL;
    return false;
  }
  return true;
}

// OFFSET: 0x0045139F
// FUNCTION: fn_02643
void NTraceLog::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}
