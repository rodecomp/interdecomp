#include "RagnarokServer/shared/N2SyncObject.h"

// OFFSET: 0x00438478
// FUNCTION: fn_01939
N2SyncObject::N2SyncObject(CRITICAL_SECTION& in_CS) : m_CS(in_CS) {
  ::EnterCriticalSection(&m_CS);
}

// OFFSET: 0x00438498
// FUNCTION: fn_01940
N2SyncObject::~N2SyncObject() {
  ::LeaveCriticalSection(&m_CS);
}
