#pragma once

#include <winsock2.h>
#include <windows.h>
#include <string.h>
#include <algorithm>
#include "RagnarokServer/InterServer/AsyncWork/CAsyncWorkMgr.h"
#include "RagnarokServer/InterServer/CEntryQueueMgr.h"
#include "RagnarokServer/InterServer/Party.h"
#include "RagnarokServer/InterServer/PartyAsyncWork/CAsyncWorkUpdateMemberRole.h"
#include "RagnarokServer/InterServer/PartyMgr.h"
#include "RagnarokServer/InterServer/UserMgr.h"
#include "RagnarokServer/InterServer/ZSvr/CZsvrMgr.h"

namespace std {
// OFFSET: 0x00408C88
// FUNCTION: fn_00412
template <>
vector<unsigned char>::vector(size_type _Count, const allocator<unsigned char>& _Al) : _Mybase(_Al) {
  if (_Buy(_Count)) {
    _TRY_BEGIN
    this->_Mylast() = _Udefault(this->_Myfirst(), _Count);
    _CATCH_ALL
    _Tidy();
    _RERAISE;
    _CATCH_END
  }
}
}
