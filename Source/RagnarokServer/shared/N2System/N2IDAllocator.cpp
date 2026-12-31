#include "RagnarokServer/shared/N2System/N2IDAllocator.h"

#include <new>

#include "RagnarokServer/shared/N2SyncObject.h"
#include "RagnarokServer/shared/N2System/N2IDGenerator.h"

// GLOBAL: gl_00150
N2IDAllocator* N2IDAllocator::m_cpSelf = NULL;

// OFFSET: 0x004564FA
// FUNCTION: fn_02807
N2IDAllocator::N2IDAllocator() {
  m_bOK = false;
  ::InitializeCriticalSection(&m_CS);
  if (this->fn_01052())
    m_bOK = true;
}

// OFFSET: 0x00456546
// FUNCTION: fn_02808
N2IDAllocator::~N2IDAllocator() {
  this->Destroy();
  ::DeleteCriticalSection(&m_CS);
}

// OFFSET: 0x004565CB
// FUNCTION: fn_02810
bool N2IDAllocator::CreateInstance() {
  if (m_cpSelf != NULL)
    return false;

  m_cpSelf = new N2IDAllocator();
  if (m_cpSelf == NULL)
    return false;
  if (!m_cpSelf->isOK()) {
    delete m_cpSelf;
    m_cpSelf = NULL;
    return false;
  }
  return true;
}

// OFFSET: 0x0045662F
// FUNCTION: fn_04772
void N2IDAllocator::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}

// OFFSET: 0x00456647
// FUNCTION: fn_02811
void N2IDAllocator::Destroy() {
  for (std::map<unsigned short, N2IDGenerator*>::iterator iter = m_GeneratorContainer.begin(); iter != m_GeneratorContainer.end(); ++iter) {
    delete iter->second;
    iter->second = NULL;
  }
}

// OFFSET: 0x00456680
// FUNCTION: fn_02812
bool N2IDAllocator::Insert(const unsigned short in_Type, const unsigned short in_MinID, const unsigned short in_MaxID) {
  N2SyncObject sync(m_CS);

  std::map<unsigned short, N2IDGenerator*>::iterator iter = m_GeneratorContainer.find(in_Type);
  if (iter != m_GeneratorContainer.end())
    return false;

  N2IDGenerator* generator = new (std::nothrow) N2IDGenerator(in_Type, in_MinID, in_MaxID);
  if (generator == NULL)
    return false;
  if (!generator->isOK()) {
    delete generator;
    return false;
  }
  if (!m_GeneratorContainer.insert(std::make_pair(in_Type, generator)).second)
    return false;
  return true;
}
