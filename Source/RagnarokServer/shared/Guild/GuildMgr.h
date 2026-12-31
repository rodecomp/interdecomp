#pragma once

#include <map>

#include "RagnarokServer/shared/Guild/Guild.h"

class CGuildMgr {
public:
  CGuildMgr();
  virtual ~CGuildMgr();
  virtual void Init();

  void ClearGuildInfo();
  BOOL AddGuild(CGuild* guild);

protected:
  /* 0004 */ std::map<DWORD, CGuild*> m_guildInfo;
};
