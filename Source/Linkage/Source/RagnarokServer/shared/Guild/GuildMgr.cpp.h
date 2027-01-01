#pragma once

#include "RagnarokServer/shared/Guild/GuildMgr.h"

namespace std {
typedef pair<const DWORD, CGuild*> GuildPair;
typedef _Tree_val<_Tree_simple_types<GuildPair> > GuildTreeVal;

// OFFSET: 0x0043E45F
// FUNCTION: fn_02231
template <>
template <>
pair<_Tree_iterator<GuildTreeVal>, bool> map<DWORD, CGuild*>::_Try_emplace(DWORD&& _Keyval) {
  _Tree_iterator<GuildTreeVal> _Where = _Mybase::lower_bound(_Keyval);
  if (_Where == _Mybase::end() || _DEBUG_LT_PRED(_Mybase::_Getcomp(), _Keyval, _Mybase::_Key(_Where._Ptr)))
    return (pair<_Tree_iterator<GuildTreeVal>, bool>(
        _Mybase::emplace_hint(_Where, piecewise_construct, _STD forward_as_tuple(_STD forward<DWORD>(_Keyval)), _STD forward_as_tuple()),
        true));
  else
    return (pair<_Tree_iterator<GuildTreeVal>, bool>(_Where, false));
}

}
