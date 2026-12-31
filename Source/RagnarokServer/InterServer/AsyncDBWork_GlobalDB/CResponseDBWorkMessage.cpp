#include "RagnarokServer/InterServer/AsyncDBWork_GlobalDB/CResponseDBWorkMessage.h"

#include "RagnarokServer/shared/N3SyncObject.h"

// OFFSET: 0x00436ECF
// FUNCTION: fn_01862
CResponseDBWorkMessage::CResponseDBWorkMessage() {
  m_WorkQueue.clear();
  this->Init();
}

// OFFSET: 0x00436F14
// FUNCTION: fn_01863
CResponseDBWorkMessage::~CResponseDBWorkMessage() {
  this->Release();
}

// FOLDED: fn_00280
void CResponseDBWorkMessage::Init() {
  ::InitializeCriticalSection(&m_CS);
}

// FOLDED: fn_00281
void CResponseDBWorkMessage::Release() {
  ::LeaveCriticalSection(&m_CS);
}

// FOLDED: fn_00282
std::pair<bool, CGlobalDBWorkPtr> CResponseDBWorkMessage::Pop() {
  N3SyncObject sync(m_CS);

  if (m_WorkQueue.empty())
    return std::make_pair(false, CGlobalDBWorkPtr());

  CGlobalDBWorkPtr work(m_WorkQueue.front());
  m_WorkQueue.pop_front();
  return std::make_pair(true, work);
}

// FOLDED: fn_00283
void CResponseDBWorkMessage::Push(CGlobalDBWorkPtr in_Work) {
  N3SyncObject sync(m_CS);
  m_WorkQueue.push_back(in_Work);
}
