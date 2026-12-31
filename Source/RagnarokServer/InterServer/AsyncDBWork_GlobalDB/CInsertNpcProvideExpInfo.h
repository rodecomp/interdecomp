#pragma once

class N3ODBCCtrl;

class CInsertNpcProvideExpInfo {
public:
  virtual ~CInsertNpcProvideExpInfo();

  int ExecQuery(N3ODBCCtrl& ctrl);

  /* 0004 */ char unknown_0004[28];
  /* 0020 */ int m_index;
  /* 0024 */ int m_field0024;
  /* 0028 */ int m_field0028;
  /* 002C */ int m_field002C;
  /* 0030 */ int m_expireTime;
};
