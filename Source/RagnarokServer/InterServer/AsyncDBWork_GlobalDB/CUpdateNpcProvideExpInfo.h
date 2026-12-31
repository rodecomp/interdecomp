#pragma once

class N3ODBCCtrl;

class CUpdateNpcProvideExpInfo {
public:
  virtual ~CUpdateNpcProvideExpInfo();

  int ExecQuery(N3ODBCCtrl& ctrl);

  /* 0004 */ char unknown_0004[28];
  /* 0020 */ int m_index;
  /* 0024 */ int m_expireTime;
};
