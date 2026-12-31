#pragma once

class CZSVRStatisticLogMgr {
private:
  static CZSVRStatisticLogMgr* m_cpSelf;
  /* 0004 */ bool m_bOK;
  /* 0005 */ bool m_bReport;

public:
  static bool CreateInstance();
  static void DestroyInstance();
  // INLINED
  static CZSVRStatisticLogMgr* GetObj() {
    return m_cpSelf;
  }

  // INLINED
  bool isOK() const {
    return m_bOK;
  }
  void fn_01802(long time, int value000C, int value0010, int value0014, int value0018, int value001C, int value0020);

private:
  CZSVRStatisticLogMgr();
  virtual ~CZSVRStatisticLogMgr();
};

static_assert(sizeof(CZSVRStatisticLogMgr) == 0x8, "");
