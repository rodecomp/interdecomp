#pragma once

#include <windows.h>

typedef void (*UNHANDLEDEXCEPTION_OUTPUTFUNC)();

class CMyMiniDumpUnhandledExceptionHandler {
private:
  static CMyMiniDumpUnhandledExceptionHandler* m_cpSelf;
  static UNHANDLEDEXCEPTION_OUTPUTFUNC m_pOutputFunc;
  static char m_MoudleFilePath[MAX_PATH];
  static char m_MoudleFileName[MAX_PATH];
  /* 0000 */ bool m_bOK;

public:
  static bool CreateInstance(UNHANDLEDEXCEPTION_OUTPUTFUNC in_pOutputFunc);
  static void DestroyInstance();
  // INLINED
  bool isOK() const {
    return m_bOK;
  }

private:
  static LONG WINAPI UnhandledExceptionHandler(EXCEPTION_POINTERS* in_pExceptionInfo);
  CMyMiniDumpUnhandledExceptionHandler(UNHANDLEDEXCEPTION_OUTPUTFUNC in_pOutputFunc);
  void DeleteOldDumps();
};

static_assert(sizeof(CMyMiniDumpUnhandledExceptionHandler) == 0x1, "");
