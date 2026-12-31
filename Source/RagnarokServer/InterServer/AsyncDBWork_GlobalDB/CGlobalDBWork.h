#pragma once

#include "RagnarokServer/InterServer/CRecycleDBMgr.h"

class CGlobalDBWork : public CRecycleObject {
public:
  /* 001C */ int m_nUnknown001C;

  CGlobalDBWork();
  virtual ~CGlobalDBWork();
};

class CDeleteNpcProvideExpInfo : public CGlobalDBWork {
public:
  /* 0020 */ int m_index;

  void Set(int index);
  virtual void Reset();
};
