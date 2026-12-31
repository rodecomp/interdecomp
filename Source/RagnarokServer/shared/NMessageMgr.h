#pragma once

#include <windows.h>
#include <map>

class NInter;

class NMessageMgr {
private:
  static NMessageMgr* m_cpSelf;
  /* 0004 */ CRITICAL_SECTION m_CS;
  /* 001C */ bool m_bOK;

  typedef std::map<unsigned int, NInter*> OBJCONTAINER;
  typedef OBJCONTAINER::iterator OBJCONTAINERITOR;
  /* 0020 */ OBJCONTAINER m_ObjContainer;

public:
  // INLINED
  bool isOK() const {
    return m_bOK;
  }
  bool Insert(const unsigned int in_hID, NInter* in_cpInter);
  void Remove(const unsigned int in_hID, NInter* in_cpInter);

public:
  static bool CreateInstance();
  static void DestroyInstance();
  // INLINED
  static NMessageMgr* GetObj() {
    return m_cpSelf;
  }

private:
  NMessageMgr();
  virtual ~NMessageMgr();
};

static_assert(sizeof(NMessageMgr) == 0x28, "");
