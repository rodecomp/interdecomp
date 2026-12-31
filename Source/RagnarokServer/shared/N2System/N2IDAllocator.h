#pragma once

#include <windows.h>
#include <map>

class N2IDGenerator;

class N2IDAllocator {
private:
  static N2IDAllocator* m_cpSelf;
  /* 0004 */ CRITICAL_SECTION m_CS;
  /* 001C */ bool m_bOK;
  /* 0020 */ std::map<unsigned short, N2IDGenerator*> m_GeneratorContainer;

public:
  // INLINED
  static N2IDAllocator* GetObj() {
    return m_cpSelf;
  }
  // INLINED
  bool isOK() const {
    return m_bOK;
  }
  bool Insert(const unsigned short in_Type, const unsigned short in_MinID, const unsigned short in_MaxID);

public:
  static bool CreateInstance();
  static void DestroyInstance();

private:
  N2IDAllocator();
  virtual ~N2IDAllocator();

  bool fn_01052();
  void Destroy();
};

static_assert(sizeof(N2IDAllocator) == 0x28, "");
