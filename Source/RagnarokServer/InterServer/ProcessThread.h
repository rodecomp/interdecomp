#pragma once

#include <string>

extern const char* g_globalDSN;

class CProcessThread;

CProcessThread* InstanceCProcessThread();

class CGlobalDBManager {
public:
  static CGlobalDBManager* m_cpSelf;
  static bool CreateInstance(const std::string& in_ConnectStr);
  static void DestroyInstance();
  // INLINED
  static __forceinline CGlobalDBManager* GetObj() {
    return m_cpSelf;
  }
  bool Begin();
  void Connect();
  void End();
  void Process();
};

extern int g_unknown4e2f20;
extern unsigned long g_sleepTime;

