#include "RagnarokServer/InterServer/GVar.h"
#include "RagnarokServer/InterServer/InterServer.h"
#include <windows.h>
#include <cstddef>
#include <new>

// GLOBAL: gl_00027
CGVar* CGVar::m_cpSelf = NULL;

// OFFSET: 0x00424763
// FUNCTION: fn_01244
CGVar::CGVar() : m_bOK(false) {
  if (this->Create()) {
    this->m_bOK = true;
  }
}

// OFFSET: 0x00424779
// FUNCTION: fn_01245
bool CGVar::Create() {
  this->m_AsyncDBThreadNum = GetPrivateProfileIntA("ASYNC DATABASE", "work thread num", 10, g_interServerConfigFile);
  return true;
}

// OFFSET: 0x0042479B
// FUNCTION: fn_01246
bool CGVar::CreateInstance() {
  if (m_cpSelf != NULL) {
    return false;
  }

  m_cpSelf = new (std::nothrow) CGVar();
  if (m_cpSelf == NULL) {
    return false;
  }

  if (!m_cpSelf->m_bOK) {
    delete m_cpSelf;
    m_cpSelf = NULL;
    return false;
  }

  return true;
}

// OFFSET: 0x00424805
// FUNCTION: fn_01247
void CGVar::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}
