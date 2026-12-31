#pragma once

class CServerExpInfoMgr {
public:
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
};
