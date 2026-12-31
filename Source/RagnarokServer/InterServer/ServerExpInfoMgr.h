#pragma once

#include <string>

struct ErrorLogger;

void fn_00856(ErrorLogger* logger, const char* format, ...);

extern ErrorLogger* g_errorLogger;

class CServerExpInfoMgr {
  static CServerExpInfoMgr* m_cpSelf;

public:
  // INLINED
  static CServerExpInfoMgr* GetObj() {
    return m_cpSelf;
  }

  virtual ~CServerExpInfoMgr();

  /* 0004 */ int m_maxExpRate;
  /* 0008 */ int m_minExpRate;
  /* 000C */ int m_expRate;
  /* 0010 */ int m_unknown0010;
  /* 0014 */ int m_maxDeathRate;
  /* 0018 */ int m_minDeathRate;
  /* 001C */ int m_deathRate;
  /* 0020 */ int m_unknown0020;
  /* 0024 */ int m_maxDropRate;
  /* 0028 */ int m_minDropRate;
  /* 002C */ int m_dropRate;

  bool SetExpInfo(int expRate, int deathRate, int dropRate);
  void fn_00897(int expRate, int deathRate, int dropRate);
  bool fn_00900(std::string id, std::string password);
};
