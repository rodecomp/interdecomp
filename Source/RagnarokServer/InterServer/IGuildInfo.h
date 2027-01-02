#pragma once

#include <windows.h>
#include <map>

#include "RagnarokServer/InterServer/IGuildInfoPacketDispatcher.h"
#include "RagnarokServer/shared/Guild/Guild.h"

struct PACKET_ZI_CHANGE_GUILD_MONEY;
struct PACKET_ZI_GUILD_EXP;
struct PACKET_ZI_GUILD_NOTICE;
struct PACKET_ZI_GUILD_SKILL;
struct PACKET_ZI_REQ_BAN_GUILD;
struct PACKET_ZI_REQ_CHANGE_MEMBERPOS;
struct PACKET_ZI_REQ_CHANGE_POSITIONINFO;
struct PACKET_ZI_REQ_JOIN_GUILD;
struct PACKET_ZI_REQ_LEAVE_GUILD;

class CIGuildInfo : public CGuild {
  friend class CIGuildInfoDB;
  friend class CIGuildInfoPacketDispatcher;
  friend class CIGuildMgr;

public:
  struct JoinRequest {
    /* 0000 */ int AID;
    /* 0004 */ int GID;
  };

  struct ZServerInfo {
    /* 0000 */ unsigned long zsid;
    /* 0004 */ int userCount;
  };

  /* 0374 */ CIGuildInfoPacketDispatcher m_packetHandler;
  /* 037C */ std::multimap<unsigned long, JoinRequest> m_joinRequests;
  /* 0384 */ int m_skillUpdateResult;
  /* 0388 */ std::map<unsigned long, ZServerInfo> m_zServers;
  /* 0390 */ int m_isBroadcastAll;
  /* 0394 */ unsigned long m_lastUpdateTime;
  /* 0398 */ int unknown_0398;
  /* 039C */ BOOL m_isActive;

  CIGuildInfo();
  virtual ~CIGuildInfo();
  virtual void Init();

  void BanMember(PACKET_ZI_REQ_BAN_GUILD* packet);
  BOOL UpdateMemberStatus(int zsid, unsigned long AID, int GID, int status);
  void DeleteJoinRequest(unsigned long GDID, int AID, int GID);
  BOOL DeleteMember(int GID);
  BOOL LeaveMember(int zsid, PACKET_ZI_REQ_LEAVE_GUILD* packet);
  BOOL DeleteRelatedGuild(int GDID, int opponentGDID, int relation);
  BOOL DisorganizeGuild(int zsid, int GDID, int AID, int GID);
  BOOL IsZServerExist(unsigned long zsid);
  void LoadAllyInfo(int GDID);
  void LoadBanishInfo(int GDID);
  void UpdateNotice(PACKET_ZI_GUILD_NOTICE* packet);
  BOOL LoadMemberInfo(int GDID);
  bool FindJoinRequest(unsigned long GDID, int AID, int GID);
  void AckJoinGuild(int zsid, int GID, int AID, char answer);
  void SendSkillInfo(int zsid);
  void UpdateSkillInfo(PACKET_ZI_GUILD_SKILL* packet);
  void AddJoinRequest(PACKET_ZI_REQ_JOIN_GUILD* packet);
  void ChangeMemberPosition(PACKET_ZI_REQ_CHANGE_MEMBERPOS* packet, unsigned short length);
  void ChangePositionInfo(PACKET_ZI_REQ_CHANGE_POSITIONINFO* packet, unsigned short length);
  void ChangeMoney(PACKET_ZI_CHANGE_GUILD_MONEY* packet);
  BOOL ReloadAllyInfo();
  BOOL ReloadGuildInfo();
  void DeleteZServer(unsigned long zsid);
  bool AddJoinRequest(unsigned long GDID, int AID, int GID);

  void OutGuildInfo(int unused);
  void AddZServerUser(unsigned long zsid);
  BOOL LoadGuildInfo(unsigned long GDID);
  BOOL LoadPositionInfo(int GDID);
  void GuildErrorLog(const char* message, int line, const char* file);
  BOOL LoadSkillInfo(BOOL isBroadcast);
  void SendGuildInfo(int zsid);
  void OnAddExp(PACKET_ZI_GUILD_EXP* packet);
  void Process(unsigned long now);
  int RefreshGuildInfo();
  void RemoveZServerUser(unsigned long zsid);
  void SaveSkillInfo();
  void SendPacket(int zsid, short length, void* buffer);
  void SetBroadcastAll(int isBroadcastAll);
  void UpdateCharGDID(char type, int zsid, int AID, int GID, int GDID, int emblemVersion);
  void UpdateMemberMap(int AID, const char* mapName);
};

static_assert(sizeof(CIGuildInfo) == 0x3A0, "");
