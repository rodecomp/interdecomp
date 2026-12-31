#pragma once

#include <windows.h>

class NFileLog {
protected:
  /* 0004 */ bool m_bOK;

private:
  /* 0005 */ bool m_bOutput;
  /* 0008 */ CRITICAL_SECTION m_CS;
  /* 0020 */ char m_Path[1024];
  /* 0420 */ char m_FileName[1024];
  /* 0820 */ int m_Year;
  /* 0824 */ int m_Month;
  /* 0828 */ int m_Day;
  /* 082C */ int m_FileIndex;
  /* 0830 */ int m_FileSize;

public:
  NFileLog(const char* in_pFolder, const char* in_pName, bool in_bOutput);
  virtual ~NFileLog();

  // INLINED
  bool isOK() const {
    return m_bOK;
  }
  void SetOutput(bool in_bOutput);
  bool GetOutput() const;
  void WriteFmt(const char* in_pSourceFileName, int in_SourceLineNum, const char* in_pFmt, ...);
  void WriteFmtAlways(const char* in_pSourceFileName, int in_SourceLineNum, const char* in_pFmt, ...);

private:
  bool Create(const char* in_pFolder, const char* in_pName);
  void DeleteLogFile(const char* in_pPath, const char* in_pName, unsigned int in_Days);
  int GetFileIndex();
  void GetFileName(char (&out_FileName)[1024], int in_Year, int in_Month, int in_Day, int in_FileIndex);
  void Write(const char* in_pSourceFileName, int in_SourceLineNum, const char* in_pText);
};

static_assert(sizeof(NFileLog) == 0x834, "");
