#pragma once

#include "RagnarokServer/shared/NSF_nexus_server_framework/AsyncWork/NAsyncWork.h"

class CAsyncWorkInsertMember : public NAsyncWork {
public:
  static const char* m_cpWorkName;

  /* 0028 */ unsigned long m_characterId;
  /* 002C */ unsigned long m_accountId;
  /* 0030 */ unsigned long m_groupId;
  /* 0034 */ short unknown_0034;
  /* 0036 */ short unknown_0036;
  /* 0038 */ char m_characterName[24];
  /* 0050 */ int unknown_0050;

  CAsyncWorkInsertMember();
  virtual void Reset();
  virtual ~CAsyncWorkInsertMember();
  virtual bool Process();

  void Set(unsigned long characterId, unsigned long accountId, unsigned long groupId, short value0034, short value0036,
           const char* characterName, int value0050);
};

static_assert(sizeof(CAsyncWorkInsertMember) == 0x58, "");
