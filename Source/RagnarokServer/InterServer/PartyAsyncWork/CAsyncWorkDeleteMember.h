#pragma once

#include "RagnarokServer/shared/NSF_nexus_server_framework/AsyncWork/NAsyncWork.h"

class CAsyncWorkDeleteMember : public NAsyncWork {
public:
  static const char* m_cpWorkName;

  /* 0028 */ unsigned long m_characterId;
  /* 002C */ char m_targetName[24];

  CAsyncWorkDeleteMember();
  virtual void Reset();
  virtual ~CAsyncWorkDeleteMember();
  virtual bool Process();

  void Set(unsigned long groupId, unsigned long characterId, const char* targetName);
};

static_assert(sizeof(CAsyncWorkDeleteMember) == 0x48, "");
