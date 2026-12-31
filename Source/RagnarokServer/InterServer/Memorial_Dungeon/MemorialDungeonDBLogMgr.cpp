#include "RagnarokServer/InterServer/Memorial_Dungeon/MemorialDungeonDBLogMgr.h"

#include <new>

// GLOBAL: gl_00210
CMemorialDungeonDBLogMgr* CMemorialDungeonDBLogMgr::m_cpSelf = NULL;

// OFFSET: 0x0042E14D
// FUNCTION: fn_01540
CMemorialDungeonDBLogMgr::CMemorialDungeonDBLogMgr() {
  m_bOK = false;
  if (this->fn_01052())
    m_bOK = true;
}

// OFFSET: 0x0042E18F
// FUNCTION: fn_01541
CMemorialDungeonDBLogMgr::~CMemorialDungeonDBLogMgr() {
}

// OFFSET: 0x0042E307
// FUNCTION: fn_01544
bool CMemorialDungeonDBLogMgr::CreateInstance() {
  if (m_cpSelf != NULL)
    return false;

  m_cpSelf = new (std::nothrow) CMemorialDungeonDBLogMgr();
  if (m_cpSelf == NULL)
    return false;
  if (!m_cpSelf->isOK()) {
    delete m_cpSelf;
    m_cpSelf = NULL;
    return false;
  }
  return true;
}

// OFFSET: 0x0042E371
// FUNCTION: fn_01545
void CMemorialDungeonDBLogMgr::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}
