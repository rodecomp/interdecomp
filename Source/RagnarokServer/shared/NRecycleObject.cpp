#include "RagnarokServer/shared/NRecycleObject.h"

class CAsyncWorkDeleteMember : public NAsyncWork {
public:
  /* 0028 */ unsigned long m_characterId;
  /* 002C */ char m_targetName[24];

  CAsyncWorkDeleteMember();
  virtual void Reset();
  virtual ~CAsyncWorkDeleteMember();
  virtual bool Process();
};

class CAsyncWorkInsertMember : public NAsyncWork {
public:
  /* 0028 */ unsigned long m_characterId;
  /* 002C */ unsigned long m_accountId;
  /* 0030 */ unsigned long m_groupId;
  /* 0034 */ short unknown_0034;
  /* 0036 */ short unknown_0036;
  /* 0038 */ char m_characterName[24];
  /* 0050 */ int unknown_0050;

  CAsyncWorkInsertMember();
  virtual void Reset();
  virtual ~CAsyncWorkInsertMember();
  virtual bool Process();
};

// OFFSET: 0x0042968E
// FUNCTION: fn_01363
NRecycleObject::NRecycleObject(const std::string in_Name) : m_name(in_Name) {
}

// OFFSET: 0x0042962A
// FUNCTION: fn_01362
NAsyncWork::NAsyncWork(const std::string in_Name) : NRecycleObject(in_Name), unknown_0020(0) {
}

// OFFSET: 0x004299A5
// FUNCTION: fn_01374
CAsyncWorkDeleteMember::CAsyncWorkDeleteMember() : NAsyncWork("DeleteMember") {
  m_characterId = 0;
  SecureZeroMemory(m_targetName, sizeof(m_targetName));
}

// OFFSET: 0x00429BB0
// FUNCTION: fn_01379
CAsyncWorkInsertMember::CAsyncWorkInsertMember()
    : NAsyncWork("InsertMember") {
  m_characterId = 0;
  m_accountId = 0;
  m_groupId = 0;
  unknown_0034 = 0;
  unknown_0036 = 0;
  SecureZeroMemory(m_characterName, sizeof(m_characterName));
  unknown_0050 = 0;
}

template NRecycleObject* NRecycleObjectPool<CAsyncWorkDeleteMember>::Alloc();
template NRecycleObject* NRecycleObjectPool<CAsyncWorkInsertMember>::Alloc();
template NRecycleObjectPool<CAsyncWorkDeleteMember>::~NRecycleObjectPool();
template NRecycleObjectPool<CAsyncWorkInsertMember>::~NRecycleObjectPool();
