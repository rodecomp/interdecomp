#include "RagnarokServer/shared/Guild/Guild.h"

#include <string.h>

// OFFSET: 0x0043CE90
// FUNCTION: fn_02159
CGuild ::CGuild() {
  m_GuildMInfoMPool.Init(MAXGUILD_MINFO);
  m_GuildAllyInfoMPool.Init(MAXGUILD_ALLYINFO);
  m_GuildBanishInfoMPool.Init(MAXGUILD_BANISHINFO);
  m_GuildMPositionMPool.Init(MAXGUILD_MPOSITION);
}

// OFFSET: 0x0043D246
// FUNCTION: fn_02168
CGuild ::~CGuild() {
}

// OFFSET: 0x0043E252
// FUNCTION: fn_02224
void CGuild ::SetGuildInfo(GUILDINFO* Info) {
  m_GDID = Info->GDID;
  m_level = Info->Level;
  strcpy(m_guildName, Info->Name);
  m_masterGID = Info->MasterGID;
  m_maxUserNum = Info->MaxUserNum;
  m_honor = Info->Honor;
  m_virtue = Info->Virtue;
  m_type = Info->Type;
  m_class = Info->Class;
  m_money = Info->Money;
  m_arenaWin = Info->ArenaWin;
  m_arenaLose = Info->ArenaLose;
  m_arenaDrawn = Info->ArenaDrawn;
  strcpy(m_manageLand, Info->ManageLand);
  m_exp = (Info->Exp < 0) ? 0x7FFFFFFF : Info->Exp;
  m_emblemVersion = Info->EmblemVersion;
  m_lastMasterChangeTime = Info->LastMasterChangeTime;
  m_point = Info->Point;
  strcpy(m_desc, Info->Desc);
}

// OFFSET: 0x0043E14A
// FUNCTION: fn_02221
void CGuild ::Init() {
  m_guildName[0] = '\0';
  m_masterGID = 0;
  m_GDID = 0;
  m_arenaDrawn = 0;
  m_arenaLose = 0;
  m_arenaWin = 0;
  m_class = 0;
  m_desc[0] = '\0';
  m_exp = 0;
  m_emblemVersion = 0;
  m_honor = 0;
  m_level = 1;
  m_manageLand[0] = '\0';
  m_maxUserNum = GD_BASE_MCOUNT;
  m_userNum = 0;
  m_money = 0;
  m_point = 0;
  m_type = 0;
  m_virtue = 0;
  m_guildNotice.Notice[0] = '\0';
  m_guildNotice.Subject[0] = '\0';
  m_skillDataLength = 0;
  m_skillPoint = 0;
  DeleteAllyInfo();
  DeleteMInfo();
  DeleteBanishInfo();
  DeleteMPosition();
}

// OFFSET: 0x0043D6F9
// FUNCTION: fn_02190
void CGuild ::ClearAll() {
  DeleteAllyInfo();
  DeleteMInfo();
  DeleteBanishInfo();
  DeleteMPosition();
  m_GDID = 0;
}

// OFFSET: 0x0043D71C
// FUNCTION: fn_02191
void CGuild ::DeleteAllyInfo() {
  std::vector<GUILDALLYINFO*>::iterator iter;
  for (iter = m_guildAllyInfo.begin(); iter != m_guildAllyInfo.end();) {
    m_GuildAllyInfoMPool.Free((*iter));
    iter = m_guildAllyInfo.erase(iter);
  }

  m_GuildAllyInfoMPool.Reset();
  m_guildAllyInfo.clear();
}

// OFFSET: 0x0043D89F
// FUNCTION: fn_02196
void CGuild ::DeleteMInfo() {
  std::vector<GUILDMINFO*>::iterator iter;
  for (iter = m_guildMInfo.begin(); iter != m_guildMInfo.end();) {
    m_GuildMInfoMPool.Free((*iter));
    iter = m_guildMInfo.erase(iter);
  }
  m_GuildMInfoMPool.Reset();
  m_guildMInfo.clear();
}

// OFFSET: 0x0043D778
// FUNCTION: fn_02192
void CGuild ::DeleteBanishInfo() {
  std::vector<GUILDBANISHINFO*>::iterator iter;
  for (iter = m_guildBanishInfo.begin(); iter != m_guildBanishInfo.end();) {
    m_GuildBanishInfoMPool.Free((*iter));
    iter = m_guildBanishInfo.erase(iter);
  }
}

// OFFSET: 0x0043D8FB
// FUNCTION: fn_02197
void CGuild ::DeleteMPosition() {
  std::vector<GUILDMPOSITION*>::iterator iter;
  for (iter = m_guildMPosition.begin(); iter != m_guildMPosition.end();) {
    m_GuildMPositionMPool.Free((*iter));
    iter = m_guildMPosition.erase(iter);
  }
}

// OFFSET: 0x0043D856
// FUNCTION: fn_02195
void CGuild ::DeleteGuildMInfo(DWORD GID) {
  std::vector<GUILDMINFO*>::iterator iter;
  for (iter = m_guildMInfo.begin(); iter != m_guildMInfo.end(); iter++) {
    if ((*iter)->GID == GID) {
      m_GuildMInfoMPool.Free((*iter));
      m_guildMInfo.erase(iter);
      return;
    }
  }
}

// OFFSET: 0x0043D800
// FUNCTION: fn_02194
void CGuild ::DeleteGuildAllyInfo(DWORD GDID, int Type) {
  std::vector<GUILDALLYINFO*>::iterator iter;
  for (iter = m_guildAllyInfo.begin(); iter != m_guildAllyInfo.end(); iter++) {
    if ((*iter)->OpponentGDID == GDID && (*iter)->Relation == Type) {
      m_GuildAllyInfoMPool.Free((*iter));
      m_guildAllyInfo.erase(iter);
      return;
    }
  }
}

// OFFSET: 0x0043D5C7
// FUNCTION: fn_02182
void CGuild ::AddGuildAllyInfo(GUILDALLYINFO* Info) {
  if (Info == NULL)
    return;

  m_guildAllyInfo.push_back(Info);
}

// OFFSET: 0x0043D5E3
// FUNCTION: fn_02183
void CGuild ::AddGuildBanishInfo(GUILDBANISHINFO* Info) {
  if (Info == NULL)
    return;
  m_guildBanishInfo.push_back(Info);
}

// OFFSET: 0x0043D6BC
// FUNCTION: fn_02186
void CGuild ::AddGuildMPosition(GUILDMPOSITION* Info) {
  if (Info == NULL)
    return;

  m_guildMPosition.push_back(Info);
}

// OFFSET: 0x0043D6E3
// FUNCTION: fn_02188
GUILDMINFO* CGuild ::AllocGuildMInfo() {
  return m_GuildMInfoMPool.Alloc();
}

// OFFSET: 0x0043D6D8
// FUNCTION: fn_02187
GUILDALLYINFO* CGuild ::AllocGuildAllyInfo() {
  return m_GuildAllyInfoMPool.Alloc();
}

// OFFSET: 0x0043D6EE
// FUNCTION: fn_02189
GUILDMPOSITION* CGuild ::AllocGuildMPosition() {
  return m_GuildMPositionMPool.Alloc();
}

// OFFSET: 0x0043E1C6
// FUNCTION: fn_02222
void CGuild ::InitGuildMInfo(
  GUILDMINFO* Guild, DWORD AID, DWORD GDID, DWORD GID, int Position, int Stat, int Level, int Job, int head, int headpal, int sex, int
) {
  Guild->AID = AID;
  Guild->GDID = GDID;
  Guild->GID = GID;
  Guild->status = Stat;
  Guild->PositionID = Position;
  Guild->Level = Level;
  Guild->head = head;
  Guild->headPalette = headpal;
  Guild->sex = sex;
  Guild->MemberExp = 0;
  Guild->job = Job;
  Guild->Memo[0] = '\0';
  Guild->Service = 0;
}

// OFFSET: 0x0043DA67
// FUNCTION: fn_02204
int CGuild ::GetGuildMSize() {
  return m_guildMInfo.size();
}

// OFFSET: 0x0043DA57
// FUNCTION: fn_02203
int CGuild ::GetGuildBanishSize() {
  return m_guildBanishInfo.size();
}

// OFFSET: 0x0043DC7B
// FUNCTION: fn_02212
int CGuild ::GetMemberExp(DWORD GID) {
  for (std::vector<GUILDMINFO*>::iterator iter = m_guildMInfo.begin(); iter != m_guildMInfo.end(); iter++) {
    if ((*iter)->GID == GID)
      return (*iter)->MemberExp;
  }
  return 0;
}

// OFFSET: 0x0043DB15
// FUNCTION: fn_02206
int CGuild ::GetGuildMemberOnline() {
  int Count = 0;
  std::vector<GUILDMINFO*>::iterator iter;
  for (iter = m_guildMInfo.begin(); iter != m_guildMInfo.end(); iter++) {
    if ((*iter)->status == GM_ONLINE) {
      Count++;
    }
  }
  return Count;
}

// OFFSET: 0x0043DA13
// FUNCTION: fn_02202
int CGuild ::GetAllyCount() {
  int Count = 0;
  std::vector<GUILDALLYINFO*>::iterator iter;
  for (iter = m_guildAllyInfo.begin(); iter != m_guildAllyInfo.end(); iter++) {
    if ((*iter)->Relation == RELATED_GUILD_TYPE_ALLY) {
      Count++;
    }
  }
  return Count;
}

// OFFSET: 0x0043DBD7
// FUNCTION: fn_02209
int CGuild ::GetHostileCount() {
  int Count = 0;
  std::vector<GUILDALLYINFO*>::iterator iter;
  for (iter = m_guildAllyInfo.begin(); iter != m_guildAllyInfo.end(); iter++) {
    if ((*iter)->Relation == RELATED_GUILD_TYPE_ENEMY) {
      Count++;
    }
  }
  return Count;
}

// OFFSET: 0x0043D944
// FUNCTION: fn_02198
BOOL CGuild ::FindAllyGuild(DWORD GDID) {
  std::vector<GUILDALLYINFO*>::iterator iter;
  for (iter = m_guildAllyInfo.begin(); iter != m_guildAllyInfo.end(); iter++) {
    if ((*iter)->Relation == RELATED_GUILD_TYPE_ALLY && (*iter)->OpponentGDID == GDID)
      return TRUE;
  }
  return FALSE;
}

// OFFSET: 0x0043D9AC
// FUNCTION: fn_02200
BOOL CGuild ::FindHostileGuild(DWORD GDID) {
  std::vector<GUILDALLYINFO*>::iterator iter;
  for (iter = m_guildAllyInfo.begin(); iter != m_guildAllyInfo.end(); iter++) {
    if ((*iter)->Relation == RELATED_GUILD_TYPE_ENEMY && (*iter)->OpponentGDID == GDID)
      return TRUE;
  }
  return FALSE;
}

// OFFSET: 0x0043E3C0
// FUNCTION: fn_02229
void CGuild ::UpdateMemberStatus(int Stat, int GID, short job, int Level, short sex, short head, short headpal, int) {
  std::vector<GUILDMINFO*>::iterator iter;
  for (iter = m_guildMInfo.begin(); iter != m_guildMInfo.end(); iter++) {
    if ((*iter)->GID == GID) {
      (*iter)->status = Stat;
      (*iter)->sex = sex;
      (*iter)->head = head;
      (*iter)->headPalette = headpal;
      (*iter)->job = job;
      (*iter)->Level = Level;
      return;
    }
  }
}

// OFFSET: 0x0043E363
// FUNCTION: fn_02228
void CGuild ::UpdateMemberPosition(DWORD PositionID, char* Name, int Service, int Storage, int Join, int Penalty) {
  std::vector<GUILDMPOSITION*>::iterator iter;
  for (iter = m_guildMPosition.begin(); iter != m_guildMPosition.end(); iter++) {
    if (PositionID == (*iter)->PositionID) {
      (*iter)->Service = Service;
      (*iter)->StorageRight = Storage;
      (*iter)->JoinRight = Join;
      (*iter)->PenaltyRight = Penalty;
      strncpy((*iter)->PosName, Name, NAME_LENGTH);
      return;
    }
  }
}

// OFFSET: 0x0043DBA6
// FUNCTION: fn_02208
int CGuild ::GetGuildPosID(DWORD GID) {
  std::vector<GUILDMINFO*>::iterator iter;
  for (iter = m_guildMInfo.begin(); iter != m_guildMInfo.end(); iter++) {
    if ((*iter)->GID == GID) {
      return (*iter)->PositionID;
    }
  }
  return GUILD_DEFAULT_POSITION;
}

// OFFSET: 0x0043E332
// FUNCTION: fn_02227
void CGuild ::UpdateMemberChangePos(DWORD GID, DWORD PosID) {
  std::vector<GUILDMINFO*>::iterator iter;
  for (iter = m_guildMInfo.begin(); iter != m_guildMInfo.end(); iter++) {
    if ((*iter)->GID == GID) {
      (*iter)->PositionID = PosID;
      return;
    }
  }
}

// OFFSET: 0x0043E21C
// FUNCTION: fn_02223
BOOL CGuild ::IsMaster(DWORD GID) {
  std::vector<GUILDMINFO*>::iterator iter;
  for (iter = m_guildMInfo.begin(); iter != m_guildMInfo.end(); iter++) {
    if ((*iter)->GID == GID) {
      if ((*iter)->PositionID == MASTER)
        return TRUE;
      else
        return FALSE;
    }
  }
  return FALSE;
}

// OFFSET: 0x0043DCDB
// FUNCTION: fn_02214
int CGuild ::GetPosJoinRight(DWORD PosID) {
  std::vector<GUILDMPOSITION*>::iterator iter;
  for (iter = m_guildMPosition.begin(); iter != m_guildMPosition.end(); iter++) {
    if ((*iter)->PositionID == PosID) {
      return (*iter)->JoinRight;
    }
  }
  return 0;
}

// OFFSET: 0x0043DD0C
// FUNCTION: fn_02215
int CGuild ::GetPosPenaltyRight(DWORD PosID) {
  std::vector<GUILDMPOSITION*>::iterator iter;
  for (iter = m_guildMPosition.begin(); iter != m_guildMPosition.end(); iter++) {
    if ((*iter)->PositionID == PosID) {
      return (*iter)->PenaltyRight;
    }
  }
  return 0;
}

// OFFSET: 0x0043DD3D
// FUNCTION: fn_02216
int CGuild ::GetPosStorageRight(DWORD PosID) {
  std::vector<GUILDMPOSITION*>::iterator iter;
  for (iter = m_guildMPosition.begin(); iter != m_guildMPosition.end(); iter++) {
    if (PosID == (*iter)->PositionID) {
      return (*iter)->StorageRight;
    }
  }
  return 0;
}
// OFFSET: 0x0043D7C1
// FUNCTION: fn_02193
int CGuild ::DeleteFirstBanishInfo() {
  std::vector<GUILDBANISHINFO*>::iterator iter = m_guildBanishInfo.begin();
  if (iter == m_guildBanishInfo.end())
    return 0;

  int GID = (*iter)->GID;
  m_GuildBanishInfoMPool.Free((*iter));
  m_guildBanishInfo.erase(iter);
  return GID;
}

// OFFSET: 0x0043D5FF
// FUNCTION: fn_02184
int CGuild ::AddGuildExp(DWORD GID, int Exp) {
  m_exp = (int)min((__int64)0x7FFFFFFF, (__int64)m_exp + Exp);
  for (std::vector<GUILDMINFO*>::iterator iter = m_guildMInfo.begin(); iter != m_guildMInfo.end(); ++iter) {
    GUILDMINFO* info = *iter;
    if (info->GID == GID) {
      info->MemberExp = (int)min((__int64)0x7FFFFFFF, (__int64)info->MemberExp + Exp);
      break;
    }
  }
  return m_exp;
}

// OFFSET: 0x0043D687
// FUNCTION: fn_02185
void CGuild ::AddGuildMInfo(GUILDMINFO* Info) {
  if (Info == NULL)
    return;

  if (Info->MemberExp < 0)
    Info->MemberExp = 0x7FFFFFFF;

  DeleteGuildMInfo(Info->GID);
  m_guildMInfo.push_back(Info);
}

// OFFSET: 0x0043D97B
// FUNCTION: fn_02199
int CGuild::FindBanishMember(DWORD GID) {
  std::vector<GUILDBANISHINFO*>::iterator iter;
  for (iter = m_guildBanishInfo.begin(); iter != m_guildBanishInfo.end(); iter++) {
    if ((*iter)->GID == GID)
      return TRUE;
  }
  return FALSE;
}

// OFFSET: 0x0043D9E3
// FUNCTION: fn_02201
int CGuild::FindMember(DWORD GID) {
  std::vector<GUILDMINFO*>::iterator iter;
  for (iter = m_guildMInfo.begin(); iter != m_guildMInfo.end(); iter++) {
    if ((*iter)->GID == GID)
      return TRUE;
  }
  return FALSE;
}

// OFFSET: 0x0043DC1B
// FUNCTION: fn_02210
int CGuild::GetMemberAID(DWORD GID) {
  std::vector<GUILDMINFO*>::iterator iter;
  for (iter = m_guildMInfo.begin(); iter != m_guildMInfo.end(); iter++) {
    if ((*iter)->GID == GID)
      return (*iter)->AID;
  }
  return 0;
}

// OFFSET: 0x0043DC4B
// FUNCTION: fn_02211
int CGuild::GetMemberJob(DWORD GID) {
  std::vector<GUILDMINFO*>::iterator iter;
  for (iter = m_guildMInfo.begin(); iter != m_guildMInfo.end(); iter++) {
    if ((*iter)->GID == GID)
      return (*iter)->job;
  }
  return 0;
}

// OFFSET: 0x0043DCAB
// FUNCTION: fn_02213
int CGuild::GetMemberLevel(DWORD GID) {
  std::vector<GUILDMINFO*>::iterator iter;
  for (iter = m_guildMInfo.begin(); iter != m_guildMInfo.end(); iter++) {
    if ((*iter)->GID == GID)
      return (*iter)->Level;
  }
  return 0;
}

// OFFSET: 0x0043E2FE
// FUNCTION: fn_02225
void CGuild::SetMasterGID(int masterGID) {
  m_masterGID = masterGID;
}

// OFFSET: 0x0043DA77
// FUNCTION: fn_02205
void CGuild::GetMemberInfo(DWORD GID, GUILD_MEMBER_INFO* Info) {
  std::vector<GUILDMINFO*>::iterator iter;
  for (iter = m_guildMInfo.begin(); iter != m_guildMInfo.end(); iter++) {
    if ((*iter)->GID == GID) {
      Info->AID = (*iter)->AID;
      Info->MemberExp = (*iter)->MemberExp;
      Info->status = (*iter)->status;
      Info->GID = (*iter)->GID;
      Info->head = (*iter)->head;
      Info->headPalette = (*iter)->headPalette;
      strncpy(Info->Memo, (*iter)->Memo, sizeof(Info->Memo));
      Info->job = (*iter)->job;
      Info->Level = (*iter)->Level;
      Info->PositionID = (*iter)->PositionID;
      Info->sex = (*iter)->sex;
      return;
    }
  }
}

// OFFSET: 0x0043E30B
// FUNCTION: fn_02226
void CGuild::SetGuildName(const char* Name) {
  if (strlen(Name) < sizeof(m_guildName))
    strcpy(m_guildName, Name);
}

// OFFSET: 0x0043DB59
// FUNCTION: fn_02207
void CGuild::GetOnlineMemberList(std::list<std::pair<int, int>>& memberList) {
  std::vector<GUILDMINFO*>::iterator iter;
  for (iter = m_guildMInfo.begin(); iter != m_guildMInfo.end(); iter++) {
    if ((*iter)->status == 1) {
      memberList.push_back(std::make_pair((*iter)->AID, (*iter)->GID));
    }
  }
}

// OFFSET: 0x0043E420
// FUNCTION: fn_02230
int CGuild::UpdateMoney(int money, int type) {
  switch (type) {
    case 0:
      m_money = money;
      return 1;
    case 2: {
      int prevMoney = m_money;
      m_money += money;
      if (m_money < 0) {
        m_money = prevMoney;
        return 2;
      }
      if (m_money > 20000000) {
        m_money = prevMoney;
        return 3;
      }
      return 1;
    }
  }
  return 2;
}
