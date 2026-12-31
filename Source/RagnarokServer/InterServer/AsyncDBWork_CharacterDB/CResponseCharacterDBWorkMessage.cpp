#include "RagnarokServer/InterServer/AsyncDBWork_CharacterDB/CResponseCharacterDBWorkMessage.h"

#include "RagnarokServer/shared/N3SyncObject.h"

namespace std {
// OFFSET: 0x00405B45
// FUNCTION: fn_00277
template <>
deque<CCharacterDBWorkPtr>::~deque() noexcept {
  _Tidy();
}
}

// OFFSET: 0x00405B00
// FUNCTION: fn_00276
CResponseCharacterDBWorkMessage::CResponseCharacterDBWorkMessage() {
  m_WorkQueue.clear();
  this->Init();
}

// OFFSET: 0x00405B97
// FUNCTION: fn_00278
CResponseCharacterDBWorkMessage::~CResponseCharacterDBWorkMessage() {
  this->Release();
}

// OFFSET: 0x00405C0B
// FUNCTION: fn_00280
void CResponseCharacterDBWorkMessage::Init() {
  ::InitializeCriticalSection(&m_CS);
}

// OFFSET: 0x00405C16
// FUNCTION: fn_00281
void CResponseCharacterDBWorkMessage::Release() {
  ::LeaveCriticalSection(&m_CS);
}

// OFFSET: 0x00405C21
// FUNCTION: fn_00282
std::pair<bool, CCharacterDBWorkPtr> CResponseCharacterDBWorkMessage::Pop() {
  N3SyncObject sync(m_CS);

  if (m_WorkQueue.empty())
    return std::make_pair(false, CCharacterDBWorkPtr());

  CCharacterDBWorkPtr work(m_WorkQueue.front());
  m_WorkQueue.pop_front();
  return std::make_pair(true, work);
}

// OFFSET: 0x00405CC8
// FUNCTION: fn_00283
void CResponseCharacterDBWorkMessage::Push(CCharacterDBWorkPtr in_Work) {
  N3SyncObject sync(m_CS);
  m_WorkQueue.push_back(in_Work);
}
