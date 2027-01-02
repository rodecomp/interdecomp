#pragma once

#include <cstddef>

class NMemoryHelper {
public:
  /* 0008 */ char* m_pBuffer;
  /* 0010 */ __int64 m_BufferSize;
  /* 0018 */ __int64 m_AllocatedSize;

  // INLINED
  NMemoryHelper(char* in_pBuffer, const __int64 in_BufferSize) : m_pBuffer(in_pBuffer), m_BufferSize(in_BufferSize), m_AllocatedSize(0) {
  }
  // OFFSET: 0x0040F603
  // FUNCTION: fn_00674
  virtual ~NMemoryHelper() {
  }

  // OFFSET: 0x00410DFA
  // FUNCTION: fn_00681
  char* Alloc(const __int64 in_Size) {
    __int64 allocatedSize = m_AllocatedSize + in_Size;
    if (allocatedSize > m_BufferSize) {
      return NULL;
    }
    char* result = m_pBuffer + m_AllocatedSize;
    m_AllocatedSize = allocatedSize;
    return result;
  }
  // INLINED
  __int64 GetUsedBytes() const {
    return m_AllocatedSize;
  }
};

static_assert(sizeof(NMemoryHelper) == 0x20, "");
