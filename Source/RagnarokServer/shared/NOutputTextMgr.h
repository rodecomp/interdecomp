#pragma once

#include <windows.h>
#include <map>
#include <string>
#include <vector>

class NOutputTextMgr {
private:
  static NOutputTextMgr* m_cpSelf;
  /* 0004 */ bool m_bOK;
  /* 0008 */ unsigned int m_LineCnt;
  /* 000C */ CRITICAL_SECTION m_CS;
  /* 0024 */ std::map<unsigned int, std::vector<char>> m_Note;

public:
  static bool CreateInstance();
  static void DestroyInstance();
  // INLINED
  static NOutputTextMgr* GetObj() {
    return m_cpSelf;
  }
  // INLINED
  bool isOK() const {
    return m_bOK;
  }
  unsigned int GetMaxLineCnt();
  std::string GetText(const unsigned int in_LineNum);
  void Insert(std::string in_Text);
  void InsertFmt(const char* in_pFmt, ...);

private:
  NOutputTextMgr();
  virtual ~NOutputTextMgr();
};

static_assert(sizeof(NOutputTextMgr) == 0x2C, "");
