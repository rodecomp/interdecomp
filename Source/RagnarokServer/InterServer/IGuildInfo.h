#pragma once

#include <windows.h>
#include <map>

#include "RagnarokServer/shared/Guild/Guild.h"

struct PACKET_ZI_GUILD_NOTICE;
struct PACKET_ZI_REQ_BAN_GUILD;
struct PACKET_ZI_REQ_LEAVE_GUILD;

class CIGuildInfoPacketHandler {
public:
  /* 0000 */ char unknown_0000[8];

  int fn_00925(int zsid, unsigned long GDID, short packetType, unsigned short length, char* buffer);
};

class CIGuildInfo : public CGuild {
  friend class CIGuildInfoDB;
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

  /* 0374 */ CIGuildInfoPacketHandler m_packetHandler;
  /* 037C */ std::multimap<unsigned long, JoinRequest> m_joinRequests;
  /* 0384 */ int unknown_0384;
  /* 0388 */ std::map<unsigned long, ZServerInfo> m_zServers;
  /* 0390 */ int m_isBroadcastAll;
  /* 0394 */ char unknown_0394[8];
  /* 039C */ BOOL m_isActive;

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

  void fn_00679(int unused);
  void fn_00951(int zsid);
  BOOL fn_00952(unsigned long GDID);
  void fn_00967(const char* message, int line, const char* file);
  BOOL fn_00971(BOOL isBroadcast);
  void fn_00972(int zsid);
  void fn_00977(unsigned long now);
  void fn_00981();
  void fn_00984(unsigned long zsid);
  void fn_00988(int zsid, short length, void* buffer);
  void fn_00989(int isBroadcastAll);
  void fn_00992(char type, int zsid, int AID, int GID, int GDID, int emblemVersion);
  void fn_00993(int AID, const char* mapName);
};

static_assert(sizeof(CIGuildInfo) == 0x3A0, "");
