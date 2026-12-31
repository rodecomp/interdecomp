#include "RagnarokServer/InterServer/AsyncDBWork_CharacterDB/CRequestCharacterDBWorkMessage.h"

#include "RagnarokServer/shared/N3SyncObject.h"

namespace std {
template <>
list<CCharacterDBWorkPtr>::iterator list<CCharacterDBWorkPtr>::erase(const_iterator _Where);

// OFFSET: 0x00405A66
// FUNCTION: fn_00273
template <>
list<CCharacterDBWorkPtr>::iterator list<CCharacterDBWorkPtr>::erase(const_iterator _Where) {
  _Nodeptr _Pnode = this->_Unlinknode(_Where++);
  this->_Freenode(_Pnode);
  return (this->_Make_iter(_Where));
}

// OFFSET: 0x0040545A
// FUNCTION: fn_00255
template <>
_List_alloc<_List_base_types<int, allocator<int> > >::~_List_alloc() noexcept {
  _Freeheadnode(_Get_data()._Myhead);
}


// OFFSET: 0x004054D6
// FUNCTION: fn_00257
template <>
list<int>::~list() noexcept {
  _Tidy();
}

// OFFSET: 0x00405525
// FUNCTION: fn_00258
template <>
list<CCharacterDBWorkPtr>::~list() noexcept {
  _Tidy();
}
}

// OFFSET: 0x004053F4
// FUNCTION: fn_00254
CRequestCharacterDBWorkMessage::CRequestCharacterDBWorkMessage() : m_WaitCnt(0), m_hSemaphore(NULL), m_bOK(false) {
  m_WorkList.clear();
  if (this->Init() == true)
    m_bOK = true;
}

// OFFSET: 0x00405574
// FUNCTION: fn_00259
CRequestCharacterDBWorkMessage::~CRequestCharacterDBWorkMessage() {
  this->Release();
}

// OFFSET: 0x004055F7
// FUNCTION: fn_00261
void CRequestCharacterDBWorkMessage::Complete(int in_Key) {
  N3SyncObject sync(m_CS);

  std::list<int>::iterator itor = std::find(m_ProcessingKeyList.begin(), m_ProcessingKeyList.end(), in_Key);
  if (m_ProcessingKeyList.end() != itor)
    m_ProcessingKeyList.erase(itor);

  if (m_WaitCnt > 0) {
    --m_WaitCnt;
    ::ReleaseSemaphore(m_hSemaphore, 1, NULL);
  }
}

// OFFSET: 0x00405672
// FUNCTION: fn_00262
bool CRequestCharacterDBWorkMessage::Init() {
  ::InitializeCriticalSection(&m_CS);
  m_hSemaphore = ::CreateSemaphoreA(NULL, 0, 0x7FFFFFFF, "");
  return m_hSemaphore != NULL;
}

// OFFSET: 0x0040569D
// FUNCTION: fn_00263
void CRequestCharacterDBWorkMessage::Release() {
  ::LeaveCriticalSection(&m_CS);
  if (m_hSemaphore != NULL) {
    ::CloseHandle(m_hSemaphore);
    m_hSemaphore = NULL;
  }
}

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
