#include "RagnarokServer/shared/ThreadSafeBuffer.h"
#include <winsock2.h>
#include <windows.h>
#include <stdarg.h>
#include <stdio.h>

#include <map>
#include <regex>

#include "RagnarokServer/shared/NIPAddr.h"
#include "RagnarokServer/shared/NSyncObject.h"

namespace {

struct lCBuffer {
  /* 0000 */ char m_Text[2048];
};

static_assert(sizeof(lCBuffer) == 0x800, "");

class ThreadSafeBuffer {
private:
  /* 0004 */ CRITICAL_SECTION m_CS;
  /* 001C */ std::map<int, lCBuffer> m_Buffers;

public:
  ThreadSafeBuffer();
  virtual ~ThreadSafeBuffer();

  char* GetBuffer();
};

static_assert(sizeof(ThreadSafeBuffer) == 0x24, "");

// OFFSET: 0x00440F51
// FUNCTION: fn_02339
ThreadSafeBuffer::ThreadSafeBuffer() {
  InitializeCriticalSection(&this->m_CS);
}

// OFFSET: 0x00441AD6
// FUNCTION: fn_02377
ThreadSafeBuffer::~ThreadSafeBuffer() {
  DeleteCriticalSection(&this->m_CS);
}

// OFFSET: 0x004424AC
// FUNCTION: fn_02417
char* ThreadSafeBuffer::GetBuffer() {
  NSyncObject sync(this->m_CS);
  int threadHandle = reinterpret_cast<int>(GetCurrentThread());

  if (this->m_Buffers.find(threadHandle) == this->m_Buffers.end())
    this->m_Buffers[threadHandle] = lCBuffer();

  return this->m_Buffers[threadHandle].m_Text;
}

}


// OFFSET: 0x00442558
// FUNCTION: fn_02418
const char* fn_02418(const char* in_pFmt, ...) {
  // GLOBAL: gl_00161
  static ThreadSafeBuffer formatBuffer;

  va_list ap;
  va_start(ap, in_pFmt);
  _vsnprintf(formatBuffer.GetBuffer(), sizeof(lCBuffer), in_pFmt, ap);
  va_end(ap);
  return formatBuffer.GetBuffer();
}

// OFFSET: 0x004425E9
// FUNCTION: fn_02419
std::string fn_02419(std::string in_ConnectStr) {
  std::regex pattern("PWD=.*?;");
  return std::regex_replace(in_ConnectStr, pattern, std::string("PWD=XXX;"));
}

// OFFSET: 0x0044266A
// FUNCTION: fn_02420
const char* fn_02420(const NIPAddr& in_IPAddr) {
  // GLOBAL: gl_00162
  static ThreadSafeBuffer buffer;

  in_addr addr;
  addr.s_addr = in_IPAddr.m_IPAddr;
  _snprintf_s(buffer.GetBuffer(), sizeof(lCBuffer), _TRUNCATE, "%s", inet_ntoa(addr));
  return buffer.GetBuffer();
}
