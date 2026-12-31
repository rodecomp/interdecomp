#include "RagnarokServer/shared/N3MessageMgr.h"

#include <new>

#include "RagnarokServer/shared/N3Inter.h"
#include "RagnarokServer/shared/N3SyncObject.h"

// GLOBAL: gl_00018
N3MessageMgr* N3MessageMgr::m_cpSelf = NULL;

// OFFSET: 0x004384F8
// FUNCTION: fn_01942
N3MessageMgr::N3MessageMgr() {
  m_bOK = false;
  ::InitializeCriticalSection(&m_CS);
  m_bOK = true;
}

// OFFSET: 0x00438539
// FUNCTION: fn_01943
N3MessageMgr::~N3MessageMgr() {
  ::DeleteCriticalSection(&m_CS);
}

// OFFSET: 0x004385B9
// FUNCTION: fn_01945
bool N3MessageMgr::CreateInstance() {
  m_cpSelf = new (std::nothrow) N3MessageMgr();
  if (m_cpSelf == NULL)
    return false;
  if (!m_cpSelf->isOK()) {
    delete m_cpSelf;
    m_cpSelf = NULL;
    return false;
  }
  return true;
}

// OFFSET: 0x0043861A
// FUNCTION: fn_01946
void N3MessageMgr::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}

// OFFSET: 0x00438632
// FUNCTION: fn_01947
bool N3MessageMgr::Insert(const unsigned int in_hID, N3Inter* in_cpInter) {
  N3SyncObject sync(m_CS);
  OBJCONTAINER::value_type value(in_hID, in_cpInter);
  std::pair<OBJCONTAINERITOR, bool> ret = m_ObjContainer.insert(value);
  return ret.second;
}

// OFFSET: 0x004386FC
// FUNCTION: fn_01949
void N3MessageMgr::Remove(const unsigned int in_hID, N3Inter* in_cpInter) {
  N3SyncObject sync(m_CS);
  OBJCONTAINER::const_iterator itor = m_ObjContainer.find(in_hID);
  if (itor == m_ObjContainer.end())
    return;
  if (itor->second != in_cpInter)
    return;
  m_ObjContainer.erase(itor);
}

// OFFSET: 0x00438692
// FUNCTION: fn_01948
bool N3MessageMgr::Post(const unsigned int in_ToInter, const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam) {
  N3SyncObject sync(m_CS);
  OBJCONTAINER::const_iterator itor = m_ObjContainer.find(in_ToInter);
  if (itor == m_ObjContainer.end())
    return false;
  itor->second->Receive(in_Msg, in_wParam, in_lParam);
  return true;
}
