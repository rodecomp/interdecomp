#include "RagnarokServer/InterServer/AsyncDBWork_CharacterDB/CRequestCharacterDBWorkMessage.h"

#include "RagnarokServer/shared/N3SyncObject.h"

// OFFSET: 0x004056BF
// FUNCTION: fn_00264
CCharacterDBWorkPtr CRequestCharacterDBWorkMessage::Pop() {
  // GLOBAL: gl_00213
  static CCharacterDBWorkPtr emptyWork;

  N3SyncObject sync(m_CS);

  if (m_WorkList.empty())
    return emptyWork;

  int cnt = 1;
  for (std::list<CCharacterDBWorkPtr>::iterator itor = m_WorkList.begin(); itor != m_WorkList.end() && cnt <= 40; ++itor, ++cnt) {
    CCharacterDBWorkPtr work(*itor);
    if (work.Get()->m_nUnknown001C == 0 || !this->isProcessing(work.Get()->m_nUnknown001C)) {
      this->InsertProcessingKey(work.Get()->m_nUnknown001C);
      m_WorkList.erase(itor);
      return work;
    }
  }

  ++m_WaitCnt;
  return emptyWork;
}

// OFFSET: 0x00405869
// FUNCTION: fn_00265
void CRequestCharacterDBWorkMessage::Push(CCharacterDBWorkPtr in_Work) {
  N3SyncObject sync(m_CS);
  m_WorkList.push_back(in_Work);
  ::ReleaseSemaphore(m_hSemaphore, 1, NULL);
}
