#pragma once

class CIsvrSchedulerIdentity {
public:
  static CIsvrSchedulerIdentity* m_cpSelf;

  static bool CreateInstance();
  static void DestroyInstance();

  /* 0004 */ bool m_bOK;
  /* 0008 */ unsigned int m_IdentityCnt;

  CIsvrSchedulerIdentity();
  virtual ~CIsvrSchedulerIdentity();

  unsigned int Get();
};

static_assert(sizeof(CIsvrSchedulerIdentity) == 0x0C, "");
