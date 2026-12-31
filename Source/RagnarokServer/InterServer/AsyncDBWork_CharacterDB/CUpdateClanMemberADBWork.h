#pragma once

class N3ODBCCtrl;

class CUpdateClanMemberADBWork {
public:
  virtual ~CUpdateClanMemberADBWork();

  int ExecQuery(N3ODBCCtrl& ctrl);

  /* 0004 */ char unknown_0004[32];
  /* 0024 */ int m_characterId;
};
