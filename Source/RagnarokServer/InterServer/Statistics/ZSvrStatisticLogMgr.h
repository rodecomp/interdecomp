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
  void Add(long time, int zsid, int playerCount, int npcCount, int usedMemoryKBytes, int mapCount, int instantMapCount);

private:
  CZSVRStatisticLogMgr();
  virtual ~CZSVRStatisticLogMgr();
};

static_assert(sizeof(CZSVRStatisticLogMgr) == 0x8, "");
