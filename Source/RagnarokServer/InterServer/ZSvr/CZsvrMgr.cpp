#include "RagnarokServer/InterServer/ZSvr/CZsvrMgr.h"
#include <cstddef>

// GLOBAL: gl_00003
CZsvrMgr* CZsvrMgr::m_cpSelf = NULL;

// OFFSET: 0x004327D2
// FUNCTION: fn_01691
void CZsvrMgr::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}
