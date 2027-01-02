#pragma once

#include "RagnarokServer/shared/NSF_nexus_server_framework/AsyncWork/NAsyncWork.h"

class CAsyncWorkUpdateMemberRole : public NAsyncWork {
public:
  static const char* m_cpWorkName;

  /* 0028 */ unsigned long m_groupId;
  /* 002C */ unsigned long m_firstCharacterId;
  /* 0030 */ int m_secondCharacterId;
  /* 0034 */ unsigned long m_firstRole;
  /* 0038 */ int m_secondRole;

  CAsyncWorkUpdateMemberRole();
  virtual void Reset();
  virtual ~CAsyncWorkUpdateMemberRole();
  virtual bool Process();

  void Set(unsigned long groupId, unsigned long firstCharacterId, unsigned long firstRole, int secondCharacterId, int secondRole);
};

static_assert(sizeof(CAsyncWorkUpdateMemberRole) == 0x40, "");
