#include "RagnarokServer/shared/NFileLog.h"

#include <io.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

#include "RagnarokServer/shared/NSyncObject.h"

static const int MAX_LOG_FILE_SIZE = 3 * 1024 * 1024;

// OFFSET: 0x00438766
// FUNCTION: fn_01950
NFileLog::NFileLog(const char* in_pFolder, const char* in_pName, bool in_bOutput) : m_bOutput(in_bOutput), m_FileIndex(0), m_FileSize(0) {
  m_bOK = false;
  ::InitializeCriticalSection(&m_CS);
  if (this->Create(in_pFolder, in_pName))
    m_bOK = true;
}

// OFFSET: 0x004387AF
// FUNCTION: fn_01951
NFileLog::~NFileLog() {
  ::DeleteCriticalSection(&m_CS);
}

// INLINED
__forceinline int NFileLog::GetFileIndex() {
  int lastIndex = -1;
  int index;
  for (index = 0;; ++index) {
    char fileName[1024] = {0};
    char baseName[1024] = {0};
    _snprintf_s(baseName, sizeof(baseName), _TRUNCATE, "%s\\%s(%04d%02d%02d)", m_Path, m_FileName, m_Year, m_Month, m_Day);
    if (index == 0)
      _snprintf_s(fileName, sizeof(fileName), _TRUNCATE, "%s.txt", baseName);
    else
      _snprintf_s(fileName, sizeof(fileName), _TRUNCATE, "%s-%04d.txt", baseName, index);
    if (_access(fileName, 0) != 0)
      break;
    lastIndex = index;
  }

  if (lastIndex >= 0) {
    char fileName[1024] = {0};
    char baseName[1024] = {0};
    _snprintf_s(baseName, sizeof(baseName), _TRUNCATE, "%s\\%s(%04d%02d%02d)", m_Path, m_FileName, m_Year, m_Month, m_Day);
    if (lastIndex == 0)
      _snprintf_s(fileName, sizeof(fileName), _TRUNCATE, "%s.txt", baseName);
    else
      _snprintf_s(fileName, sizeof(fileName), _TRUNCATE, "%s-%04d.txt", baseName, lastIndex);

    FILE* fp = NULL;
    if (fopen_s(&fp, fileName, "r") == 0 && fp != NULL) {
      fseek(fp, 0, SEEK_END);
      m_FileSize = ftell(fp);
      fclose(fp);
      if (m_FileSize < MAX_LOG_FILE_SIZE)
        return lastIndex;
    }
  }

  m_FileSize = 0;
  return index;
}

// OFFSET: 0x00438813
// FUNCTION: fn_01953
bool NFileLog::Create(const char* in_pFolder, const char* in_pName) {
  char currentDirectory[1024] = {0};
  GetCurrentDirectoryA(sizeof(currentDirectory), currentDirectory);
  _snprintf_s(m_Path, sizeof(m_Path), _TRUNCATE, "%s\\%s", currentDirectory, in_pFolder);
  CreateDirectoryA(m_Path, NULL);

  SYSTEMTIME st;
  GetLocalTime(&st);
  _snprintf_s(m_FileName, sizeof(m_FileName), _TRUNCATE, "%s", in_pName);
  m_Year = st.wYear;
  m_Month = st.wMonth;
  m_Day = st.wDay;
  this->DeleteLogFile(m_Path, m_FileName, 180);

  m_FileIndex = this->GetFileIndex();
  if (static_cast<unsigned int>(m_FileIndex) > 9999)
    return false;
  return true;
}

// OFFSET: 0x00438AEE
// FUNCTION: fn_01954
void NFileLog::DeleteLogFile(const char* in_pPath, const char* in_pName, unsigned int in_Days) {
  if (in_Days > 365)
    return;

  __time32_t deleteTime = _time32(NULL) - in_Days * 24 * 60 * 60;
  tm date = *_localtime32(&deleteTime);

  char prefix[260] = {0};
  _snprintf_s(prefix, sizeof(prefix), _TRUNCATE, "%s(%04d%02d%2d)", in_pName, date.tm_year + 1900, date.tm_mon, date.tm_mday);

  char findPath[1024] = {0};
  _snprintf_s(findPath, sizeof(findPath), _TRUNCATE, "%s\\%s*.*", in_pPath, in_pName);

  WIN32_FIND_DATAA findData = {0};
  HANDLE hFind = FindFirstFileA(findPath, &findData);
  if (hFind == INVALID_HANDLE_VALUE)
    return;

  do {
    if (strncmp(findData.cFileName, prefix, strlen(prefix)) < 0) {
      char deletePath[260] = {0};
      _snprintf_s(deletePath, sizeof(deletePath), _TRUNCATE, "%s\\%s", in_pPath, findData.cFileName);
      _unlink(deletePath);
    }
  } while (FindNextFileA(hFind, &findData));
  FindClose(hFind);
}

// INLINED
static __forceinline int ResetLogIndex(int& fileIndex, int& fileSize) {
  fileIndex = 0;
  const int firstIndex = fileIndex;
  fileSize = 0;
  return firstIndex;
}

// INLINED
__forceinline void NFileLog::GetFileName(char (&out_FileName)[1024], int in_Year, int in_Month, int in_Day, int in_FileIndex) {
  if (m_Year != in_Year || m_Month != in_Month || m_Day != in_Day) {
    m_Year = in_Year;
    m_Month = in_Month;
    m_Day = in_Day;
    in_FileIndex = ResetLogIndex(m_FileIndex, m_FileSize);
  }

  char baseName[1024] = {0};
  _snprintf_s(baseName, sizeof(baseName), _TRUNCATE, "%s\\%s(%04d%02d%02d)", m_Path, m_FileName, in_Year, in_Month, in_Day);
  if (in_FileIndex == 0)
    _snprintf_s(out_FileName, sizeof(out_FileName), _TRUNCATE, "%s.txt", baseName);
  else
    _snprintf_s(out_FileName, sizeof(out_FileName), _TRUNCATE, "%s-%04d.txt", baseName, in_FileIndex);
}

// INLINED
__forceinline void NFileLog::Write(const char* in_pSourceFileName, int in_SourceLineNum, const char* in_pText) {
  const char* sourceFileName = in_pSourceFileName;
  if (strrchr(in_pSourceFileName, '\\') != NULL)
    sourceFileName = strrchr(in_pSourceFileName, '\\') + 1;

  NSyncObject sync(m_CS);
  SYSTEMTIME st = {0};
  GetLocalTime(&st);
  char fileName[1024] = {0};
  this->GetFileName(fileName, st.wYear, st.wMonth, st.wDay, m_FileIndex);

  FILE* fp = NULL;
  if (fopen_s(&fp, fileName, "a") == 0 && fp != NULL) {
    char source[260] = {0};
    _snprintf_s(source, sizeof(source), _TRUNCATE, "%s(%d)", sourceFileName, in_SourceLineNum);
    m_FileSize += fprintf(
      fp, "%-30s [%02d-%02d-%02d %02d:%02d:%02d.%03d] %s\n", source, st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute, st.wSecond, st.wMilliseconds, in_pText
    );
    if (m_FileSize > MAX_LOG_FILE_SIZE) {
      ++m_FileIndex;
      m_FileSize = 0;
    }
    fclose(fp);
    fp = NULL;
  } else {
    CreateDirectoryA(m_Path, NULL);
  }
}

// OFFSET: 0x00438C82
// FUNCTION: fn_01955
void NFileLog::WriteFmtAlways(const char* in_pSourceFileName, int in_SourceLineNum, const char* in_pFmt, ...) {
  if (this == NULL)
    return;

  char buffer[2048] = {0};
  va_list ap;
  va_start(ap, in_pFmt);
  _vsnprintf_s(buffer, sizeof(buffer), _TRUNCATE, in_pFmt, ap);
  this->Write(in_pSourceFileName, in_SourceLineNum, buffer);
}

// OFFSET: 0x00438F64
// FUNCTION: fn_01956
bool NFileLog::GetOutput() const {
  if (this == NULL)
    return false;
  return m_bOutput;
}

// OFFSET: 0x00438F6F
// FUNCTION: fn_01957
void NFileLog::SetOutput(bool in_bOutput) {
  if (this != NULL)
    m_bOutput = in_bOutput;
}

// OFFSET: 0x00438F80
// FUNCTION: fn_01958
void NFileLog::WriteFmt(const char* in_pSourceFileName, int in_SourceLineNum, const char* in_pFmt, ...) {
  if (this == NULL || !m_bOutput)
    return;

  char buffer[2048] = {0};
  va_list ap;
  va_start(ap, in_pFmt);
  _vsnprintf_s(buffer, sizeof(buffer), _TRUNCATE, in_pFmt, ap);
  this->Write(in_pSourceFileName, in_SourceLineNum, buffer);
}
