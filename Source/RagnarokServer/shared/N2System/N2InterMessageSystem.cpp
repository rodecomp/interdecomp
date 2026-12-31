#include "RagnarokServer/shared/N2System/N2InterMessageSystem.h"

// GLOBAL: gl_00151
N2InterMessageSystem* N2InterMessageSystem::m_cpSelf = NULL;

// OFFSET: 0x004635BE
// FUNCTION: fn_03275
N2InterMessageSystem::N2InterMessageSystem() {
  m_bOK = false;
  ::InitializeCriticalSection(&m_CS);
  m_bOK = true;
}

// OFFSET: 0x004635FF
// FUNCTION: fn_03276
N2InterMessageSystem::~N2InterMessageSystem() {
  ::DeleteCriticalSection(&m_CS);
}

// OFFSET: 0x0046367F
// FUNCTION: fn_03278
bool N2InterMessageSystem::CreateInstance() {
  m_cpSelf = new N2InterMessageSystem();
  if (m_cpSelf == NULL)
    return false;
  if (!m_cpSelf->isOK()) {
    delete m_cpSelf;
    m_cpSelf = NULL;
    return false;
  }
  return true;
}

// OFFSET: 0x004636E1
// FUNCTION: fn_03279
void N2InterMessageSystem::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}

// OFFSET: 0x004636F9
// FUNCTION: fn_03280
bool N2InterMessageSystem::isOK() const {
  return m_bOK;
}
