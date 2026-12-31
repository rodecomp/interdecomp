#pragma once

#include <windows.h>
#include <deque>
#include <set>
#include <string>

class CRecycleObject {
public:
  /* 0004 */ std::string m_strName;

  CRecycleObject();
  virtual void Reset() = 0;
  // INLINED
  virtual ~CRecycleObject() {
  }
};

class CCharacterDBWork : public CRecycleObject {
public:
  /* 001C */ int m_nUnknown001C;

  CCharacterDBWork();
};

class CAddClanMemberADBWork : public CCharacterDBWork {
public:
  /* 0020 */ int m_nUnknown0020;
  /* 0024 */ int m_nUnknown0024;
  /* 0028 */ int m_nUnknown0028;

  CAddClanMemberADBWork();
  virtual void Reset();
};

class CDeleteClanMemberADBWork : public CCharacterDBWork {
public:
  /* 0020 */ int m_nUnknown0020;
  /* 0024 */ int m_nUnknown0024;
  /* 0028 */ int m_nUnknown0028;

  CDeleteClanMemberADBWork();
  virtual void Reset();
};

class CRecycleObjectMemoryPoolInter {
public:
  /* 0004 */ std::set<CCharacterDBWork*> m_setObject;
  /* 000C */ std::deque<CCharacterDBWork*> m_dequeObject;
  /* 0020 */ CRITICAL_SECTION m_CS;

  // INLINED
  virtual ~CRecycleObjectMemoryPoolInter() {
  }
  void Clear();
  void Release(CCharacterDBWork* in_pObject);
};
