#include "RagnarokServer/InterServer/Instant_Map/InstantMapIDGenerator.h"

#include <algorithm>

// OFFSET: 0x00455E01
// FUNCTION: fn_02781
CN3RecycleIDGenerator::CN3RecycleIDGenerator(const unsigned int in_StartID, const unsigned int in_EndID, const unsigned int in_RecycleCount)
    : m_StartID(in_StartID), m_EndID(in_EndID), m_RecycleCount(in_RecycleCount), m_NextID(in_StartID) {
  m_bOK = true;
}

// OFFSET: 0x00455E51
// FUNCTION: fn_02782
CN3RecycleIDGenerator::~CN3RecycleIDGenerator() {
}

// OFFSET: 0x00455ED8
// FUNCTION: fn_02785
unsigned int CN3RecycleIDGenerator::fn_02785() {
  if (m_RecycleIDs.size() > m_RecycleCount) {
    unsigned int id = m_RecycleIDs.front();
    m_RecycleIDs.pop_front();
    return id;
  }
  if (m_NextID > m_EndID) {
    if (m_RecycleIDs.empty())
      return 0xFFFFFFFF;
    unsigned int id = m_RecycleIDs.front();
    m_RecycleIDs.pop_front();
    return id;
  }
  return m_NextID++;
}

// OFFSET: 0x00455F1E
// FUNCTION: fn_02786
void CN3RecycleIDGenerator::fn_02786(const unsigned int in_ID) {
  if (in_ID >= m_NextID)
    return;
  if (in_ID > m_EndID)
    return;
  std::deque<unsigned int>::const_iterator itor = std::find(m_RecycleIDs.begin(), m_RecycleIDs.end(), in_ID);
  if (itor == m_RecycleIDs.end())
    m_RecycleIDs.push_back(in_ID);
}
