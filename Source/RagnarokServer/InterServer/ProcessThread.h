#pragma once

extern const char* g_globalDSN;

struct CThreadIDHolder {
  /* 0000 */ char m_Unknown0000[0x40];
  /* 0040 */ unsigned long m_ProcessThreadID;
};

extern CThreadIDHolder* g_threadIDHolder;

class CProcessThread;

CProcessThread* fn_01308();
