#pragma once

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
  _Alnode_traits::construct(_Getal(), addressof(_Pnode->_Myval), _Val.first, _Val.second);
  _CATCH_ALL
  _Freenode0(_Pnode);
  _RERAISE;
  _CATCH_END
  return (_Pnode);
}

}
