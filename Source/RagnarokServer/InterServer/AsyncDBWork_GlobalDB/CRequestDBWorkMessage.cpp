#include "RagnarokServer/InterServer/AsyncDBWork_GlobalDB/CRequestDBWorkMessage.h"

#include "RagnarokServer/shared/N3SyncObject.h"

// OFFSET: 0x00436C3C
// FUNCTION: fn_01858
CRequestDBWorkMessage::CRequestDBWorkMessage() : m_WaitCnt(0), m_hSemaphore(NULL), m_bOK(false) {
  m_WorkList.clear();
  if (this->Init() == true)
    m_bOK = true;
}

// OFFSET: 0x00436CA2
// FUNCTION: fn_01859
CRequestDBWorkMessage::~CRequestDBWorkMessage() {
  this->Release();
}

// FOLDED: fn_00262
bool CRequestDBWorkMessage::Init() {
  ::InitializeCriticalSection(&m_CS);
  m_hSemaphore = ::CreateSemaphoreA(NULL, 0, 0x7FFFFFFF, "");
  return m_hSemaphore != NULL;
}

// FOLDED: fn_00263
void CRequestDBWorkMessage::Release() {
  ::LeaveCriticalSection(&m_CS);
  if (m_hSemaphore != NULL) {
    ::CloseHandle(m_hSemaphore);
    m_hSemaphore = NULL;
  }
}

// FOLDED: fn_00261
void CRequestDBWorkMessage::Complete(int in_Key) {
  N3SyncObject sync(m_CS);

  std::list<int>::iterator itor = std::find(m_ProcessingKeyList.begin(), m_ProcessingKeyList.end(), in_Key);
  if (m_ProcessingKeyList.end() != itor)
    m_ProcessingKeyList.erase(itor);

  if (m_WaitCnt > 0) {
    --m_WaitCnt;
    ::ReleaseSemaphore(m_hSemaphore, 1, NULL);
  }
}

// OFFSET: 0x00436D25
// FUNCTION: fn_01861
CGlobalDBWorkPtr CRequestDBWorkMessage::Pop() {
  // GLOBAL: gl_00216
  static CGlobalDBWorkPtr emptyWork;

  N3SyncObject sync(m_CS);

  if (m_WorkList.empty())
    return emptyWork;

  int cnt = 1;
  for (std::list<CGlobalDBWorkPtr>::iterator itor = m_WorkList.begin(); itor != m_WorkList.end() && cnt <= 40; ++itor, ++cnt) {
    CGlobalDBWorkPtr work(*itor);
    if (work.Get()->m_nUnknown001C == 0 || !this->isProcessing(work.Get()->m_nUnknown001C)) {
      this->InsertProcessingKey(work.Get()->m_nUnknown001C);
      m_WorkList.erase(itor);
      return work;
    }
  }

  ++m_WaitCnt;
  return emptyWork;
}

// FOLDED: fn_00265
void CRequestDBWorkMessage::Push(CGlobalDBWorkPtr in_Work) {
  N3SyncObject sync(m_CS);
  m_WorkList.push_back(in_Work);
  ::ReleaseSemaphore(m_hSemaphore, 1, NULL);
}
