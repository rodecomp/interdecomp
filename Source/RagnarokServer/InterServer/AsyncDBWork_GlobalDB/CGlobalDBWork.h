#pragma once

#include "RagnarokServer/InterServer/CRecycleDBMgr.h"

class N3ODBCCtrl;

class CGlobalDBWork : public CRecycleObject {
public:
  /* 001C */ int m_nUnknown001C;

  CGlobalDBWork();
  // INLINED
  virtual void Reset() {
  }
  virtual ~CGlobalDBWork();
  // FOLDED: fn_00042
  virtual int ExecQuery(N3ODBCCtrl& ctrl) {
    return 0;
  }
  // INLINED
  virtual void OnComplete() {
  }
};

static_assert(sizeof(CGlobalDBWork) == 0x20, "");

class CDeleteNpcProvideExpInfo : public CGlobalDBWork {
public:
  /* 0020 */ int m_index;

  CDeleteNpcProvideExpInfo();
  virtual void Reset();
  virtual ~CDeleteNpcProvideExpInfo();
  virtual int ExecQuery(N3ODBCCtrl& ctrl);

  void Set(int index);
};

static_assert(sizeof(CDeleteNpcProvideExpInfo) == 0x24, "");
