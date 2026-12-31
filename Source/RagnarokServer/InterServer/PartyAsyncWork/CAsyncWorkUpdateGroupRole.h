#pragma once

#include "RagnarokServer/shared/NSF_nexus_server_framework/AsyncWork/NAsyncWork.h"

class CAsyncWorkUpdateGroupRole : public NAsyncWork {
public:
  static const char* m_cpWorkName;

  /* 0028 */ unsigned long m_groupId;
  /* 002C */ unsigned int m_expOption;
  /* 0030 */ unsigned char m_itemPickupRule;
  /* 0031 */ unsigned char m_itemDivideRule;

  CAsyncWorkUpdateGroupRole();
  virtual void Reset();
  virtual ~CAsyncWorkUpdateGroupRole();
  virtual bool Process();

  void Set(unsigned long groupId, unsigned char itemPickupRule, unsigned char itemDivideRule, unsigned int expOption);
};

static_assert(sizeof(CAsyncWorkUpdateGroupRole) == 0x38, "");
