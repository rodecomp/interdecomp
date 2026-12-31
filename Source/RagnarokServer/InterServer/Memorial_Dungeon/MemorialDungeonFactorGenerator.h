#pragma once

#include "RagnarokServer/InterServer/Instant_Map/InstantMapIDGenerator.h"

class CMemorialDungeonFactorGenerator : public CN3RecycleIDGenerator {
private:
  static CMemorialDungeonFactorGenerator* m_cpSelf;

public:
  static bool CreateInstance();
  static void DestroyInstance();
  // INLINED
  static CMemorialDungeonFactorGenerator* GetObj() {
    return m_cpSelf;
  }

private:
  CMemorialDungeonFactorGenerator();
  virtual ~CMemorialDungeonFactorGenerator();
};

static_assert(sizeof(CMemorialDungeonFactorGenerator) == 0x2C, "");
