#pragma once

#include "RagnarokServer/shared/TimeValue.h"

class CStatisticsMgr {
private:
  static CStatisticsMgr* m_cpSelf;
  /* 0004 */ bool m_bOK;
  /* 0008 */ TimeValue m_ReportTime;
  /* 000C */ int m_ReportMinute;

public:
  static bool CreateInstance();
  static void DestroyInstance();
  // INLINED
  static CStatisticsMgr* GetObj() {
    return m_cpSelf;
  }

  // INLINED
  bool isOK() const {
    return m_bOK;
  }
  void Process();

private:
  CStatisticsMgr();
  virtual ~CStatisticsMgr();

  bool Init();
  void Destroy();
};

static_assert(sizeof(CStatisticsMgr) == 0x10, "");
