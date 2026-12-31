#pragma once

#include "RagnarokServer/shared/NStringCrypt.h"

class CStringCrypt : public NStringCrypt {
public:
  CStringCrypt(const unsigned long in_Seed, const unsigned long in_Multiplier, const unsigned long in_Increment, const std::string in_Key);
  virtual ~CStringCrypt();
};

static_assert(sizeof(CStringCrypt) == 0x28, "");
