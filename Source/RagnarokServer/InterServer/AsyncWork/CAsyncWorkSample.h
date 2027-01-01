#pragma once

#include "RagnarokServer/shared/NSF_nexus_server_framework/AsyncWork/NAsyncWork.h"

class CAsyncWorkSample : public NAsyncWork {
public:
  static const char* m_cpWorkName;

  CAsyncWorkSample();
  virtual void Reset();
  virtual ~CAsyncWorkSample();
  virtual bool Process();
  virtual void OnComplete();

  void Set();
};

static_assert(sizeof(CAsyncWorkSample) == 0x28, "");
