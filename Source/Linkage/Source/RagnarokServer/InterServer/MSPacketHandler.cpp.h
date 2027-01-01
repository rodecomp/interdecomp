#pragma once

#include <winsock2.h>
#include <windows.h>
#include <timeapi.h>
#include <string>
#include <vector>
#include <malloc.h>
#include "RagnarokServer/NetLib/AsyncStream.h"
#include "RagnarokServer/NetLib/PacketQueue.h"
#include "RagnarokServer/shared/CErrorLog.h"
#include "RagnarokServer/shared/CPacketSizeMgr.h"
#include "RagnarokServer/shared/CServerInfoMgr.h"
#include "RagnarokServer/shared/Client.h"
#include "RagnarokServer/shared/NCriticalErrorLog.h"
#include "RagnarokServer/shared/NIPAddr.h"
#include "RagnarokServer/InterServer/CManagerAuth.h"
#include "RagnarokServer/InterServer/IGuildMgr.h"
#include "RagnarokServer/InterServer/MClient.h"
#include "RagnarokServer/InterServer/MServerLog.h"
#include "RagnarokServer/InterServer/ServerExpInfoMgr.h"
#include "RagnarokServer/InterServer/ZSvr/CZsvrMgr.h"

namespace std {

// OFFSET: 0x00409E0C
// FUNCTION: fn_00460
template <>
void vector<char>::_Reallocate_exactly(const size_type _Newcapacity) {
  const size_type _Size = size();
  const pointer _Newvec = this->_Getal().allocate(_Newcapacity);
  _TRY_BEGIN
  _Umove_if_noexcept(this->_Myfirst(), this->_Mylast(), _Newvec);
  _CATCH_ALL
  this->_Getal().deallocate(_Newvec, _Newcapacity);
  _RERAISE;
  _CATCH_END
  _Change_array(_Newvec, _Size, _Newcapacity);
}

template class vector<char>;

}
