#include <windows.h>
#include <cstring>
#include <map>
#include <vector>

#include "RagnarokServer/InterServer/IGuildInfo.h"
#include "RagnarokServer/InterServer/IGuildInfoDB.h"
#include "RagnarokServer/InterServer/IGuildMgr.h"
#include "RagnarokServer/InterServer/UserMgr.h"
#include "RagnarokServer/shared/NCriticalErrorLog.h"

#pragma pack(push, 1)
struct PACKET_ZI_REQ_BAN_GUILD {
  /* 0000 */ short PacketType;
  /* 0002 */ int GDID;
  /* 0006 */ int AID;
  /* 000A */ int GID;
  /* 000E */ int MyGID;
  /* 0012 */ char CharName[24];
  /* 002A */ char Reason[40];
};

struct PACKET_ZI_REQ_LEAVE_GUILD {
  /* 0000 */ short PacketType;
  /* 0002 */ int GDID;
  /* 0006 */ int AID;
  /* 000A */ int GID;
  /* 000E */ char Reason[40];
};

struct PACKET_ZI_GUILD_NOTICE {
  /* 0000 */ short PacketType;
  /* 0002 */ int GDID;
  /* 0006 */ char Subject[60];
  /* 0042 */ char Notice[120];
};

struct PACKET_IZ_ACK_BAN_GUILD {
  /* 0000 */ short PacketType;
  /* 0002 */ int GDID;
  /* 0006 */ int AID;
  /* 000A */ int GID;
  /* 000E */ char Reason[40];
};

struct PACKET_IZ_ACK_LEAVE_GUILD {
  /* 0000 */ short PacketType;
  /* 0002 */ int GDID;
  /* 0006 */ int AID;
  /* 000A */ int GID;
  /* 000E */ char Reason[40];
};

struct PACKET_IZ_UPDATE_CHARSTAT {
  /* 0000 */ short PacketType;
  /* 0002 */ int GDID;
  /* 0006 */ int GID;
  /* 000A */ int AID;
  /* 000E */ int status;
  /* 0012 */ short sex;
  /* 0014 */ short head;
  /* 0016 */ short headPalette;
  /* 0018 */ short job;
  /* 001A */ int Level;
};

struct PACKET_IZ_DELETE_RELATED_GUILD {
  /* 0000 */ short PacketType;
  /* 0002 */ int GDID;
  /* 0006 */ int OpponentGDID;
  /* 000A */ int Relation;
};

struct PACKET_IZ_REQ_DISORGANIZE_GUILD_RESULT {
  /* 0000 */ short PacketType;
  /* 0002 */ int GDID;
  /* 0006 */ int AID;
  /* 000A */ int GID;
  /* 000E */ int result;
};

struct PACKET_IZ_GUILD_NOTICE {
  /* 0000 */ short PacketType;
  /* 0002 */ int GDID;
  /* 0006 */ char Subject[60];
  /* 0042 */ char Notice[120];
};
#pragma pack(pop)

template <class T> class CMemoryMgrObject {
public:
  /* 0000 */ CMemoryMgr<T>& m_memoryMgr;
  /* 0004 */ T* m_object;

  // INLINED
  CMemoryMgrObject(CMemoryMgr<T>& memoryMgr) : m_memoryMgr(memoryMgr), m_object(memoryMgr.Alloc()) {}

  // INLINED
  ~CMemoryMgrObject() {
    if (m_object != NULL) {
      m_memoryMgr.Free(m_object);
      m_object = NULL;
    }
  }
};

// OFFSET: 0x0041997A
// FUNCTION: fn_00953
void CIGuildInfo::BanMember(PACKET_ZI_REQ_BAN_GUILD* packet) {
  if (!GetPosPenaltyRight(GetGuildPosID(packet->MyGID))) {
    return;
  }

  for (std::vector<GUILDMINFO*>::iterator it = m_guildMInfo.begin(); it != m_guildMInfo.end(); ++it) {
    GUILDMINFO* member = *it;
    if (member->GID != packet->GID) {
      continue;
    }

    if (member->PositionID == 0) {
      return;
    }

    if (GetGuildBanishSize() >= 1) {
      int GID = DeleteFirstBanishInfo();
      if (GID == 0) {
        return;
      }
      g_guildInfoDB.DeleteGuildBanishInfo(m_GDID, GID);
    }

    {
      CMemoryMgrObject<GUILDBANISHINFO> banishInfo(m_GuildBanishInfoMPool);
      if (banishInfo.m_object == NULL) {
        return;
      }

      if (!g_guildInfoDB.DeleteGuildMInfo(packet->GID)) {
        fn_00967("Guild Ban DB Failed\n", 591, "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfo.cpp");
        return;
      }

      banishInfo.m_object->AID = packet->AID;
      banishInfo.m_object->GDID = m_GDID;
      banishInfo.m_object->GID = packet->GID;
      memcpy(banishInfo.m_object->Reason, packet->Reason, sizeof(packet->Reason));
      if (!FindBanishMember(packet->GID)) {
        g_guildInfoDB.InsertGuildBanishInfo(banishInfo.m_object);
        AddGuildBanishInfo(banishInfo.m_object);
        banishInfo.m_object = NULL;
      }
    }

    fn_00993(packet->AID, "\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0");

    PACKET_IZ_ACK_BAN_GUILD ack;
    ack.PacketType = 0x2EF7;
    ack.AID = packet->AID;
    ack.GDID = packet->GDID;
    ack.GID = packet->GID;
    memcpy(ack.Reason, packet->Reason, sizeof(ack.Reason));
    fn_00988(-1, sizeof(ack), &ack);

    CUserData* user = g_userMgr.SearchUser(packet->AID, packet->GID);
    if (user != NULL) {
      fn_00984(user->m_zoneServerID);
    }

    m_GuildMInfoMPool.Free(member);
    m_guildMInfo.erase(it);
    return;
  }
}

// OFFSET: 0x00419B5B
// FUNCTION: fn_00954
BOOL CIGuildInfo::UpdateMemberStatus(int zsid, unsigned long AID, int GID, int status) {
  CUserData* user = g_userMgr.SearchUser(AID, GID);
  if (user == NULL) {
    return FALSE;
  }

  PACKET_IZ_UPDATE_CHARSTAT packet;
  packet.PacketType = 0x295E;
  packet.GDID = m_GDID;
  packet.GID = GID;
  packet.AID = AID;
  packet.sex = user->m_sex;
  packet.head = user->m_head;
  packet.headPalette = user->m_headPalette;
  packet.job = user->m_job;
  packet.Level = user->m_level;
  packet.status = status;
  CGuild::UpdateMemberStatus(status, GID, user->m_job, user->m_level, user->m_sex, user->m_head, user->m_headPalette, 0);

  if (status == 1) {
    fn_00951(zsid);
    fn_00988(-1, sizeof(packet), &packet);
  } else {
    fn_00988(-1, sizeof(packet), &packet);
    fn_00984(zsid);
  }

  return TRUE;
}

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

// OFFSET: 0x00419C9A
// FUNCTION: fn_00956
BOOL CIGuildInfo::DeleteMember(int GID) {
  for (std::vector<GUILDMINFO*>::iterator it = m_guildMInfo.begin(); it != m_guildMInfo.end(); ++it) {
    if ((*it)->GID == GID) {
      if (!g_guildInfoDB.DeleteGuildMInfo(GID)) {
        return FALSE;
      }

      m_GuildMInfoMPool.Free(*it);
      m_guildMInfo.erase(it);
      return TRUE;
    }
  }

  return FALSE;
}

// OFFSET: 0x00419CFA
// FUNCTION: fn_00957
BOOL CIGuildInfo::LeaveMember(int zsid, PACKET_ZI_REQ_LEAVE_GUILD* packet) {
  for (std::vector<GUILDMINFO*>::iterator it = m_guildMInfo.begin(); it != m_guildMInfo.end(); ++it) {
    if ((*it)->GID == packet->GID) {
      if ((*it)->PositionID == 0 && GetGuildMSize() >= 2) {
        return FALSE;
      }

      if (!g_guildInfoDB.DeleteGuildMInfo(packet->GID)) {
        return FALSE;
      }

      char mapName[16];
      strcpy(mapName, "");
      fn_00993(packet->AID, mapName);

      PACKET_IZ_ACK_LEAVE_GUILD ack;
      ack.PacketType = 0x2EF8;
      ack.AID = packet->AID;
      ack.GDID = m_GDID;
      ack.GID = packet->GID;
      memcpy(ack.Reason, packet->Reason, sizeof(ack.Reason));
      fn_00988(-1, sizeof(ack), &ack);
      fn_00984(zsid);

      m_GuildMInfoMPool.Free(*it);
      m_guildMInfo.erase(it);
      return TRUE;
    }
  }

  return FALSE;
}

// OFFSET: 0x00419DF1
// FUNCTION: fn_00958
BOOL CIGuildInfo::DeleteRelatedGuild(int GDID, int opponentGDID, int relation) {
  DeleteGuildAllyInfo(opponentGDID, relation);

  PACKET_IZ_DELETE_RELATED_GUILD packet;
  packet.GDID = GDID;
  packet.PacketType = 0x2969;
  packet.OpponentGDID = opponentGDID;
  packet.Relation = relation;
  fn_00988(-1, sizeof(packet), &packet);
  return TRUE;
}

// OFFSET: 0x00419E4B
// FUNCTION: fn_00959
BOOL CIGuildInfo::DisorganizeGuild(int zsid, int GDID, int AID, int GID) {
  if (GetGuildMSize() >= 2) {
    PACKET_IZ_REQ_DISORGANIZE_GUILD_RESULT packet;
    packet.AID = AID;
    packet.GDID = GDID;
    packet.GID = GID;
    packet.PacketType = 0x294B;
    packet.result = 2;
    fn_00988(zsid, sizeof(packet), &packet);
    return FALSE;
  }

  DeleteMember(GID);
  fn_00992(1, zsid, AID, GID, 0, 0);

  if (!g_guildInfoDB.DeleteGuildAllyInfo(GDID)) {
    return FALSE;
  }
  if (!g_guildInfoDB.DeleteGuildBanishInfo(GDID)) {
    return FALSE;
  }
  if (!g_guildInfoDB.DeleteGuildMPosition(GDID)) {
    return FALSE;
  }
  if (!g_guildInfoDB.DeleteGuild(GDID)) {
    return FALSE;
  }
  if (!g_guildInfoDB.DeleteGuildNotice(GDID)) {
    return FALSE;
  }
  if (!g_guildInfoDB.DeleteGuildSkill(GDID)) {
    return FALSE;
  }
  if (!g_guildInfoDB.DeleteGuildStorage(GDID)) {
    return FALSE;
  }

  for (std::vector<GUILDALLYINFO*>::iterator it = m_guildAllyInfo.begin(); it != m_guildAllyInfo.end(); ++it) {
    if (*it != NULL && (*it)->Relation == 0) {
      CIGuildMgr::GetObj()->DeleteRelatedGuild((*it)->OpponentGDID, GDID, 0, 1);
    }
  }

  PACKET_IZ_REQ_DISORGANIZE_GUILD_RESULT packet;
  packet.AID = AID;
  packet.GDID = GDID;
  packet.GID = GID;
  packet.PacketType = 0x294B;
  packet.result = 0;
  fn_00988(zsid, sizeof(packet), &packet);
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

// OFFSET: 0x0041A031
// FUNCTION: fn_00962
void CIGuildInfo::LoadAllyInfo(int GDID) {
  int size = 0;
  char buffer[3072] = {0};
  if (!g_guildInfoDB.GetGuildAllyInfo(GDID, &size, reinterpret_cast<GUILDALLYINFO*>(buffer))) {
    return;
  }

  unsigned int count = size / sizeof(GUILDALLYINFO);
  m_GuildAllyInfoMPool.Reset();
  for (int i = 0; i < count; ++i) {
    GUILDALLYINFO* info = m_GuildAllyInfoMPool.Alloc();
    if (info != NULL) {
      memcpy(info, &buffer[i * sizeof(GUILDALLYINFO)], sizeof(GUILDALLYINFO));
      AddGuildAllyInfo(info);
      if (i + 1 >= 6) {
        break;
      }
    }
  }
}

// OFFSET: 0x0041A10B
// FUNCTION: fn_00963
void CIGuildInfo::LoadBanishInfo(int GDID) {
  int size = 0;
  char buffer[4440] = {0};
  if (!g_guildInfoDB.GetGuildBanishInfo(GDID, &size, reinterpret_cast<GUILDBANISHINFO*>(buffer))) {
    return;
  }

  unsigned int count = size / sizeof(GUILDBANISHINFO);
  if (count < 1) {
    return;
  }

  for (int i = 0; i < count; ++i) {
    if (GetGuildBanishSize() >= 1) {
      int GID = DeleteFirstBanishInfo();
      if (GID == 0) {
        continue;
      }
      g_guildInfoDB.DeleteGuildBanishInfo(m_GDID, GID);
    }

    GUILDBANISHINFO* info = m_GuildBanishInfoMPool.Alloc();
    if (info != NULL) {
      memcpy(info, &buffer[i * sizeof(GUILDBANISHINFO)], sizeof(GUILDBANISHINFO));
      AddGuildBanishInfo(info);
      if (i + 1 >= 2) {
        break;
      }
    }
  }
}

// OFFSET: 0x0041A201
// FUNCTION: fn_00964
void CIGuildInfo::UpdateNotice(PACKET_ZI_GUILD_NOTICE* packet) {
  if (!g_guildInfoDB.UpdateGuildNotice(m_GDID, packet->Subject, packet->Notice)) {
    return;
  }

  memcpy(m_guildNotice.Notice, packet->Notice, sizeof(m_guildNotice.Notice));
  memcpy(m_guildNotice.Subject, packet->Subject, sizeof(m_guildNotice.Subject));
  m_guildNotice.GDID = m_GDID;

  PACKET_IZ_GUILD_NOTICE notice;
  notice.GDID = m_GDID;
  memcpy(notice.Notice, packet->Notice, sizeof(notice.Notice));
  memcpy(notice.Subject, packet->Subject, sizeof(notice.Subject));
  notice.PacketType = 0x2960;
  fn_00988(-1, sizeof(notice), &notice);
}

// OFFSET: 0x0041A2B2
// FUNCTION: fn_00965
BOOL CIGuildInfo::LoadMemberInfo(int GDID) {
  int size = 0;
  char buffer[8816] = {0};
  if (!g_guildInfoDB.GetGuildMInfo(GDID, &size, reinterpret_cast<GUILDMINFO*>(buffer))) {
    return FALSE;
  }

  unsigned int count = size / sizeof(GUILDMINFO);
  if (count < 1) {
    return FALSE;
  }

  if (count > 76) {
    count = 76;
  }

  if (m_GuildMInfoMPool.GetAllocSize() != 0) {
    NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfo.cpp", 283, "GetMInfo Size Error : %d ",
                             m_GuildMInfoMPool.GetAllocSize());
    m_GuildMInfoMPool.Reset();
  }

  int masterGID = 0;
  for (int i = 0; i < count; ++i) {
    GUILDMINFO* info = m_GuildMInfoMPool.Alloc();
    if (info == NULL) {
      NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfo.cpp", 297, "m_GuildMInfoMPool Over Size");
      break;
    }

    memcpy(info, &buffer[i * sizeof(GUILDMINFO)], sizeof(GUILDMINFO));
    if (info->MemberExp < 0) {
      info->MemberExp = 0;
    }
    info->headPalette = 0;
    info->sex = 0;
    info->head = 0;
    info->status = 0;
    AddGuildMInfo(info);
    if (info->PositionID == 0) {
      masterGID = info->GID;
    }
  }

  if (masterGID != m_masterGID) {
    if (m_masterGID != 0) {
      NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfo.cpp", 323,
                               "Guild : [%d] SetMasterGID [%d] -> [%d]", GDID, m_masterGID, masterGID);
    }
    fn_02225(masterGID);
    g_guildInfoDB.UpdateGuildInfo(this);
  }

  return TRUE;
}
