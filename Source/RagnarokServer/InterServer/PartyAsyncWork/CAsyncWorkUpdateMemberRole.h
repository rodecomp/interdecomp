#pragma once

#include "RagnarokServer/shared/NSF_nexus_server_framework/AsyncWork/NAsyncWork.h"

class CAsyncWorkUpdateMemberRole : public NAsyncWork {
public:
  static const char* m_cpWorkName;

  /* 0028 */ unsigned long m_groupId;
  /* 002C */ unsigned long unknown_002C;
  /* 0030 */ int unknown_0030;
  /* 0034 */ unsigned long unknown_0034;
  /* 0038 */ int unknown_0038;

  CAsyncWorkUpdateMemberRole();
  virtual void Reset();
  virtual ~CAsyncWorkUpdateMemberRole();
  virtual bool Process();

  void Set(unsigned long groupId, unsigned long value002C, unsigned long value0034, int value0030, int value0038);
};

static_assert(sizeof(CAsyncWorkUpdateMemberRole) == 0x40, "");
