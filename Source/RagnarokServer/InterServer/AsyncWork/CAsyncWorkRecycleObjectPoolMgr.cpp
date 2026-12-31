#include "RagnarokServer/InterServer/AsyncWork/CAsyncWorkRecycleObjectPoolMgr.h"

#include "RagnarokServer/shared/NRecycleObjectPool.h"

class CAsyncWorkDeleteGroup : public NAsyncWork {
private:
  /* 0028 */ unsigned char unknown_0028[0x20];

public:
  CAsyncWorkDeleteGroup();
  virtual void Reset();
  virtual ~CAsyncWorkDeleteGroup();
  virtual bool Process();
};

class CAsyncWorkSample : public NAsyncWork {
public:
  CAsyncWorkSample();
  virtual void Reset();
  virtual ~CAsyncWorkSample();
  virtual bool Process();
};

class CAsyncWorkUpdateGroupRole : public NAsyncWork {
private:
  /* 0028 */ unsigned char unknown_0028[0x10];

public:
  CAsyncWorkUpdateGroupRole();
  virtual void Reset();
  virtual ~CAsyncWorkUpdateGroupRole();
  virtual bool Process();
};

class CAsyncWorkUpdateMemberRole : public NAsyncWork {
private:
  /* 0028 */ unsigned char unknown_0028[0x18];

public:
  CAsyncWorkUpdateMemberRole();
  virtual void Reset();
  virtual ~CAsyncWorkUpdateMemberRole();
  virtual bool Process();
};

class CAsyncWorkUpdatePartyMemberInfo : public NAsyncWork {
private:
  /* 0028 */ unsigned char unknown_0028[0x8];

public:
  CAsyncWorkUpdatePartyMemberInfo();
  virtual void Reset();
  virtual ~CAsyncWorkUpdatePartyMemberInfo();
  virtual bool Process();
};

template class NRecycleObjectPool<CAsyncWorkUpdatePartyMemberInfo>;
template class NRecycleObjectPool<CAsyncWorkUpdateMemberRole>;
template class NRecycleObjectPool<CAsyncWorkUpdateGroupRole>;
template class NRecycleObjectPool<CAsyncWorkSample>;
template class NRecycleObjectPool<CAsyncWorkDeleteGroup>;

// OFFSET: 0x0042A9C7
// FUNCTION: fn_01420
CAsyncWorkRecycleObjectPoolMgr::CAsyncWorkRecycleObjectPoolMgr() {
  m_bOK = false;
  if (!this->fn_01445())
    return;
  m_bOK = true;
}

// OFFSET: 0x0042AE04
// FUNCTION: fn_01428
CAsyncWorkRecycleObjectPoolMgr::~CAsyncWorkRecycleObjectPoolMgr() {
  this->fn_01446();
}

// OFFSET: 0x0042B607
// FUNCTION: fn_01446
void CAsyncWorkRecycleObjectPoolMgr::fn_01446() {
  for (stdext::hash_map<std::string, NRecycleObjectPoolInter*>::iterator iter = m_PoolMap.begin(); iter != m_PoolMap.end(); ++iter)
    delete iter->second;
}
