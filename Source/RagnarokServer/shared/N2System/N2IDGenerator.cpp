#include "RagnarokServer/shared/N2System/N2IDGenerator.h"

namespace std {
typedef pair<const unsigned long, bool> N2IDPair;
typedef _Tree_node<N2IDPair, void*> N2IDNode;
typedef _Tmap_traits<unsigned long, bool, less<unsigned long>, allocator<N2IDPair>, 0> N2IDTraits;

// OFFSET: 0x00464A95
// FUNCTION: fn_03319
template <>
template <>
N2IDNode* _Tree_comp_alloc<N2IDTraits>::_Buynode<N2IDPair&&>(N2IDPair&& _Val) {
  N2IDNode* _Pnode = _Buynode0();
  _Pnode->_Color = _Red;
  _Pnode->_Isnil = false;
  _TRY_BEGIN
  _Alnode_traits::construct(_Getal(), addressof(_Pnode->_Myval), _STD forward<N2IDPair>(_Val));
  _CATCH_ALL
  _Freenode0(_Pnode);
  _RERAISE;
  _CATCH_END
  return (_Pnode);
}

}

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
