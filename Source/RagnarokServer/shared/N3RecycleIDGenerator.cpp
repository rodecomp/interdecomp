#include "RagnarokServer/InterServer/Instant_Map/InstantMapIDGenerator.h"

#include <algorithm>
namespace std {
// OFFSET: 0x00455D38
// FUNCTION: fn_02778
template <>
_Deque_unchecked_iterator<_Deque_val<_Deque_simple_types<unsigned int>>> _Find_unchecked1<_Deque_unchecked_iterator<_Deque_val<_Deque_simple_types<unsigned int>>>, unsigned int>(
    _Deque_unchecked_iterator<_Deque_val<_Deque_simple_types<unsigned int>>> _First,
    const _Deque_unchecked_iterator<_Deque_val<_Deque_simple_types<unsigned int>>> _Last, const unsigned int& _Val, false_type) {
  for (; _First != _Last; ++_First)
    if (*_First == _Val)
      break;
  return (_First);
}

// OFFSET: 0x00455D7F
// FUNCTION: fn_02779
template <>
_Deque_unchecked_iterator<_Deque_val<_Deque_simple_types<unsigned int>>> _Find_unchecked<_Deque_unchecked_iterator<_Deque_val<_Deque_simple_types<unsigned int>>>, unsigned int>(
    const _Deque_unchecked_iterator<_Deque_val<_Deque_simple_types<unsigned int>>> _First,
    const _Deque_unchecked_iterator<_Deque_val<_Deque_simple_types<unsigned int>>> _Last, const unsigned int& _Val) {
  return (_Find_unchecked1(_First, _Last, _Val, false_type{}));
}

// OFFSET: 0x00455DA9
// FUNCTION: fn_02780
template <>
deque<unsigned int>::iterator find<deque<unsigned int>::iterator, unsigned int>(
    deque<unsigned int>::iterator _First, const deque<unsigned int>::iterator _Last, const unsigned int& _Val) {
  _Adl_verify_range(_First, _Last);
  _Seek_wrapped(_First, _Find_unchecked(_Get_unwrapped(_First), _Get_unwrapped(_Last), _Val));
  return (_First);
}
}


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
