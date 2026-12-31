#pragma once

#include "RagnarokServer/InterServer/AsyncDBWork_GlobalDB/CGlobalDBWork.h"
#include "RagnarokServer/InterServer/CRecycleDBMgr.h"

class CRecycleGlobalDBMgr : public CRecycleObjectMgr<CGlobalDBWork> {
public:
  CRecycleGlobalDBMgr();
  virtual ~CRecycleGlobalDBMgr();

private:
  void Init();
};

static_assert(sizeof(CRecycleGlobalDBMgr) == 0x40, "");
