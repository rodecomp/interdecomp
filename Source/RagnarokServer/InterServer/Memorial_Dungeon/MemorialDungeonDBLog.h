#pragma once

#include <string>

#include "RagnarokServer/shared/N2System/DBLog/N2DBLogThread.h"

class CMemorialDungeonDBLog : public N2DBLog {
private:
  /* 0008 */ bool m_bOK;
  /* 000C */ int m_Type;
  /* 0010 */ std::string m_MemorialDungeonName;
  /* 0028 */ std::string m_Name;
  /* 0040 */ unsigned long m_hPartyID;
  /* 0044 */ int m_Value;

public:
  CMemorialDungeonDBLog(const int in_Type, const std::string in_MemorialDungeonName, const std::string in_Name, const unsigned long in_hPartyID,
                        const int in_Value);
  virtual bool Process(N2ODBCCtrl& in_ODBCCtrl);
  virtual ~CMemorialDungeonDBLog();
};

static_assert(sizeof(CMemorialDungeonDBLog) == 0x48, "");
