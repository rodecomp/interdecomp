#pragma once

#include <windows.h>
#include <list>
#include <utility>
#include <vector>

#include "RagnarokServer/NetLib/MemoryMgr.h"

#define NAME_LENGTH 24
#define GUILDSKILL_BUFSIZE 300

#define MAXGUILD_MINFO 76
#define MAXGUILD_ALLYINFO 6
#define MAXGUILD_BANISHINFO 2
#define MAXGUILD_MPOSITION 20

#define GD_BASE_MCOUNT 16
#define MASTER 0
#define GM_ONLINE 1
#define GUILD_DEFAULT_POSITION 19

#define RELATED_GUILD_TYPE_ALLY 0
#define RELATED_GUILD_TYPE_ENEMY 1

#pragma pack(push, 1)
struct GUILDINFO {
  /* 0000 */ int GDID;
  /* 0004 */ int Level;
  /* 0008 */ char Name[24];
  /* 0020 */ int MasterGID;
  /* 0024 */ int MaxUserNum;
  /* 0028 */ int UserNum;
  /* 002C */ int Honor;
  /* 0030 */ int Virtue;
  /* 0034 */ int Type;
  /* 0038 */ int Class;
  /* 003C */ int Money;
  /* 0040 */ int ArenaWin;
  /* 0044 */ int ArenaLose;
  /* 0048 */ int ArenaDrawn;
  /* 004C */ char ManageLand[24];
  /* 0064 */ int Exp;
  /* 0068 */ int EmblemVersion;
  /* 006C */ int Point;
  /* 0070 */ char Desc[80];
  /* 00C0 */ int LastMasterChangeTime;
};

struct GUILDMINFO {
  /* 0000 */ int GID;
  /* 0004 */ char CharName[24];
  /* 001C */ int Level;
  /* 0020 */ char Memo[50];
  /* 0052 */ int Service;
  /* 0056 */ int MemberExp;
  /* 005A */ int GDID;
  /* 005E */ int AID;
  /* 0062 */ int PositionID;
  /* 0066 */ short head;
  /* 0068 */ short headPalette;
  /* 006A */ short sex;
  /* 006C */ int job;
  /* 0070 */ int status;
};

struct GUILDALLYINFO {
  /* 0000 */ int GDID;
  /* 0004 */ int OpponentGDID;
  /* 0008 */ char GuildName[24];
  /* 0020 */ int Relation;
};

struct GUILDBANISHINFO {
  /* 0000 */ int GDID;
  /* 0004 */ char Reason[50];
  /* 0036 */ int GID;
  /* 003A */ int AID;
};

struct GUILDMPOSITION {
  /* 0000 */ int GDID;
  /* 0004 */ int Grade;
  /* 0008 */ char PosName[24];
  /* 0020 */ int JoinRight;
  /* 0024 */ int PenaltyRight;
  /* 0028 */ int StorageRight;
  /* 002C */ int PositionID;
  /* 0030 */ int Service;
};

struct GUILDNOTICE {
  /* 0000 */ int GDID;
  /* 0004 */ char Subject[60];
  /* 0040 */ char Notice[120];
};

struct GUILD_MEMBER_INFO {
  /* 0000 */ int AID;
  /* 0004 */ int GID;
  /* 0008 */ short head;
  /* 000A */ short headPalette;
  /* 000C */ short sex;
  /* 000E */ short job;
  /* 0010 */ short Level;
  /* 0012 */ int MemberExp;
  /* 0016 */ int status;
  /* 001A */ int PositionID;
  /* 001E */ char Memo[50];
};
#pragma pack(pop)

class CGuild {
public:
  void UpdateMemberStatus(int Stat, int GID, short job, int Level, short sex, short head, short headpal, int unused);
  void UpdateMemberChangePos(DWORD GID, DWORD PosID);
  void UpdateMemberPosition(DWORD PositionID, char* Name, int Service, int Storage, int Join, int Penalty);
  BOOL FindAllyGuild(DWORD GDID);
  BOOL FindHostileGuild(DWORD GDID);
  BOOL IsMaster(DWORD GID);
  int GetPosJoinRight(DWORD PosID);
  int GetPosPenaltyRight(DWORD PosID);
  int GetPosStorageRight(DWORD PosID);
  int GetAllyCount();
  int GetHostileCount();
  CGuild();
  virtual ~CGuild();
  virtual void Init();
  void DeleteMPosition();
  void DeleteBanishInfo();
  void DeleteMInfo();
  void DeleteAllyInfo();
  int DeleteFirstBanishInfo();
  void ClearAll();
  void SetGuildInfo(GUILDINFO* Info);
  int GetGuildMemberOnline();
  int GetGuildPosID(DWORD GID);
  void AddGuildMInfo(GUILDMINFO* Info);
  void AddGuildAllyInfo(GUILDALLYINFO* Info);
  void AddGuildBanishInfo(GUILDBANISHINFO* Info);
  void AddGuildMPosition(GUILDMPOSITION* Info);
  int GetGuildMSize();
  int GetGuildBanishSize();
  GUILDMINFO* AllocGuildMInfo();
  GUILDALLYINFO* AllocGuildAllyInfo();
  GUILDMPOSITION* AllocGuildMPosition();
  void DeleteGuildAllyInfo(DWORD GDID, int Type);
  void DeleteGuildMInfo(DWORD GID);
  int AddGuildExp(DWORD GID, int Exp);
  int GetMemberExp(DWORD GID);

  void InitGuildMInfo(GUILDMINFO* Guild, DWORD AID, DWORD GDID, DWORD GID, int Position, int Stat, int Level, int Job, int head, int headpal, int sex, int unused);
  int FindBanishMember(DWORD GID);
  int FindMember(DWORD GID);
  int GetMemberAID(DWORD GID);
  int GetMemberJob(DWORD GID);
  int GetMemberLevel(DWORD GID);
  void GetMemberInfo(DWORD GID, GUILD_MEMBER_INFO* Info);
  void SetMasterGID(int masterGID);
  int UpdateMoney(int money, int type);
  void SetGuildName(const char* Name);
  void GetOnlineMemberList(std::list<std::pair<int, int>>& memberList);
  // INLINED
  int GetGDID() {
    return m_GDID;
  }

protected:
  /* 0004 */ int m_GDID;
  /* 0008 */ int m_level;
  /* 000C */ char m_guildName[NAME_LENGTH];
  /* 0024 */ int m_masterGID;
  /* 0028 */ int m_maxUserNum;
  /* 002C */ int m_userNum;
  /* 0030 */ int m_honor;
  /* 0034 */ int m_virtue;
  /* 0038 */ int m_type;
  /* 003C */ int m_class;
  /* 0040 */ int m_money;
  /* 0044 */ int m_arenaWin;
  /* 0048 */ int m_arenaLose;
  /* 004C */ int m_arenaDrawn;
  /* 0050 */ char m_manageLand[NAME_LENGTH];
  /* 0068 */ int m_exp;
  /* 006C */ int m_point;
  /* 0070 */ char m_desc[80];

  /* 00C0 */ GUILDNOTICE m_guildNotice;
  /* 0178 */ int m_emblemVersion;
  /* 017C */ std::vector<GUILDMINFO*> m_guildMInfo;
  /* 0188 */ std::vector<GUILDALLYINFO*> m_guildAllyInfo;
  /* 0194 */ std::vector<GUILDBANISHINFO*> m_guildBanishInfo;
  /* 01A0 */ std::vector<GUILDMPOSITION*> m_guildMPosition;

  /* 01AC */ CMemoryMgr<GUILDMINFO> m_GuildMInfoMPool;
  /* 01D0 */ CMemoryMgr<GUILDALLYINFO> m_GuildAllyInfoMPool;
  /* 01F4 */ CMemoryMgr<GUILDBANISHINFO> m_GuildBanishInfoMPool;
  /* 0218 */ CMemoryMgr<GUILDMPOSITION> m_GuildMPositionMPool;

  /* 023C */ int m_skillDataLength;
  /* 0240 */ BYTE m_skillData[GUILDSKILL_BUFSIZE];
  /* 036C */ int m_skillPoint;
  /* 0370 */ int m_lastMasterChangeTime;
};
