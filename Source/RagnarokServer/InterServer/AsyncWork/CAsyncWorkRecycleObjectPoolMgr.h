#pragma once

#include "RagnarokServer/shared/NRecycleObjectPoolMgr.h"

class CAsyncWorkRecycleObjectPoolMgr : public NRecycleObjectPoolMgr {
private:
  /* 002C */ bool m_bOK;

public:
  CAsyncWorkRecycleObjectPoolMgr();
  virtual ~CAsyncWorkRecycleObjectPoolMgr();

private:
  bool Create();
  void Destroy();
};

static_assert(sizeof(CAsyncWorkRecycleObjectPoolMgr) == 0x30, "");
