#include "RagnarokServer/shared/N2System/DBLog/N2DBLogMgr.h"

#include <new>

// GLOBAL: gl_00087
N2DBLogMgr* N2DBLogMgr::m_cpSelf = NULL;

// OFFSET: 0x00455175
// FUNCTION: fn_02746
N2DBLogMgr::N2DBLogMgr(const int in_ThreadNum, const std::string in_ConnectStr) {
  m_bOK = false;
  if (this->Init(in_ThreadNum, in_ConnectStr))
    m_bOK = true;
}

// OFFSET: 0x004551F7
// FUNCTION: fn_02747
N2DBLogMgr::~N2DBLogMgr() {
  this->Destroy();
}

// OFFSET: 0x0045527A
// FUNCTION: fn_02749
bool N2DBLogMgr::Init(const int in_ThreadNum, const std::string in_ConnectStr) {
  for (int i = 1; i <= in_ThreadNum; ++i) {
    N2DBLogThread* thread = new (std::nothrow) N2DBLogThread(&m_RequestQueue, in_ConnectStr);
    if (thread == NULL)
      return false;
    if (!thread->isOK()) {
      delete thread;
      return false;
    }
    m_ThreadContainer.push_back(thread);
  }
  return true;
}

// OFFSET: 0x0045532C
// FUNCTION: fn_02750
bool N2DBLogMgr::CreateInstance(const int in_ThreadNum, const std::string in_ConnectStr) {
  if (m_cpSelf != NULL)
    return false;

  m_cpSelf = new (std::nothrow) N2DBLogMgr(in_ThreadNum, in_ConnectStr);
  if (m_cpSelf == NULL)
    return false;
  if (!m_cpSelf->isOK()) {
    delete m_cpSelf;
    m_cpSelf = NULL;
    return false;
  }
  return true;
}

// OFFSET: 0x004553C9
// FUNCTION: fn_02751
void N2DBLogMgr::Destroy() {
  for (std::vector<N2DBLogThread*>::iterator iter = m_ThreadContainer.begin(); iter != m_ThreadContainer.end(); ++iter)
    delete *iter;
}

// OFFSET: 0x004553E9
// FUNCTION: fn_02752
void N2DBLogMgr::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}

// OFFSET: 0x00455401
// FUNCTION: fn_02753
bool N2DBLogMgr::Start() {
  for (std::vector<N2DBLogThread*>::iterator iter = m_ThreadContainer.begin(); iter != m_ThreadContainer.end(); ++iter) {
    if (!(*iter)->Begin())
      return false;
  }
  return true;
}

// OFFSET: 0x00455426
// FUNCTION: fn_02754
void N2DBLogMgr::Stop() {
  for (std::vector<N2DBLogThread*>::iterator iter = m_ThreadContainer.begin(); iter != m_ThreadContainer.end(); ++iter)
    (*iter)->End();
}
