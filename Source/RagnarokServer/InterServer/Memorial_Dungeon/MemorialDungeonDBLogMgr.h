#pragma once

#include <string>

#include "RagnarokServer/shared/N2System/DBLog/N2DBLogThread.h"

class CMemorialDungeonDBLogMgr {
private:
  static CMemorialDungeonDBLogMgr* m_cpSelf;
  /* 0004 */ bool m_bOK;
  /* 0008 */ N2ODBCCtrl m_ODBCCtrl;

public:
  static bool CreateInstance();
  static void DestroyInstance();
  // INLINED
  static CMemorialDungeonDBLogMgr* GetObj() {
    return m_cpSelf;
  }
  // INLINED
  bool isOK() const {
    return m_bOK;
  }
  void fn_01543(const int in_Type, const std::string in_MemorialDungeonName, const std::string in_Name, const unsigned long in_hPartyID,
                const int in_Value);

private:
  CMemorialDungeonDBLogMgr();
  virtual ~CMemorialDungeonDBLogMgr();

  bool fn_01052();
};

static_assert(sizeof(CMemorialDungeonDBLogMgr) == 0x1C, "");
