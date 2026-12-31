#pragma once

#include <map>
#include <string>

class CMAPStatisticLogMgr {
private:
  static CMAPStatisticLogMgr* m_cpSelf;
  /* 0004 */ bool m_bOK;
  /* 0005 */ bool m_bReport;

public:
  static bool CreateInstance();
  static void DestroyInstance();
  // INLINED
  static CMAPStatisticLogMgr* GetObj() {
    return m_cpSelf;
  }

  // INLINED
  bool isOK() const {
    return m_bOK;
  }
  void fn_01785(long time, int value000C, const std::map<std::string, int>& value0010);

private:
  CMAPStatisticLogMgr();
  virtual ~CMAPStatisticLogMgr();
};

static_assert(sizeof(CMAPStatisticLogMgr) == 0x8, "");
