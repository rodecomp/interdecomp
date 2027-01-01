#pragma once

#include <winsock2.h>
#include <windows.h>
#include <stdio.h>
#include <cstring>
#include <list>
#include <map>
#include <set>
#include <string>
#include <new>
#include "RagnarokServer/InterServer/GuildPacket.h"
#include "RagnarokServer/InterServer/IGuildInfo.h"
#include "RagnarokServer/InterServer/IGuildInfoDB.h"
#include "RagnarokServer/InterServer/IGuildMgr.h"
#include "RagnarokServer/InterServer/UserMgr.h"
#include "RagnarokServer/InterServer/ZSvr/CZsvrMgr.h"
#include "RagnarokServer/shared/NCriticalErrorLog.h"

namespace std {
// OFFSET: 0x0041E9AC
// FUNCTION: fn_01040
template <>
template <>
map<unsigned long, int>::_Pairib map<unsigned long, int>::_Try_emplace(const unsigned long& _Keyval) {
  iterator _Where = _Mybase::lower_bound(_Keyval);
  if (_Where == _Mybase::end() || _DEBUG_LT_PRED(_Mybase::_Getcomp(), _Keyval, _Mybase::_Key(_Where._Ptr))) {
    return (_Pairib(_Mybase::emplace_hint(_Where, piecewise_construct, _STD forward_as_tuple(_Keyval), _STD forward_as_tuple()), true));
  }
  return (_Pairib(_Where, false));
}

// OFFSET: 0x00420066
// FUNCTION: fn_01080
template <>
void list<unsigned long>::remove(const unsigned long& _Val) {
  iterator _Val_it = end();
  for (iterator _First = begin(); _First != end();)
    if (*_First == _Val)
      if (addressof(*_First) == addressof(_Val))
        _Val_it = _First++;
      else
        _First = erase(_First);
    else
      ++_First;
  if (_Val_it != end())
    erase(_Val_it);
}
}
