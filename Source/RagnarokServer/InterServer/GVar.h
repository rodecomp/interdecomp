#pragma once

class CGVar {
public:
  static CGVar* m_cpSelf;

  static bool CreateInstance();
  static void DestroyInstance();

  /* 0000 */ bool m_bOK;
  /* 0004 */ int m_AsyncDBThreadNum;

  CGVar();

  bool Create();
};

static_assert(sizeof(CGVar) == 0x08, "");
