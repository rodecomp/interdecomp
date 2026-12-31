#include "RagnarokServer/InterServer/AsyncDBWork_GlobalDB/CGlobalDBWork.h"

// OFFSET: 0x00437059
// FUNCTION: fn_01868
CGlobalDBWork::~CGlobalDBWork() {
}

// OFFSET: 0x004370EC
// FUNCTION: fn_01871
void CDeleteNpcProvideExpInfo::Set(int index) {
  m_index = index;
  m_nUnknown001C = 1;
}

// OFFSET: 0x00437100
// FUNCTION: fn_01872
void CDeleteNpcProvideExpInfo::Reset() {
  m_index = 0;
}
