#include "RagnarokServer/shared/NSyncObject.h"

// OFFSET: 0x00447308
// FUNCTION: fn_02590
NSyncObject::NSyncObject(CRITICAL_SECTION& in_CS) : m_CS(in_CS) {
  EnterCriticalSection(&this->m_CS);
}

// OFFSET: 0x00447328
// FUNCTION: fn_02591
NSyncObject::~NSyncObject() {
  LeaveCriticalSection(&this->m_CS);
}
