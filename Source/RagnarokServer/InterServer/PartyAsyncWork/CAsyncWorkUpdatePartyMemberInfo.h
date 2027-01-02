#pragma once

#include "RagnarokServer/shared/NSF_nexus_server_framework/AsyncWork/NAsyncWork.h"

class CAsyncWorkUpdatePartyMemberInfo : public NAsyncWork {
public:
  static const char* m_cpWorkName;

  /* 0028 */ unsigned long m_characterId;
  /* 002C */ short m_level;
  /* 002E */ short m_job;

  CAsyncWorkUpdatePartyMemberInfo();
  virtual void Reset();
  virtual ~CAsyncWorkUpdatePartyMemberInfo();
  virtual bool Process();

  void Set(unsigned long groupId, unsigned long characterId, int level, int job);
};

static_assert(sizeof(CAsyncWorkUpdatePartyMemberInfo) == 0x30, "");
