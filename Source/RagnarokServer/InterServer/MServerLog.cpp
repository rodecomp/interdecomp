#define _NO_CRT_STDIO_INLINE
#include "RagnarokServer/InterServer/MServerLog.h"
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <new>

#include "RagnarokServer/shared/NSyncObject.h"

extern "C" int __vsnprintf_l(char* buffer, size_t count, const char* format, _locale_t locale, va_list argList);

// OFFSET: 0x0040EC34
// FUNCTION: fn_00636
inline int _snprintf(char* buffer, size_t count, const char* format, ...) {
  va_list argList;
  va_start(argList, format);
  int result = __vsnprintf_l(buffer, count, format, NULL, argList);
  va_end(argList);
  return result;
}

// GLOBAL: gl_00058
CMServerLog* CMServerLog::m_cpSelf = NULL;

// OFFSET: 0x00416A81
// FUNCTION: fn_00851
CMServerLog::CMServerLog() : m_bOK(false) {
  ::InitializeCriticalSection(&m_CS);
  CreateDirectoryA("MServerLog", NULL);

  SYSTEMTIME st;
  GetLocalTime(&st);
  _snprintf(m_fileName, sizeof(m_fileName), "MServerLog/Mserverlog(%04d%02d%02d).txt", st.wYear, st.wMonth, st.wDay);
  m_bOK = true;
}

// OFFSET: 0x00416B5B
// FUNCTION: fn_00854
bool CMServerLog::CreateInstance() {
  if (m_cpSelf != NULL)
    return false;

  m_cpSelf = new (std::nothrow) CMServerLog();
  if (m_cpSelf == NULL)
    return false;

  if (!m_cpSelf->isOK()) {
    delete m_cpSelf;
    m_cpSelf = NULL;
    return false;
  }
  return true;
}

// OFFSET: 0x00416BC8
// FUNCTION: fn_00855
void CMServerLog::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}

// OFFSET: 0x00416BE0
// FUNCTION: fn_00856
void CMServerLog::fn_00856(const char* format, ...) {
  if (this != NULL) {
    char buffer[2048];
    memset(buffer, 0, sizeof(buffer));
    va_list ap;
    va_start(ap, format);
    __vsnprintf_l(buffer, sizeof(buffer) - 1, format, NULL, ap);
    va_end(ap);

    NSyncObject sync(m_CS);
    FILE* fp = fopen(m_fileName, "a");
    if (fp != NULL) {
      SYSTEMTIME st;
      GetLocalTime(&st);
      fprintf(
        fp, "%02d-%02d-%02d %02d:%02d:%02d.%03d %s\n", st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute, st.wSecond, st.wMilliseconds, buffer
      );
      fclose(fp);
    }
  }
}
