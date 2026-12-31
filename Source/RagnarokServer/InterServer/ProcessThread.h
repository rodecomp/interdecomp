#pragma once

extern const char* g_globalDSN;

class CProcessThread;

CProcessThread* fn_01308();

class CGlobalDBManager {
public:
  static CGlobalDBManager* m_cpSelf;
  void fn_01826();
};

extern int g_unknown4e2f20;
extern unsigned long g_sleepTime;

