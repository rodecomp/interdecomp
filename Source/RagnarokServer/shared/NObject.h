#pragma once

class NObject {
private:
  static unsigned int m_LastID;

  /* 0004 */ unsigned int m_MyID;

public:
  // INLINED
  unsigned int GetMyID() const {
    return m_MyID;
  }

  NObject();
  virtual ~NObject();
};
