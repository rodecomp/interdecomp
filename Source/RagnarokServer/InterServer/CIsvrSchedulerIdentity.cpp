#include "RagnarokServer/InterServer/CIsvrSchedulerIdentity.h"
#include <cstddef>
#include <new>

// GLOBAL: gl_00028
CIsvrSchedulerIdentity* CIsvrSchedulerIdentity::m_cpSelf = NULL;

// OFFSET: 0x00424820
// FUNCTION: fn_01248
CIsvrSchedulerIdentity::CIsvrSchedulerIdentity() : m_IdentityCnt(4) {
  this->m_bOK = true;
}

// OFFSET: 0x00424834
// FUNCTION: fn_01249
CIsvrSchedulerIdentity::~CIsvrSchedulerIdentity() {
}

// OFFSET: 0x0042485D
// FUNCTION: fn_01251
bool CIsvrSchedulerIdentity::CreateInstance() {
  if (m_cpSelf != NULL) {
    return false;
  }

  m_cpSelf = new (std::nothrow) CIsvrSchedulerIdentity();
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

// OFFSET: 0x004248C7
// FUNCTION: fn_01252
void CIsvrSchedulerIdentity::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}

// OFFSET: 0x004248DF
// FUNCTION: fn_01253
unsigned int CIsvrSchedulerIdentity::Get() {
  unsigned int identity = this->m_IdentityCnt;

  if (this->m_IdentityCnt >= 0xFFFFFFFF) {
    this->m_IdentityCnt = 4;
  } else {
    this->m_IdentityCnt = identity + 1;
  }

  return identity;
}
