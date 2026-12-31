#pragma once

#include "RagnarokServer/shared/NSF_nexus_server_framework/AsyncWork/NAsyncWork.h"

class CAsyncWorkDeleteGroup : public NAsyncWork {
public:
  static const char* m_cpWorkName;

  /* 0028 */ unsigned long m_groupId;
  /* 002C */ char m_targetName[24];

  CAsyncWorkDeleteGroup();
  virtual void Reset();
  virtual ~CAsyncWorkDeleteGroup();
  virtual bool Process();

  void Set(unsigned long groupId, const char* targetName);
};

static_assert(sizeof(CAsyncWorkDeleteGroup) == 0x48, "");
