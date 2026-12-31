#pragma once

#include <windows.h>

class N2SyncObject {
public:
  /* 0004 */ CRITICAL_SECTION& m_CS;

  N2SyncObject(CRITICAL_SECTION& in_CS);
  virtual ~N2SyncObject();
};
