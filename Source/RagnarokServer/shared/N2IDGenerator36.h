#pragma once

#include <string>

class N2IDGenerator36 {
private:
  static N2IDGenerator36* m_cpSelf;
  static const char m_Table[36];
  /* 0000 */ bool m_bOK;

public:
  static bool CreateInstance();
  static void DestroyInstance();
  // INLINED
  static N2IDGenerator36* GetObj() {
    return m_cpSelf;
  }
  // INLINED
  bool isOK() const {
    return m_bOK;
  }
  std::string Encode(int in_Value);
  int Decode(const char* in_pText);

private:
  N2IDGenerator36();
};

static_assert(sizeof(N2IDGenerator36) == 0x1, "");
