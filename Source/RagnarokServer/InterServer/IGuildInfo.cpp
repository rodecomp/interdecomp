#include <windows.h>
#include <map>
#include <vector>

#include "RagnarokServer/shared/N3SyncObject.h"

#pragma pack(push, 1)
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

struct GUILDNOTICE {
  /* 0000 */ int GDID;
  /* 0004 */ char Subject[60];
  /* 0040 */ char Notice[120];
};

struct PACKET_IZ_DELETE_RELATED_GUILD {
  /* 0000 */ short PacketType;
  /* 0002 */ int GDID;
  /* 0006 */ int OpponentGDID;
  /* 000A */ int Relation;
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

  int GetAllocSize();
};

// OFFSET: 0x00419FDE
// FUNCTION: fn_00961
template <class T> int CMemoryMgr<T>::GetAllocSize() {
  N3SyncObject sync(m_cs);

  int count = 0;
  for (int i = 0; i < m_MemoryCnt; ++i) {
    if (m_MemoryPool[i].m_bUsed) {
      ++count;
    }
  }

  return count;
}

class CGuild {
public:
  /* 0004 */ int m_GDID;
  /* 0008 */ int m_level;
  /* 000C */ char m_guildName[24];
  /* 0024 */ int m_masterGID;
  /* 0028 */ char unknown_0028[0x98];
  /* 00C0 */ GUILDNOTICE m_guildNotice;
  /* 0178 */ int m_emblemVersion;
  /* 017C */ std::vector<GUILDMINFO*> m_guildMInfo;
  /* 0188 */ std::vector<GUILDALLYINFO*> m_guildAllyInfo;
  /* 0194 */ std::vector<GUILDBANISHINFO*> m_guildBanishInfo;
  /* 01A0 */ char unknown_01A0[0xC];
  /* 01AC */ CMemoryMgr<GUILDMINFO> m_GuildMInfoMPool;
  /* 01D0 */ CMemoryMgr<GUILDALLYINFO> m_GuildAllyInfoMPool;
  /* 01F4 */ CMemoryMgr<GUILDBANISHINFO> m_GuildBanishInfoMPool;
  /* 0218 */ char unknown_0218[0x15C];

  virtual ~CGuild();
  virtual void fn_02221();

  void fn_02194(int GDID, int relation);
};

class CIGuildInfo : public CGuild {
public:
  struct JoinRequest {
    /* 0000 */ int AID;
    /* 0004 */ int GID;
  };

  struct ZServerInfo {
    /* 0000 */ unsigned long zsid;
    /* 0004 */ int userCount;
  };

  /* 0374 */ char unknown_0374[8];
  /* 037C */ std::multimap<unsigned long, JoinRequest> m_joinRequests;
  /* 0384 */ int unknown_0384;
  /* 0388 */ std::map<unsigned long, ZServerInfo> m_zServers;
  /* 0390 */ int m_isBroadcastAll;

  virtual ~CIGuildInfo();

  void DeleteJoinRequest(unsigned long GDID, int AID, int GID);
  BOOL DeleteRelatedGuild(int GDID, int opponentGDID, int relation);
  BOOL IsZServerExist(unsigned long zsid);

  void fn_00988(int zsid, short length, void* buffer);
};

// OFFSET: 0x00419C3D
// FUNCTION: fn_00955
void CIGuildInfo::DeleteJoinRequest(unsigned long GDID, int AID, int GID) {
  typedef std::multimap<unsigned long, JoinRequest>::iterator iterator;
  std::pair<iterator, iterator> range = m_joinRequests.equal_range(GDID);
  for (iterator it = range.first; it != range.second; ++it) {
    JoinRequest& request = it->second;
    if (request.AID == AID && request.GID == GID) {
      m_joinRequests.erase(it);
      return;
    }
  }
}

// OFFSET: 0x00419DF1
// FUNCTION: fn_00958
BOOL CIGuildInfo::DeleteRelatedGuild(int GDID, int opponentGDID, int relation) {
  fn_02194(opponentGDID, relation);

  PACKET_IZ_DELETE_RELATED_GUILD packet;
  packet.GDID = GDID;
  packet.PacketType = 0x2969;
  packet.OpponentGDID = opponentGDID;
  packet.Relation = relation;
  fn_00988(-1, sizeof(packet), &packet);
  return TRUE;
}

// OFFSET: 0x00419FA2
// FUNCTION: fn_00960
BOOL CIGuildInfo::IsZServerExist(unsigned long zsid) {
  if (m_isBroadcastAll == 1) {
    return TRUE;
  }

  if (m_zServers.end() == m_zServers.find(zsid)) {
    return FALSE;
  }

  return TRUE;
}

template int CMemoryMgr<GUILDMINFO>::GetAllocSize();
