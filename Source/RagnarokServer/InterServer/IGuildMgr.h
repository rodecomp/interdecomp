#pragma once

#include <windows.h>
#include <list>
#include <map>
#include <set>

#include "RagnarokServer/NetLib/MemoryMgr.h"
#include "RagnarokServer/shared/Guild/GuildMgr.h"

class CIGuildInfo;

class CIGuildMgr : public CGuildMgr {
public:
  static CIGuildMgr* m_cpSelf;

  static bool CreateInstance();
  static void DestroyInstance();
  // INLINED
  static __forceinline CIGuildMgr* GetObj() {
    return m_cpSelf;
  }

  /* 000C */ unsigned long m_lastUpdateTime;
  /* 0010 */ CMemoryMgr<CIGuildInfo> m_guildMPool;
  /* 0034 */ std::map<unsigned long, int> m_joinRequests;
  /* 003C */ std::list<unsigned long> m_inactiveGuilds;
  /* 0044 */ std::set<unsigned long> m_agitGuilds;
  /* 004C */ bool m_bOK;

  CIGuildMgr();
  virtual ~CIGuildMgr();
  virtual bool Init(int count);
  bool Create();
  // INLINED
  int GetGuildCount() const {
    return m_guildInfo.size();
  }

  CIGuildInfo* AddGuild(unsigned long GDID);
  void EnterMember(int zsid, int GID, int AID);
  void MakeGuild(int zsid, int AID, int GID, char* guildName);
  void SendGuildInfo(int zsid, unsigned long GDID);
  void ChangeAgitGuild(unsigned long oldGDID, unsigned long newGDID);
  void DeleteRelatedGuild(unsigned long GDID, unsigned long opponentGDID, int relation, BOOL isDeletedFromDB);
  void DisorganizeGuild(int zsid, unsigned long GDID, int AID, int GID);
  void OutGuildInfo(unsigned long GDID);
  void Update();
  void DeleteGuild(unsigned long GDID);
  void RequestJoinGuild(int zsid, int AID, unsigned long GID, int inviterGID, int inviterAID);
  int PopJoinRequest(unsigned long GID);
  void SendMakeGuildResult(int zsid, int AID, int GID, unsigned char result);
  void DispatchPacket(int zsid, short packetType, unsigned long GDID, unsigned short length, char* buffer);

  CIGuildInfo* SearchGuild(unsigned long GDID);
  void AllyGuild(int zsid, unsigned long GDID, void* packet);
  BOOL AllyGuildInit(unsigned long GDID);
  void ExitMember(int zsid, int AID, int GID);
  void LoadAgitGuild();
  void GuildInfoUpdate(unsigned long GDID);
  void HostileGuild(int zsid, void* packet);
  void InitZServerGuildInfo(int zsid, std::list<unsigned long>* guilds);
  void FreeGuild(CIGuildInfo* guild, BOOL isDelete);
  BOOL GetGuildInfo(unsigned long GDID, void* packet);
  void GuildInfoAllUpdate();
  BOOL GuildInfoInit(unsigned long GDID);
};

static_assert(sizeof(CIGuildMgr) == 0x50, "");
