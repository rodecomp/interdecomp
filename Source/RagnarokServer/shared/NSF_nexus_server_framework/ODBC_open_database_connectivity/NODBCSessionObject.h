#pragma once

#include <windows.h>
#include <sql.h>
#include <sqlext.h>
#include <string>

class NODBCSessionObject {
private:
  /* 0004 */ std::string m_Name;
  /* 001C */ std::string m_ConnectStr;
  /* 0034 */ bool m_bOK;
  /* 0038 */ SQLHENV m_hEnv;
  /* 003C */ SQLHDBC m_hDbc;

public:
  NODBCSessionObject(std::string in_Name, std::string in_ConnectStr);
  virtual ~NODBCSessionObject();

  bool Connect();
  void Disconnect();
  bool isConnect() const;
  bool isOK() const;
  // FOLDED: fn_00205
  std::string GetName() const {
    return m_Name;
  }
  // INLINED
  SQLHDBC GetDBC() const {
    return m_hDbc;
  }

private:
  bool Init();
};

static_assert(sizeof(NODBCSessionObject) == 0x40, "");

std::string MaskODBCConnectionPassword(std::string in_ConnectStr);
