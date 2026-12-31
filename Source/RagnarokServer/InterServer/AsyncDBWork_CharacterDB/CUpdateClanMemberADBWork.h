#pragma once

#include "RagnarokServer/InterServer/CRecycleDBMgr.h"

class N3ODBCCtrl;

class CUpdateClanMemberADBWork : public CCharacterDBWork {
public:
  /* 0020 */ int m_AID;
  /* 0024 */ int m_GID;
  /* 0028 */ int m_clanID;
  /* 002C */ int m_type;

  CUpdateClanMemberADBWork();
  virtual void Reset();
  // INLINED
  virtual ~CUpdateClanMemberADBWork() {
  }
  virtual int ExecQuery(N3ODBCCtrl& ctrl);
  virtual void OnComplete();

  void Set(int AID, int GID, int clanID, int type);
};

static_assert(sizeof(CUpdateClanMemberADBWork) == 0x30, "");
