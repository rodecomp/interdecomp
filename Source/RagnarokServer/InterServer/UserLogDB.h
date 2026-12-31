#pragma once

#include "RagnarokServer/shared/CODBC.h"

class CUserLogDB : public CODBC {
public:
  CUserLogDB();
  virtual ~CUserLogDB();
};

static_assert(sizeof(CUserLogDB) == 0x12, "");

extern CUserLogDB g_userLogDB;
