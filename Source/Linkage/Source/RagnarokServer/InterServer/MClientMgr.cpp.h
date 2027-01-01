#pragma once

#include "RagnarokServer/InterServer/MClientMgr.h"

namespace std {
typedef _Tree_val<_Tree_simple_types<pair<const int, CMClient*> > > MClientTreeVal;

// OFFSET: 0x00416CC8
// FUNCTION: fn_00857
template <>
template <>
pair<_Tree_iterator<MClientTreeVal>, bool> map<int, CMClient*>::_Try_emplace(const int& _Keyval) {
  _Tree_iterator<MClientTreeVal> _Where = _Mybase::lower_bound(_Keyval);
  if (_Where == _Mybase::end() || _DEBUG_LT_PRED(_Mybase::_Getcomp(), _Keyval, _Mybase::_Key(_Where._Ptr)))
    return (pair<_Tree_iterator<MClientTreeVal>, bool>(
        _Mybase::emplace_hint(_Where, piecewise_construct, _STD forward_as_tuple(_Keyval), _STD forward_as_tuple()),
        true));
  else
    return (pair<_Tree_iterator<MClientTreeVal>, bool>(_Where, false));
}
}
