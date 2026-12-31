#pragma once

#include "RagnarokServer/InterServer/CRecycleDBMgr.h"

class N3ODBCCtrl;

class CDeleteClanMemberADBWork : public CCharacterDBWork {
public:
  /* 0020 */ int m_AID;
  /* 0024 */ int m_GID;
  /* 0028 */ int m_clanID;

  CDeleteClanMemberADBWork();
  virtual void Reset();
  // INLINED
  virtual ~CDeleteClanMemberADBWork() {
  }
  virtual int ExecQuery(N3ODBCCtrl& ctrl);
  virtual void OnComplete();

  void Set(int AID, int GID, int clanID);
};

static_assert(sizeof(CDeleteClanMemberADBWork) == 0x2C, "");
