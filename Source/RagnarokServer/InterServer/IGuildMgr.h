#pragma once

#include <windows.h>
#include <list>
#include <map>
#include <set>

#include "RagnarokServer/NetLib/MemoryMgr.h"

class CIGuildInfo;

class CIGuildMgr {
public:
  static CIGuildMgr* m_cpSelf;

  static bool CreateInstance();
  static void DestroyInstance();
  // INLINED
  static CIGuildMgr* GetObj() {
    return m_cpSelf;
  }

  /* 0004 */ std::map<unsigned long, CIGuildInfo*> m_guilds;
  /* 000C */ unsigned long m_lastUpdateTime;
  /* 0010 */ CMemoryMgr<CIGuildInfo> m_guildMPool;
  /* 0034 */ std::map<unsigned long, int> m_joinRequests;
  /* 003C */ std::list<unsigned long> m_inactiveGuilds;
  /* 0044 */ std::set<unsigned long> m_agitGuilds;
  /* 004C */ bool m_bOK;

  CIGuildMgr();
  virtual ~CIGuildMgr();
  virtual bool Init(int count);
  virtual void Init();
  bool fn_01052();

  CIGuildInfo* AddGuild(unsigned long GDID);
  void EnterMember(int zsid, int GID, int AID);
  void MakeGuild(int zsid, int AID, int GID, char* guildName);
  void SendGuildInfo(int zsid, unsigned long GDID);
  void ChangeAgitGuild(unsigned long oldGDID, unsigned long newGDID);
  void DeleteRelatedGuild(unsigned long GDID, unsigned long opponentGDID, int relation, BOOL isDeletedFromDB);
  void DisorganizeGuild(int zsid, unsigned long GDID, int AID, int GID);
  void fn_01073(unsigned long GDID);
  void Update();
  void DeleteGuild(unsigned long GDID);
  void RequestJoinGuild(int zsid, int AID, unsigned long GID, int inviterGID, int inviterAID);
  int PopJoinRequest(unsigned long GID);
  void SendMakeGuildResult(int zsid, int AID, int GID, unsigned char result);
  void DispatchPacket(int zsid, short packetType, unsigned long GDID, unsigned short length, char* buffer);

  CIGuildInfo* fn_00508(unsigned long GDID);
  void fn_01050(int zsid, unsigned long GDID, void* packet);
  void fn_01051(unsigned long GDID);
  void fn_01055(int zsid, int AID, int GID);
  void fn_01057();
  void fn_01061(unsigned long GDID);
  void fn_01062(int zsid, void* packet);
  void fn_01065(int zsid, std::list<unsigned long>* guilds);
  void fn_01056(CIGuildInfo* guild, BOOL isDelete);
  BOOL fn_01058(unsigned long GDID, void* packet);
  void fn_01059();
  void fn_01060(unsigned long GDID);
  BOOL fn_02235(CIGuildInfo* guild);
};

static_assert(sizeof(CIGuildMgr) == 0x50, "");
