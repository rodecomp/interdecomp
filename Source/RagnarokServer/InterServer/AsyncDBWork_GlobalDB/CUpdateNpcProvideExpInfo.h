#pragma once

#include "RagnarokServer/InterServer/AsyncDBWork_GlobalDB/CGlobalDBWork.h"

class CUpdateNpcProvideExpInfo : public CGlobalDBWork {
public:
  /* 0020 */ int m_index;
  /* 0024 */ int m_expireTime;

  CUpdateNpcProvideExpInfo();
  virtual void Reset();
  virtual ~CUpdateNpcProvideExpInfo();
  virtual int ExecQuery(N3ODBCCtrl& ctrl);

  void Set(int index, int expireTime);
};

static_assert(sizeof(CUpdateNpcProvideExpInfo) == 0x28, "");
