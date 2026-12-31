#include "RagnarokServer/shared/N3SyncObject.h"

// OFFSET: 0x0043A2A4
// FUNCTION: fn_02006
N3SyncObject::N3SyncObject(CRITICAL_SECTION& in_CS) : m_CS(in_CS) {
  EnterCriticalSection(&this->m_CS);
}

// OFFSET: 0x0043A2C4
// FUNCTION: fn_02007
N3SyncObject::~N3SyncObject() {
  LeaveCriticalSection(&this->m_CS);
}
