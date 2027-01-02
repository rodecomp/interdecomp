#pragma once

#include "RagnarokServer/shared/NSF_nexus_server_framework/AsyncWork/NAsyncWork.h"

class CAsyncWorkInsertMember : public NAsyncWork {
public:
  static const char* m_cpWorkName;

  /* 0028 */ unsigned long m_characterId;
  /* 002C */ unsigned long m_accountId;
  /* 0030 */ unsigned long m_groupId;
  /* 0034 */ short m_job;
  /* 0036 */ short m_level;
  /* 0038 */ char m_characterName[24];
  /* 0050 */ int m_role;

  CAsyncWorkInsertMember();
  virtual void Reset();
  virtual ~CAsyncWorkInsertMember();
  virtual bool Process();

  void Set(unsigned long characterId, unsigned long accountId, unsigned long groupId, short job, short level,
           const char* characterName, int role);
};

static_assert(sizeof(CAsyncWorkInsertMember) == 0x58, "");
