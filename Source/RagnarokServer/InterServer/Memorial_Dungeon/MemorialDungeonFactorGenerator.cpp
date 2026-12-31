#include "RagnarokServer/InterServer/Memorial_Dungeon/MemorialDungeonFactorGenerator.h"

#include <new>

// GLOBAL: gl_00211
CMemorialDungeonFactorGenerator* CMemorialDungeonFactorGenerator::m_cpSelf = NULL;

// OFFSET: 0x0042E389
// FUNCTION: fn_01546
CMemorialDungeonFactorGenerator::CMemorialDungeonFactorGenerator() : CN3RecycleIDGenerator(1, 46655, 100) {
}

// OFFSET: 0x0042E3BE
// FUNCTION: fn_01547
CMemorialDungeonFactorGenerator::~CMemorialDungeonFactorGenerator() {
}

// OFFSET: 0x0042E422
// FUNCTION: fn_01549
bool CMemorialDungeonFactorGenerator::CreateInstance() {
  if (m_cpSelf != NULL)
    return false;

  m_cpSelf = new (std::nothrow) CMemorialDungeonFactorGenerator();
  if (m_cpSelf == NULL)
    return false;
  if (!m_cpSelf->isOK()) {
    delete m_cpSelf;
    m_cpSelf = NULL;
    return false;
  }
  return true;
}

// OFFSET: 0x0042E48C
// FUNCTION: fn_01550
void CMemorialDungeonFactorGenerator::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}
