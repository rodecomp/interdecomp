#pragma once

#include <windows.h>
#include <sqlext.h>

class N3ODBCCtrl {
public:
  /* 0004 */ bool m_bOK;
  /* 0008 */ SQLHENV m_hEnv;
  /* 000C */ SQLHDBC m_hDbc;

  virtual ~N3ODBCCtrl();

  // INLINED
  operator SQLHDBC() { return this->m_hDbc; }
};
