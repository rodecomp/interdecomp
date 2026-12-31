#pragma once

class N2SystemMgr {
private:
  static N2SystemMgr* m_cpSelf;
  /* 0004 */ bool m_bOK;

public:
  bool isOK() const;

public:
  static bool CreateInstance();
  static void DestroyInstance();

private:
  N2SystemMgr();
  virtual ~N2SystemMgr();

  bool Init();
  void Destroy();
};

static_assert(sizeof(N2SystemMgr) == 0x8, "");
