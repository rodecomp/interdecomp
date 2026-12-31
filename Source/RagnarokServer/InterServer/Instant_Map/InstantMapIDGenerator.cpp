#include "RagnarokServer/InterServer/Instant_Map/InstantMapIDGenerator.h"

#include <new>

// GLOBAL: gl_00139
CInstantMapIDGenerator* CInstantMapIDGenerator::m_cpSelf = NULL;

// OFFSET: 0x004344A7
// FUNCTION: fn_01750
CInstantMapIDGenerator::CInstantMapIDGenerator() : CN3RecycleIDGenerator(10000, 30000, 1000) {
}

// OFFSET: 0x004344E2
// FUNCTION: fn_01751
CInstantMapIDGenerator::~CInstantMapIDGenerator() {
}

// OFFSET: 0x00434546
// FUNCTION: fn_01753
bool CInstantMapIDGenerator::CreateInstance() {
  if (m_cpSelf != NULL)
    return false;

  m_cpSelf = new (std::nothrow) CInstantMapIDGenerator();
  if (m_cpSelf == NULL)
    return false;
  if (!m_cpSelf->isOK()) {
    delete m_cpSelf;
    m_cpSelf = NULL;
    return false;
  }
  return true;
}

// OFFSET: 0x004345B0
// FUNCTION: fn_01754
void CInstantMapIDGenerator::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}
