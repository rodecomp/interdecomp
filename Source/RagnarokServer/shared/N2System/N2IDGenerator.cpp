#include "RagnarokServer/shared/N2System/N2IDGenerator.h"

// OFFSET: 0x00464AE8
// FUNCTION: fn_03320
N2IDGenerator::N2IDGenerator(const unsigned short in_Type, const unsigned short in_MinID, const unsigned short in_MaxID)
    : m_MinID(in_MinID), m_MaxID(in_MaxID), m_Type(in_Type) {
  m_bOK = false;
  if (m_MinID == 0 || m_MinID > m_MaxID)
    return;

  for (unsigned short i = m_MinID; i <= m_MaxID; ++i) {
    unsigned long id = (m_Type << 16) + i;
    if (!m_IDContainer.insert(std::make_pair(id, false)).second)
      return;
    m_FreeIDQueue.push(id);
  }
  m_bOK = true;
}

// OFFSET: 0x00464BEA
// FUNCTION: fn_03322
N2IDGenerator::~N2IDGenerator() {
  for (std::map<unsigned long, bool>::iterator iter = m_IDContainer.begin(); iter != m_IDContainer.end(); ++iter)
    iter->second = false;
}
