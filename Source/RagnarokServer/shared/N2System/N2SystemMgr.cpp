#include "RagnarokServer/shared/N2System/N2SystemMgr.h"

#include <new>

#include "RagnarokServer/shared/N2System/N2IDAllocator.h"
#include "RagnarokServer/shared/N2System/N2InterMessageSystem.h"

// GLOBAL: gl_00183
N2SystemMgr* N2SystemMgr::m_cpSelf = NULL;

// OFFSET: 0x0045504C
// FUNCTION: fn_02738
N2SystemMgr::N2SystemMgr() : m_bOK(false) {
  if (this->Init())
    m_bOK = true;
}

// OFFSET: 0x0045506A
// FUNCTION: fn_02739
N2SystemMgr::~N2SystemMgr() {
  this->Destroy();
}

// OFFSET: 0x004550C6
// FUNCTION: fn_02741
bool N2SystemMgr::Init() {
  if (!N2IDAllocator::CreateInstance())
    return false;
  if (!N2InterMessageSystem::CreateInstance())
    return false;
  return true;
}

// OFFSET: 0x004550DE
// FUNCTION: fn_02742
bool N2SystemMgr::CreateInstance() {
  if (m_cpSelf != NULL)
    return false;

  m_cpSelf = new (std::nothrow) N2SystemMgr();
  if (m_cpSelf == NULL)
    return false;
  if (!m_cpSelf->isOK()) {
    delete m_cpSelf;
    m_cpSelf = NULL;
    return false;
  }
  return true;
}

// OFFSET: 0x0045514F
// FUNCTION: fn_02743
void N2SystemMgr::Destroy() {
  N2InterMessageSystem::DestroyInstance();
  N2IDAllocator::DestroyInstance();
}

// OFFSET: 0x00455159
// FUNCTION: fn_02744
void N2SystemMgr::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}

// OFFSET: 0x00455171
// FUNCTION: fn_02745
bool N2SystemMgr::isOK() const {
  return m_bOK;
}
