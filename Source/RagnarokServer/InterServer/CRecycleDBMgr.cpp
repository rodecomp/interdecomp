#include "RagnarokServer/InterServer/CRecycleDBMgr.h"
#include "RagnarokServer/shared/N2SyncObject.h"

// OFFSET: 0x0040134B
// FUNCTION: fn_00029
CRecycleObject::CRecycleObject() : m_strName("") {
}

// OFFSET: 0x0040131B
// FUNCTION: fn_00028
CCharacterDBWork::CCharacterDBWork() {
  m_nUnknown001C = 0;
}


// OFFSET: 0x00405F41
// FUNCTION: fn_00292
void CAddClanMemberADBWork::Reset() {
  m_nUnknown0024 = 0;
  m_nUnknown0028 = 0;
  m_nUnknown0020 = 0;
}


// OFFSET: 0x00406100
// FUNCTION: fn_00298
void CDeleteClanMemberADBWork::Reset() {
  m_nUnknown0020 = 0;
  m_nUnknown0024 = 0;
  m_nUnknown0028 = 0;
}


