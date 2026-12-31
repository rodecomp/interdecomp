#pragma once

#include <windows.h>

class N3SyncObject {
public:
  /* 0004 */ CRITICAL_SECTION& m_CS;

  N3SyncObject(CRITICAL_SECTION& in_CS);
  virtual ~N3SyncObject();
};
