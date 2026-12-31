#pragma once

#include <windows.h>
#include <map>

class N2InterMessageSystem {
private:
  static N2InterMessageSystem* m_cpSelf;
  /* 0004 */ CRITICAL_SECTION m_CS;
  /* 001C */ bool m_bOK;
  /* 0020 */ std::map<unsigned int, void*> m_InterContainer;

public:
  bool isOK() const;

public:
  static bool CreateInstance();
  static void DestroyInstance();

private:
  N2InterMessageSystem();
  virtual ~N2InterMessageSystem();
};

static_assert(sizeof(N2InterMessageSystem) == 0x28, "");
