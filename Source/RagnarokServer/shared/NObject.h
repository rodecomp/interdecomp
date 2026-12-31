#pragma once

class NObject {
private:
  static unsigned int m_LastID;

  /* 0004 */ unsigned int m_MyID;

public:
  NObject();
  virtual ~NObject();
};
