#pragma once

#include <set>
#include <utility>

#include "RagnarokServer/shared/Guild/Guild.h"
#include "RagnarokServer/shared/Guild/GuildDB.h"

class CIGuildInfo;

struct GuildPositionUpdate {
  /* 0000 */ int positionID;
  /* 0004 */ int right;
  /* 0008 */ int ranking;
  /* 000C */ int service;
  /* 0010 */ char name[24];
};

class CIGuildInfoDB : public CGuildDB {
public:
  CIGuildInfoDB();
  virtual ~CIGuildInfoDB();

  int ChangeGuildMaster(unsigned long guildId, unsigned long masterId, unsigned long newMasterId, unsigned long newMasterPosition);
  int DeleteGuildAllyInfo(unsigned long guildId);
  int DeleteGuildBanishInfo(unsigned long guildId);
  int DeleteGuildMPosition(unsigned long guildId);
  int DeleteGuildAllyInfo(unsigned long guildId, unsigned long opponentGuildId, int relation);
  int DeleteGuildBanishInfo(unsigned long guildId, unsigned long characterId);
  int DeleteGuild(unsigned long guildId);
  int DeleteGuildMInfo(unsigned long characterId);
  int DeleteGuildNotice(unsigned long guildId);
  int DeleteGuildSkill(unsigned long guildId);
  bool DeleteGuildStorage(unsigned long guildId);
  unsigned long GetGuildId(unsigned long characterId);
  bool GetGuildAgit(std::set<unsigned long>& guildIds);
  int GetGuildAllyInfo(unsigned long guildId, int* size, GUILDALLYINFO* allies);
  int GetGuildBanishInfo(unsigned long guildId, int* size, GUILDBANISHINFO* banishes);
  int GetGuildInfo(unsigned long guildId, GUILDINFO* info);
  int GetGuildMInfo(unsigned long guildId, int* size, GUILDMINFO* members);
  int GetGuildMPosition(unsigned long guildId, int* size, GUILDMPOSITION* positions);
  int GetGuildNotice(unsigned long guildId, GUILDNOTICE* notice);
  std::pair<bool, unsigned long> GetGuildStorePermission(unsigned long guildId);
  int InsertGuildAllyInfo(GUILDALLYINFO* ally);
  int InsertGuildBanishInfo(GUILDBANISHINFO* banish);
  int InsertGuildMPosition(GUILDMPOSITION* position);
  int InsertGuildMInfo(GUILDMINFO* member);
  int InsertGuildNotice(unsigned long guildId);
  int InsertGuild(unsigned long masterId, const char* guildName);
  int UpdateGuildInfo(CIGuildInfo* guild);
  int UpdateGuildMember(unsigned long guildId, unsigned long characterId, int service, int memberExp, int memberExpLevel, int memberExpPoint);
  int UpdateGuildNotice(unsigned long guildId, const char* subject, const char* notice);
  bool UpdateGuildStorePermission(unsigned long guildId, unsigned long characterId, int permission);
  int UpdateGuildMInfoPosition(unsigned long guildId, unsigned long characterId, int positionId);
  bool UpdateGuildMPosition(unsigned long guildId, GuildPositionUpdate* position, int storageRight, int joinRight, int penaltyRight);
};

static_assert(sizeof(CIGuildInfoDB) == 4, "");

class CIGuildSkillDB : public CGuildDB {
public:
  int GetGuildSkill(unsigned long guildId, unsigned char* skillInfo, int* skillPoint);
  void InsertGuildSkill(unsigned long guildId, int skillPoint);
  int UpdateGuildSkill(unsigned long guildId, const unsigned char* skillInfo, int size, int skillPoint);
};

static_assert(sizeof(CIGuildSkillDB) == 4, "");

extern CIGuildInfoDB g_guildInfoDB;
extern CIGuildSkillDB g_guildSkillDB;
