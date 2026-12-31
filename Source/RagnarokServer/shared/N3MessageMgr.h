#pragma once

#include <windows.h>
#include <map>

class N3Inter;

class N3MessageMgr {
private:
  static N3MessageMgr* m_cpSelf;
  /* 0004 */ CRITICAL_SECTION m_CS;
  /* 001C */ bool m_bOK;

  typedef std::map<unsigned int, N3Inter*> OBJCONTAINER;
  typedef OBJCONTAINER::iterator OBJCONTAINERITOR;
  /* 0020 */ OBJCONTAINER m_ObjContainer;

public:
  // INLINED
  bool isOK() const {
    return m_bOK;
  }
  bool Insert(const unsigned int in_hID, N3Inter* in_cpInter);
  void Remove(const unsigned int in_hID, N3Inter* in_cpInter);
  bool Post(const unsigned int in_ToInter, const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam);

public:
  static bool CreateInstance();
  static void DestroyInstance();
  // INLINED
  static N3MessageMgr* GetObj() {
    return m_cpSelf;
  }

private:
  N3MessageMgr();
  virtual ~N3MessageMgr();
};
