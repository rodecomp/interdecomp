#include "RagnarokServer/shared/NMessageMgr.h"

#include <new>

#include "RagnarokServer/shared/NSyncObject.h"

// GLOBAL: gl_00149
NMessageMgr* NMessageMgr::m_cpSelf = NULL;

// OFFSET: 0x00455441
// FUNCTION: fn_02755
NMessageMgr::NMessageMgr() {
  m_bOK = false;
  ::InitializeCriticalSection(&m_CS);
  m_bOK = true;
}

// OFFSET: 0x00455482
// FUNCTION: fn_02756
NMessageMgr::~NMessageMgr() {
  ::DeleteCriticalSection(&m_CS);
}

// OFFSET: 0x00455502
// FUNCTION: fn_02758
bool NMessageMgr::CreateInstance() {
  m_cpSelf = new (std::nothrow) NMessageMgr();
  if (m_cpSelf == NULL)
    return false;
  if (!m_cpSelf->isOK()) {
    delete m_cpSelf;
    m_cpSelf = NULL;
    return false;
  }
  return true;
}

// OFFSET: 0x00455563
// FUNCTION: fn_04773
void NMessageMgr::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}

// OFFSET: 0x0045557B
// FUNCTION: fn_02759
bool NMessageMgr::Insert(const unsigned int in_hID, NInter* in_cpInter) {
  NSyncObject sync(m_CS);
  return m_ObjContainer.insert(std::make_pair(in_hID, in_cpInter)).second;
}

// OFFSET: 0x004555DB
// FUNCTION: fn_02760
void NMessageMgr::Remove(const unsigned int in_hID, NInter* in_cpInter) {
  NSyncObject sync(m_CS);
  OBJCONTAINER::const_iterator itor = m_ObjContainer.find(in_hID);
  if (itor == m_ObjContainer.end())
    return;
  if (itor->second != in_cpInter)
    return;
  m_ObjContainer.erase(itor);
}
