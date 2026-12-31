#pragma once

#include "RagnarokServer/InterServer/CRecycleDBMgr.h"

class N3ODBCCtrl;

class CAddClanMemberADBWork : public CCharacterDBWork {
public:
  /* 0020 */ int m_clanID;
  /* 0024 */ int m_AID;
  /* 0028 */ int m_GID;

  CAddClanMemberADBWork();
  virtual void Reset();
  // INLINED
  virtual ~CAddClanMemberADBWork() {
  }
  virtual int ExecQuery(N3ODBCCtrl& ctrl);
  virtual void OnComplete();

  void Set(int AID, int GID, int clanID);
};

static_assert(sizeof(CAddClanMemberADBWork) == 0x2C, "");
