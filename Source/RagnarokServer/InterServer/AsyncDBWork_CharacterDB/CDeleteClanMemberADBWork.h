#pragma once

#include "RagnarokServer/shared/N3ODBCCtrl.h"

class CDeleteClanMemberADBWork {
public:
  /* 0004 */ char unknown_0004[0x20];
  /* 0024 */ long m_GID;

  // INLINED
  virtual ~CDeleteClanMemberADBWork() {
  }

  int Process(N3ODBCCtrl& in_ODBCCtrl);
};
