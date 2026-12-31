#pragma once

class CInstantMapConfiguration {
private:
  static CInstantMapConfiguration* m_cpSelf;
  /* 0004 */ bool m_bOK;
  /* 0008 */ int m_DestroyWaitSecond;
  /* 000C */ int m_CreateWaitSecond;
  /* 0010 */ bool m_bOpen;

public:
  static bool CreateInstance();
  static void DestroyInstance();
  // INLINED
  static CInstantMapConfiguration* GetObj() {
    return m_cpSelf;
  }
  // INLINED
  bool isOK() const {
    return m_bOK;
  }
  // INLINED
  int GetDestroyWaitSecond() const {
    return m_DestroyWaitSecond;
  }
  // INLINED
  int GetCreateWaitSecond() const {
    return m_CreateWaitSecond;
  }

private:
  CInstantMapConfiguration();
  virtual ~CInstantMapConfiguration();

  bool Create();
};

static_assert(sizeof(CInstantMapConfiguration) == 0x14, "");
