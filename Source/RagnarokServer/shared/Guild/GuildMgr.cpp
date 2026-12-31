#include "RagnarokServer/shared/Guild/GuildMgr.h"

// OFFSET: 0x0043E4C4
// FUNCTION: fn_02232
CGuildMgr::CGuildMgr() {
}

// OFFSET: 0x0043E4EF
// FUNCTION: fn_02233
CGuildMgr::~CGuildMgr() {
  ClearGuildInfo();
}

// OFFSET: 0x0043E5C2
// FUNCTION: fn_02236
void CGuildMgr::ClearGuildInfo() {
  std::map<DWORD, CGuild*>::iterator iter;
  for (iter = m_guildInfo.begin(); iter != m_guildInfo.end();) {
    CGuild* pInfo = iter->second;
    iter = m_guildInfo.erase(iter);
    delete pInfo;
  }
}

// OFFSET: 0x0043E56A
// FUNCTION: fn_02235
BOOL CGuildMgr::AddGuild(CGuild* guild) {
  if (guild == NULL)
    return FALSE;

  std::map<DWORD, CGuild*>::iterator iter;
  if ((iter = m_guildInfo.find(guild->GetGDID())) != m_guildInfo.end())
    return FALSE;

  m_guildInfo[guild->GetGDID()] = guild;

  return TRUE;
}
