#pragma once

#include <hash_map>
#include <string>

class NRecycleObject;

class NRecycleObjectPoolInter {
public:
  virtual NRecycleObject* Alloc() = 0;
  virtual bool Free(NRecycleObject* in_pObject) = 0;
  // INLINED
  virtual ~NRecycleObjectPoolInter() {
  }
};

class NRecycleObjectPoolMgr {
private:
  /* 0004 */ bool m_bOK;

protected:
  /* 0008 */ stdext::hash_map<std::string, NRecycleObjectPoolInter*> m_PoolMap;

public:
  virtual NRecycleObject* Alloc(const std::string in_Name);
  virtual bool Free(const std::string in_Name, NRecycleObject* in_pObject);

  NRecycleObjectPoolMgr();
  virtual ~NRecycleObjectPoolMgr();
};

static_assert(sizeof(NRecycleObjectPoolMgr) == 0x2C, "");
