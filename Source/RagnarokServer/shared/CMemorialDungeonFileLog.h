#pragma once

#include "RagnarokServer/shared/NFileLog.h"

class CMemorialDungeonFileLog : public NFileLog {
private:
  static CMemorialDungeonFileLog* m_cpSelf;
  /* 0834 */ bool m_bOK;

public:
  static bool CreateInstance();
  static void DestroyInstance();
  // INLINED
  static CMemorialDungeonFileLog* GetObj() {
    return m_cpSelf;
  }
  // INLINED
  bool isOK() const {
    return m_bOK;
  }
  void WriteLog(const char* in_pSourceFileName, int in_SourceLineNum, int in_Type, unsigned long in_hPartyID, const char* in_pFmt, ...);

private:
  CMemorialDungeonFileLog();
  virtual ~CMemorialDungeonFileLog();
};

static_assert(sizeof(CMemorialDungeonFileLog) == 0x838, "");
