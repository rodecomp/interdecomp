#include "RagnarokServer/InterServer/CRecycleDBMgr.h"

#include "RagnarokServer/InterServer/AsyncDBWork_CharacterDB/CAddClanMemberADBWork.h"
#include "RagnarokServer/InterServer/AsyncDBWork_CharacterDB/CDeleteClanMemberADBWork.h"
#include "RagnarokServer/InterServer/AsyncDBWork_CharacterDB/CUpdateClanMemberADBWork.h"

#include <map>
#include <vector>

// OFFSET: 0x0040131B
// FUNCTION: fn_00028
CCharacterDBWork::CCharacterDBWork() {
  m_nUnknown001C = 0;
}

// OFFSET: 0x0040134B
// FUNCTION: fn_00029
CRecycleObject::CRecycleObject() : m_strName("") {
}

// OFFSET: 0x0040141A
// FUNCTION: fn_00032
CCharacterDBWork::~CCharacterDBWork() {
}

// OFFSET: 0x00403B91
// FUNCTION: fn_00170
CRecycleDBMgr::CRecycleDBMgr() {
  this->Init();
}

// OFFSET: 0x004040BB
// FUNCTION: fn_00186
CRecycleDBMgr::~CRecycleDBMgr() {
}

// OFFSET: 0x0040451E
// FUNCTION: fn_00202
void CRecycleDBMgr::Init() {
  this->Insert("CDeleteClanMemberADBWork", new CRecycleObjectMemoryPool<CDeleteClanMemberADBWork>(0));
  this->Insert("CAddClanMemberADBWork", new CRecycleObjectMemoryPool<CAddClanMemberADBWork>(0));
  this->Insert("CUpdateClanMemberADBWork", new CRecycleObjectMemoryPool<CUpdateClanMemberADBWork>(0));
}
