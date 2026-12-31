#pragma once

#include <windows.h>
#include <sql.h>
#include <sqlext.h>
#include <string>

class N3ODBCCtrl {
private:
  /* 0004 */ bool m_bOK;
  /* 0008 */ SQLHENV m_hEnv;
  /* 000C */ SQLHDBC m_hDbc;
  /* 0010 */ bool m_bConnect;

public:
  N3ODBCCtrl();
  virtual ~N3ODBCCtrl();

  // INLINED
  bool isOK() const {
    return m_bOK;
  }
  // INLINED
  operator SQLHDBC() {
    return m_hDbc;
  }
  bool Connect(std::string in_ConnectStr);
  void Disconnect();
  void OutputErrorString(
    const SQLSMALLINT in_HandleType, const SQLHANDLE in_Handle, const char* in_pSourceFileName, const int in_SourceLineNum, const char* in_pMessage
  );

private:
  bool Init();
};

static_assert(sizeof(N3ODBCCtrl) == 0x14, "");
