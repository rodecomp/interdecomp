#include "RagnarokServer/shared/NOutputTextMgr.h"

#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <new>

#include "RagnarokServer/shared/NSyncObject.h"

// GLOBAL: gl_00025
NOutputTextMgr* NOutputTextMgr::m_cpSelf = NULL;

// OFFSET: 0x0043965D
// FUNCTION: fn_01969
NOutputTextMgr::NOutputTextMgr() : m_LineCnt(0) {
  m_bOK = false;
  ::InitializeCriticalSection(&m_CS);
  m_bOK = true;
}

// OFFSET: 0x00439776
// FUNCTION: fn_01973
NOutputTextMgr::~NOutputTextMgr() {
  for (std::map<unsigned int, std::vector<char>>::iterator iter = m_Note.begin(); iter != m_Note.end(); ++iter)
    iter->second.clear();
  m_Note.clear();
  ::DeleteCriticalSection(&m_CS);
}

// OFFSET: 0x00439876
// FUNCTION: fn_01976
bool NOutputTextMgr::CreateInstance() {
  if (m_cpSelf != NULL)
    return false;

  m_cpSelf = new (std::nothrow) NOutputTextMgr();
  if (m_cpSelf == NULL)
    return false;
  if (!m_cpSelf->isOK()) {
    delete m_cpSelf;
    m_cpSelf = NULL;
    return false;
  }
  return true;
}

// OFFSET: 0x004398E0
// FUNCTION: fn_01977
void NOutputTextMgr::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}

// OFFSET: 0x004398F8
// FUNCTION: fn_01978
unsigned int NOutputTextMgr::GetMaxLineCnt() {
  NSyncObject sync(m_CS);
  return m_LineCnt;
}

// OFFSET: 0x0043992D
// FUNCTION: fn_01979
std::string NOutputTextMgr::GetText(const unsigned int in_LineNum) {
  NSyncObject sync(m_CS);
  std::map<unsigned int, std::vector<char>>::iterator iter = m_Note.find(in_LineNum);
  if (iter == m_Note.end())
    return std::string("");

  const std::vector<char>& text = iter->second;
  return std::string(text.begin(), text.end());
}

// OFFSET: 0x004399AD
// FUNCTION: fn_01980
void NOutputTextMgr::Insert(std::string in_Text) {
  if (this == NULL)
    return;

  NSyncObject sync(m_CS);
  SYSTEMTIME st;
  GetLocalTime(&st);
  char buffer[2048] = "00:00:00:0000";
  sprintf_s(buffer, sizeof(buffer), "[%02d:%02d:%02d:%04d] %s", st.wHour, st.wMinute, st.wSecond, st.wMilliseconds, in_Text.c_str());

  ++m_LineCnt;
  m_Note.insert(std::make_pair(m_LineCnt, std::vector<char>(buffer, buffer + strlen(buffer))));
  if (m_Note.size() > 50)
    m_Note.erase(m_Note.begin());
}

// OFFSET: 0x00439B22
// FUNCTION: fn_01981
void NOutputTextMgr::InsertFmt(const char* in_pFmt, ...) {
  if (this == NULL)
    return;

  char buffer[2048 + 1] = {0};
  va_list ap;
  va_start(ap, in_pFmt);
  _vsnprintf(buffer, 2048, in_pFmt, ap);
  va_end(ap);
  this->Insert(buffer);
}

