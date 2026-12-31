#pragma once

class N3ODBCCtrl;

class CAddClanMemberADBWork {
public:
  virtual ~CAddClanMemberADBWork();

  int ExecQuery(N3ODBCCtrl& ctrl);

  /* 0004 */ char unknown_0004[28];
  /* 0020 */ int m_clanId;
  /* 0024 */ int m_characterId;
  /* 0028 */ int m_clanType;
};
