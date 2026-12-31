#include <windows.h>
#include <cstring>
#include <list>
#include <map>
#include <set>

#include "RagnarokServer/shared/N3SyncObject.h"
#include "RagnarokServer/shared/NCriticalErrorLog.h"

#pragma pack(push, 1)
struct PACKET_IZ_ACK_MAKE_GUILD {
  /* 0000 */ short PacketType;
  /* 0002 */ int AID;
  /* 0006 */ int GID;
  /* 000A */ unsigned char result;
};

struct PACKET_IZ_DELETE_GUILD {
  /* 0000 */ short PacketType;
  /* 0002 */ int GDID;
};
#pragma pack(pop)

template <class T> class CMemoryMgr {
public:
  class lcMemory {
  public:
    /* 0004 */ T* m_pObject;
    /* 0008 */ bool m_bUsed;

    virtual ~lcMemory();
  };

  /* 0004 */ lcMemory* m_MemoryPool;
  /* 0008 */ int m_MemoryCnt;
  /* 000C */ CRITICAL_SECTION m_cs;

  virtual ~CMemoryMgr();

  T* Alloc();
  void Free(T* object);
};

// OFFSET: 0x004090AF
// FUNCTION: fn_00424
template <class T> T* CMemoryMgr<T>::Alloc() {
  N3SyncObject sync(m_cs);

  T* object = NULL;
  for (int i = 0; i < m_MemoryCnt; ++i) {
    if (m_MemoryPool[i].m_bUsed != true) {
      m_MemoryPool[i].m_bUsed = true;
      object = m_MemoryPool[i].m_pObject;
      break;
    }
  }

  return object;
}

// OFFSET: 0x004092F0
// FUNCTION: fn_00430
template <class T> void CMemoryMgr<T>::Free(T* object) {
  N3SyncObject sync(m_cs);

  for (int i = 0; i < m_MemoryCnt; ++i) {
    if (m_MemoryPool[i].m_pObject == object) {
      m_MemoryPool[i].m_bUsed = false;
      break;
    }
  }
}

class CIGuildInfoPacketHandler {
public:
  /* 0000 */ char unknown_0000[8];

  int fn_00925(int zsid, unsigned long GDID, short packetType, unsigned short length, char* buffer);
};

class CIGuildInfo {
public:
  /* 0004 */ int m_GDID;
  /* 0008 */ int m_level;
  /* 000C */ char m_guildName[24];
  /* 0024 */ int m_masterGID;
  /* 0028 */ int m_maxUserNum;
  /* 002C */ char unknown_002C[0x14C];
  /* 0178 */ int m_emblemVersion;
  /* 017C */ char unknown_017C[0x1F8];
  /* 0374 */ CIGuildInfoPacketHandler m_packetHandler;
  /* 037C */ char unknown_037C[0x20];
  /* 039C */ BOOL m_isActive;

  virtual ~CIGuildInfo();
  virtual void fn_02221();

  BOOL fn_00952(unsigned long GDID);
  void fn_00967(const char* message, int line, const char* file);
  void fn_00972(int zsid);
  void fn_00977(unsigned long now);
  void fn_00989(int isBroadcastAll);
  void fn_02190();
  void fn_00679(int unused);
};

static_assert(sizeof(CIGuildInfo) == 0x3A0, "");

class CZsvrMgr {
  static CZsvrMgr* m_cpSelf;

public:
  // INLINED
  static CZsvrMgr* GetObj() {
    return m_cpSelf;
  }

  virtual ~CZsvrMgr();

  void fn_00622(short length, const void* buffer);
  void fn_00634(int zsid, short length, const void* buffer);
};

int fn_01283(int type);

class CIGuildMgr {
public:
  /* 0004 */ std::map<unsigned long, CIGuildInfo*> m_guilds;
  /* 000C */ unsigned long m_lastUpdateTime;
  /* 0010 */ CMemoryMgr<CIGuildInfo> m_guildMPool;
  /* 0034 */ std::map<unsigned long, int> m_joinRequests;
  /* 003C */ std::list<unsigned long> m_inactiveGuilds;
  /* 0044 */ std::set<unsigned long> m_agitGuilds;

  virtual ~CIGuildMgr();

  CIGuildInfo* AddGuild(unsigned long GDID);
  void SendGuildInfo(int zsid, unsigned long GDID);
  void ChangeAgitGuild(unsigned long oldGDID, unsigned long newGDID);
  void fn_01073(unsigned long GDID);
  void Update();
  void DeleteGuild(unsigned long GDID);
  int PopJoinRequest(unsigned long GID);
  void SendMakeGuildResult(int zsid, int AID, int GID, unsigned char result);
  void DispatchPacket(int zsid, short packetType, unsigned long GDID, unsigned short length, char* buffer);

  CIGuildInfo* fn_00508(unsigned long GDID);
  BOOL fn_02235(CIGuildInfo* guild);
};

static_assert(sizeof(CIGuildMgr) == 0x4C, "");

// OFFSET: 0x0041F4C0
// FUNCTION: fn_01066
CIGuildInfo* CIGuildMgr::AddGuild(unsigned long GDID) {
  CIGuildInfo* guild = fn_00508(GDID);
  if (guild == NULL) {
    guild = m_guildMPool.Alloc();
    if (guild == NULL) {
      return NULL;
    }

    guild->fn_02221();
    if (!guild->fn_00952(GDID)) {
      m_guildMPool.Free(guild);
      return NULL;
    }

    if (!fn_02235(guild)) {
      char message[256];
      memset(message, 0, sizeof(message));
      wsprintfA(message, "Add Guild %d Failed\n", GDID);
      guild->fn_00967(message, 153, "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildmgr.cpp");
      m_guildMPool.Free(guild);
      return NULL;
    }
  }

  return guild;
}

// OFFSET: 0x0041FB93
// FUNCTION: fn_01069
void CIGuildMgr::SendGuildInfo(int zsid, unsigned long GDID) {
  CIGuildInfo* guild = fn_00508(GDID);
  if (guild != NULL) {
    guild->fn_00972(zsid);
  }
}

// OFFSET: 0x0041FBB0
// FUNCTION: fn_01070
void CIGuildMgr::ChangeAgitGuild(unsigned long oldGDID, unsigned long newGDID) {
  if (oldGDID != 0) {
    std::set<unsigned long>::iterator it = m_agitGuilds.find(oldGDID);
    if (m_agitGuilds.end() != it) {
      m_agitGuilds.erase(it);
    }
  }

  if (newGDID != 0) {
    m_agitGuilds.insert(newGDID);
    CIGuildInfo* guild = fn_00508(newGDID);
    if (guild != NULL) {
      guild->fn_00989(1);
    }
  }
}

// OFFSET: 0x0041FD17
// FUNCTION: fn_01073
void CIGuildMgr::fn_01073(unsigned long GDID) {
  CIGuildInfo* guild = fn_00508(GDID);
  if (guild != NULL) {
    guild->fn_00679(0);
  }
}

// OFFSET: 0x0041FD33
// FUNCTION: fn_01074
void CIGuildMgr::Update() {
  unsigned long now = timeGetTime();
  if (now > m_lastUpdateTime + 10000) {
    for (std::map<unsigned long, CIGuildInfo*>::iterator it = m_guilds.begin(); it != m_guilds.end(); ++it) {
      it->second->fn_00977(now);
    }

    m_lastUpdateTime = now;
  }
}

// OFFSET: 0x0041FD7C
// FUNCTION: fn_01075
void CIGuildMgr::DeleteGuild(unsigned long GDID) {
  CIGuildInfo* guild = fn_00508(GDID);
  if (guild == NULL) {
    return;
  }

  guild->fn_02190();
  m_guildMPool.Free(guild);

  std::map<unsigned long, CIGuildInfo*>::iterator it = m_guilds.find(GDID);
  if (it != m_guilds.end()) {
    m_guilds.erase(it);
  }

  if (fn_01283(0)) {
    PACKET_IZ_DELETE_GUILD packet;
    packet.PacketType = 0x298C;
    packet.GDID = GDID;
    CZsvrMgr::GetObj()->fn_00622(sizeof(packet), &packet);
  }
}

// OFFSET: 0x0041FF64
// FUNCTION: fn_01077
int CIGuildMgr::PopJoinRequest(unsigned long GID) {
  std::map<unsigned long, int>::iterator it = m_joinRequests.find(GID);
  if (it != m_joinRequests.end()) {
    int inviterAID = it->second;
    m_joinRequests.erase(it);
    return inviterAID;
  }

  return 0;
}

// OFFSET: 0x0041FFA4
// FUNCTION: fn_01078
void CIGuildMgr::SendMakeGuildResult(int zsid, int AID, int GID, unsigned char result) {
  PACKET_IZ_ACK_MAKE_GUILD packet;
  packet.PacketType = 0x295C;
  packet.GID = GID;
  packet.AID = AID;
  packet.result = result;
  CZsvrMgr::GetObj()->fn_00634(zsid, sizeof(packet), &packet);
}

// OFFSET: 0x0041FFF1
// FUNCTION: fn_01079
void CIGuildMgr::DispatchPacket(int zsid, short packetType, unsigned long GDID, unsigned short length, char* buffer) {
  CIGuildInfo* guild = fn_00508(GDID);
  if (guild == NULL) {
    guild = AddGuild(GDID);
    if (guild == NULL) {
      return;
    }

    guild->fn_00989(1);
  }

  if (guild->m_packetHandler.fn_00925(zsid, GDID, packetType, length, buffer) != -1) {
    NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildmgr.cpp", 813,
                                          "Guild DispatchPacket error- PacketType:%d", packetType);
  }
}
