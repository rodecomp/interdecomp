#pragma once

#include <string>

class CInstantMapCreateResult {
public:
  /* 0000 */ std::string m_MapName;
  /* 0018 */ int m_MapID;
  /* 001C */ unsigned char m_bSuccess;

  CInstantMapCreateResult(std::string in_MapName, int in_MapID, unsigned char in_bSuccess);
};
