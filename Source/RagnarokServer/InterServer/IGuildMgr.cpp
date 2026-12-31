#include <windows.h>
#include <cstring>
#include <list>
#include <map>
#include <set>

#include "RagnarokServer/InterServer/IGuildInfo.h"
#include "RagnarokServer/InterServer/IGuildMgr.h"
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

// GLOBAL: gl_00081
CIGuildMgr* CIGuildMgr::m_cpSelf = NULL;

// OFFSET: 0x0041F4C0
// FUNCTION: fn_01066
CIGuildInfo* CIGuildMgr::AddGuild(unsigned long GDID) {
  CIGuildInfo* guild = fn_00508(GDID);
  if (guild == NULL) {
    guild = m_guildMPool.Alloc();
    if (guild == NULL) {
      return NULL;
    }

    guild->Init();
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

  guild->ClearAll();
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
