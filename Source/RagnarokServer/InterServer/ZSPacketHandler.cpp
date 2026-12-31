#include <windows.h>
#include <cstring>
#include <new>
#include <string>
#include <ctime>
#include <malloc.h>
#include <vector>
#include <list>
#include <utility>
#include <cstdio>
#include <memory>

namespace std {
template <>
basic_string<char>& basic_string<char>::replace(const basic_string<char>::size_type, basic_string<char>::size_type, const char* const, const basic_string<char>::size_type);
template <>
void basic_string<char>::reserve(const basic_string<char>::size_type);
}


#include "RagnarokServer/InterServer/AsyncWork/CAsyncWorkMgr.h"
#include "RagnarokServer/InterServer/CClanMgr.h"
#include "RagnarokServer/InterServer/CCommandBroadcaster.h"
#include "RagnarokServer/InterServer/CEntryQueueMgr.h"
#include "RagnarokServer/InterServer/CNpcProvideExpInfoMgr.h"
#include "RagnarokServer/InterServer/PartyAsyncWork/CAsyncWorkUpdatePartyMemberInfo.h"
#include "RagnarokServer/InterServer/PartyMgr.h"
#include "RagnarokServer/InterServer/Ranking/CRankingMgr.h"
#include "RagnarokServer/InterServer/UserMgr.h"
#include "RagnarokServer/NetLib/PacketQueue.h"
#include "RagnarokServer/shared/NCriticalErrorLog.h"
#include "RagnarokServer/shared/N3MessageMgr.h"
#include "RagnarokServer/shared/N3DataTransferMgr.h"
#include "RagnarokServer/shared/NMemoryHelper.h"
#include "RagnarokServer/InterServer/CIsvrSchedulerIdentity.h"
#include "RagnarokServer/InterServer/MClient.h"
#include "RagnarokServer/InterServer/ServerExpInfoMgr.h"
#include "RagnarokServer/shared/CPacketSizeMgr.h"
#include "RagnarokServer/shared/CServerInfoMgr.h"
#include "RagnarokServer/shared/NOutputTextMgr.h"

namespace std {

// OFFSET: 0x004157F4
// FUNCTION: fn_00801
template <>
basic_string<char>& basic_string<char>::replace(const size_type _Off, size_type _N0, const char* const _Ptr, const size_type _Count) {
  auto& _My_data = this->_Get_data();
  _My_data._Check_offset(_Off);
  _N0 = _My_data._Clamp_suffix_size(_Off, _N0);
  if (_N0 == _Count) {
    char_traits<char>::move(_My_data._Myptr() + _Off, _Ptr, _Count);
    return (*this);
  }
  const size_type _Old_size = _My_data._Mysize;
  const size_type _Suffix_size = _Old_size - _N0 - _Off + 1;
  if (_Count < _N0) {
    _My_data._Mysize = _Old_size - (_N0 - _Count);
    char* const _Old_ptr = _My_data._Myptr();
    char* const _Insert_at = _Old_ptr + _Off;
    char_traits<char>::move(_Insert_at, _Ptr, _Count);
    char_traits<char>::move(_Insert_at + _Count, _Insert_at + _N0, _Suffix_size);
    return (*this);
  }
  const size_type _Growth = static_cast<size_type>(_Count - _N0);
  if (_Growth <= _My_data._Myres - _Old_size) {
    _My_data._Mysize = _Old_size + _Growth;
    char* const _Old_ptr = _My_data._Myptr();
    char* const _Insert_at = _Old_ptr + _Off;
    char* const _Suffix_at = _Insert_at + _N0;
    size_type _Ptr_shifted_after;
    if (_Ptr + _Count <= _Insert_at || _Ptr > _Old_ptr + _Old_size) {
      _Ptr_shifted_after = _Count;
    } else if (_Suffix_at <= _Ptr) {
      _Ptr_shifted_after = 0;
    } else {
      _Ptr_shifted_after = static_cast<size_type>(_Suffix_at - _Ptr);
    }
    char_traits<char>::move(_Suffix_at + _Growth, _Suffix_at, _Suffix_size);
    char_traits<char>::move(_Insert_at, _Ptr, _Ptr_shifted_after);
    char_traits<char>::copy(_Insert_at + _Ptr_shifted_after, _Ptr + _Growth + _Ptr_shifted_after, _Count - _Ptr_shifted_after);
    return (*this);
  }
  return (_Reallocate_grow_by(_Growth,
                              [](char* const _New_ptr, const char* const _Old_ptr, const size_type _Old_size, const size_type _Off,
                                 const size_type _N0, const char* const _Ptr, const size_type _Count) {
                                char_traits<char>::copy(_New_ptr, _Old_ptr, _Off);
                                char_traits<char>::copy(_New_ptr + _Off, _Ptr, _Count);
                                char_traits<char>::copy(_New_ptr + _Off + _Count, _Old_ptr + _Off + _N0, _Old_size - _N0 - _Off + 1);
                              },
                              _Off, _N0, _Ptr, _Count));
}

// OFFSET: 0x0041593B
// FUNCTION: fn_00802
template <>
void basic_string<char>::reserve(const size_type _Newcap) {
  auto& _My_data = this->_Get_data();
  if (_My_data._Mysize > _Newcap) {
    return;
  }
  if (_My_data._Myres == _Newcap) {
    return;
  }
  if (_My_data._Myres < _Newcap) {
    const size_type _Old_size = _My_data._Mysize;
    _Reallocate_grow_by(_Newcap - _Old_size,
                        [](char* const _New_ptr, const char* const _Old_ptr, const size_type _Old_size) {
                          char_traits<char>::copy(_New_ptr, _Old_ptr, _Old_size + 1);
                        });
    _My_data._Mysize = _Old_size;
    return;
  }
  if (this->_BUF_SIZE > _Newcap && _My_data._Large_string_engaged()) {
    _Become_small();
    return;
  }
}
}


#pragma pack(push, 1)
struct PACKET_ZS_00684 {
  /* 0000 */ short header;
  /* 0002 */ char unknown_0002[8];
};

struct PACKET_ZS_00687 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long GDID;
  /* 0006 */ int unknown_0006;
  /* 000A */ int unknown_000A;
};

struct PACKET_ZS_00689 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long GDID;
  /* 0006 */ int unknown_0006;
  /* 000A */ int unknown_000A;
};

struct PACKET_ZS_00693 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long unknown_0002;
  /* 0006 */ unsigned long unknown_0006;
  /* 000A */ unsigned long unknown_000A;
};

struct PACKET_ZS_00694 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long unknown_0002;
  /* 0006 */ unsigned long unknown_0006;
  /* 000A */ int unknown_000A;
};

struct PACKET_ZS_00699 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long unknown_0002;
  /* 0006 */ unsigned long unknown_0006;
  /* 000A */ char unknown_000A[24];
};

struct PACKET_ZS_00705 {
  /* 0000 */ short header;
  /* 0002 */ int unknown_0002;
  /* 0006 */ unsigned long unknown_0006;
  /* 000A */ unsigned long unknown_000A[6];
};

struct PACKET_ZS_00709 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long unknown_0002;
  /* 0006 */ int unknown_0006;
  /* 000A */ int unknown_000A;
  /* 000E */ char unknown_000E[40];
};

struct PACKET_ZS_00712 {
  /* 0000 */ short header;
  /* 0002 */ int unknown_0002;
  /* 0006 */ int unknown_0006;
  /* 000A */ int unknown_000A;
  /* 000E */ unsigned long unknown_000E;
};

struct PACKET_ZS_00725 {
  /* 0000 */ short header;
  /* 0002 */ char unknown_0002[4];
};

struct PACKET_ZS_SEND_00732 {
  /* 0000 */ short header;
  /* 0002 */ unsigned short length;
};

struct PACKET_ZS_00734 {
  /* 0000 */ short header;
  /* 0002 */ unsigned short length;
  /* 0004 */ unsigned long AID;
  /* 0008 */ unsigned long partyID;
  /* 000C */ char text[1];
};

struct PACKET_ZS_00735 {
  /* 0000 */ short header;
  /* 0002 */ int unknown_0002;
  /* 0006 */ int unknown_0006;
};

struct PACKET_ZS_00736 {
  /* 0000 */ short header;
  /* 0002 */ int unknown_0002;
  /* 0006 */ char unknown_0006;
};

struct PACKET_ZS_00737 {
  /* 0000 */ short header;
  /* 0002 */ int unknown_0002;
};

struct PACKET_ZS_00747 {
  /* 0000 */ short header;
  /* 0002 */ int unknown_0002;
  /* 0006 */ char unknown_0006;
};


struct PACKET_ZS_00688 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long GDID;
  /* 0006 */ int unknown_0006;
  /* 000A */ int unknown_000A;
};

struct PACKET_ZS_00690 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long unknown_0002;
  /* 0006 */ unsigned long unknown_0006;
  /* 000A */ char unknown_000A[16];
};

struct PACKET_ZS_00707 {
  /* 0000 */ short header;
  /* 0002 */ short unknown_0002;
  /* 0004 */ unsigned long AID;
};

struct PACKET_ZS_00713 {
  /* 0000 */ short header;
  /* 0002 */ int unknown_0002;
};

struct PACKET_ZS_00714 {
  /* 0000 */ short header;
  /* 0002 */ char unknown_0002[52];
};

struct PACKET_ZS_00718 {
  /* 0000 */ short header;
  /* 0002 */ int unknown_0002;
  /* 0006 */ char unknown_0006[16];
};

struct PACKET_ZS_00719 {
  /* 0000 */ short header;
  /* 0002 */ int unknown_0002;
  /* 0006 */ char unknown_0006[36];
};

struct PACKET_ZS_00720 {
  /* 0000 */ short header;
  /* 0002 */ int unknown_0002;
  /* 0006 */ char unknown_0006[20];
};

struct PACKET_ZS_00724 {
  /* 0000 */ short header;
  /* 0002 */ short unknown_0002;
  /* 0004 */ int unknown_0004;
  /* 0008 */ int unknown_0008;
  /* 000C */ char unknown_000C[24];
};

struct PACKET_ZS_00739 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long GID;
  /* 0006 */ int unknown_0006;
  /* 000A */ char unknown_000A[24];
};

struct PACKET_ZS_00748 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long unknown_0002;
  /* 0006 */ char unknown_0006[16];
  /* 0016 */ int unknown_0016;
  /* 001A */ unsigned char unknown_001A;
};

struct ENTRY_QUEUE_NAME {
  /* 0000 */ char name[24];
};

struct PACKET_ZS_00744 {
  /* 0000 */ short header;
  /* 0002 */ short length;
};

struct PACKET_ZS_00749 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long unknown_0002;
  /* 0006 */ int unknown_0006;
  /* 000A */ int unknown_000A;
};

struct PACKET_ZS_SEND_00713 {
  /* 0000 */ short header;
  /* 0002 */ int unknown_0002;
  /* 0006 */ int unknown_0006;
};

struct PACKET_ZS_SEND_00718 {
  /* 0000 */ short header;
  /* 0002 */ char unknown_0002[16];
};

struct PACKET_ZS_SEND_00719 {
  /* 0000 */ short header;
  /* 0002 */ char unknown_0002[36];
};

struct PACKET_ZS_SEND_00720 {
  /* 0000 */ short header;
  /* 0002 */ char unknown_0002[20];
};

struct ZS_00720_BUFFER {
  /* 0000 */ short header;
  /* 0002 */ int unknown_0002;
  /* 0006 */ char prefix[sizeof(PACKET_ZS_00720::unknown_0006) - sizeof(PACKET_ZS_SEND_00720::header)];
  /* 0018 */ PACKET_ZS_SEND_00720 reply;
};

static_assert(sizeof(ZS_00720_BUFFER) == 0x2E, "");
static_assert(offsetof(ZS_00720_BUFFER, reply) + offsetof(PACKET_ZS_SEND_00720, unknown_0002) == sizeof(PACKET_ZS_00720), "");

struct PACKET_ZS_SEND_00739 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long unknown_0002;
  /* 0006 */ unsigned long unknown_0006;
  /* 000A */ int unknown_000A;
};

struct PACKET_ZS_00696 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long unknown_0002;
  /* 0006 */ char unknown_0006[24];
};

struct PACKET_ZS_00697 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long unknown_0002;
  /* 0006 */ int unknown_0006;
  /* 000A */ int unknown_000A;
};

struct PACKET_ZS_00730 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long unknown_0002;
  /* 0006 */ char unknown_0006[24];
};

struct PACKET_ZS_00756 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long unknown_0002;
  /* 0006 */ unsigned long unknown_0006;
  /* 000A */ char unknown_000A[24];
  /* 0022 */ int unknown_0022;
};

struct PACKET_ZS_00757 {
  /* 0000 */ short header;
  /* 0002 */ int unknown_0002;
  /* 0006 */ int unknown_0006;
  /* 000A */ int unknown_000A;
};

struct PACKET_ZS_SEND_00757 {
  /* 0000 */ short header;
  /* 0002 */ unsigned char unknown_0002;
  /* 0003 */ int unknown_0003;
  /* 0007 */ int unknown_0007;
};

struct PACKET_ZS_00745 {
  /* 0000 */ short header;
  /* 0002 */ int unknown_0002;
  /* 0006 */ int unknown_0006;
  /* 000A */ char unknown_000A[24];
};

struct PACKET_ZS_00743 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long AID;
  /* 0006 */ unsigned long GID;
  /* 000A */ char unknown_000A[16];
  /* 001A */ int unknown_001A;
  /* 001E */ int unknown_001E;
};

struct PACKET_ZS_00755 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long AID;
  /* 0006 */ unsigned long GID;
  /* 000A */ char unknown_000A[16];
  /* 001A */ int unknown_001A;
  /* 001E */ int unknown_001E;
};

struct PACKET_ZS_00740 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long AID;
  /* 0006 */ unsigned long GID;
  /* 000A */ char unknown_000A[24];
};

struct PACKET_ZS_00729 {
  /* 0000 */ short header;
  /* 0002 */ int unknown_0002;
  /* 0006 */ char unknown_0006[24];
  /* 001E */ int unknown_001E;
  /* 0022 */ char unknown_0022;
};

struct PACKET_ZS_SEND_00743 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long GID;
  /* 0006 */ char unknown_0006[16];
  /* 0016 */ int unknown_0016;
  /* 001A */ int unknown_001A;
};

struct PACKET_ZS_SEND_00740 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long GID;
  /* 0006 */ char unknown_0006[24];
};

struct PACKET_ZS_SEND_00729 {
  /* 0000 */ short header;
  /* 0002 */ int unknown_0002;
  /* 0006 */ int unknown_0006;
  /* 000A */ char unknown_000A;
};

struct PACKET_ZS_00704 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long unknown_0002;
  /* 0006 */ int unknown_0006;
  /* 000A */ char unknown_000A[24];
  /* 0022 */ unsigned char unknown_0022;
  /* 0023 */ unsigned char unknown_0023;
};

struct PACKET_ZS_SEND_00704 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long unknown_0002;
  /* 0006 */ unsigned long unknown_0006;
  /* 000A */ char unknown_000A[24];
  /* 0022 */ unsigned char unknown_0022;
};

struct PACKET_ZS_00717 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long unknown_0002;
  /* 0006 */ unsigned long unknown_0006;
  /* 000A */ char unknown_000A[24];
};

struct PACKET_ZS_00751 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long unknown_0002;
  /* 0006 */ unsigned long unknown_0006;
  /* 000A */ char unknown_000A[24];
  /* 0022 */ char unknown_0022[24];
};

struct PACKET_ZS_SEND_00751 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long unknown_0002;
  /* 0006 */ char unknown_0006[24];
  /* 001E */ char unknown_001E[24];
};

struct PACKET_ZS_00738 {
  /* 0000 */ short header;
  /* 0002 */ short length;
  /* 0004 */ int unknown_0004;
  /* 0008 */ int unknown_0008;
  /* 000C */ char unknown_000C[1];
};

struct PACKET_ZS_00700 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long GDID;
  /* 0006 */ unsigned long unknown_0006;
  /* 000A */ int unknown_000A;
  /* 000E */ int unknown_000E;
  /* 0012 */ unsigned char itemPickupRule;
  /* 0013 */ unsigned char itemDivisionRule;
};

struct PACKET_ZS_00682 {
  /* 0000 */ short header;
  /* 0002 */ __time32_t unknown_0002;
  /* 0006 */ __time32_t unknown_0006;
};

struct PACKET_ZS_00754 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long unknown_0002;
  /* 0006 */ unsigned long unknown_0006;
  /* 000A */ char unknown_000A[24];
  /* 0022 */ char unknown_0022[24];
  /* 003A */ unsigned char unknown_003A;
  /* 003B */ short unknown_003B;
  /* 003D */ short unknown_003D;
};

struct PACKET_ZS_SEND_00754 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long unknown_0002;
  /* 0006 */ char unknown_0006[24];
  /* 001E */ char unknown_001E[24];
  /* 0036 */ unsigned char unknown_0036;
  /* 0037 */ short unknown_0037;
  /* 0039 */ short unknown_0039;
};

struct PACKET_ZS_00698 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long unknown_0002;
  /* 0006 */ unsigned long unknown_0006;
  /* 000A */ char unknown_000A[24];
};

struct PACKET_ZS_00733 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long unknown_0002;
  /* 0006 */ unsigned short unknown_0006;
};

struct PACKET_ZS_SEND_00733 {
  /* 0000 */ unsigned long unknown_0000;
  /* 0004 */ unsigned long unknown_0004;
  /* 0008 */ short unknown_0008;
};

struct PACKET_ZS_00742 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long unknown_0002;
  /* 0006 */ unsigned long unknown_0006;
  /* 000A */ char unknown_000A[24];
};

struct PACKET_ZS_SEND_00742 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long unknown_0002;
  /* 0006 */ unsigned long unknown_0006;
  /* 000A */ char unknown_000A[24];
};

struct PACKET_ZS_SEND2_00742 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long unknown_0002;
  /* 0006 */ unsigned char unknown_0006;
  /* 0007 */ char unknown_0007[24];
};

struct PACKET_ZS_00759 {
  /* 0000 */ short header;
  /* 0002 */ char unknown_0002[61];
  /* 003F */ char unknown_003F[61];
  /* 007C */ unsigned long partyID;
  /* 0080 */ unsigned long unknown_0080;
  /* 0084 */ unsigned long unknown_0084;
};

struct PACKET_ZS_SEND_00759 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long unknown_0002;
  /* 0006 */ unsigned long unknown_0006;
  /* 000A */ int unknown_000A;
  /* 000E */ char unknown_000E[61];
};

struct PACKET_ZS_00760 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long unknown_0002;
  /* 0006 */ unsigned long unknown_0006;
};

struct PACKET_ZS_00761 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long AID;
  /* 0006 */ unsigned long GID;
  /* 000A */ char unknown_000A[24];
  /* 0022 */ int unknown_0022;
};

struct PACKET_ZS_SEND_00761 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long GID;
  /* 0006 */ char unknown_0006[24];
  /* 001E */ int unknown_001E;
};

struct PACKET_ZS_00762 {
  /* 0000 */ short header;
  /* 0002 */ int unknown_0002;
  /* 0006 */ int unknown_0006;
  /* 000A */ int unknown_000A;
  /* 000E */ unsigned int unknown_000E;
};

struct PACKET_ZS_00763 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long AID;
  /* 0006 */ unsigned long partyID;
  /* 000A */ char characterName[24];
};

struct PACKET_ZS_SEND_00763 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long AID;
  /* 0006 */ unsigned long partyID;
  /* 000A */ char partyName[24];
};

struct PACKET_ZS_00764 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long AID;
  /* 0006 */ unsigned long partyID;
  /* 000A */ int answer;
};

struct PACKET_ZS_00765 {
  /* 0000 */ short header;
  /* 0002 */ int unknown_0002;
  /* 0006 */ int unknown_0006;
};

struct PACKET_ZS_00766 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long AID;
  /* 0006 */ unsigned long GID;
  /* 000A */ char characterName[24];
};

struct PACKET_ZS_SEND_00766 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long unknown_0002;
  /* 0006 */ unsigned long unknown_0006;
  /* 000A */ unsigned long unknown_000A;
  /* 000E */ char characterName[24];
};

struct PACKET_ZS_00767 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long unknown_0002;
};

struct PACKET_ZS_00768 {
  /* 0000 */ short header;
  /* 0002 */ unsigned char unknown_0002;
  /* 0003 */ unsigned long unknown_0003;
  /* 0007 */ unsigned long unknown_0007;
  /* 000B */ unsigned long unknown_000B;
};

struct PACKET_ZS_00770 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long AID;
  /* 0006 */ unsigned long GID;
  /* 000A */ char queueName[24];
};

struct PACKET_ZS_00771 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long unknown_0002;
  /* 0006 */ unsigned long unknown_0006;
  /* 000A */ unsigned long unknown_000A;
};

struct PACKET_ZS_00772 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long AID;
  /* 0006 */ unsigned long GID;
  /* 000A */ char characterName[24];
};

struct PACKET_ZS_SEND_00772 {
  /* 0000 */ short header;
  /* 0002 */ int unknown_0002;
  /* 0006 */ unsigned long AID;
  /* 000A */ int unknown_000A;
  /* 000E */ unsigned char result;
};

struct PACKET_ZS_00773 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long AID;
  /* 0006 */ unsigned long GID;
};

struct PACKET_ZS_00776 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long AID;
  /* 0006 */ unsigned long GID;
  /* 000A */ unsigned char result;
  /* 000B */ char unknown_000B[24];
};

struct PACKET_ZS_SEND_00776 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long GID;
  /* 0006 */ unsigned char result;
  /* 0007 */ char unknown_0007[24];
};

struct PACKET_ZS_00780 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long AID;
  /* 0006 */ unsigned long GID;
  /* 000A */ unsigned char result;
  /* 000B */ char unknown_000B[24];
  /* 0023 */ char unknown_0023[24];
};

struct PACKET_ZS_SEND_00780 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long GID;
  /* 0006 */ unsigned char result;
  /* 0007 */ char unknown_0007[24];
  /* 001F */ char unknown_001F[24];
};

struct PACKET_ZS_00782 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long unknown_0002;
};

struct PACKET_ZS_SEND_00784 {
  /* 0000 */ short header;
  /* 0002 */ short result;
  /* 0004 */ unsigned long unknown_0004;
  /* 0008 */ unsigned long unknown_0008;
  /* 000C */ unsigned long unknown_000C;
  /* 0010 */ char characterName[24];
};

struct PACKET_ZS_SEND_00786 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long AID;
  /* 0006 */ char characterName[24];
  /* 001E */ int result;
};

struct PACKET_ZS_00783 {
  /* 0000 */ short header;
  /* 0002 */ unsigned short length;
  /* 0004 */ int unknown_0004;
  /* 0008 */ int unknown_0008;
  /* 000C */ char unknown_000C[24];
  /* 0024 */ char unknown_0024[24];
  /* 003C */ char unknown_003C[24];
  /* 0054 */ char unknown_0054[1];
};

struct PACKET_ZS_SEND_00783 {
  /* 0000 */ short header;
  /* 0002 */ unsigned short length;
  /* 0004 */ unsigned long AID;
  /* 0008 */ int unknown_0008;
  /* 000C */ int unknown_000C;
  /* 0010 */ char unknown_0010[24];
  /* 0028 */ char unknown_0028[24];
  /* 0040 */ char unknown_0040[1];
};

struct PACKET_ZS_00769 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long AID;
  /* 0006 */ unsigned long GID;
  /* 000A */ char queueName[24];
  /* 0022 */ short type;
  /* 0024 */ unsigned long GDID;
};

struct PACKET_IZ_ENTRY_QUEUE_PARTY {
  /* 0000 */ short header;
  /* 0002 */ unsigned short length;
  /* 0004 */ unsigned long AID;
  /* 0008 */ unsigned long GID;
  /* 000C */ char queueName[24];
  /* 0024 */ short entryType;
};

struct PACKET_ZS_00683 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long AID;
  /* 0006 */ unsigned long GID;
  /* 000A */ unsigned long friendAID;
  /* 000E */ unsigned long friendGID;
  /* 0012 */ short result;
};

struct PACKET_ZS_00701 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long AID;
  /* 0006 */ unsigned long partyID;
  /* 000A */ int result;
};

struct PACKET_ZS_SEND_00701 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long unknown_0002;
  /* 0006 */ char characterName[24];
  /* 001E */ unsigned char result;
};

struct PACKET_ZS_SEND_00711 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long AID;
  /* 0006 */ unsigned long partyID;
  /* 000A */ char partyName[24];
};

struct PACKET_ZS_00702 {
  /* 0000 */ short header;
  /* 0002 */ short unknown_0002;
  /* 0004 */ unsigned long GID;
  /* 0008 */ unsigned long AID;
};

struct PACKET_ZS_00703 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long AID;
  /* 0006 */ unsigned long GID;
  /* 000A */ int sex;
  /* 000E */ short unknown_000E;
  /* 0010 */ short unknown_0010;
  /* 0012 */ short unknown_0012;
  /* 0014 */ short unknown_0014;
  /* 0016 */ char accountName[24];
  /* 002E */ char characterName[24];
  /* 0046 */ char mapName[16];
};

struct PACKET_ZS_00706 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long AID;
  /* 0006 */ char mapName[16];
};

struct PACKET_ZS_00721 {
  /* 0000 */ short header;
  /* 0002 */ int type;
  /* 0006 */ unsigned long AID;
  /* 000A */ int unknown_000A;
  /* 000E */ int unknown_000E;
  /* 0012 */ char name[24];
  /* 002A */ int unknown_002A;
};

struct PACKET_ZS_00722 {
  /* 0000 */ short header;
  /* 0002 */ int type;
  /* 0006 */ unsigned long AID;
  /* 000A */ int unknown_000A;
  /* 000E */ int unknown_000E;
  /* 0012 */ char name[24];
};

struct PACKET_ZS_00723 {
  /* 0000 */ short header;
  /* 0002 */ int type;
  /* 0006 */ unsigned long AID;
  /* 000A */ int unknown_000A;
  /* 000E */ int unknown_000E;
  /* 0012 */ unsigned long targetAID;
  /* 0016 */ int targetGID;
  /* 001A */ char name[24];
};

struct PACKET_ZS_SEND_00721 {
  /* 0000 */ short header;
  /* 0002 */ int type;
  /* 0006 */ unsigned long AID;
  /* 000A */ unsigned long targetAID;
  /* 000E */ int unknown_000E;
  /* 0012 */ int unknown_0012;
  /* 0016 */ char mapName[16];
  /* 0026 */ char characterName[24];
};

struct PACKET_ZS_00731 {
  /* 0000 */ short header;
  /* 0002 */ unsigned short length;
  /* 0004 */ char text[1];
};

struct PACKET_ZS_00741 {
  /* 0000 */ short header;
  /* 0002 */ int unknown_0002;
  /* 0006 */ int unknown_0006;
  /* 000A */ char name[24];
  /* 0022 */ char mapName[16];
  /* 0032 */ int unknown_0032;
  /* 0036 */ int unknown_0036;
};

struct PACKET_ZS_SEND_00741 {
  /* 0000 */ short header;
  /* 0002 */ int unknown_0002;
  /* 0006 */ int unknown_0006;
  /* 000A */ char name[24];
  /* 0022 */ char mapName[16];
  /* 0032 */ int unknown_0032;
  /* 0036 */ int unknown_0036;
};

struct PACKET_ZS_SEND_00741_FAIL {
  /* 0000 */ short header;
  /* 0002 */ int unknown_0002;
  /* 0006 */ unsigned char result;
  /* 0007 */ char name[24];
};

struct PACKET_ZS_00752 {
  /* 0000 */ short header;
  /* 0002 */ int unknown_0002;
  /* 0006 */ int unknown_0006;
  /* 000A */ char name[24];
  /* 0022 */ char mapName[24];
  /* 003A */ char unknown_003A[16];
  /* 004A */ int unknown_004A;
  /* 004E */ int unknown_004E;
};

struct PACKET_ZS_SEND_00752 {
  /* 0000 */ short header;
  /* 0002 */ int unknown_0002;
  /* 0006 */ int unknown_0006;
  /* 000A */ char name[24];
  /* 0022 */ char mapName[24];
  /* 003A */ char unknown_003A[16];
  /* 004A */ int unknown_004A;
  /* 004E */ int unknown_004E;
};

struct PACKET_ZS_SEND_00752_FAIL {
  /* 0000 */ short header;
  /* 0002 */ int unknown_0002;
  /* 0006 */ unsigned char result;
  /* 0007 */ char name[24];
  /* 001F */ char mapName[24];
};

struct PACKET_ZS_00753 {
  /* 0000 */ short header;
  /* 0002 */ int unknown_0002;
  /* 0006 */ int unknown_0006;
  /* 000A */ char name[24];
  /* 0022 */ char mapName[24];
};

struct PACKET_ZS_SEND_00753 {
  /* 0000 */ short header;
  /* 0002 */ int unknown_0002;
  /* 0006 */ int unknown_0006;
  /* 000A */ char name[24];
  /* 0022 */ char mapName[24];
};

struct ENTRY_QUEUE_USER {
  /* 0000 */ unsigned long AID;
  /* 0004 */ unsigned long GID;
};

struct PACKET_ZS_00746 {
  /* 0000 */ short header;
  /* 0002 */ short length;
  /* 0004 */ unsigned char type;
  /* 0005 */ char queueName[24];
  /* 001D */ int unknown_001D;
  /* 0021 */ ENTRY_QUEUE_USER users[1];
};

struct PACKET_ZS_SEND_00746 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long GID;
  /* 0006 */ char queueName[24];
  /* 001E */ int unknown_001E;
};

struct PACKET_ZS_00750 {
  /* 0000 */ short header;
  /* 0002 */ int GID;
  /* 0006 */ unsigned long AID;
  /* 000A */ short job;
};

struct PACKET_ZS_00758 {
  /* 0000 */ short header;
  /* 0002 */ short length;
  /* 0004 */ char partyName[61];
  /* 0041 */ unsigned long partyID;
  /* 0045 */ unsigned long masterGID;
  /* 0049 */ int unknown_0049;
  /* 004D */ char dungeonName[1];
};

struct PACKET_ZS_SEND_00758 {
  /* 0000 */ short header;
  /* 0002 */ short length;
  /* 0004 */ int unknown_0004;
  /* 0008 */ unsigned long masterGID;
  /* 000C */ int result;
};

struct PACKET_ZS_SEND_00785 {
  /* 0000 */ short header;
  /* 0002 */ int clientId;
  /* 0006 */ int expRate;
  /* 000A */ int deathRate;
  /* 000E */ int dropRate;
};

struct PACKET_ZS_01227 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long unknown_0002;
  /* 0006 */ unsigned long unknown_0006;
  /* 000A */ unsigned long unknown_000A;
};

struct PACKET_ZS_GUILD {
  /* 0000 */ short header;
  /* 0002 */ unsigned long GDID;
};

struct PACKET_ZS_GUILD2 {
  /* 0000 */ short header;
  /* 0002 */ short unknown_0002;
  /* 0004 */ unsigned long GDID;
};

struct PACKET_ZS_HEADER {
  /* 0000 */ short header;
};
#pragma pack(pop)

namespace std {
typedef _List_node<pair<int, int>, void*> IntPairNode;
typedef _List_node<MakerRankInfo, void*> MakerRankInfoNode;

// OFFSET: 0x0041570C
// FUNCTION: fn_00798
template <>
inline void allocator<IntPairNode>::deallocate(IntPairNode* const _Ptr, const size_t _Count) {
  _Deallocate<_New_alignof<IntPairNode> >(_Ptr, sizeof(IntPairNode) * _Count);
}

// OFFSET: 0x00415724
// FUNCTION: fn_00799
template <>
inline void allocator<MakerRankInfoNode>::deallocate(MakerRankInfoNode* const _Ptr, const size_t _Count) {
  _Deallocate<_New_alignof<MakerRankInfoNode> >(_Ptr, sizeof(MakerRankInfoNode) * _Count);
}

// OFFSET: 0x004154FE
// FUNCTION: fn_00791
template <>
IntPairNode* _List_alloc<_List_base_types<pair<int, int>, allocator<pair<int, int> > > >::_Buynode0(IntPairNode* _Next, IntPairNode* _Prev) {
  IntPairNode* _Pnode = _Getal().allocate(1);
  if (_Next == nullptr) {
    _Next = _Pnode;
    _Prev = _Pnode;
  }
  _Alnode& _Al = _Getal();
  _TRY_BEGIN
  _Alnode_traits::construct(_Al, _STD addressof(_Pnode->_Next), _Next);
  _Alnode_traits::construct(_Al, _STD addressof(_Pnode->_Prev), _Prev);
  _CATCH_ALL
  _Al.deallocate(_Pnode, 1);
  _RERAISE;
  _CATCH_END
  return (_Pnode);
}

// OFFSET: 0x00415554
// FUNCTION: fn_00792
template <>
MakerRankInfoNode* _List_alloc<_List_base_types<MakerRankInfo, allocator<MakerRankInfo> > >::_Buynode0(MakerRankInfoNode* _Next, MakerRankInfoNode* _Prev) {
  MakerRankInfoNode* _Pnode = _Getal().allocate(1);
  if (_Next == nullptr) {
    _Next = _Pnode;
    _Prev = _Pnode;
  }
  _Alnode& _Al = _Getal();
  _TRY_BEGIN
  _Alnode_traits::construct(_Al, _STD addressof(_Pnode->_Next), _Next);
  _Alnode_traits::construct(_Al, _STD addressof(_Pnode->_Prev), _Prev);
  _CATCH_ALL
  _Al.deallocate(_Pnode, 1);
  _RERAISE;
  _CATCH_END
  return (_Pnode);
}

// OFFSET: 0x004155AA
// FUNCTION: fn_00793
template <>
bool basic_string<char>::_Equal(const char* const _Ptr) const noexcept {
  auto& _My_data = this->_Get_data();
  return (_Traits_equal<char_traits<char> >(_My_data._Myptr(), _My_data._Mysize, _Ptr, char_traits<char>::length(_Ptr)));
}

// OFFSET: 0x00415602
// FUNCTION: fn_00794
template <>
void list<MakerRankInfo>::_Incsize(const size_type _Count) {
  if (max_size() - this->_Mysize() - 1 < _Count)
    _Xlength_error("list<T> too long");
  this->_Mysize() += _Count;
}

// OFFSET: 0x0041562D
// FUNCTION: fn_00795
template <>
inline void list<MakerRankInfo>::_Splice_same(const_iterator _Where, list<MakerRankInfo>& _Right, const_iterator _First, const_iterator _Last, size_type _Count) {
  if (this != addressof(_Right)) {
    _Incsize(_Count);
    _Right._Mysize() -= _Count;
  }
  _First._Ptr->_Prev->_Next = _Last._Ptr;
  _Last._Ptr->_Prev->_Next = _Where._Ptr;
  _Where._Ptr->_Prev->_Next = _First._Ptr;
  MakerRankInfoNode* _Pnode = _Where._Ptr->_Prev;
  _Where._Ptr->_Prev = _Last._Ptr->_Prev;
  _Last._Ptr->_Prev = _First._Ptr->_Prev;
  _First._Ptr->_Prev = _Pnode;
}

// OFFSET: 0x0041597D
// FUNCTION: fn_00803
template <>
void list<MakerRankInfo>::splice(const_iterator _Where, list<MakerRankInfo>& _Right, const_iterator _First) {
  if (_First != _Right.end()) {
    const_iterator _Last = _First;
    ++_Last;
    if (this != addressof(_Right) || (_Where != _First && _Where != _Last))
      _Splice(_Where, _Right, _First, _Last, 1);
  }
}

// OFFSET: 0x0041568D
// FUNCTION: fn_00796
template <>
char* vector<char>::_Ufill(char* _Dest, const size_type _Count, const char& _Val) {
  return (_Uninitialized_fill_n(_Dest, _Count, _Val, this->_Getal()));
}

// OFFSET: 0x004156B2
// FUNCTION: fn_00797
template <>
void list<pair<int, int> >::clear() noexcept {
  IntPairNode* _Pnode = this->_Myhead()->_Next;
  this->_Myhead()->_Next = this->_Myhead();
  this->_Myhead()->_Prev = this->_Myhead();
  this->_Mysize() = 0;
  for (IntPairNode* _Pnext; _Pnode != this->_Myhead(); _Pnode = _Pnext) {
    _Pnext = _Pnode->_Next;
    this->_Freenode(_Pnode);
  }
}

template class vector<char>;
template void list<MakerRankInfo>::push_back(const MakerRankInfo&);
template void list<MakerRankInfo>::splice(const_iterator, list<MakerRankInfo>&, const_iterator);
}

class CIGuildInfo {
public:
  /* 0000 */ char unknown_0000[0x178];
  /* 0178 */ int m_unknown0178;

  void fn_00447(int unknown1, int unknown2);
  void fn_00448(int unknown1, int length, char* buffer);
  void fn_00456(int unknown1, char unknown2);
  BOOL fn_00444();
  void fn_00446(int unknown1, int unknown2);
  BOOL fn_02223(unsigned long unknown1);
  void fn_02207(std::list<std::pair<int, int>>& unknown1);
};

class CIGuildMgr {
  static CIGuildMgr* m_cpSelf;

public:
  /* 0000 */ char unknown_0000[0x4C];

  // INLINED
  static CIGuildMgr* GetObj() {
    return m_cpSelf;
  }

  CIGuildInfo* fn_00508(unsigned long GDID);
  void fn_01061(unsigned long unknown1);
  void fn_00494(unsigned long unknown1, unsigned long unknown2, char* unknown3);
  void fn_01068(int zsid, unsigned long unknown1, int unknown2, unsigned long* unknown3);
  void fn_01071(unsigned long unknown1, unsigned long unknown2, int unknown3, int unknown4);
  void fn_01072(int zsid, unsigned long unknown1, int unknown2, int unknown3);
  void fn_01076(int zsid, int unknown1, unsigned long unknown2, int unknown3, int unknown4);
  void fn_01050(int zsid, int unknown1, char* packet);
  void fn_01062(int unknown1, char* packet);
  void DispatchPacket(int zsid, short packetType, unsigned long GDID, unsigned short length, char* buffer);
  void ChangeAgitGuild(unsigned long oldGDID, unsigned long newGDID);
};

class CZsvrMgr {
  static CZsvrMgr* m_cpSelf;

public:
  // INLINED
  static CZsvrMgr* GetObj() {
    return m_cpSelf;
  }

  virtual ~CZsvrMgr();

  void fn_00622(short length, void* buffer);
  void fn_00634(int zsid, short length, const char* data);
};

class CZClient;

template <class T> class N3SchedulerTask {
public:
  /* 0004 */ int m_ID;
  /* 0008 */ unsigned long m_Time;

  // INLINED
  N3SchedulerTask(const int in_ID, const unsigned long in_Time) : m_ID(in_ID), m_Time(in_Time) {
  }
  // FOLDED: fn_00076
  virtual bool Execute(T* in_pObject) {
    return true;
  }
  // INLINED
  virtual ~N3SchedulerTask() {
  }
};

class CZSScheduler {
public:
  typedef std::shared_ptr<N3SchedulerTask<CZClient>> TASK;

  void fn_00094(const TASK& in_Task);
};

class CZClient {
public:
  virtual void fn_00580();
  virtual void fn_00581();
  virtual void fn_00582();
  virtual void fn_00584(const char* path, int line, int unknown, DWORD time);
  virtual void fn_00586();
  virtual void fn_00585(int length, char* data);
  void fn_00592(std::string unknown1);
  int fn_00583();
  void fn_00579(std::string unknown1);
  void fn_00595(unsigned long unknown1, unsigned char unknown2, std::string unknown3);
  // INLINED
  int GetHSID() const {
    return m_hsid;
  }

  /* 0004 */ char unknown_0004[0x34];
  /* 0038 */ int m_zsid;
  /* 003C */ char unknown_003C[0x18];
  /* 0054 */ int m_hsid;
  /* 0058 */ CZSScheduler m_scheduler;
  /* 005C */ char unknown_005C[0x24];
  /* 0080 */ int m_unknown0080;
  /* 0084 */ unsigned long m_connectSeq;
};

void fn_00785(CZClient* client);

class CMsvrMgr {
  static CMsvrMgr* m_cpSelf;

public:
  // INLINED
  static CMsvrMgr* GetObj() {
    return m_cpSelf;
  }

  void fn_00872(int unknown1, short length, void* buffer);
};

class CMemorialDungeonMgr {
  static CMemorialDungeonMgr* m_cpSelf;

public:
  /* 0000 */ char unknown_0000[5];
  /* 0005 */ unsigned char m_unknown0005;

  // INLINED
  static CMemorialDungeonMgr* GetObj() {
    return m_cpSelf;
  }

  void fn_01601(int zsid);
  void fn_01592(unsigned long unknown1, int unknown2);
  void fn_01607(unsigned long unknown1, unsigned long unknown2, std::string unknown3);
  void fn_01612(int unknown1, unsigned long unknown2, unsigned long unknown3, std::string unknown4, std::string unknown5, unsigned long unknown6,
                std::string unknown7);
  bool fn_01602(unsigned long unknown1);
  void fn_01613(int unknown1, unsigned long unknown2, unsigned long unknown3);
  void fn_01604(const int in_ZSID, const unsigned int& in_Time);
  void fn_01606(unsigned long unknown1, unsigned long unknown2, unsigned long unknown3, std::string unknown4);
  void fn_01608(int unknown1, unsigned long unknown2, unsigned long unknown3, unsigned long unknown4, std::string unknown5);
};

class CGuildStorageMgr {
  static CGuildStorageMgr* m_cpSelf;

public:
  // INLINED
  static CGuildStorageMgr* GetObj() {
    return m_cpSelf;
  }

  void fn_00389(unsigned int unknown1, unsigned int unknown2, unsigned int unknown3, unsigned int unknown4, unsigned int unknown5);
};

class CZSMgr2ec8 {
public:
  void fn_01172(std::string unknown1, int unknown2);
  void fn_01175(unsigned long unknown1);
  void fn_01177(int zsid);
  int fn_01178(std::string unknown1);
  void fn_01180(unsigned long unknown1);
  bool fn_00441(std::string unknown1);
};

class CZSMgr2ecc {
public:
  void fn_01217(int unknown1, int unknown2, char* unknown3, int unknown4);
  void fn_01226(unsigned long unknown1);
  void fn_01227(unsigned long unknown1, unsigned long unknown2, unsigned long unknown3);
  void fn_01228(unsigned long unknown1, unsigned long unknown2, unsigned long unknown3);
  void fn_01229(int unknown1, unsigned long unknown2);
  void fn_01230(int unknown1);
};

// GLOBAL: gl_00142
CZSMgr2ecc* g_zsMgr2ecc;

// GLOBAL: gl_00144
int g_unknown4e2f24;

// GLOBAL: gl_00145
double g_unknown4e2f28;

// GLOBAL: gl_00146
double g_unknown4e2f30;

// GLOBAL: gl_00131
CZSMgr2ec8* g_zsMgr2ec8;

// GLOBAL: gl_00133
int g_unknown4e2ef4;

class CZSUnknown681 {
public:
  /* 0000 */ char unknown_0000[8];
  /* 0008 */ int m_unknown0008;
  /* 000C */ char unknown_000C[4];
  /* 0010 */ __int64 m_unknown0010;
  /* 0018 */ __int64 m_unknown0018;

  int fn_00681(__int64 unknown1);
};

class CZSUnknown724 {
public:
  /* 0000 */ char unknown_0000[4];
  /* 0004 */ std::string m_unknown0004;
  /* 001C */ char unknown_001C[16];

  void* fn_00663(int unknown1, std::string unknown2, int unknown3);
};

class CZSUnknown748 {
public:
  /* 0000 */ std::string m_unknown0000;
  /* 0018 */ int m_unknown0018;
  /* 001C */ unsigned char m_unknown001C;

  CZSUnknown748(std::string unknown1, int unknown2, unsigned char unknown3);
};

std::string fn_00800(DWORD unknown1);

static_assert(sizeof(PACKET_ZS_00769) == 0x28, "");
static_assert(sizeof(PACKET_IZ_ENTRY_QUEUE_PARTY) == 0x26, "");

template <class HEADER, class ENTRY, int MAX_ENTRIES> class CVariablePacket {
private:
  /* 0000 */ std::vector<unsigned char> m_buffer;

public:
  CVariablePacket();

  // INLINED
  HEADER* GetHeader() {
    return reinterpret_cast<HEADER*>(m_buffer.data());
  }
  // INLINED
  void AddEntry(const ENTRY& entry) {
    const unsigned char* data = reinterpret_cast<const unsigned char*>(&entry);
    m_buffer.insert(m_buffer.end(), data, data + sizeof(ENTRY));
  }
  // INLINED
  size_t GetLength() const {
    return m_buffer.size();
  }
};


class CInstantMapMgr {
  static CInstantMapMgr* m_cpSelf;
public:
  // INLINED
  static CInstantMapMgr* GetObj() {
    return m_cpSelf;
  }
  void SendInstantMapList(const int in_ZSID, const unsigned int& in_CreateIndex);
};

class CMemorialDungeonFileLog {
  static CMemorialDungeonFileLog* m_cpSelf;
public:
  // INLINED
  static CMemorialDungeonFileLog* GetObj() {
    return m_cpSelf;
  }
  void fn_02615(const char* path, int line, int unknown1, unsigned long unknown2, const char* format, ...);
};

// GLOBAL: gl_00185
int g_broadcastLog;

namespace {
class lcConnectStep : public N3SchedulerTask<CZClient> {
public:
  /* 000C */ char unknown_000C[4];
  /* 0010 */ int m_unknown0010;
  /* 0014 */ int m_unknown0014;

  // INLINED
  lcConnectStep() : N3SchedulerTask<CZClient>(CIsvrSchedulerIdentity::GetObj()->Get(), timeGetTime()), m_unknown0010(1), m_unknown0014(0) {
  }
};

static_assert(sizeof(lcConnectStep) == 0x18, "");
}

class CZPacketHandler : public CPacketHandler {
public:
  /* 0008 */ CZClient* m_client;
  /* 000C */ unsigned long m_lastRecvTime;
  int fn_00680(short header, int length);

  void fn_00685(int length);
  void fn_00686(short header, short length);
  void fn_00688(int length);
  void fn_00690(int length);
  void fn_00691(DWORD unknown1);
  void fn_00707(const PACKET_ZS_00707* packet);
  void fn_00710(int length);
  void fn_00713(int length);
  void fn_00714(int length);
  void fn_00715(int length);
  void fn_00718(int length);
  void fn_00719(int length);
  void fn_00720(int length);
  void fn_00724(int length);
  void fn_00728(int length);
  void fn_00739(const PACKET_ZS_00739* packet);
  void fn_00744(const PACKET_ZS_00744* packet);
  void fn_00748(const PACKET_ZS_00748* packet);
  void fn_00749(const PACKET_ZS_00749* packet);
  void fn_00684(int length);
  void fn_00687(int length);
  void fn_00689(int length);
  void fn_00692();
  void fn_00693(int length);
  void fn_00694(int length);
  void fn_00695(int length);
  void fn_00699(int length);
  void fn_00705(int length);
  void fn_00709(int length);
  void fn_00712(int length);
  void fn_00716(int length);
  void fn_00725(int length);
  void fn_00726(char* packet);
  void fn_00732(std::vector<char>& packet);
  void fn_00734(const PACKET_ZS_00734* packet);
  void fn_00735(const PACKET_ZS_00735* packet);
  void fn_00736(const PACKET_ZS_00736* packet);
  void fn_00737(const PACKET_ZS_00737* packet);
  void fn_00747(const PACKET_ZS_00747* packet);
  void fn_00760(const PACKET_ZS_00760* packet);
  void fn_00765(const PACKET_ZS_00765* packet);
  void fn_00768(const PACKET_ZS_00768* packet);
  void fn_00771(const PACKET_ZS_00771* packet);
  void fn_00774(const PACKET_ZS_00771* packet);
  void fn_00782(const PACKET_ZS_00782* packet);
  void fn_00682(int length);
  void fn_00696(int length);
  void fn_00697();
  void fn_00698(int length);
  void fn_00700(int length);
  void fn_00704(int length);
  void fn_00717(int length);
  void fn_00729(const PACKET_ZS_00729* packet);
  void fn_00730(const PACKET_ZS_00730* packet);
  void fn_00733(PACKET_ZS_00733 packet);
  void fn_00738(int length);
  void fn_00740(const PACKET_ZS_00740* packet);
  void fn_00742(const PACKET_ZS_00742* packet);
  void fn_00743(const PACKET_ZS_00743* packet);
  void fn_00745(const PACKET_ZS_00745* packet);
  void fn_00751(const PACKET_ZS_00751* packet);
  void fn_00754(const PACKET_ZS_00754* packet);
  void fn_00755(const PACKET_ZS_00755* packet);
  void fn_00756(const PACKET_ZS_00756* packet);
  void fn_00757(const PACKET_ZS_00757* packet);
  void fn_00769(const PACKET_ZS_00769* packet);
  void fn_00783(const PACKET_ZS_00783* packet);
  void fn_00759(PACKET_ZS_00759* packet);
  void fn_00761(const PACKET_ZS_00761* packet);
  void fn_00762(const PACKET_ZS_00762* packet);
  void fn_00763(const PACKET_ZS_00763* packet);
  void fn_00764(const PACKET_ZS_00764* packet);
  void fn_00766(const PACKET_ZS_00766* packet);
  void fn_00767(const PACKET_ZS_00767* packet);
  void fn_00770(const PACKET_ZS_00770* packet);
  void fn_00772(const PACKET_ZS_00772* packet);
  void fn_00773(const PACKET_ZS_00773* packet);
  void fn_00775(const PACKET_ZS_00767* packet);
  void fn_00776(const PACKET_ZS_00776* packet);
  void fn_00777(const PACKET_ZS_00776* packet);
  void fn_00778(const PACKET_ZS_00776* packet);
  void fn_00779(const PACKET_ZS_00776* packet);
  void fn_00780(const PACKET_ZS_00780* packet);
  void fn_00781(const PACKET_ZS_00780* packet);
  void fn_00683(int length);
  void fn_00701(int length);
  void fn_00702(int length);
  void fn_00703(int length);
  void fn_00706(int length);
  int fn_00708();
  void fn_00711(int length);
  void fn_00721(int length);
  void fn_00722(int length);
  void fn_00723(int length);
  void fn_00727(int length);
  void fn_00731(const PACKET_ZS_00731* packet);
  void fn_00741(const PACKET_ZS_00741* packet);
  void fn_00746(const PACKET_ZS_00746* packet);
  void fn_00750(const PACKET_ZS_00750* packet);
  void fn_00752(const PACKET_ZS_00752* packet);
  void fn_00753(const PACKET_ZS_00753* packet);
  void fn_00758(int length);
  void fn_00787(CZClient* client);
};

// OFFSET: 0x00415023
// FUNCTION: fn_00784
static void fn_00784(int zsid, short result, unsigned long unknown1, unsigned long unknown2, unsigned long unknown3, const char* characterName) {
  PACKET_ZS_SEND_00784 sendPacket = {};
  sendPacket.header = 0x299C;
  sendPacket.result = result;
  sendPacket.unknown_0004 = unknown1;
  sendPacket.unknown_0008 = unknown2;
  sendPacket.unknown_000C = unknown3;
  memcpy_s(sendPacket.characterName, sizeof(sendPacket.characterName), characterName, sizeof(sendPacket.characterName));
  CZsvrMgr::GetObj()->fn_00634(zsid, sizeof(sendPacket), reinterpret_cast<const char*>(&sendPacket));
}

// OFFSET: 0x0041509C
// FUNCTION: fn_00785
void fn_00785(CZClient* client) {
  PACKET_ZS_SEND_00785 sendPacket = {};
  sendPacket.header = 0x2A3F;
  sendPacket.clientId = g_mClient.fn_00844();
  std::tuple<int, int, int> total = CNpcProvideExpInfoMgr::GetObj()->GetTotal();
  sendPacket.expRate = CServerExpInfoMgr::GetObj()->m_expFactor.m_rate * 1000 + std::get<0>(total);
  sendPacket.deathRate = CServerExpInfoMgr::GetObj()->m_deathFactor.m_rate * 1000 + std::get<1>(total);
  sendPacket.dropRate = CServerExpInfoMgr::GetObj()->m_dropFactor.m_rate * 1000 + std::get<2>(total);
  client->fn_00585(sizeof(sendPacket), reinterpret_cast<char*>(&sendPacket));
}

// OFFSET: 0x00415129
// FUNCTION: fn_00786
static void fn_00786(int zsid, const char* characterName, unsigned long AID, int result) {
  PACKET_ZS_SEND_00786 sendPacket = {};
  sendPacket.header = 0x29CD;
  strncpy(sendPacket.characterName, characterName, sizeof(sendPacket.characterName));
  sendPacket.AID = AID;
  sendPacket.result = result;
  CZsvrMgr::GetObj()->fn_00634(zsid, sizeof(sendPacket), reinterpret_cast<const char*>(&sendPacket));
}

// OFFSET: 0x00415197
// FUNCTION: fn_00787
void CZPacketHandler::fn_00787(CZClient* client) {
  m_client = client;
}

// OFFSET: 0x004151A4
// FUNCTION: fn_00788
std::tuple<bool, MakerRankInfo, MakerRankInfo> MakerRankList::UpdateTopRanker(const MakerRankInfo& in_Info) {
  MakerRankInfo oldTop = !m_Infos.empty() ? m_Infos.front() : MakerRankInfo(0, "", 0);
  std::list<MakerRankInfo>::iterator iter = std::find(m_Infos.begin(), m_Infos.end(), in_Info);
  if (iter != m_Infos.end())
    iter->point = in_Info.point;
  else
    m_Infos.push_back(in_Info);
  m_Infos.sort();
  MakerRankInfo newTop = m_Infos.front();
  if (oldTop.charId != newTop.charId) {
    return std::tuple<bool, MakerRankInfo, MakerRankInfo>(true, oldTop, newTop);
  }
  return std::tuple<bool, MakerRankInfo, MakerRankInfo>(false, MakerRankInfo(0, "", 0), MakerRankInfo(0, "", 0));
}

// OFFSET: 0x00415402
// FUNCTION: fn_00789
void CRankingMgr::Update(const int in_Type, const MakerRankInfo& in_Info) {
  std::map<int, MakerRankList>::iterator iter = m_RankLists.find(in_Type);
  if (iter != m_RankLists.end()) {
    std::tuple<bool, MakerRankInfo, MakerRankInfo> result = iter->second.UpdateTopRanker(in_Info);
    SendRankList(in_Type);
    bool isChanged = std::get<0>(result);
    MakerRankInfo oldTop = std::get<1>(result);
    MakerRankInfo newTop = std::get<2>(result);
    if (isChanged == true) {
      fn_01715(oldTop);
      fn_01716(in_Type, newTop);
    }
  }
}

// OFFSET: 0x0040F1C0
// FUNCTION: fn_00657
// OFFSET: 0x0040F1FF
// FUNCTION: fn_00658
template <class HEADER, class ENTRY, int MAX_ENTRIES> CVariablePacket<HEADER, ENTRY, MAX_ENTRIES>::CVariablePacket() : m_buffer(sizeof(HEADER)) {
  m_buffer.reserve(sizeof(HEADER) + sizeof(ENTRY) * MAX_ENTRIES);
}

// OFFSET: 0x0040F3D7
// FUNCTION: fn_00665
CZSUnknown748::CZSUnknown748(std::string unknown1, int unknown2, unsigned char unknown3)
    : m_unknown0000(unknown1), m_unknown0018(unknown2), m_unknown001C(unknown3) {
}

// OFFSET: 0x00410FA8
// FUNCTION: fn_00684
void CZPacketHandler::fn_00684(int length) {
  PACKET_ZS_00684 packet;
  m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
}

// OFFSET: 0x004110A4
// FUNCTION: fn_00687
void CZPacketHandler::fn_00687(int length) {
  PACKET_ZS_00687 packet;
  m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
  CParty* party = g_partyMgr.SearchParty(packet.GDID);
  if (party != NULL) {
    party->fn_00456(packet.unknown_000A, 1);
  }
}

// OFFSET: 0x004110ED
// FUNCTION: fn_00688
void CZPacketHandler::fn_00688(int length) {
  PACKET_ZS_00688 packet;
  m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
  CParty* party = g_partyMgr.SearchParty(packet.GDID);
  if (party != NULL) {
    if (packet.unknown_000A == 1) {
      if (party->fn_00444() == FALSE) {
        party->SendExpOption(packet.unknown_0006, 2);
      } else {
        party->fn_00456(packet.unknown_000A, 1);
      }
    } else {
      party->fn_00456(packet.unknown_000A, 1);
    }
  }
}

// OFFSET: 0x00411157
// FUNCTION: fn_00689
void CZPacketHandler::fn_00689(int length) {
  PACKET_ZS_00689 packet;
  m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
  CParty* party = g_partyMgr.SearchParty(packet.GDID);
  if (party != NULL) {
    party->fn_00447(packet.unknown_0006, packet.unknown_000A);
  }
}

// OFFSET: 0x00411279
// FUNCTION: fn_00692
void CZPacketHandler::fn_00692() {
  PACKET_ZS_HEADER packet;
  packet.header = 0x29C9;
  m_recvQueue->resetANDinsert(sizeof(packet), reinterpret_cast<const char*>(&packet));
}

// OFFSET: 0x00411296
// FUNCTION: fn_00693
void CZPacketHandler::fn_00693(int length) {
  PACKET_ZS_00693 packet;
  m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
  g_userMgr.fn_01337(packet.unknown_0002, packet.unknown_0006, packet.unknown_000A);
}

// OFFSET: 0x004112D5
// FUNCTION: fn_00694
void CZPacketHandler::fn_00694(int length) {
  PACKET_ZS_00694 packet;
  m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
  CIGuildMgr::GetObj()->fn_01071(packet.unknown_0002, packet.unknown_0006, packet.unknown_000A, 0);
}

// OFFSET: 0x00411317
// FUNCTION: fn_00695
void CZPacketHandler::fn_00695(int length) {
  PACKET_ZS_HEADER packet;
  m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
  PACKET_ZS_HEADER sendPacket = packet;
  sendPacket.header = 0x292F;
  CZsvrMgr::GetObj()->fn_00622(sizeof(sendPacket), &sendPacket);
}

// OFFSET: 0x00411516
// FUNCTION: fn_00699
void CZPacketHandler::fn_00699(int length) {
  PACKET_ZS_00699 packet;
  m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
  g_partyMgr.fn_00494(packet.unknown_0002, packet.unknown_0006, packet.unknown_000A);
}

// OFFSET: 0x004119FC
// FUNCTION: fn_00705
void CZPacketHandler::fn_00705(int length) {
  PACKET_ZS_00705 packet;
  m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
  CIGuildMgr::GetObj()->fn_01068(m_client->m_zsid, packet.unknown_0006, packet.unknown_0002, packet.unknown_000A);
}

// OFFSET: 0x00411D32
// FUNCTION: fn_00709
void CZPacketHandler::fn_00709(int length) {
  PACKET_ZS_00709 packet;
  m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
  CIGuildMgr::GetObj()->fn_01072(m_client->m_zsid, packet.unknown_0002, packet.unknown_0006, packet.unknown_000A);
}

// OFFSET: 0x00411ED6
// FUNCTION: fn_00712
void CZPacketHandler::fn_00712(int length) {
  PACKET_ZS_00712 packet;
  m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
  CIGuildMgr::GetObj()->fn_01076(m_client->m_zsid, packet.unknown_0002, packet.unknown_000E, packet.unknown_0006, packet.unknown_000A);
}

// OFFSET: 0x00412078
// FUNCTION: fn_00716
void CZPacketHandler::fn_00716(int length) {
  struct Packet {
    int unknown_0000;
    int unknown_0004;
  } packet;
  m_recvQueue->GetData(length, reinterpret_cast<char*>(&packet));
}

// OFFSET: 0x00412769
// FUNCTION: fn_00725
void CZPacketHandler::fn_00725(int length) {
  struct Packet {
    int unknown_0000;
    int unknown_0004;
  } packet;
  m_recvQueue->GetData(6, reinterpret_cast<char*>(&packet));
  NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\zspackethandler.cpp", 1673,
                                        "ZoneProcess Connected:%d", m_client->m_zsid);
}

// OFFSET: 0x004127A7
// FUNCTION: fn_00726
void CZPacketHandler::fn_00726(char* packet) {
  *reinterpret_cast<short*>(packet) = 0x2F0A;
  CZsvrMgr::GetObj()->fn_00622(0x20, packet);
}



// OFFSET: 0x00412C8B
// FUNCTION: fn_00734
void CZPacketHandler::fn_00734(const PACKET_ZS_00734* packet) {
  const short textLength = packet->length - offsetof(PACKET_ZS_00734, text);
  CParty* party = g_partyMgr.SearchParty(packet->partyID);
  if (party != NULL) {
    party->SendChat(packet->AID, textLength, packet->text);
  }
}

// OFFSET: 0x00412CC0
// FUNCTION: fn_00735
void CZPacketHandler::fn_00735(const PACKET_ZS_00735* packet) {
  PACKET_ZS_00735 sendPacket;
  sendPacket.header = 0x2F18;
  sendPacket.unknown_0002 = packet->unknown_0002;
  sendPacket.unknown_0006 = packet->unknown_0006;
  CZsvrMgr::GetObj()->fn_00622(sizeof(sendPacket), &sendPacket);
}

// OFFSET: 0x00412D07
// FUNCTION: fn_00736
void CZPacketHandler::fn_00736(const PACKET_ZS_00736* packet) {
  PACKET_ZS_00736 sendPacket;
  sendPacket.header = 0x2AE7;
  sendPacket.unknown_0002 = packet->unknown_0002;
  sendPacket.unknown_0006 = packet->unknown_0006;
  CZsvrMgr::GetObj()->fn_00622(sizeof(sendPacket), &sendPacket);
}

// OFFSET: 0x00412D39
// FUNCTION: fn_00737
void CZPacketHandler::fn_00737(const PACKET_ZS_00737* packet) {
  PACKET_ZS_00737 sendPacket;
  sendPacket.header = 0x2F1A;
  sendPacket.unknown_0002 = packet->unknown_0002;
  CZsvrMgr::GetObj()->fn_00622(sizeof(sendPacket), &sendPacket);
}


// OFFSET: 0x00410DFA
// FUNCTION: fn_00681
int CZSUnknown681::fn_00681(__int64 unknown1) {
  __int64 unknown2 = m_unknown0018 + unknown1;
  if (unknown2 > m_unknown0010) {
    return 0;
  }
  int result = m_unknown0008 + static_cast<int>(m_unknown0018);
  m_unknown0018 = unknown2;
  return result;
}

// OFFSET: 0x00410FD4
// FUNCTION: fn_00685
void CZPacketHandler::fn_00685(int length) {
  char packet[0xC00];
  m_recvQueue->GetData(length, packet);
  CIGuildMgr::GetObj()->fn_01050(m_client->m_zsid, *reinterpret_cast<int*>(packet + 2), packet);
}



// OFFSET: 0x00411029
// FUNCTION: fn_00686
void CZPacketHandler::fn_00686(short header, short length) {
  char packet[0x100];
  memset(packet, 0, sizeof(packet));
  m_recvQueue->GetData(length, packet);
  memcpy(packet, &header, sizeof(header));
  CZsvrMgr::GetObj()->fn_00622(length, packet);
}


// OFFSET: 0x004111A1
// FUNCTION: fn_00690
void CZPacketHandler::fn_00690(int length) {
  PACKET_ZS_00690 packet;
  m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
  CIGuildMgr::GetObj()->ChangeAgitGuild(packet.unknown_0002, packet.unknown_0006);
  PACKET_ZS_00690 sendPacket;
  sendPacket.header = 0x298D;
  sendPacket.unknown_0002 = packet.unknown_0002;
  sendPacket.unknown_0006 = packet.unknown_0006;
  memcpy(sendPacket.unknown_000A, packet.unknown_000A, 16);
  CZsvrMgr::GetObj()->fn_00622(sizeof(sendPacket), &sendPacket);
}

// OFFSET: 0x00411216
// FUNCTION: fn_00691
void CZPacketHandler::fn_00691(DWORD unknown1) {
  NCriticalErrorLog::GetObj()->WriteFmtAlways("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\zspackethandler.cpp", 129,
                                              "StreamObject Close : %d : %s", unknown1, fn_00800(unknown1).c_str());
  OnClose();
}

// OFFSET: 0x00411B5B
// FUNCTION: fn_00707
void CZPacketHandler::fn_00707(const PACKET_ZS_00707* packet) {
  if (packet->AID != 0) {
    int zsid = g_userMgr.SearchZoneServerID(packet->AID);
    if (zsid != 0) {
      PACKET_ZS_00707 sendPacket;
      sendPacket.header = 0x2A95;
      sendPacket.unknown_0002 = packet->unknown_0002;
      sendPacket.AID = packet->AID;
      CZsvrMgr::GetObj()->fn_00634(zsid, sizeof(sendPacket), reinterpret_cast<const char*>(&sendPacket));
    }
  }
}

// OFFSET: 0x00411D7C
// FUNCTION: fn_00710
void CZPacketHandler::fn_00710(int length) {
  char packet[0xD8];
  m_recvQueue->GetData(length, packet);
  CIGuildMgr::GetObj()->fn_01062(*reinterpret_cast<int*>(packet + 2), packet);
}

// OFFSET: 0x00411F23
// FUNCTION: fn_00713
void CZPacketHandler::fn_00713(int length) {
  PACKET_ZS_00713 packet;
  m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
  if (g_unknown4e2ef4 == 1) {
    PACKET_ZS_SEND_00713 sendPacket;
    sendPacket.header = 0x291D;
    sendPacket.unknown_0002 = packet.unknown_0002;
    sendPacket.unknown_0006 = g_userMgr.GetUserCount();
    m_client->fn_00585(sizeof(sendPacket), reinterpret_cast<char*>(&sendPacket));
  }
}

// OFFSET: 0x00411F86
// FUNCTION: fn_00714
void CZPacketHandler::fn_00714(int length) {
  PACKET_ZS_00714 packet;
  m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
  PACKET_ZS_00714 sendPacket;
  sendPacket.header = 0x29EF;
  memcpy(sendPacket.unknown_0002, packet.unknown_0002, 24);
  *reinterpret_cast<int*>(sendPacket.unknown_0002 + 24) = *reinterpret_cast<int*>(packet.unknown_0002 + 24);
  *reinterpret_cast<int*>(sendPacket.unknown_0002 + 28) = *reinterpret_cast<int*>(packet.unknown_0002 + 28);
  memcpy(sendPacket.unknown_0002 + 32, packet.unknown_0002 + 32, 16);
  *reinterpret_cast<int*>(sendPacket.unknown_0002 + 48) = *reinterpret_cast<int*>(packet.unknown_0002 + 48);
  CZsvrMgr::GetObj()->fn_00622(sizeof(sendPacket), &sendPacket);
}

// OFFSET: 0x00411FFF
// FUNCTION: fn_00715
void CZPacketHandler::fn_00715(int length) {
  PACKET_ZS_00714 packet;
  m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
  PACKET_ZS_00714 sendPacket;
  sendPacket.header = 0x29F1;
  memcpy(sendPacket.unknown_0002, packet.unknown_0002, 24);
  *reinterpret_cast<int*>(sendPacket.unknown_0002 + 24) = *reinterpret_cast<int*>(packet.unknown_0002 + 24);
  *reinterpret_cast<int*>(sendPacket.unknown_0002 + 28) = *reinterpret_cast<int*>(packet.unknown_0002 + 28);
  memcpy(sendPacket.unknown_0002 + 32, packet.unknown_0002 + 32, 16);
  *reinterpret_cast<int*>(sendPacket.unknown_0002 + 48) = *reinterpret_cast<int*>(packet.unknown_0002 + 48);
  CZsvrMgr::GetObj()->fn_00622(sizeof(sendPacket), &sendPacket);
}


// OFFSET: 0x0041212E
// FUNCTION: fn_00718
void CZPacketHandler::fn_00718(int length) {
  PACKET_ZS_00718 packet = {};
  m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
  PACKET_ZS_SEND_00718 sendPacket;
  SecureZeroMemory(&sendPacket, sizeof(sendPacket));
  memcpy(sendPacket.unknown_0002, packet.unknown_0006, 16);
  sendPacket.header = 0x2AFE;
  CMsvrMgr::GetObj()->fn_00872(packet.unknown_0002, sizeof(sendPacket), &sendPacket);
}

// OFFSET: 0x00412201
// FUNCTION: fn_00720
void CZPacketHandler::fn_00720(int length) {
  ZS_00720_BUFFER buffer;
  char* data = reinterpret_cast<char*>(&buffer);
  m_recvQueue->GetData(sizeof(PACKET_ZS_00720), data);
  memcpy(buffer.reply.unknown_0002, data + offsetof(PACKET_ZS_00720, unknown_0006), sizeof(buffer.reply.unknown_0002));
  buffer.reply.header = 0x2B07;
  CMsvrMgr::GetObj()->fn_00872(buffer.unknown_0002, sizeof(buffer.reply), &buffer.reply);
}

// OFFSET: 0x004126FC
// FUNCTION: fn_00724
void CZPacketHandler::fn_00724(int length) {
  PACKET_ZS_00724 packet;
  m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
  CRankingMgr::GetObj()->Update(packet.unknown_0002, MakerRankInfo(packet.unknown_0004, packet.unknown_000C, packet.unknown_0008));
}

// OFFSET: 0x004121A6
// FUNCTION: fn_00719
void CZPacketHandler::fn_00719(int length) {
  PACKET_ZS_00719 packet;
  m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
  PACKET_ZS_SEND_00719 sendPacket;
  sendPacket.header = 0x2B08;
  memcpy(sendPacket.unknown_0002, packet.unknown_0006, 36);
  CMsvrMgr::GetObj()->fn_00872(packet.unknown_0002, sizeof(sendPacket), &sendPacket);
}



// OFFSET: 0x00412912
// FUNCTION: fn_00728
void CZPacketHandler::fn_00728(int length) {
  CEntryQueueMgr::GetObj()->RemoveZoneServer(m_client->m_zsid);
  CMemorialDungeonMgr::GetObj()->fn_01601(m_client->m_zsid);
  m_client->fn_00584("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\zspackethandler.cpp", 3382, 4, timeGetTime());
  NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\zspackethandler.cpp", 3384,
                                        "\xc1\xa4\xbb\xf3\xc1\xbe\xb7\xe1 : %d", m_client->m_zsid);
}

// OFFSET: 0x00412E04
// FUNCTION: fn_00739
void CZPacketHandler::fn_00739(const PACKET_ZS_00739* packet) {
  CUserData* user = g_userMgr.SearchUserByName(packet->unknown_000A, packet->GID);
  if (user != NULL) {
    PACKET_ZS_SEND_00739 sendPacket;
    sendPacket.header = 0x2EFB;
    sendPacket.unknown_0002 = user->m_AID;
    sendPacket.unknown_0006 = user->m_GID;
    sendPacket.unknown_000A = packet->unknown_0006;
    CZsvrMgr::GetObj()->fn_00634(user->m_zoneServerID, sizeof(sendPacket), reinterpret_cast<const char*>(&sendPacket));
  }
}


// OFFSET: 0x00413149
// FUNCTION: fn_00744
void CZPacketHandler::fn_00744(const PACKET_ZS_00744* packet) {
  const int size = packet->length - static_cast<int>(sizeof(PACKET_ZS_00744));
  const int count = size / static_cast<int>(sizeof(ENTRY_QUEUE_NAME));
  if (size % static_cast<int>(sizeof(ENTRY_QUEUE_NAME)) != 0) {
    return;
  }

  const ENTRY_QUEUE_NAME* queues = reinterpret_cast<const ENTRY_QUEUE_NAME*>(packet + 1);
  for (int i = 0; i < count; ++i) {
    CEntryQueueMgr::GetObj()->InsertQueue(queues[i].name, m_client->fn_00583());
  }
}

// OFFSET: 0x0041334D
// FUNCTION: fn_00748
void CZPacketHandler::fn_00748(const PACKET_ZS_00748* packet) {
  CZSUnknown748* unknown = new (std::nothrow) CZSUnknown748(std::string(packet->unknown_0006), packet->unknown_0016, packet->unknown_001A);
  if (unknown != NULL) {
    N3MessageMgr::GetObj()->Post(packet->unknown_0002, 0x90004, reinterpret_cast<unsigned int>(unknown), 0);
  }
}

// OFFSET: 0x004133C9
// FUNCTION: fn_00749
void CZPacketHandler::fn_00749(const PACKET_ZS_00749* packet) {
  N3MessageMgr::GetObj()->Post(packet->unknown_0002, 0x90005, packet->unknown_0006, packet->unknown_000A);
  NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\zspackethandler.cpp", 3347,
                                        "\xc0\xce\xbd\xba\xc5\xcf\xc6\xae\xb8\xca: \xc1\xb8\xbc\xad\xb9\xf6(%d)\xbf\xa1\xbc\xad \xbf\xc0\xb7\xf9\xb8\xa6 \xb3\xd1\xb0\xdc\xc1\xd6\xbe\xfa\xb4\xd9.",
                                        m_client->fn_00583());
}


// OFFSET: 0x004113D4
// FUNCTION: fn_00697
void CZPacketHandler::fn_00697() {
  PACKET_ZS_00697 packet = {};
  m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
  CIGuildInfo* guild = CIGuildMgr::GetObj()->fn_00508(packet.unknown_0002);
  if (guild != NULL) {
    guild->m_unknown0178 = packet.unknown_0006;
    CIGuildMgr::GetObj()->fn_01061(packet.unknown_0002);
    PACKET_ZS_00697 sendPacket;
    sendPacket.header = 0x2F32;
    sendPacket.unknown_0002 = packet.unknown_0002;
    sendPacket.unknown_0006 = packet.unknown_0006;
    sendPacket.unknown_000A = packet.unknown_000A;
    CZsvrMgr::GetObj()->fn_00622(sizeof(sendPacket), &sendPacket);
  }
}

// OFFSET: 0x00412A0F
// FUNCTION: fn_00730
void CZPacketHandler::fn_00730(const PACKET_ZS_00730* packet) {
  int zsid = g_userMgr.SearchZoneServerID(packet->unknown_0002);
  if (zsid != 0) {
    PACKET_ZS_00730 sendPacket = {};
    sendPacket.header = 0x2EFD;
    sendPacket.unknown_0002 = packet->unknown_0002;
    memcpy_s(sendPacket.unknown_0006, 24, packet->unknown_0006, 24);
    CZsvrMgr::GetObj()->fn_00634(zsid, sizeof(sendPacket), reinterpret_cast<const char*>(&sendPacket));
  }
}

// OFFSET: 0x00413901
// FUNCTION: fn_00756
void CZPacketHandler::fn_00756(const PACKET_ZS_00756* packet) {
  if (packet->unknown_0022 == 2) {
    CParty* party = g_partyMgr.SearchPartyByName(packet->unknown_000A);
    if (party == NULL) {
      return;
    }
    CMemorialDungeonMgr::GetObj()->fn_01592(party->fn_00433(), packet->unknown_0022);
  } else {
    CUserData* user = g_userMgr.SearchUser(packet->unknown_0006, packet->unknown_0002);
    if (user == NULL) {
      return;
    }
    CParty* party = g_partyMgr.SearchParty(user->m_groupID);
    if (party == NULL) {
      return;
    }
    CMemorialDungeonMgr::GetObj()->fn_01592(user->m_groupID, packet->unknown_0022);
  }
}



// OFFSET: 0x004130BB
// FUNCTION: fn_00743
void CZPacketHandler::fn_00743(const PACKET_ZS_00743* packet) {
  int zsid = g_userMgr.SearchZoneServerID(packet->GID, packet->AID);
  if (zsid != 0) {
    PACKET_ZS_SEND_00743 sendPacket = {};
    sendPacket.header = 0x2A64;
    sendPacket.GID = packet->GID;
    strncpy_s(sendPacket.unknown_0006, sizeof(sendPacket.unknown_0006), packet->unknown_000A, _TRUNCATE);
    sendPacket.unknown_0016 = packet->unknown_001A;
    sendPacket.unknown_001A = packet->unknown_001E;
    CZsvrMgr::GetObj()->fn_00634(zsid, sizeof(sendPacket), reinterpret_cast<const char*>(&sendPacket));
  }
}

// OFFSET: 0x00413873
// FUNCTION: fn_00755
void CZPacketHandler::fn_00755(const PACKET_ZS_00755* packet) {
  int zsid = g_userMgr.SearchZoneServerID(packet->GID, packet->AID);
  if (zsid != 0) {
    PACKET_ZS_SEND_00743 sendPacket = {};
    sendPacket.header = 0x2A66;
    sendPacket.GID = packet->GID;
    strncpy_s(sendPacket.unknown_0006, sizeof(sendPacket.unknown_0006), packet->unknown_000A, _TRUNCATE);
    sendPacket.unknown_0016 = packet->unknown_001A;
    sendPacket.unknown_001A = packet->unknown_001E;
    CZsvrMgr::GetObj()->fn_00634(zsid, sizeof(sendPacket), reinterpret_cast<const char*>(&sendPacket));
  }
}

// OFFSET: 0x00412E6C
// FUNCTION: fn_00740
void CZPacketHandler::fn_00740(const PACKET_ZS_00740* packet) {
  int zsid = g_userMgr.SearchZoneServerID(packet->GID, packet->AID);
  if (zsid == 0) {
    CEntryQueueMgr::GetObj()->CancelUser(packet->GID);
  } else {
    PACKET_ZS_SEND_00740 sendPacket = {};
    sendPacket.header = 0x2A4F;
    sendPacket.GID = packet->GID;
    strncpy_s(sendPacket.unknown_0006, sizeof(sendPacket.unknown_0006), packet->unknown_000A, _TRUNCATE);
    CZsvrMgr::GetObj()->fn_00634(zsid, sizeof(sendPacket), reinterpret_cast<const char*>(&sendPacket));
  }
}

// OFFSET: 0x0041297D
// FUNCTION: fn_00729
void CZPacketHandler::fn_00729(const PACKET_ZS_00729* packet) {
  char characterName[24] = {};
  _snprintf_s(characterName, sizeof(characterName), _TRUNCATE, "%s", packet->unknown_0006);
  unsigned long AID = 0;
  int zsid = g_userMgr.SearchZoneServerID(characterName, &AID);
  if (zsid != -1) {
    PACKET_ZS_SEND_00729 sendPacket;
    sendPacket.header = 0x2EE8;
    sendPacket.unknown_0002 = packet->unknown_0002;
    sendPacket.unknown_0006 = packet->unknown_001E;
    sendPacket.unknown_000A = packet->unknown_0022;
    CZsvrMgr::GetObj()->fn_00634(zsid, sizeof(sendPacket), reinterpret_cast<const char*>(&sendPacket));
  }
}


// OFFSET: 0x00412090
// FUNCTION: fn_00717
void CZPacketHandler::fn_00717(int length) {
  PACKET_ZS_00717 packet;
  m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
  CUserData* user = g_userMgr.SearchUser(packet.unknown_0002, packet.unknown_0006);
  if (user != NULL) {
    m_client->fn_00592(std::string(user->m_mapName));
    CMemorialDungeonMgr::GetObj()->fn_01607(user->m_GID, user->m_AID, std::string(user->m_mapName));
  }
  g_userMgr.fn_01346(m_client->m_zsid, packet.unknown_0002, packet.unknown_0006, packet.unknown_000A);
}

// OFFSET: 0x004134EF
// FUNCTION: fn_00751
void CZPacketHandler::fn_00751(const PACKET_ZS_00751* packet) {
  int zsid = g_userMgr.SearchZoneServerID(packet->unknown_0006, packet->unknown_0002);
  if (zsid == 0) {
    CEntryQueueMgr::GetObj()->CancelUser(packet->unknown_0006);
  } else {
    PACKET_ZS_SEND_00751 sendPacket = {};
    sendPacket.header = 0x2A59;
    sendPacket.unknown_0002 = packet->unknown_0006;
    strncpy_s(sendPacket.unknown_0006, 24, packet->unknown_000A, _TRUNCATE);
    strncpy_s(sendPacket.unknown_001E, 24, packet->unknown_0022, _TRUNCATE);
    CZsvrMgr::GetObj()->fn_00634(zsid, sizeof(sendPacket), reinterpret_cast<const char*>(&sendPacket));
  }
}

// OFFSET: 0x00412D65
// FUNCTION: fn_00738
void CZPacketHandler::fn_00738(int length) {
  PACKET_ZS_00738* packet = static_cast<PACKET_ZS_00738*>(_malloca(length));
  if (packet != NULL) {
    m_recvQueue->GetData(length, reinterpret_cast<char*>(packet));
    if (packet->length == length) {
      CClanMgr::GetObj()->SendClanMessage(packet->unknown_0004, packet->unknown_0008, packet->unknown_000C, packet->length - 0xC);
    }
    _freea(packet);
  }
}



// OFFSET: 0x004137BF
// FUNCTION: fn_00754
void CZPacketHandler::fn_00754(const PACKET_ZS_00754* packet) {
  int zsid = g_userMgr.SearchZoneServerID(packet->unknown_0006, packet->unknown_0002);
  if (zsid == 0) {
    CEntryQueueMgr::GetObj()->CancelUser(packet->unknown_0006);
  } else {
    PACKET_ZS_SEND_00754 sendPacket = {};
    sendPacket.header = 0x2A89;
    sendPacket.unknown_0002 = packet->unknown_0006;
    strncpy_s(sendPacket.unknown_0006, sizeof(sendPacket.unknown_0006), packet->unknown_000A, _TRUNCATE);
    strncpy_s(sendPacket.unknown_001E, sizeof(sendPacket.unknown_001E), packet->unknown_0022, _TRUNCATE);
    sendPacket.unknown_0036 = packet->unknown_003A;
    sendPacket.unknown_0037 = packet->unknown_003B;
    sendPacket.unknown_0039 = packet->unknown_003D;
    CZsvrMgr::GetObj()->fn_00634(zsid, sizeof(sendPacket), reinterpret_cast<const char*>(&sendPacket));
  }
}

// OFFSET: 0x0041145F
// FUNCTION: fn_00698
void CZPacketHandler::fn_00698(int length) {
  PACKET_ZS_00698 packet;
  m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
  CUserData* user = g_userMgr.SearchUser(packet.unknown_0002, packet.unknown_0006);
  if (user != NULL) {
    m_client->fn_00592(std::string(user->m_mapName));
    CMemorialDungeonMgr::GetObj()->fn_01607(user->m_GID, user->m_AID, std::string(user->m_mapName));
  }
  g_userMgr.fn_01339(m_client->fn_00583(), packet.unknown_000A);
  CEntryQueueMgr::GetObj()->CancelUser(packet.unknown_0006);
  g_zsMgr2ecc->fn_01226(packet.unknown_0006);
}

// OFFSET: 0x00413C47
// FUNCTION: fn_00759
void CZPacketHandler::fn_00759(PACKET_ZS_00759* packet) {
  packet->unknown_0002[sizeof(packet->unknown_0002) - 1] = 0;
  packet->unknown_003F[sizeof(packet->unknown_003F) - 1] = 0;
  CParty* party = g_partyMgr.SearchParty(packet->partyID);
  if (party != NULL && packet->unknown_0080 == party->fn_00436()) {
    CMemorialDungeonMgr::GetObj()->fn_01612(m_client->GetHSID(), packet->unknown_0080, packet->unknown_0084, std::string(packet->unknown_0002),
                                            std::string(packet->unknown_003F), packet->partyID, std::string(party->fn_00435()));
  } else {
    PACKET_ZS_SEND_00759 sendPacket = {};
    sendPacket.header = 0x29CA;
    sendPacket.unknown_000A = 0;
    memcpy(sendPacket.unknown_000E, packet->unknown_0002, sizeof(sendPacket.unknown_000E));
    sendPacket.unknown_0006 = packet->unknown_0080;
    sendPacket.unknown_000E[sizeof(sendPacket.unknown_000E) - 1] = 0;
    sendPacket.unknown_0002 = packet->unknown_0084;
    m_client->fn_00585(sizeof(sendPacket), reinterpret_cast<char*>(&sendPacket));
  }
}

// OFFSET: 0x00413D4C
// FUNCTION: fn_00760
void CZPacketHandler::fn_00760(const PACKET_ZS_00760* packet) {
  CUserData* user = g_userMgr.SearchUser(packet->unknown_0006, packet->unknown_0002);
  if (user != NULL) {
    CMemorialDungeonMgr::GetObj()->fn_01613(packet->unknown_0002, packet->unknown_0006, user->m_groupID);
  }
}

// OFFSET: 0x00413D80
// FUNCTION: fn_00761
void CZPacketHandler::fn_00761(const PACKET_ZS_00761* packet) {
  int zsid = g_userMgr.SearchZoneServerID(packet->GID, packet->AID);
  if (zsid != 0) {
    PACKET_ZS_SEND_00761 sendPacket = {};
    sendPacket.header = 0x2A83;
    sendPacket.GID = packet->GID;
    strncpy_s(sendPacket.unknown_0006, sizeof(sendPacket.unknown_0006), packet->unknown_000A, _TRUNCATE);
    sendPacket.unknown_001E = packet->unknown_0022;
    CZsvrMgr::GetObj()->fn_00634(zsid, sizeof(sendPacket), reinterpret_cast<const char*>(&sendPacket));
  }
}

// OFFSET: 0x00413E0C
// FUNCTION: fn_00762
void CZPacketHandler::fn_00762(const PACKET_ZS_00762* packet) {
  std::vector<unsigned char> data;
  data.insert(data.end(), reinterpret_cast<const unsigned char*>(&packet->unknown_0002), reinterpret_cast<const unsigned char*>(&packet->unknown_0002 + 1));
  data.insert(data.end(), reinterpret_cast<const unsigned char*>(&packet->unknown_0006), reinterpret_cast<const unsigned char*>(&packet->unknown_0006 + 1));
  data.insert(data.end(), reinterpret_cast<const unsigned char*>(&packet->unknown_000A), reinterpret_cast<const unsigned char*>(&packet->unknown_000A + 1));
  N3MessageMgr::GetObj()->Post(CNpcProvideExpInfoMgr::GetObj()->GetMyID(), N3MSGID(N3Object::CNpcProvideExpInfoMgr, 0), packet->unknown_000E,
                               N3DataTransferMgr::GetObj()->Put(data));
}

// OFFSET: 0x00413EA6
// FUNCTION: fn_00763
void CZPacketHandler::fn_00763(const PACKET_ZS_00763* packet) {
  CUserData* user = g_userMgr.SearchUserByName(packet->characterName, 0);
  if (user == NULL) {
    fn_00786(m_client->fn_00583(), packet->characterName, packet->AID, 7);
    return;
  }
  if (user->m_groupID != 0) {
    return;
  }
  if (CMemorialDungeonMgr::GetObj()->fn_01602(packet->partyID)) {
    fn_00786(m_client->fn_00583(), packet->characterName, packet->AID, 10);
    return;
  }
  if (g_partyMgr.fn_00510(user->m_GID) != 0) {
    fn_00786(m_client->fn_00583(), packet->characterName, packet->AID, 0);
    return;
  }
  CParty* party = g_partyMgr.SearchParty(packet->partyID);
  if (party == NULL) {
    return;
  }
  int maxMemberCount = g_partyMgr.m_maxMemberCount;
  if (party->GetMemberCount() >= maxMemberCount) {
    fn_00786(m_client->fn_00583(), packet->characterName, packet->AID, 3);
    return;
  }
  PACKET_ZS_SEND_00763 sendPacket = {};
  sendPacket.header = 0x29CE;
  sendPacket.AID = user->m_AID;
  sendPacket.partyID = packet->partyID;
  g_partyMgr.fn_00496(packet->partyID, sendPacket.partyName);
  g_userMgr.SendToZoneServer(sendPacket.AID, sizeof(sendPacket), reinterpret_cast<const char*>(&sendPacket));
}

// OFFSET: 0x00413FB9
// FUNCTION: fn_00764
void CZPacketHandler::fn_00764(const PACKET_ZS_00764* packet) {
  CParty* party = g_partyMgr.SearchParty(packet->partyID);
  if (party == NULL) {
    return;
  }
  CUserData* user = g_userMgr.SearchUser(packet->AID, 0);
  if (user == NULL || user->m_groupID != 0) {
    return;
  }
  if (packet->answer != 2) {
    fn_00786(g_userMgr.SearchZoneServerID(party->fn_00436()), user->m_characterName, party->fn_00436(), packet->answer);
    return;
  }
  int result = 2;
  switch (g_partyMgr.fn_00501(party, user)) {
  case 1:
    result = 3;
    break;
  case 2:
    result = 4;
    break;
  case 4:
    party->fn_00433();
    party->SendExpOption(user->m_AID, party->GetExpOption());
    party->fn_00445(user->m_AID);
    CMemorialDungeonMgr::GetObj()->fn_01608(m_client->GetHSID(), user->m_GID, user->m_AID, party->fn_00433(), std::string(user->m_mapName));
    break;
  case 5:
    result = 10;
    break;
  default:
    result = 6;
    break;
  }
  fn_00786(g_userMgr.SearchZoneServerID(party->fn_00436()), user->m_characterName, party->fn_00436(), result);
}

// OFFSET: 0x004140E7
// FUNCTION: fn_00765
void CZPacketHandler::fn_00765(const PACKET_ZS_00765* packet) {
  *reinterpret_cast<int*>(reinterpret_cast<char*>(m_client) + 0x74) = packet->unknown_0002;
  *reinterpret_cast<int*>(reinterpret_cast<char*>(m_client) + 0x78) = packet->unknown_0006;
}

// OFFSET: 0x00414105
// FUNCTION: fn_00766
void CZPacketHandler::fn_00766(const PACKET_ZS_00766* packet) {
  unsigned long AID = packet->AID;
  unsigned long GID = packet->GID;
  std::string characterName(packet->characterName);
  CUserData* user = g_userMgr.SearchUser(AID, GID);
  if (user == NULL) {
    return;
  }
  CUserData* target = g_userMgr.SearchUserByName(characterName.c_str(), 0);
  if (target == NULL) {
    fn_00784(user->m_zoneServerID, 7, AID, 0, 0, user->m_characterName);
    return;
  }
  PACKET_ZS_SEND_00766 sendPacket = {};
  sendPacket.header = 0x2F10;
  sendPacket.unknown_0002 = target->m_GID;
  sendPacket.unknown_0006 = AID;
  sendPacket.unknown_000A = GID;
  memcpy_s(sendPacket.characterName, sizeof(sendPacket.characterName), user->m_characterName, sizeof(user->m_characterName));
  CZsvrMgr::GetObj()->fn_00634(target->m_zoneServerID, sizeof(sendPacket), reinterpret_cast<const char*>(&sendPacket));
}

// OFFSET: 0x004141DD
// FUNCTION: fn_00767
void CZPacketHandler::fn_00767(const PACKET_ZS_00767* packet) {
  if (packet->unknown_0002 != 0) {
    unsigned long unknown1 = packet->unknown_0002;
    std::vector<unsigned char> data;
    data.reserve(sizeof(unknown1));
    data.insert(data.end(), reinterpret_cast<unsigned char*>(&unknown1), reinterpret_cast<unsigned char*>(&unknown1 + 1));
    unsigned int dataKey = N3DataTransferMgr::GetObj()->Put(data);
    CCommandBroadcaster::GetObj()->Broadcast(1, dataKey);
  }
}

// OFFSET: 0x00414260
// FUNCTION: fn_00768
void CZPacketHandler::fn_00768(const PACKET_ZS_00768* packet) {
  if (packet->unknown_0007 != 0) {
    CGuildStorageMgr::GetObj()->fn_00389(0x730002, packet->unknown_0003, packet->unknown_0007, packet->unknown_000B, packet->unknown_0002);
  }
}

// OFFSET: 0x0041480B
// FUNCTION: fn_00770
void CZPacketHandler::fn_00770(const PACKET_ZS_00770* packet) {
  std::string queueName;
  if (CEntryQueueMgr::GetObj()->GetQueueName(packet->GID, queueName)) {
    int zsid = CEntryQueueMgr::GetObj()->SearchZoneServerID(queueName);
    if (queueName == packet->queueName && zsid != -1) {
      PACKET_ZS_00770 sendPacket = {};
      sendPacket.header = 0x2A4B;
      sendPacket.AID = packet->AID;
      sendPacket.GID = packet->GID;
      strncpy_s(sendPacket.queueName, sizeof(sendPacket.queueName), packet->queueName, _TRUNCATE);
      CZsvrMgr::GetObj()->fn_00634(zsid, sizeof(sendPacket), reinterpret_cast<const char*>(&sendPacket));
      return;
    }
    PACKET_ZS_SEND_00776 sendPacket = {};
    sendPacket.header = 0x2A4D;
    sendPacket.result = 3;
    sendPacket.GID = packet->GID;
    strncpy_s(sendPacket.unknown_0007, sizeof(sendPacket.unknown_0007), packet->queueName, _TRUNCATE);
    m_client->fn_00585(sizeof(sendPacket), reinterpret_cast<char*>(&sendPacket));
  }
}

// OFFSET: 0x00414936
// FUNCTION: fn_00771
void CZPacketHandler::fn_00771(const PACKET_ZS_00771* packet) {
  if (packet->unknown_0002 != 0) {
    CGuildStorageMgr::GetObj()->fn_00389(0x730004, packet->unknown_0002, packet->unknown_0006, packet->unknown_000A, 0);
  }
}

// OFFSET: 0x00414A56
// FUNCTION: fn_00774
void CZPacketHandler::fn_00774(const PACKET_ZS_00771* packet) {
  if (packet->unknown_0006 != 0) {
    CGuildStorageMgr::GetObj()->fn_00389(0x730000, packet->unknown_0002, packet->unknown_0006, packet->unknown_000A, 0);
  }
}

// OFFSET: 0x00414961
// FUNCTION: fn_00772
void CZPacketHandler::fn_00772(const PACKET_ZS_00772* packet) {
  CUserData* user = g_userMgr.SearchUserByName(packet->characterName, 0);
  if (user == NULL) {
    int zsid = g_userMgr.SearchZoneServerID(packet->GID, packet->AID);
    PACKET_ZS_SEND_00772 sendPacket;
    sendPacket.header = 0x2954;
    sendPacket.AID = packet->AID;
    sendPacket.unknown_000A = 0;
    sendPacket.unknown_0002 = 0;
    sendPacket.result = 4;
    CZsvrMgr::GetObj()->fn_00634(zsid, sizeof(sendPacket), reinterpret_cast<const char*>(&sendPacket));
  } else {
    int zsid = g_userMgr.SearchZoneServerID(user->m_AID);
    CIGuildMgr::GetObj()->fn_01076(zsid, user->m_AID, user->m_GID, packet->GID, packet->AID);
  }
}

// OFFSET: 0x004149F8
// FUNCTION: fn_00773
void CZPacketHandler::fn_00773(const PACKET_ZS_00773* packet) {
  if (g_partyMgr.fn_00502(packet->AID, packet->GID) == true) {
    PACKET_ZS_00773 sendPacket;
    sendPacket.header = 0x29DB;
    sendPacket.AID = packet->AID;
    sendPacket.GID = packet->GID;
    m_client->fn_00585(sizeof(sendPacket), reinterpret_cast<char*>(&sendPacket));
  }
}

// OFFSET: 0x00414A81
// FUNCTION: fn_00775
void CZPacketHandler::fn_00775(const PACKET_ZS_00767* packet) {
  if (packet->unknown_0002 != 0) {
    unsigned long unknown1 = packet->unknown_0002;
    std::vector<unsigned char> data;
    data.reserve(sizeof(unknown1));
    data.insert(data.end(), reinterpret_cast<unsigned char*>(&unknown1), reinterpret_cast<unsigned char*>(&unknown1 + 1));
    unsigned int dataKey = N3DataTransferMgr::GetObj()->Put(data);
    CCommandBroadcaster::GetObj()->Broadcast(2, dataKey);
  }
}

// OFFSET: 0x00414B04
// FUNCTION: fn_00776
void CZPacketHandler::fn_00776(const PACKET_ZS_00776* packet) {
  int zsid = g_userMgr.SearchZoneServerID(packet->GID, packet->AID);
  if (zsid != 0) {
    PACKET_ZS_SEND_00776 sendPacket = {};
    sendPacket.header = 0x2A53;
    sendPacket.GID = packet->GID;
    sendPacket.result = packet->result;
    strncpy_s(sendPacket.unknown_0007, sizeof(sendPacket.unknown_0007), packet->unknown_000B, _TRUNCATE);
    CZsvrMgr::GetObj()->fn_00634(zsid, sizeof(sendPacket), reinterpret_cast<const char*>(&sendPacket));
  }
}

// OFFSET: 0x00414B8C
// FUNCTION: fn_00777
void CZPacketHandler::fn_00777(const PACKET_ZS_00776* packet) {
  if (packet->result == 1) {
    CEntryQueueMgr::GetObj()->RemoveUser(packet->GID);
  }
  int zsid = g_userMgr.SearchZoneServerID(packet->GID, packet->AID);
  if (zsid != 0) {
    PACKET_ZS_SEND_00776 sendPacket = {};
    sendPacket.header = 0x2A57;
    sendPacket.GID = packet->GID;
    sendPacket.result = packet->result;
    strncpy_s(sendPacket.unknown_0007, sizeof(sendPacket.unknown_0007), packet->unknown_000B, _TRUNCATE);
    CZsvrMgr::GetObj()->fn_00634(zsid, sizeof(sendPacket), reinterpret_cast<const char*>(&sendPacket));
  }
}

// OFFSET: 0x00414C28
// FUNCTION: fn_00778
void CZPacketHandler::fn_00778(const PACKET_ZS_00776* packet) {
  int zsid = g_userMgr.SearchZoneServerID(packet->GID, packet->AID);
  if (zsid != 0) {
    if (packet->result != 1) {
      CEntryQueueMgr::GetObj()->RemoveUser(packet->GID);
    }
    PACKET_ZS_SEND_00776 sendPacket = {};
    sendPacket.header = 0x2A47;
    sendPacket.GID = packet->GID;
    sendPacket.result = packet->result;
    strncpy_s(sendPacket.unknown_0007, sizeof(sendPacket.unknown_0007), packet->unknown_000B, _TRUNCATE);
    CZsvrMgr::GetObj()->fn_00634(zsid, sizeof(sendPacket), reinterpret_cast<const char*>(&sendPacket));
  }
}

// OFFSET: 0x00414CC6
// FUNCTION: fn_00779
void CZPacketHandler::fn_00779(const PACKET_ZS_00776* packet) {
  if (packet->result == 1) {
    CEntryQueueMgr::GetObj()->RemoveUser(packet->GID);
  }
  int zsid = g_userMgr.SearchZoneServerID(packet->GID, packet->AID);
  if (zsid != 0) {
    PACKET_ZS_SEND_00776 sendPacket = {};
    sendPacket.header = 0x2A4D;
    sendPacket.GID = packet->GID;
    sendPacket.result = packet->result;
    strncpy_s(sendPacket.unknown_0007, sizeof(sendPacket.unknown_0007), packet->unknown_000B, _TRUNCATE);
    CZsvrMgr::GetObj()->fn_00634(zsid, sizeof(sendPacket), reinterpret_cast<const char*>(&sendPacket));
  }
}

// OFFSET: 0x00414D62
// FUNCTION: fn_00780
void CZPacketHandler::fn_00780(const PACKET_ZS_00780* packet) {
  int zsid = g_userMgr.SearchZoneServerID(packet->GID, packet->AID);
  if (zsid != 0) {
    PACKET_ZS_SEND_00780 sendPacket = {};
    sendPacket.header = 0x2A5D;
    sendPacket.GID = packet->GID;
    sendPacket.result = packet->result;
    strncpy_s(sendPacket.unknown_0007, sizeof(sendPacket.unknown_0007), packet->unknown_000B, _TRUNCATE);
    strncpy_s(sendPacket.unknown_001F, sizeof(sendPacket.unknown_001F), packet->unknown_0023, _TRUNCATE);
    CZsvrMgr::GetObj()->fn_00634(zsid, sizeof(sendPacket), reinterpret_cast<const char*>(&sendPacket));
  }
}

// OFFSET: 0x00414DF6
// FUNCTION: fn_00781
void CZPacketHandler::fn_00781(const PACKET_ZS_00780* packet) {
  if (packet->result == 1) {
    CEntryQueueMgr::GetObj()->RemoveUser(packet->GID);
  }
  int zsid = g_userMgr.SearchZoneServerID(packet->GID, packet->AID);
  if (zsid != 0) {
    PACKET_ZS_SEND_00780 sendPacket = {};
    sendPacket.header = 0x2A61;
    sendPacket.GID = packet->GID;
    sendPacket.result = packet->result;
    strncpy_s(sendPacket.unknown_0007, sizeof(sendPacket.unknown_0007), packet->unknown_000B, _TRUNCATE);
    strncpy_s(sendPacket.unknown_001F, sizeof(sendPacket.unknown_001F), packet->unknown_0023, _TRUNCATE);
    CZsvrMgr::GetObj()->fn_00634(zsid, sizeof(sendPacket), reinterpret_cast<const char*>(&sendPacket));
  }
}

// OFFSET: 0x00414E9E
// FUNCTION: fn_00782
void CZPacketHandler::fn_00782(const PACKET_ZS_00782* packet) {
  PACKET_ZS_00782 sendPacket;
  sendPacket.header = 0x2EF5;
  sendPacket.unknown_0002 = packet->unknown_0002;
  CZsvrMgr::GetObj()->fn_00622(sizeof(sendPacket), &sendPacket);
}

// OFFSET: 0x00414ECA
// FUNCTION: fn_00783
void CZPacketHandler::fn_00783(const PACKET_ZS_00783* packet) {
  char characterName[24] = {};
  _snprintf_s(characterName, sizeof(characterName), _TRUNCATE, "%s", packet->unknown_0024);
  unsigned long AID = 0;
  int zsid = g_userMgr.SearchZoneServerID(characterName, &AID);
  if (zsid != -1) {
    int textLength = packet->length - 0x54;
    int sendLength = textLength + 0x40;
    PACKET_ZS_SEND_00783* sendPacket = static_cast<PACKET_ZS_SEND_00783*>(_malloca(sendLength));
    if (sendPacket != NULL) {
      sendPacket->header = 0x2EE6;
      sendPacket->length = sendLength;
      sendPacket->AID = AID;
      sendPacket->unknown_0008 = packet->unknown_0004;
      sendPacket->unknown_000C = packet->unknown_0008;
      memcpy_s(sendPacket->unknown_0010, sizeof(sendPacket->unknown_0010), packet->unknown_000C, sizeof(packet->unknown_000C));
      memcpy_s(sendPacket->unknown_0028, sizeof(sendPacket->unknown_0028), packet->unknown_003C, sizeof(packet->unknown_003C));
      memcpy_s(sendPacket->unknown_0040, textLength, packet->unknown_0054, textLength);
      CZsvrMgr::GetObj()->fn_00634(zsid, sendPacket->length, reinterpret_cast<const char*>(sendPacket));
      _freea(sendPacket);
    }
  } else {
    PACKET_ZS_SEND_00729 sendPacket;
    sendPacket.header = 0x2EE8;
    sendPacket.unknown_0002 = packet->unknown_0004;
    sendPacket.unknown_0006 = 0;
    sendPacket.unknown_000A = 1;
    m_client->fn_00585(sizeof(sendPacket), reinterpret_cast<char*>(&sendPacket));
  }
}

// OFFSET: 0x0041573A
// FUNCTION: fn_00800
std::string fn_00800(DWORD unknown1) {
  if (unknown1 == 0) {
    return "CAsyncStream::NONE";
  }
  if (unknown1 == 1) {
    return "CAsyncStream::ERR_RECVQUEUEOVERFLOW";
  }
  if (unknown1 == 2) {
    return "CAsyncStream::ERR_SENDQUEUEOVERFLOW";
  }
  char message[256] = "unknown";
  FormatMessageA(FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS, NULL, unknown1, MAKELANGID(LANG_ENGLISH, SUBLANG_ENGLISH_US), message,
                 sizeof(message), NULL);
  return message;
}

// OFFSET: 0x0041428E
// FUNCTION: fn_00769
void CZPacketHandler::fn_00769(const PACKET_ZS_00769* packet) {
  CUserData* user = g_userMgr.SearchUser(packet->AID, packet->GID);
  if (user == NULL) {
    m_client->fn_00595(packet->GID, 8, std::string(packet->queueName));
    return;
  }
  std::string queueName;
  if (CEntryQueueMgr::GetObj()->GetQueueName(packet->GID, queueName) == true) {
    if (queueName != packet->queueName) {
      m_client->fn_00595(packet->GID, 3, std::string(packet->queueName));
    } else {
      m_client->fn_00595(packet->GID, 7, std::string(packet->queueName));
    }
    return;
  }
  int zsid = CEntryQueueMgr::GetObj()->SearchZoneServerID(std::string(packet->queueName));
  if (zsid == -1) {
    m_client->fn_00595(packet->GID, 3, std::string(packet->queueName));
    return;
  }
  switch (packet->type) {
  case 1: {
    CEntryQueueMgr::GetObj()->InsertUser(packet->GID, packet->AID, std::string(packet->queueName));
    CVariablePacket<PACKET_IZ_ENTRY_QUEUE_PARTY, ENTRY_QUEUE_MEMBER, 1> sendPacket;
    sendPacket.GetHeader()->header = 0x2A45;
    sendPacket.GetHeader()->AID = packet->AID;
    sendPacket.GetHeader()->GID = packet->GID;
    strncpy_s(sendPacket.GetHeader()->queueName, sizeof(sendPacket.GetHeader()->queueName), packet->queueName, _TRUNCATE);
    sendPacket.GetHeader()->entryType = packet->type;
    ENTRY_QUEUE_MEMBER entry(user->m_AID, user->m_GID, std::string(user->m_characterName), user->m_job, user->m_level);
    sendPacket.AddEntry(entry);
    sendPacket.GetHeader()->length = static_cast<unsigned short>(sendPacket.GetLength());
    CZsvrMgr::GetObj()->fn_00634(zsid, sendPacket.GetHeader()->length, reinterpret_cast<const char*>(sendPacket.GetHeader()));
  } break;
  case 2: {
    CParty* party = g_partyMgr.SearchParty(user->m_groupID);
    if (party == NULL) {
      return;
    }
    if (packet->AID != party->fn_00436()) {
      m_client->fn_00595(packet->GID, 9, std::string(packet->queueName));
      return;
    }
    std::list<unsigned long> GIDs;
    party->GetOnlineMembers(GIDs);
    if (GIDs.size() == 0) {
      return;
    }
    for (std::list<unsigned long>::iterator it = GIDs.begin(); it != GIDs.end(); ++it) {
      if (CEntryQueueMgr::GetObj()->GetQueueName(*it, queueName) == true) {
        m_client->fn_00595(packet->GID, 7, std::string(packet->queueName));
        return;
      }
    }
    if (party->IsAnyMemberInBattleField() == true) {
      m_client->fn_00595(packet->GID, 15, std::string(packet->queueName));
      return;
    }
    party->EnterQueue(zsid, packet->AID, packet->GID, std::string(packet->queueName), packet->type);
  } break;
  case 3:
    break;
  case 4: {
    CIGuildInfo* guild = CIGuildMgr::GetObj()->fn_00508(packet->GDID);
    if (guild == NULL) {
      return;
    }
    if (!guild->fn_02223(packet->GID)) {
      m_client->fn_00595(packet->GID, 9, std::string(packet->queueName));
      return;
    }
    std::list<std::pair<int, int>> members;
    guild->fn_02207(members);
    if (members.size() == 0) {
      return;
    }
    for (std::list<std::pair<int, int>>::iterator it = members.begin(); it != members.end(); ++it) {
      if (CEntryQueueMgr::GetObj()->GetQueueName(it->second, queueName) == true) {
        m_client->fn_00595(packet->GID, 7, std::string(packet->queueName));
        return;
      }
    }
    for (std::list<std::pair<int, int>>::iterator it = members.begin(); it != members.end(); ++it) {
      CUserData* member = g_userMgr.SearchUser(it->first, it->second);
      if (member != NULL) {
        if (CEntryQueueMgr::GetObj()->IsBattleFieldMap(std::string(member->m_mapName)) == true) {
          m_client->fn_00595(packet->GID, 15, std::string(packet->queueName));
          return;
        }
      }
    }
    CVariablePacket<PACKET_IZ_ENTRY_QUEUE_PARTY, ENTRY_QUEUE_MEMBER, 100> sendPacket;
    sendPacket.GetHeader()->header = 0x2A45;
    sendPacket.GetHeader()->AID = packet->AID;
    sendPacket.GetHeader()->GID = packet->GID;
    strncpy_s(sendPacket.GetHeader()->queueName, sizeof(sendPacket.GetHeader()->queueName), packet->queueName, _TRUNCATE);
    sendPacket.GetHeader()->entryType = packet->type;
    for (std::list<std::pair<int, int>>::iterator it = members.begin(); it != members.end(); ++it) {
      CUserData* member = g_userMgr.SearchUser(it->first, it->second);
      if (member != NULL) {
        ENTRY_QUEUE_MEMBER entry(member->m_AID, member->m_GID, std::string(member->m_characterName), member->m_job, member->m_level);
        sendPacket.AddEntry(entry);
        CEntryQueueMgr::GetObj()->InsertUser(member->m_GID, member->m_AID, std::string(packet->queueName));
      }
    }
    size_t length = sendPacket.GetLength();
    if (length > sizeof(PACKET_IZ_ENTRY_QUEUE_PARTY)) {
      sendPacket.GetHeader()->length = static_cast<unsigned short>(length);
      CZsvrMgr::GetObj()->fn_00634(zsid, sendPacket.GetHeader()->length, reinterpret_cast<const char*>(sendPacket.GetHeader()));
    }
  } break;
  }
}

// OFFSET: 0x0040F6F7
// FUNCTION: fn_00680
int CZPacketHandler::fn_00680(short header, int length) {
  switch (header) {
  case 0x2A16: {
    std::vector<char> packet(length, 0);
    m_recvQueue->GetData(length, packet.data());
    fn_00732(packet);
    break;
  }
  case 0x29DC: {
    PACKET_ZS_00757 packet = {};
    m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
    fn_00757(&packet);
    break;
  }
  case 0x29D7: {
    PACKET_ZS_00760 packet = {};
    m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
    fn_00760(&packet);
    break;
  }
  case 0x29D5: {
    PACKET_ZS_00756 packet = {};
    m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
    fn_00756(&packet);
    break;
  }
  case 0x29CF: {
    PACKET_ZS_00764 packet = {};
    m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
    fn_00764(&packet);
    break;
  }
  case 0x29CC: {
    PACKET_ZS_00763 packet = {};
    m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
    fn_00763(&packet);
    break;
  }
  case 0x29C8: {
    PACKET_ZS_HEADER packet = {};
    m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
    fn_00727(reinterpret_cast<int>(&packet));
    break;
  }
  case 0x29C9: {
    PACKET_ZS_HEADER packet = {};
    m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
    fn_00728(reinterpret_cast<int>(&packet));
    break;
  }
  case 0x29C7: {
    PACKET_ZS_00747 packet = {};
    m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
    fn_00747(&packet);
    break;
  }
  case 0x29C6: {
    PACKET_ZS_00765 packet;
    m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
    fn_00765(&packet);
    break;
  }
  case 0x29C4: {
    PACKET_ZS_00749 packet;
    m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
    fn_00749(&packet);
    break;
  }
  case 0x29BF: {
    PACKET_ZS_00748 packet;
    m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
    fn_00748(&packet);
    break;
  }
  case 0x29BC: {
    PACKET_ZS_00759 packet = {};
    m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
    fn_00759(&packet);
    break;
  }
  case 0x2992:
    fn_00725(length);
    break;
  case 0x2975:
    fn_00702(length);
    break;
  case 0x2904:
    fn_00716(length);
    break;
  case 0x291C:
    fn_00713(length);
    break;
  case 0x291E: {
    PACKET_ZS_00731* packet = static_cast<PACKET_ZS_00731*>(_malloca(length));
    if (packet != NULL) {
      m_recvQueue->GetData(length, reinterpret_cast<char*>(packet));
      fn_00731(packet);
      _freea(packet);
    }
    break;
  }
  case 0x2916:
    fn_00703(length);
    break;
  case 0x2917:
    fn_00698(length);
    break;
  case 0x298E:
    fn_00704(length);
    break;
  case 0x2923:
    fn_00711(length);
    break;
  case 0x2931:
    fn_00688(length);
    break;
  case 0x2993:
    fn_00687(length);
    break;
  case 0x2926:
    fn_00701(length);
    break;
  case 0x2927: {
    PACKET_ZS_00773 packet = {};
    m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
    fn_00773(&packet);
    break;
  }
  case 0x2928:
    fn_00699(length);
    break;
  case 0x292B:
    fn_00706(length);
    break;
  case 0x292D: {
    PACKET_ZS_00734* packet = static_cast<PACKET_ZS_00734*>(_malloca(length));
    if (packet != NULL) {
      m_recvQueue->GetData(length, reinterpret_cast<char*>(packet));
      fn_00734(packet);
      _freea(packet);
    }
    break;
  }
  case 0x2930:
    fn_00695(length);
    break;
  case 0x2935:
    fn_00718(length);
    break;
  case 0x29C1:
    fn_00720(length);
    break;
  case 0x2A19:
    fn_00719(length);
    break;
  case 0x2988:
    fn_00722(length);
    break;
  case 0x2990:
    fn_00721(length);
    break;
  case 0x2997:
    fn_00696(length);
    break;
  case 0x2951:
    fn_00712(length);
    break;
  case 0x2961:
    fn_00685(length);
    break;
  case 0x2964:
    fn_00710(length);
    break;
  case 0x296A:
    fn_00684(length);
    break;
  case 0x297B:
    fn_00690(length);
    break;
  case 0x2968:
    fn_00694(length);
    break;
  case 0x294A:
    fn_00709(length);
    break;
  case 0x297A: {
    char buffer[0x2800] = {};
    PACKET_ZS_GUILD2 guildPacket;
    m_recvQueue->PeekData(sizeof(guildPacket), reinterpret_cast<char*>(&guildPacket));
    m_recvQueue->GetData(length, buffer);
    break;
  }
  case 0x293E:
  case 0x2942:
  case 0x294C:
  case 0x296B:
  case 0x2985: {
    char buffer[0x2800] = {};
    PACKET_ZS_GUILD2 guildPacket;
    m_recvQueue->PeekData(sizeof(guildPacket), reinterpret_cast<char*>(&guildPacket));
    m_recvQueue->GetData(length, buffer);
    CIGuildMgr::GetObj()->DispatchPacket(m_client->m_zsid, guildPacket.header, guildPacket.GDID, length, buffer);
    break;
  }
  case 0x299D:
    fn_00693(length);
    break;
  case 0x299B:
    fn_00683(length);
    break;
  case 0x299F:
    fn_00717(length);
    break;
  case 0x29A2:
    fn_00724(length);
    break;
  case 0x29B0:
    fn_00682(length);
    break;
  case 0x29E8:
    fn_00700(length);
    break;
  case 0x29EA:
    fn_00689(length);
    break;
  case 0x29EE:
    fn_00714(length);
    break;
  case 0x29F0:
    fn_00715(length);
    break;
  case 0x2A1A:
    fn_00686(0x2A1B, 0x36);
    break;
  case 0x2A1C:
    fn_00686(0x2A1D, 6);
    break;
  case 0x2A1E:
    fn_00686(0x2A1F, 0x12);
    break;
  case 0x2A42: {
    PACKET_ZS_00746* packet = static_cast<PACKET_ZS_00746*>(_malloca(length));
    m_recvQueue->GetData(length, reinterpret_cast<char*>(packet));
    fn_00746(packet);
    _freea(packet);
    break;
  }
  case 0x2A44: {
    PACKET_ZS_00769 packet = {};
    m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
    fn_00769(&packet);
    break;
  }
  case 0x2A46: {
    PACKET_ZS_00776 packet = {};
    m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
    fn_00778(&packet);
    break;
  }
  case 0x2A4A: {
    PACKET_ZS_00770 packet = {};
    m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
    fn_00770(&packet);
    break;
  }
  case 0x2A4C: {
    PACKET_ZS_00776 packet = {};
    m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
    fn_00779(&packet);
    break;
  }
  case 0x2A4E: {
    PACKET_ZS_00740 packet = {};
    m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
    fn_00740(&packet);
    break;
  }
  case 0x2A50: {
    PACKET_ZS_00741 packet = {};
    m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
    fn_00741(&packet);
    break;
  }
  case 0x2A52: {
    PACKET_ZS_00776 packet = {};
    m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
    fn_00776(&packet);
    break;
  }
  case 0x2A54: {
    PACKET_ZS_00742 packet = {};
    m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
    fn_00742(&packet);
    break;
  }
  case 0x2A56: {
    PACKET_ZS_00776 packet = {};
    m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
    fn_00777(&packet);
    break;
  }
  case 0x2A58: {
    PACKET_ZS_00751 packet = {};
    m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
    fn_00751(&packet);
    break;
  }
  case 0x2A88: {
    PACKET_ZS_00754 packet = {};
    m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
    fn_00754(&packet);
    break;
  }
  case 0x2A5A: {
    PACKET_ZS_00752 packet = {};
    m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
    fn_00752(&packet);
    break;
  }
  case 0x2A5C: {
    PACKET_ZS_00780 packet = {};
    m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
    fn_00780(&packet);
    break;
  }
  case 0x2A5E: {
    PACKET_ZS_00753 packet = {};
    m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
    fn_00753(&packet);
    break;
  }
  case 0x2A60: {
    PACKET_ZS_00780 packet = {};
    m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
    fn_00781(&packet);
    break;
  }
  case 0x2A63: {
    PACKET_ZS_00743 packet = {};
    m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
    fn_00743(&packet);
    break;
  }
  case 0x2A65: {
    PACKET_ZS_00755 packet = {};
    m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
    fn_00755(&packet);
    break;
  }
  case 0x2A67: {
    PACKET_ZS_00744* packet = static_cast<PACKET_ZS_00744*>(_malloca(length));
    m_recvQueue->GetData(length, reinterpret_cast<char*>(packet));
    fn_00744(packet);
    _freea(packet);
    break;
  }
  case 0x2A78: {
    PACKET_ZS_00767 packet = {};
    m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
    CEntryQueueMgr::GetObj()->RemoveUser(packet.unknown_0002);
    break;
  }
  case 0x2A80: {
    PACKET_ZS_00745 packet = {};
    m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
    fn_00745(&packet);
    break;
  }
  case 0x2A86: {
    PACKET_ZS_00750 packet = {};
    m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
    fn_00750(&packet);
    break;
  }
  case 0x2A82: {
    PACKET_ZS_00761 packet = {};
    m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
    fn_00761(&packet);
    break;
  }
  case 0x2A30:
  case 0x2A8E: {
    short packet;
    m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
    break;
  }
  case 0x2A90: {
    PACKET_ZS_00765 packet;
    m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
    fn_00765(&packet);
    break;
  }
  case 0x2A79:
    fn_00758(length);
    break;
  case 0x2A8A: {
    PACKET_ZS_00772 packet = {};
    m_recvQueue->GetData(length, reinterpret_cast<char*>(&packet));
    fn_00772(&packet);
    break;
  }
  case 0x2A2A:
    fn_00723(length);
    break;
  case 0x2A94: {
    PACKET_ZS_00707 packet = {};
    m_recvQueue->GetData(length, reinterpret_cast<char*>(&packet));
    fn_00707(&packet);
    break;
  }
  case 0x2AA2: {
    PACKET_ZS_01227 packet = {};
    m_recvQueue->GetData(length, reinterpret_cast<char*>(&packet));
    g_zsMgr2ecc->fn_01227(packet.unknown_0002, packet.unknown_0006, packet.unknown_000A);
    break;
  }
  case 0x2AA3: {
    PACKET_ZS_01227 packet = {};
    m_recvQueue->GetData(length, reinterpret_cast<char*>(&packet));
    g_zsMgr2ecc->fn_01228(packet.unknown_0002, packet.unknown_0006, packet.unknown_000A);
    break;
  }
  case 0x2AA6:
    fn_00738(length);
    break;
  case 0x2AAA: {
    PACKET_ZS_00767 packet = {};
    m_recvQueue->GetData(length, reinterpret_cast<char*>(&packet));
    g_zsMgr2ecc->fn_01229(m_client->fn_00583(), packet.unknown_0002);
    break;
  }
  case 0x2AAC: {
    PACKET_ZS_00762 packet = {};
    m_recvQueue->GetData(length, reinterpret_cast<char*>(&packet));
    fn_00762(&packet);
    break;
  }
  case 0x2AAD: {
    char packet[6] = {};
    m_recvQueue->GetData(sizeof(packet), packet);
    break;
  }
  case 0x2ABD: {
    PACKET_ZS_00767 packet = {};
    m_recvQueue->GetData(length, reinterpret_cast<char*>(&packet));
    fn_00767(&packet);
    break;
  }
  case 0x2ABE: {
    PACKET_ZS_00767 packet = {};
    m_recvQueue->GetData(length, reinterpret_cast<char*>(&packet));
    fn_00775(&packet);
    break;
  }
  case 0x2AC0: {
    PACKET_ZS_00733 packet = {};
    m_recvQueue->GetData(length, reinterpret_cast<char*>(&packet));
    fn_00733(packet);
    break;
  }
  case 0x2AC6: {
    PACKET_ZS_00771 packet = {};
    m_recvQueue->GetData(length, reinterpret_cast<char*>(&packet));
    fn_00774(&packet);
    break;
  }
  case 0x2AC8: {
    PACKET_ZS_00768 packet = {};
    m_recvQueue->GetData(length, reinterpret_cast<char*>(&packet));
    fn_00768(&packet);
    break;
  }
  case 0x2AE6: {
    PACKET_ZS_00736 packet = {};
    m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
    fn_00736(&packet);
    break;
  }
  case 0x2EE5: {
    PACKET_ZS_00783* packet = static_cast<PACKET_ZS_00783*>(_malloca(length));
    if (packet != NULL) {
      m_recvQueue->GetData(length, reinterpret_cast<char*>(packet));
      fn_00783(packet);
      _freea(packet);
    }
    break;
  }
  case 0x2EE7: {
    PACKET_ZS_00729 packet;
    m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
    fn_00729(&packet);
    break;
  }
  case 0x2EEB: {
    PACKET_ZS_00771 packet = {};
    m_recvQueue->GetData(length, reinterpret_cast<char*>(&packet));
    fn_00771(&packet);
    break;
  }
  case 0x2EEF: {
    char packet[7] = {};
    m_recvQueue->GetData(sizeof(packet), packet);
    break;
  }
  case 0x2F3B: {
    char packet[7] = {};
    m_recvQueue->GetData(sizeof(packet), packet);
    break;
  }
  case 0x2EF4: {
    PACKET_ZS_00782 packet = {};
    m_recvQueue->GetData(length, reinterpret_cast<char*>(&packet));
    fn_00782(&packet);
    break;
  }
  case 0x2937:
  case 0x2A20:
  case 0x2EF6:
    fn_00705(length);
    break;
  case 0x2EFC: {
    PACKET_ZS_00730 packet = {};
    m_recvQueue->GetData(length, reinterpret_cast<char*>(&packet));
    fn_00730(&packet);
    break;
  }
  case 0x2EFA: {
    PACKET_ZS_00739 packet = {};
    m_recvQueue->GetData(length, reinterpret_cast<char*>(&packet));
    fn_00739(&packet);
    break;
  }
  case 0x2946:
  case 0x2948:
  case 0x2953:
  case 0x295F:
  case 0x296D:
  case 0x2976:
  case 0x298A:
  case 0x2A21:
  case 0x2A23:
  case 0x2A8C:
  case 0x2EF9: {
    char buffer[0x2800] = {};
    PACKET_ZS_GUILD guildPacket;
    m_recvQueue->PeekData(sizeof(guildPacket), reinterpret_cast<char*>(&guildPacket));
    m_recvQueue->GetData(length, buffer);
    CIGuildMgr::GetObj()->DispatchPacket(m_client->m_zsid, guildPacket.header, guildPacket.GDID, length, buffer);
    break;
  }
  case 0x2F01: {
    char packet[7] = {};
    m_recvQueue->GetData(length, packet);
    break;
  }
  case 0x2F2B: {
    char packet[11] = {};
    m_recvQueue->GetData(sizeof(packet), packet);
    break;
  }
  case 0x2F17: {
    PACKET_ZS_00735 packet = {};
    m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
    fn_00735(&packet);
    break;
  }
  case 0x2F19: {
    PACKET_ZS_00737 packet = {};
    m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
    fn_00737(&packet);
    break;
  }
  case 0x2F31:
    fn_00697();
    break;
  case 0x2F09: {
    char packet[32] = {};
    m_recvQueue->GetData(length, packet);
    fn_00726(packet);
    break;
  }
  case 0x2F0D:
  case 0x2F1B: {
    char packet[14] = {};
    m_recvQueue->GetData(length, packet);
    break;
  }
  case 0x2F0F: {
    PACKET_ZS_00766 packet = {};
    m_recvQueue->GetData(length, reinterpret_cast<char*>(&packet));
    fn_00766(&packet);
    break;
  }
  case 0x2F1D: {
    char* packet = static_cast<char*>(_malloca(length));
    if (packet != NULL) {
      m_recvQueue->GetData(length, packet);
      _freea(packet);
    }
    break;
  }
  case 0x2F29: {
    char packet[18] = {};
    m_recvQueue->GetData(length, packet);
    break;
  }
  case 0x2F2D:
  case 0x2F2F: {
    char packet[26] = {};
    m_recvQueue->GetData(length, packet);
    break;
  }
  case 0x2F37: {
    char packet[33] = {};
    m_recvQueue->GetData(length, packet);
    break;
  }
  case 0x2F15:
  case 0x2F33:
    break;
  case 0x2911:
    return 0;
  default:
    m_client->fn_00584("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\zspackethandler.cpp", 0x659, 4, timeGetTime());
    m_recvQueue->Reset();
    NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\zspackethandler.cpp", 0x65D,
                                          "ZSPacketHandler not header:%d:%d, freesize:%d, recvQueuesize:%d", header, m_client->fn_00583(),
                                          m_recvQueue->GetFreeSize(), m_recvQueue->GetSize());
    return 0;
  }
  return -1;
}

// OFFSET: 0x00410E2B
// FUNCTION: fn_00682
void CZPacketHandler::fn_00682(int length) {
  __time32_t timer;
  __time32_t currentTime = _time32(&timer);
  PACKET_ZS_00682 packet;
  m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
  double unknown1 = _difftime32(packet.unknown_0006, packet.unknown_0002);
  double unknown2 = _difftime32(currentTime, packet.unknown_0006);
  if (unknown1 > g_unknown4e2f28) {
    g_unknown4e2f28 = unknown1;
    g_unknown4e2f24 = m_client->fn_00583();
  }
  if (unknown2 > g_unknown4e2f30) {
    g_unknown4e2f30 = unknown2;
    g_unknown4e2f24 = m_client->fn_00583();
  }
}

// OFFSET: 0x00411348
// FUNCTION: fn_00696
void CZPacketHandler::fn_00696(int length) {
  PACKET_ZS_00696 packet;
  m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
  CUserData* user = g_userMgr.SearchUserByName(packet.unknown_0006, packet.unknown_0002);
  if (user != NULL) {
    PACKET_ZS_00696 sendPacket = {};
    sendPacket.header = 0x2998;
    sendPacket.unknown_0002 = packet.unknown_0002;
    memcpy(sendPacket.unknown_0006, packet.unknown_0006, sizeof(sendPacket.unknown_0006));
    CZsvrMgr::GetObj()->fn_00634(user->m_zoneServerID, sizeof(sendPacket), reinterpret_cast<const char*>(&sendPacket));
  }
}

// OFFSET: 0x00411556
// FUNCTION: fn_00700
void CZPacketHandler::fn_00700(int length) {
  PACKET_ZS_00700 packet;
  m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
  CParty* party = g_partyMgr.SearchParty(packet.GDID);
  if (party != NULL && party->fn_00436() == packet.unknown_0006) {
    PARTY_OPTION option;
    option.expOption = 1;
    if (packet.unknown_000A == 1) {
      option.expOption = packet.unknown_000E;
    } else if (packet.unknown_000E == 1) {
      if (party->fn_00444() != 0) {
        party->fn_00456(1, 0);
      } else {
        option.expOption = 2;
      }
    } else {
      option.expOption = 0;
    }
    option.itemRule.divide = packet.itemDivisionRule;
    option.itemRule.pickup = packet.itemPickupRule;
    party->fn_00426(option);
  }
}

// OFFSET: 0x00411964
// FUNCTION: fn_00704
void CZPacketHandler::fn_00704(int length) {
  PACKET_ZS_00704 packet;
  m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
  if (g_partyMgr.fn_00510(packet.unknown_0006) == 0) {
    unsigned long unknown;
    int result = g_partyMgr.fn_00505(packet.unknown_0002, packet.unknown_0006, &unknown, packet.unknown_000A, packet.unknown_0022, packet.unknown_0023);
    PACKET_ZS_SEND_00704 sendPacket;
    sendPacket.header = 0x2921;
    sendPacket.unknown_0002 = packet.unknown_0002;
    sendPacket.unknown_0006 = unknown;
    sendPacket.unknown_0022 = result;
    memcpy(sendPacket.unknown_000A, packet.unknown_000A, sizeof(sendPacket.unknown_000A));
    m_client->fn_00585(sizeof(sendPacket), reinterpret_cast<char*>(&sendPacket));
  }
}

// OFFSET: 0x00412BD1
// FUNCTION: fn_00733
void CZPacketHandler::fn_00733(PACKET_ZS_00733 packet) {
  if (packet.unknown_0002 != 0) {
    PACKET_ZS_SEND_00733 sendPacket = {};
    sendPacket.unknown_0000 = packet.unknown_0002;
    sendPacket.unknown_0004 = packet.unknown_0006;
    std::string data;
    data.reserve(sizeof(sendPacket));
    data.insert(data.end(), reinterpret_cast<char*>(&sendPacket), reinterpret_cast<char*>(&sendPacket) + sizeof(sendPacket));
    CCommandBroadcaster::GetObj()->Broadcast(0, N3DataTransferMgr::GetObj()->Put(data));
  }
}

// OFFSET: 0x00412FEB
// FUNCTION: fn_00742
void CZPacketHandler::fn_00742(const PACKET_ZS_00742* packet) {
  int zsid = CEntryQueueMgr::GetObj()->SearchZoneServerID(std::string(packet->unknown_000A));
  if (zsid == -1) {
    PACKET_ZS_SEND2_00742 sendPacket = {};
    sendPacket.header = 0x2A57;
    sendPacket.unknown_0002 = packet->unknown_0006;
    sendPacket.unknown_0006 = 3;
    strncpy_s(sendPacket.unknown_0007, sizeof(sendPacket.unknown_0007), packet->unknown_000A, _TRUNCATE);
    m_client->fn_00585(sizeof(sendPacket), reinterpret_cast<char*>(&sendPacket));
    return;
  }

  PACKET_ZS_SEND_00742 sendPacket = {};
  sendPacket.header = 0x2A55;
  sendPacket.unknown_0002 = packet->unknown_0002;
  sendPacket.unknown_0006 = packet->unknown_0006;
  strncpy_s(sendPacket.unknown_000A, sizeof(sendPacket.unknown_000A), packet->unknown_000A, _TRUNCATE);
  CZsvrMgr::GetObj()->fn_00634(zsid, sizeof(sendPacket), reinterpret_cast<const char*>(&sendPacket));
}

// OFFSET: 0x004131AE
// FUNCTION: fn_00745
void CZPacketHandler::fn_00745(const PACKET_ZS_00745* packet) {
  int zsid = CEntryQueueMgr::GetObj()->SearchZoneServerID(std::string(packet->unknown_000A));
  if (zsid != -1) {
    PACKET_ZS_00745 sendPacket = {};
    sendPacket.header = 0x2A81;
    sendPacket.unknown_0002 = packet->unknown_0002;
    sendPacket.unknown_0006 = packet->unknown_0006;
    strncpy_s(sendPacket.unknown_000A, sizeof(sendPacket.unknown_000A), packet->unknown_000A, _TRUNCATE);
    CZsvrMgr::GetObj()->fn_00634(zsid, sizeof(sendPacket), reinterpret_cast<const char*>(&sendPacket));
  }
}

// OFFSET: 0x00413974
// FUNCTION: fn_00757
void CZPacketHandler::fn_00757(const PACKET_ZS_00757* packet) {
  switch (packet->unknown_0002) {
  case 0:
    CMemorialDungeonMgr::GetObj()->m_unknown0005 = 1;
    break;
  case 1:
    CMemorialDungeonMgr::GetObj()->m_unknown0005 = 0;
    break;
  }
  PACKET_ZS_SEND_00757 sendPacket = {};
  sendPacket.header = 0x29DD;
  sendPacket.unknown_0002 = CMemorialDungeonMgr::GetObj()->m_unknown0005;
  sendPacket.unknown_0007 = packet->unknown_000A;
  sendPacket.unknown_0003 = packet->unknown_0006;
  m_client->fn_00585(sizeof(sendPacket), reinterpret_cast<char*>(&sendPacket));
}

// OFFSET: 0x00412BAC
// FUNCTION: fn_00732
void CZPacketHandler::fn_00732(std::vector<char>& packet) {
  PACKET_ZS_SEND_00732* header = reinterpret_cast<PACKET_ZS_SEND_00732*>(&packet[0]);
  header->header = 0x2A17;
  CZsvrMgr::GetObj()->fn_00622(header->length, header);
}


// OFFSET: 0x00413322
// FUNCTION: fn_00747
void CZPacketHandler::fn_00747(const PACKET_ZS_00747* packet) {
  if (packet->unknown_0006 == 1) {
    if (m_client->m_unknown0080 > 0) {
      m_client->m_unknown0080--;
    }
  } else {
    m_client->m_unknown0080++;
  }
}

// OFFSET: 0x00410ECE
// FUNCTION: fn_00683
void CZPacketHandler::fn_00683(int length) {
  PACKET_ZS_00683 packet = {};
  m_recvQueue->GetData(sizeof(packet), (char*)&packet);
  switch (packet.result) {
  case 5:
    g_userMgr.fn_01333(packet.friendAID, packet.friendGID, packet.AID, packet.GID);
    break;
  case 1:
  case 6: {
    CUserData* user = g_userMgr.SearchUser(packet.AID, packet.GID);
    if (user != NULL) {
      CUserData* friendUser = g_userMgr.SearchUser(packet.friendAID, packet.friendGID);
      if (friendUser != NULL)
        fn_00784(user->m_zoneServerID, packet.result, packet.AID, packet.friendAID, packet.friendGID, friendUser->m_characterName);
    }
    break;
  }
  default: {
    CUserData* user = g_userMgr.SearchUser(packet.AID, packet.GID);
    if (user != NULL)
      fn_00784(user->m_zoneServerID, packet.result, packet.AID, packet.friendAID, packet.friendGID, user->m_characterName);
    break;
  }
  }
}



// OFFSET: 0x004115F6
// FUNCTION: fn_00701
void CZPacketHandler::fn_00701(int length) {
  PACKET_ZS_00701 packet;
  m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
  CUserData* user = g_userMgr.SearchUser(packet.AID, 0);
  if (user != NULL) {
    unsigned long masterAID = g_partyMgr.fn_00497(packet.partyID);
    if (masterAID != 0) {
      PACKET_ZS_SEND_00701 sendPacket;
      sendPacket.header = 0x2924;
      sendPacket.unknown_0002 = masterAID;
      memcpy(sendPacket.characterName, user->m_characterName, sizeof(sendPacket.characterName));
      if (packet.result == 1 && user->m_groupID == 0) {
        int result = g_partyMgr.fn_00500(packet.AID, packet.partyID);
        if (result != 0) {
          sendPacket.result = result;
          if (result == 1) {
            sendPacket.result = 2;
          }
        }
      } else {
        sendPacket.result = 1;
      }
      g_userMgr.SendToZoneServer(masterAID, sizeof(sendPacket), reinterpret_cast<const char*>(&sendPacket));
      if (sendPacket.result == 2) {
        CParty* party = g_partyMgr.SearchParty(packet.partyID);
        if (party != NULL) {
          party->SendExpOption(user->m_AID, party->GetExpOption());
        }
        g_partyMgr.fn_00507(packet.AID, packet.partyID);
      }
    }
  }
}

// OFFSET: 0x004116EC
// FUNCTION: fn_00702
void CZPacketHandler::fn_00702(int length) {
  char buffer[1024];
  m_recvQueue->GetData(length, buffer);
  PACKET_ZS_00702* packet = reinterpret_cast<PACKET_ZS_00702*>(buffer);
  CUserData* user = g_userMgr.SearchUser(packet->AID, packet->GID);
  if (user != NULL) {
    user->m_level++;
    CParty* party = g_partyMgr.SearchParty(user->m_groupID);
    if (party != NULL) {
      CHARINFO_IN_GROUP* member = party->SearchMember(user->m_AID);
      if (member != NULL) {
        member->m_level = user->m_level;
        NAsyncWorkPtr workPtr(CAsyncWorkMgr::GetObj()->GetRecycleObjectPoolMgr(), CAsyncWorkUpdatePartyMemberInfo::m_cpWorkName);
        CAsyncWorkUpdatePartyMemberInfo* work = static_cast<CAsyncWorkUpdatePartyMemberInfo*>(workPtr.Get());
        if (work != NULL) {
          work->Set(user->m_groupID, user->m_GID, user->m_level, user->m_job);
          CAsyncWorkMgr::GetObj()->Request(workPtr);
        }
      }
    }
  }
}

// OFFSET: 0x004117E0
// FUNCTION: fn_00703
void CZPacketHandler::fn_00703(int length) {
  PACKET_ZS_00703 packet;
  m_recvQueue->GetData(sizeof(packet), (char*)&packet);
  CUserData user;
  memset(&user, 0, sizeof(user));
  user.m_AID = packet.AID;
  user.m_GID = packet.GID;
  user.m_zoneServerID = m_client->m_zsid;
  user.m_groupID = 0;
  user.m_sex = packet.sex;
  user.m_job = packet.unknown_0014;
  user.m_level = packet.unknown_0012;
  user.m_head = packet.unknown_000E;
  user.m_headPalette = packet.unknown_0010;
  memcpy(user.m_mapName, packet.mapName, sizeof(user.m_mapName));
  memcpy(user.m_accountName, packet.accountName, sizeof(user.m_accountName));
  memcpy(user.m_characterName, packet.characterName, sizeof(user.m_characterName));
  user.m_friendCount = 0;
  if (g_userMgr.fn_01335(m_client->fn_00583(), &user) == 0)
    return;
  CUserData* foundUser = g_userMgr.SearchUser(packet.AID, packet.GID);
  if (foundUser != NULL) {
    m_client->fn_00579(std::string(foundUser->m_mapName));
    CMemorialDungeonMgr::GetObj()->fn_01608(m_client->GetHSID(), foundUser->m_GID, foundUser->m_AID, foundUser->m_groupID, std::string(foundUser->m_mapName));
  }
}

// OFFSET: 0x00411A47
// FUNCTION: fn_00706
void CZPacketHandler::fn_00706(int length) {
  PACKET_ZS_00706 packet;
  m_recvQueue->GetData(sizeof(packet), (char*)&packet);
  CUserData* user = g_userMgr.SearchUser(packet.AID, 0);
  if (user != NULL) {
    std::string oldMapName(user->m_mapName);
    memcpy(user->m_mapName, packet.mapName, 16);
    m_client->fn_00592(oldMapName);
    m_client->fn_00579(std::string(user->m_mapName));
    CMemorialDungeonMgr::GetObj()->fn_01607(user->m_GID, user->m_AID, oldMapName);
    CMemorialDungeonMgr::GetObj()->fn_01606(user->m_groupID, user->m_GID, user->m_AID, std::string(user->m_mapName));
    g_partyMgr.fn_00506(user->m_groupID, user->m_AID, user->m_mapName);
  }
}

// OFFSET: 0x00411BA9
// FUNCTION: fn_00708
int CZPacketHandler::fn_00708() {
  struct {
    /* 0000 */ short header;
    /* 0002 */ unsigned short length;
  } packet = {};
  int queueSize = m_recvQueue->GetSize();
  if (queueSize < 2)
    return -1;
  m_recvQueue->PeekData(queueSize >= (int)sizeof(packet) ? sizeof(packet) : sizeof(packet.header), (char*)&packet);
  CPacketSizeMgr::Info info = g_packetSizeMgr.fn_02605(packet.header);
  if (info.type == 1) {
    packet.length = (unsigned short)info.size;
  } else if (info.type == 0) {
    if (queueSize < (int)sizeof(packet))
      return -1;
    if (packet.length < info.size) {
      NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\zspackethandler.cpp", 0xB3,
                                           "variable packet size minimum guarantee. header(%d) packetSize(%d) min(%d)", packet.header, packet.length, info.size);
      return 0;
    }
  } else {
    NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\zspackethandler.cpp", 0xBA,
                                         "unknown packet receive header(%d)", packet.header);
    return 0;
  }
  if (packet.length == 0 || packet.length > 0xFFDC) {
    NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\zspackethandler.cpp", 0xC1,
                                         "packetsize:%d, Freesize:%d, Size:%d, header:%d", packet.length, m_recvQueue->GetFreeSize(), m_recvQueue->GetSize(), packet.header);
    return 0;
  }
  if (queueSize < packet.length)
    return -1;
  int result = fn_00680(packet.header, packet.length);
  if (result != -1) {
    NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\zspackethandler.cpp", 0xDD,
                                         "packetsize:%d, Freesize:%d, Size:%d, header:%d", packet.length, m_recvQueue->GetFreeSize(), m_recvQueue->GetSize(), packet.header);
    return result;
  }
  m_lastRecvTime = timeGetTime();
  return -1;
}

// OFFSET: 0x00411DC7
// FUNCTION: fn_00711
void CZPacketHandler::fn_00711(int length) {
#pragma pack(push, 1)
  struct PACKET_ZS_00711 {
    /* 0000 */ short header;
    /* 0002 */ int unknown_0002;
    /* 0006 */ unsigned long AID;
    /* 000A */ unsigned long partyID;
  } packet;
#pragma pack(pop)
  m_recvQueue->GetData(sizeof(packet), (char*)&packet);
  CUserData* user = g_userMgr.SearchUser(packet.AID, 0);
  if (user == NULL)
    return;

  PACKET_ZS_SEND_00701 sendPacket;
  if (g_partyMgr.fn_00510(user->m_GID) != 0) {
    sendPacket.header = 0x2924;
    sendPacket.unknown_0002 = packet.unknown_0002;
    memcpy(sendPacket.characterName, user->m_characterName, sizeof(sendPacket.characterName));
    sendPacket.result = 0;
    m_client->fn_00585(sizeof(sendPacket), (char*)&sendPacket);
    return;
  }

  CParty* party = g_partyMgr.SearchParty(packet.partyID);
  if (party == NULL)
    return;
  if (party->GetMemberCount() >= g_partyMgr.GetMaxMemberCount()) {
    sendPacket.header = 0x2924;
    sendPacket.unknown_0002 = packet.unknown_0002;
    memcpy(sendPacket.characterName, user->m_characterName, sizeof(sendPacket.characterName));
    sendPacket.result = 3;
    m_client->fn_00585(sizeof(sendPacket), (char*)&sendPacket);
    return;
  }

  PACKET_ZS_SEND_00711 invitePacket;
  invitePacket.header = 0x2925;
  invitePacket.AID = packet.AID;
  invitePacket.partyID = packet.partyID;
  g_partyMgr.fn_00496(packet.partyID, invitePacket.partyName);
  g_userMgr.SendToZoneServer(packet.AID, sizeof(invitePacket), (const char*)&invitePacket);
}



// OFFSET: 0x00412409
// FUNCTION: fn_00722
void CZPacketHandler::fn_00722(int length) {
  PACKET_ZS_00722 packet;
  m_recvQueue->GetData(sizeof(packet), (char*)&packet);
  int type = packet.type;
  unsigned long AID = packet.AID;
  int unknown1 = packet.unknown_000A;
  int unknown2 = packet.unknown_000E;

  PACKET_ZS_SEND_00721 sendPacket;
  sendPacket.type = type;
  sendPacket.header = 0x2989;
  CUserData* sender = g_userMgr.SearchUser(AID, 0);
  if (sender == NULL)
    return;

  int zsid;
  switch (type) {
  case 0: {
    CUserData* target = g_userMgr.SearchUserByAccountName(packet.name, 0);
    if (target == NULL)
      return;
    zsid = target->m_zoneServerID;
    sendPacket.targetAID = target->m_AID;
    sendPacket.AID = AID;
    memcpy(sendPacket.characterName, sender->m_characterName, sizeof(sendPacket.characterName));
    break;
  }
  case 1: {
    CUserData* target = g_userMgr.SearchUserByName(packet.name, 0);
    if (target == NULL)
      return;
    zsid = target->m_zoneServerID;
    sendPacket.targetAID = target->m_AID;
    sendPacket.AID = AID;
    memcpy(sendPacket.characterName, sender->m_characterName, sizeof(sendPacket.characterName));
    break;
  }
  case 2: {
    CUserData* target = g_userMgr.SearchUserByAccountName(packet.name, 0);
    if (target == NULL)
      return;
    zsid = target->m_zoneServerID;
    sendPacket.unknown_000E = unknown1;
    sendPacket.unknown_0012 = unknown2;
    memcpy(sendPacket.mapName, sender->m_mapName, sizeof(sendPacket.mapName));
    sendPacket.targetAID = target->m_AID;
    break;
  }
  case 3: {
    CUserData* target = g_userMgr.SearchUserByName(packet.name, 0);
    if (target == NULL)
      return;
    zsid = target->m_zoneServerID;
    sendPacket.unknown_000E = unknown1;
    sendPacket.unknown_0012 = unknown2;
    memcpy(sendPacket.mapName, sender->m_mapName, sizeof(sendPacket.mapName));
    sendPacket.targetAID = target->m_AID;
    break;
  }
  default:
    return;
  }

  if (CServerInfoMgr::GetObj()->IsSameDestinationOne(m_client->m_zsid, zsid))
    CZsvrMgr::GetObj()->fn_00634(zsid, sizeof(sendPacket), (char*)&sendPacket);
}

// OFFSET: 0x0041225C
// FUNCTION: fn_00721
void CZPacketHandler::fn_00721(int length) {
  PACKET_ZS_00721 packet;
  m_recvQueue->GetData(sizeof(packet), (char*)&packet);
  int type = packet.type;
  unsigned long AID = packet.AID;
  int unknown1 = packet.unknown_000A;
  int unknown2 = packet.unknown_000E;

  PACKET_ZS_SEND_00721 sendPacket;
  sendPacket.type = type;
  sendPacket.header = 0x2989;
  CUserData* sender = g_userMgr.SearchUser(AID, 0);
  if (sender == NULL)
    return;

  int zsid;
  switch (type) {
  case 0: {
    CUserData* target = g_userMgr.SearchUserByAccountName(packet.name, packet.unknown_002A);
    if (target == NULL)
      return;
    zsid = target->m_zoneServerID;
    sendPacket.targetAID = target->m_AID;
    sendPacket.AID = AID;
    memcpy(sendPacket.characterName, sender->m_characterName, sizeof(sendPacket.characterName));
    break;
  }
  case 1: {
    CUserData* target = g_userMgr.SearchUserByName(packet.name, packet.unknown_002A);
    if (target == NULL)
      return;
    zsid = target->m_zoneServerID;
    sendPacket.targetAID = target->m_AID;
    sendPacket.AID = AID;
    memcpy(sendPacket.characterName, sender->m_characterName, sizeof(sendPacket.characterName));
    break;
  }
  case 2: {
    CUserData* target = g_userMgr.SearchUserByAccountName(packet.name, packet.unknown_002A);
    if (target == NULL)
      return;
    zsid = target->m_zoneServerID;
    sendPacket.unknown_000E = unknown1;
    sendPacket.unknown_0012 = unknown2;
    memcpy(sendPacket.mapName, sender->m_mapName, sizeof(sendPacket.mapName));
    sendPacket.targetAID = target->m_AID;
    break;
  }
  case 3: {
    CUserData* target = g_userMgr.SearchUserByName(packet.name, packet.unknown_002A);
    if (target == NULL)
      return;
    zsid = target->m_zoneServerID;
    sendPacket.unknown_000E = unknown1;
    sendPacket.unknown_0012 = unknown2;
    memcpy(sendPacket.mapName, sender->m_mapName, sizeof(sendPacket.mapName));
    sendPacket.targetAID = target->m_AID;
    break;
  }
  case 4: {
    CUserData* target = g_userMgr.SearchUserByName(packet.name, packet.unknown_002A);
    if (target == NULL)
      return;
    zsid = target->m_zoneServerID;
    sendPacket.unknown_000E = unknown1;
    sendPacket.unknown_0012 = unknown2;
    memcpy(sendPacket.mapName, sender->m_mapName, sizeof(sendPacket.mapName));
    sendPacket.targetAID = target->m_AID;
    sendPacket.AID = AID;
    break;
  }
  default:
    return;
  }

  if (CServerInfoMgr::GetObj()->IsSameDestinationOne(m_client->m_zsid, zsid))
    CZsvrMgr::GetObj()->fn_00634(zsid, sizeof(sendPacket), (char*)&sendPacket);
}

// OFFSET: 0x00412549
// FUNCTION: fn_00723
void CZPacketHandler::fn_00723(int length) {
  PACKET_ZS_00723 packet;
  m_recvQueue->GetData(sizeof(packet), (char*)&packet);
  int type = packet.type;
  unsigned long AID = packet.AID;
  int unknown1 = packet.unknown_000A;
  int unknown2 = packet.unknown_000E;

  PACKET_ZS_SEND_00721 sendPacket;
  sendPacket.type = type;
  sendPacket.header = 0x2989;
  CUserData* sender = g_userMgr.SearchUser(AID, 0);
  if (sender == NULL)
    return;

  int zsid;
  switch (type) {
  case 0: {
    CUserData* target = g_userMgr.SearchUser(packet.targetAID, packet.targetGID);
    if (target == NULL)
      return;
    zsid = target->m_zoneServerID;
    sendPacket.targetAID = target->m_AID;
    sendPacket.AID = AID;
    memcpy(sendPacket.characterName, sender->m_characterName, sizeof(sendPacket.characterName));
    break;
  }
  case 1: {
    CUserData* target = g_userMgr.SearchUserByName(packet.name, 0);
    if (target == NULL)
      return;
    zsid = target->m_zoneServerID;
    sendPacket.targetAID = target->m_AID;
    sendPacket.AID = AID;
    memcpy(sendPacket.characterName, sender->m_characterName, sizeof(sendPacket.characterName));
    break;
  }
  case 2: {
    CUserData* target = g_userMgr.SearchUser(packet.targetAID, packet.targetGID);
    if (target == NULL)
      return;
    zsid = target->m_zoneServerID;
    sendPacket.unknown_000E = unknown1;
    sendPacket.unknown_0012 = unknown2;
    memcpy(sendPacket.mapName, sender->m_mapName, sizeof(sendPacket.mapName));
    sendPacket.targetAID = target->m_AID;
    break;
  }
  case 3: {
    CUserData* target = g_userMgr.SearchUserByName(packet.name, 0);
    if (target == NULL)
      return;
    zsid = target->m_zoneServerID;
    sendPacket.unknown_000E = unknown1;
    sendPacket.unknown_0012 = unknown2;
    memcpy(sendPacket.mapName, sender->m_mapName, sizeof(sendPacket.mapName));
    sendPacket.targetAID = target->m_AID;
    break;
  }
  case 5: {
    CUserData* target = g_userMgr.SearchUser(packet.targetAID, packet.targetGID);
    if (target == NULL)
      return;
    zsid = target->m_zoneServerID;
    sendPacket.unknown_000E = unknown1;
    sendPacket.unknown_0012 = unknown2;
    memcpy_s(sendPacket.mapName, sizeof(sendPacket.mapName), sender->m_mapName, sizeof(sender->m_mapName));
    sendPacket.targetAID = target->m_AID;
    sendPacket.AID = AID;
    break;
  }
  default:
    return;
  }

  if (CServerInfoMgr::GetObj()->IsSameDestinationOne(m_client->m_zsid, zsid))
    CZsvrMgr::GetObj()->fn_00634(zsid, sizeof(sendPacket), (char*)&sendPacket);
}

// OFFSET: 0x004127C7
// FUNCTION: fn_00727
void CZPacketHandler::fn_00727(int length) {
  struct PACKET_ZS_SEND_00727 {
    /* 0000 */ short header;
  } sendPacket;
  sendPacket.header = 0x2A3C;
  m_client->fn_00585(sizeof(sendPacket), (char*)&sendPacket);
  NOutputTextMgr::GetObj()->InsertFmt("ZSVR(%d) auth... complete", m_client->fn_00583());
  CInstantMapMgr::GetObj()->SendInstantMapList(m_client->fn_00583(), m_client->m_connectSeq);
  CMemorialDungeonMgr::GetObj()->fn_01604(m_client->fn_00583(), m_client->m_connectSeq);
  fn_00785(m_client);
  CClanMgr::GetObj()->fn_01230(m_client->fn_00583());
  lcConnectStep* step = new (std::nothrow) lcConnectStep;
  m_client->m_scheduler.fn_00094(CZSScheduler::TASK(step));
}

// OFFSET: 0x00412A8E
// FUNCTION: fn_00731
void CZPacketHandler::fn_00731(const PACKET_ZS_00731* packet) {
  int length = packet->length;
  int textLength = length - 4;
  const char* text = packet->text;
  PACKET_ZS_00731* sendPacket = static_cast<PACKET_ZS_00731*>(_malloca(length));
  if (sendPacket != NULL) {
    sendPacket->header = 0x291F;
    sendPacket->length = length;
    memcpy_s(sendPacket->text, length - 4, text, textLength);
    CZsvrMgr::GetObj()->fn_00622(sendPacket->length, sendPacket);
    _freea(sendPacket);
  }
  if (g_broadcastLog == 1) {
    FILE* file = fopen("BroadCastLog.log", "a");
    if (file != NULL) {
      std::string broadcastText(text, textLength);
      fprintf(file, " BroadCastLog = %s \n", broadcastText.c_str());
      fclose(file);
    }
  }
}

// OFFSET: 0x00412EFC
// FUNCTION: fn_00741
void CZPacketHandler::fn_00741(const PACKET_ZS_00741* packet) {
  int zsid = CEntryQueueMgr::GetObj()->SearchZoneServerID(std::string(packet->name));
  if (zsid == -1) {
    PACKET_ZS_SEND_00741_FAIL sendPacket = {};
    sendPacket.header = 0x2A53;
    sendPacket.unknown_0002 = packet->unknown_0006;
    sendPacket.result = 3;
    strncpy_s(sendPacket.name, sizeof(sendPacket.name), packet->name, _TRUNCATE);
    m_client->fn_00585(sizeof(sendPacket), reinterpret_cast<char*>(&sendPacket));
    return;
  }

  PACKET_ZS_SEND_00741 sendPacket = {};
  sendPacket.header = 0x2A51;
  sendPacket.unknown_0002 = packet->unknown_0002;
  sendPacket.unknown_0006 = packet->unknown_0006;
  strncpy_s(sendPacket.name, sizeof(sendPacket.name), packet->name, _TRUNCATE);
  strncpy_s(sendPacket.mapName, sizeof(sendPacket.mapName), packet->mapName, _TRUNCATE);
  sendPacket.unknown_0032 = packet->unknown_0032;
  sendPacket.unknown_0036 = packet->unknown_0036;
  CZsvrMgr::GetObj()->fn_00634(zsid, sizeof(sendPacket), reinterpret_cast<const char*>(&sendPacket));
}

// OFFSET: 0x0041323A
// FUNCTION: fn_00746
void CZPacketHandler::fn_00746(const PACKET_ZS_00746* packet) {
  if (packet->type == 1) {
    PACKET_ZS_SEND_00746 sendPacket = {};
    sendPacket.header = 0x2A43;
    sendPacket.GID = -1;
    strncpy_s(sendPacket.queueName, sizeof(sendPacket.queueName), packet->queueName, _TRUNCATE);
    sendPacket.unknown_001E = packet->unknown_001D;

    const size_t usersLength = packet->length - offsetof(PACKET_ZS_00746, users);
    if (usersLength % sizeof(ENTRY_QUEUE_USER) != 0) {
      return;
    }

    const size_t count = usersLength / sizeof(ENTRY_QUEUE_USER);
    const ENTRY_QUEUE_USER* user = packet->users;
    for (size_t i = 0; i < count; ++i, ++user) {
      int zsid = g_userMgr.SearchZoneServerID(user->GID, user->AID);
      if (zsid != 0) {
        sendPacket.GID = user->GID;
        CZsvrMgr::GetObj()->fn_00634(zsid, sizeof(sendPacket), reinterpret_cast<const char*>(&sendPacket));
      }
    }
  } else {
    const size_t usersLength = packet->length - offsetof(PACKET_ZS_00746, users);
    if (usersLength % sizeof(ENTRY_QUEUE_USER) != 0) {
      return;
    }

    const size_t count = usersLength / sizeof(ENTRY_QUEUE_USER);
    const ENTRY_QUEUE_USER* user = packet->users;
    for (size_t i = 0; i < count; ++i, ++user) {
      CEntryQueueMgr::GetObj()->RemoveUser(user->GID);
    }
  }
}

// OFFSET: 0x00413419
// FUNCTION: fn_00750
void CZPacketHandler::fn_00750(const PACKET_ZS_00750* packet) {
  CUserData* user = g_userMgr.SearchUser(packet->AID, packet->GID);
  if (user != NULL) {
    user->m_job = packet->job;
    if (4001 == user->m_job) {
      user->m_level = 1;
    }
    CParty* party = g_partyMgr.SearchParty(user->m_groupID);
    if (party != NULL) {
      CHARINFO_IN_GROUP* member = party->SearchMember(user->m_AID);
      if (member != NULL) {
        member->m_job = user->m_job;
        NAsyncWorkPtr workPtr(CAsyncWorkMgr::GetObj()->GetRecycleObjectPoolMgr(), CAsyncWorkUpdatePartyMemberInfo::m_cpWorkName);
        CAsyncWorkUpdatePartyMemberInfo* work = static_cast<CAsyncWorkUpdatePartyMemberInfo*>(workPtr.Get());
        if (work != NULL) {
          work->Set(user->m_groupID, user->m_GID, user->m_level, user->m_job);
          CAsyncWorkMgr::GetObj()->Request(workPtr);
        }
      }
    }
  }
}

// OFFSET: 0x0041358D
// FUNCTION: fn_00752
void CZPacketHandler::fn_00752(const PACKET_ZS_00752* packet) {
  int zsid = CEntryQueueMgr::GetObj()->SearchZoneServerID(std::string(packet->mapName));
  if (zsid == -1) {
    PACKET_ZS_SEND_00752_FAIL sendPacket = {};
    sendPacket.header = 0x2A5D;
    sendPacket.unknown_0002 = packet->unknown_0006;
    sendPacket.result = 3;
    strncpy_s(sendPacket.name, sizeof(sendPacket.name), packet->name, _TRUNCATE);
    strncpy_s(sendPacket.mapName, sizeof(sendPacket.mapName), packet->mapName, _TRUNCATE);
    m_client->fn_00585(sizeof(sendPacket), reinterpret_cast<char*>(&sendPacket));
    return;
  }

  PACKET_ZS_SEND_00752 sendPacket = {};
  sendPacket.header = 0x2A5B;
  sendPacket.unknown_0002 = packet->unknown_0002;
  sendPacket.unknown_0006 = packet->unknown_0006;
  strncpy_s(sendPacket.name, sizeof(sendPacket.name), packet->name, _TRUNCATE);
  strncpy_s(sendPacket.mapName, sizeof(sendPacket.mapName), packet->mapName, _TRUNCATE);
  strncpy_s(sendPacket.unknown_003A, sizeof(sendPacket.unknown_003A), packet->unknown_003A, _TRUNCATE);
  sendPacket.unknown_004A = packet->unknown_004A;
  sendPacket.unknown_004E = packet->unknown_004E;
  CZsvrMgr::GetObj()->fn_00634(zsid, sizeof(sendPacket), reinterpret_cast<const char*>(&sendPacket));
}

// OFFSET: 0x004136B9
// FUNCTION: fn_00753
void CZPacketHandler::fn_00753(const PACKET_ZS_00753* packet) {
  int zsid = CEntryQueueMgr::GetObj()->SearchZoneServerID(std::string(packet->mapName));
  if (zsid == -1) {
    PACKET_ZS_SEND_00752_FAIL sendPacket = {};
    sendPacket.header = 0x2A61;
    sendPacket.unknown_0002 = packet->unknown_0006;
    sendPacket.result = 3;
    strncpy_s(sendPacket.name, sizeof(sendPacket.name), packet->name, _TRUNCATE);
    strncpy_s(sendPacket.mapName, sizeof(sendPacket.mapName), packet->mapName, _TRUNCATE);
    m_client->fn_00585(sizeof(sendPacket), reinterpret_cast<char*>(&sendPacket));
    return;
  }

  PACKET_ZS_SEND_00753 sendPacket = {};
  sendPacket.header = 0x2A5F;
  sendPacket.unknown_0002 = packet->unknown_0002;
  sendPacket.unknown_0006 = packet->unknown_0006;
  strncpy_s(sendPacket.name, sizeof(sendPacket.name), packet->name, _TRUNCATE);
  strncpy_s(sendPacket.mapName, sizeof(sendPacket.mapName), packet->mapName, _TRUNCATE);
  CZsvrMgr::GetObj()->fn_00634(zsid, sizeof(sendPacket), reinterpret_cast<const char*>(&sendPacket));
}

// OFFSET: 0x004139F0
// FUNCTION: fn_00758
void CZPacketHandler::fn_00758(int length) {
  char buffer[0x400] = {};
  if (m_recvQueue->GetData(length, buffer) == -1) {
    return;
  }
  PACKET_ZS_00758* packet = reinterpret_cast<PACKET_ZS_00758*>(buffer);
  unsigned int dungeonNameLength = packet->length - offsetof(PACKET_ZS_00758, dungeonName);
  packet->partyName[sizeof(packet->partyName) - 1] = 0;
  packet->dungeonName[dungeonNameLength] = 0;
  CParty* party = g_partyMgr.SearchParty(packet->partyID);
  if (party == NULL || packet->masterGID != party->fn_00436()) {
    CMemorialDungeonFileLog::GetObj()->fn_02615("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\zspackethandler.cpp", 0x11C3, 0,
                                                packet->partyID, "fail Subscription Error PartyID(%d)", packet->partyID);
    int sendLength = dungeonNameLength + sizeof(PACKET_ZS_SEND_00758);
    char* sendBuffer = static_cast<char*>(_malloca(sendLength));
    if (sendBuffer == NULL) {
      NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\zspackethandler.cpp", 0x11C8,
                                            "Stack Memory Buffer is NULL.");
      return;
    }
    NMemoryHelper helper(sendBuffer, sendLength);
    PACKET_ZS_SEND_00758* sendPacket =
        reinterpret_cast<PACKET_ZS_SEND_00758*>(reinterpret_cast<CZSUnknown681*>(&helper)->fn_00681(sizeof(PACKET_ZS_SEND_00758)));
    sendPacket->header = 0x2A7B;
    sendPacket->result = 0;
    sendPacket->masterGID = packet->masterGID;
    sendPacket->unknown_0004 = packet->unknown_0049;
    if (dungeonNameLength > 0) {
      reinterpret_cast<CZSUnknown681*>(&helper)->fn_00681(dungeonNameLength);
    }
    short sendPacketLength = static_cast<short>(helper.m_AllocatedSize);
    sendPacket->length = sendPacketLength;
    m_client->fn_00585(sendPacketLength, reinterpret_cast<char*>(sendPacket));
    _freea(sendBuffer);
  } else {
    CMemorialDungeonMgr::GetObj()->fn_01612(m_client->GetHSID(), packet->masterGID, packet->unknown_0049, std::string(packet->dungeonName),
                                            std::string(packet->partyName), packet->partyID, std::string(party->fn_00435()));
  }
}
