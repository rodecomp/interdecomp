#include "RagnarokServer/InterServer/Instant_Map/InstantMapConfiguration.h"

#include <windows.h>
#include <new>

#include "RagnarokServer/InterServer/InterServer.h"

// GLOBAL: gl_00138
CInstantMapConfiguration* CInstantMapConfiguration::m_cpSelf = NULL;

// OFFSET: 0x00434378
// FUNCTION: fn_01744
CInstantMapConfiguration::CInstantMapConfiguration() : m_DestroyWaitSecond(30), m_CreateWaitSecond(60), m_bOpen(true) {
  m_bOK = false;
  if (Create())
    m_bOK = true;
}

// OFFSET: 0x004343A8
// FUNCTION: fn_01745
CInstantMapConfiguration::~CInstantMapConfiguration() {
}

// OFFSET: 0x004343D1
// FUNCTION: fn_01747
bool CInstantMapConfiguration::Create() {
  m_DestroyWaitSecond = GetPrivateProfileIntA("INSTANT MAP", "destroy wait second", 30, g_interServerConfigFile);
  m_CreateWaitSecond = GetPrivateProfileIntA("INSTANT MAP", "create wait second from zone server", 60, g_interServerConfigFile);
  m_bOpen = GetPrivateProfileIntA("INSTANT MAP", "open", 1, g_interServerConfigFile) != 0;
  return true;
}

// OFFSET: 0x00434425
// FUNCTION: fn_01748
bool CInstantMapConfiguration::CreateInstance() {
  if (m_cpSelf != NULL)
    return false;

  m_cpSelf = new (std::nothrow) CInstantMapConfiguration();
  if (m_cpSelf == NULL)
    return false;
  if (!m_cpSelf->isOK()) {
    delete m_cpSelf;
    m_cpSelf = NULL;
    return false;
  }
  return true;
}

// OFFSET: 0x0043448F
// FUNCTION: fn_01749
void CInstantMapConfiguration::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}
