#pragma once

#include "RagnarokServer/shared/NSF_nexus_server_framework/AsyncWork/NAsyncWork.h"

class CAsyncWorkUpdatePartyMemberInfo : public NAsyncWork {
public:
  static const char* m_cpWorkName;

  /* 0028 */ unsigned long m_characterId;
  /* 002C */ short unknown_002C;
  /* 002E */ short unknown_002E;

  CAsyncWorkUpdatePartyMemberInfo();
  virtual void Reset();
  virtual ~CAsyncWorkUpdatePartyMemberInfo();
  virtual bool Process();

  void Set(unsigned long groupId, unsigned long characterId, short value002C, short value002E);
};

static_assert(sizeof(CAsyncWorkUpdatePartyMemberInfo) == 0x30, "");
