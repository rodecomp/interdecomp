#pragma once

#include "RagnarokServer/InterServer/AsyncDBWork_GlobalDB/CGlobalDBWork.h"

class CInsertNpcProvideExpInfo : public CGlobalDBWork {
public:
  /* 0020 */ int m_index;
  /* 0024 */ int m_exp;
  /* 0028 */ int m_death;
  /* 002C */ int m_drop;
  /* 0030 */ int m_expireTime;

  CInsertNpcProvideExpInfo();
  virtual void Reset();
  virtual ~CInsertNpcProvideExpInfo();
  virtual int ExecQuery(N3ODBCCtrl& ctrl);
  virtual void OnComplete();

  void Set(int index, int exp, int death, int drop, int expireTime);
};

static_assert(sizeof(CInsertNpcProvideExpInfo) == 0x34, "");
