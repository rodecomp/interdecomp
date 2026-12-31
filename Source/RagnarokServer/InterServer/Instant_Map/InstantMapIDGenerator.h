#pragma once

#include <deque>

class CN3RecycleIDGenerator {
protected:
  /* 0004 */ bool m_bOK;

private:
  /* 0008 */ std::deque<unsigned int> m_RecycleIDs;
  /* 001C */ unsigned int m_StartID;
  /* 0020 */ unsigned int m_EndID;
  /* 0024 */ unsigned int m_RecycleCount;
  /* 0028 */ unsigned int m_NextID;

public:
  CN3RecycleIDGenerator(const unsigned int in_StartID, const unsigned int in_EndID, const unsigned int in_RecycleCount);
  virtual ~CN3RecycleIDGenerator();

  // INLINED
  bool isOK() const {
    return m_bOK;
  }
  unsigned int fn_02785();
  void fn_02786(const unsigned int in_ID);
};

static_assert(sizeof(CN3RecycleIDGenerator) == 0x2C, "");

class CInstantMapIDGenerator : public CN3RecycleIDGenerator {
private:
  static CInstantMapIDGenerator* m_cpSelf;

public:
  static bool CreateInstance();
  static void DestroyInstance();
  // INLINED
  static CInstantMapIDGenerator* GetObj() {
    return m_cpSelf;
  }

private:
  CInstantMapIDGenerator();
  virtual ~CInstantMapIDGenerator();
};

static_assert(sizeof(CInstantMapIDGenerator) == 0x2C, "");
