#include <winsock2.h>
#include <windows.h>
#include <cstring>
#include <list>
#include <map>
#include <set>
#include <string>
#include <new>

#include "RagnarokServer/InterServer/IGuildInfo.h"
#include "RagnarokServer/InterServer/IGuildInfoDB.h"
#include "RagnarokServer/InterServer/IGuildMgr.h"
#include "RagnarokServer/InterServer/UserMgr.h"
#include "RagnarokServer/InterServer/ZSvr/CZsvrMgr.h"
#include "RagnarokServer/shared/NCriticalErrorLog.h"

namespace std {
// OFFSET: 0x0041E9AC
// FUNCTION: fn_01040
template <>
template <>
map<unsigned long, int>::_Pairib map<unsigned long, int>::_Try_emplace(const unsigned long& _Keyval) {
  iterator _Where = _Mybase::lower_bound(_Keyval);
  if (_Where == _Mybase::end() || _DEBUG_LT_PRED(_Mybase::_Getcomp(), _Keyval, _Mybase::_Key(_Where._Ptr))) {
    return (_Pairib(_Mybase::emplace_hint(_Where, piecewise_construct, _STD forward_as_tuple(_Keyval), _STD forward_as_tuple()), true));
  }
  return (_Pairib(_Where, false));
}

// OFFSET: 0x00420066
// FUNCTION: fn_01080
template <>
void list<unsigned long>::remove(const unsigned long& _Val) {
  iterator _Val_it = end();
  for (iterator _First = begin(); _First != end();)
    if (*_First == _Val)
      if (addressof(*_First) == addressof(_Val))
        _Val_it = _First++;
      else
        _First = erase(_First);
    else
      ++_First;
  if (_Val_it != end())
    erase(_Val_it);
}
}

#pragma pack(push, 1)
struct PACKET_IZ_GUILDINFO {
  /* 0000 */ short PacketType;
  /* 0002 */ int GDID;
  /* 0006 */ int unknown_0006;
  /* 000A */ GUILDINFO info;
};

struct PACKET_IZ_GUILD_LIST {
  /* 0000 */ short PacketType;
  /* 0002 */ short PacketLength;
  /* 0004 */ int GDID;
  /* 0008 */ int unknown_0008;
};

struct PACKET_IZ_REQ_JOIN_GUILD {
  /* 0000 */ short PacketType;
  /* 0002 */ int GDID;
  /* 0006 */ int AID;
  /* 000A */ int inviterAID;
  /* 000E */ char guildName[24];
};

struct PACKET_IZ_ACK_JOIN_GUILD {
  /* 0000 */ short PacketType;
  /* 0002 */ int AID;
  /* 0006 */ char unknown_0006[8];
  /* 000E */ unsigned char answer;
};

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

struct PACKET_IZ_GUILD_ALLY {
  /* 0000 */ short PacketType;
  /* 0002 */ int GDID;
  /* 0006 */ int unknown_0006;
  /* 000A */ unsigned char result;
  /* 000B */ GUILDALLYINFO ally;
};

struct PACKET_ZI_GUILD_RELATION {
  /* 0000 */ short PacketType;
  /* 0002 */ unsigned long GDID;
  /* 0006 */ unsigned long opponentGDID;
  /* 000A */ int unknown_000A;
  /* 000E */ int unknown_000E;
  /* 0012 */ int unknown_0012;
};

struct PACKET_IZ_GUILD_NAME {
  /* 0000 */ short PacketType;
  /* 0002 */ int GDID;
  /* 0006 */ char guildName[24];
  /* 001E */ unsigned char level;
  /* 001F */ int exp;
};
#pragma pack(pop)

int fn_01283(int type);

void fn_00309(char* buffer, size_t size, size_t count, const char* format, ...);

// GLOBAL: gl_00081
CIGuildMgr* CIGuildMgr::m_cpSelf = NULL;






// OFFSET: 0x0041EA11
// FUNCTION: fn_01041
template <>
CMemoryMgr<CIGuildInfo>::CMemoryMgr() : m_MemoryPool(NULL), m_MemoryCnt(0) {
  InitializeCriticalSection(&m_cs);
}

// OFFSET: 0x0041EABC
// FUNCTION: fn_01044
template <>
CMemoryMgr<CIGuildInfo>::~CMemoryMgr() {
  if (m_MemoryPool != NULL) {
    for (int i = 0; i < m_MemoryCnt; ++i) {
      if (m_MemoryPool[i].m_pObject != NULL) {
        delete m_MemoryPool[i].m_pObject;
        m_MemoryPool[i].m_pObject = NULL;
      }
    }
    delete[] m_MemoryPool;
    m_MemoryPool = NULL;
  }
  DeleteCriticalSection(&m_cs);
}

// OFFSET: 0x0041EA30
// FUNCTION: fn_01042
CIGuildMgr::CIGuildMgr() : m_bOK(false) {
  m_lastUpdateTime = timeGetTime();
  if (fn_01052()) {
    m_bOK = true;
  }
}

// OFFSET: 0x0041EB59
// FUNCTION: fn_01045
CIGuildMgr::~CIGuildMgr() {
  m_inactiveGuilds.clear();
  m_guildInfo.clear();
}

// FOLDED: fn_00508
CIGuildInfo* CIGuildMgr::fn_00508(unsigned long GDID) {
  std::map<DWORD, CGuild*>::iterator it = m_guildInfo.find(GDID);
  if (it != m_guildInfo.end()) {
    return static_cast<CIGuildInfo*>(it->second);
  }

  return NULL;
}

// OFFSET: 0x0041ECC4
// FUNCTION: fn_01050
void CIGuildMgr::fn_01050(int zsid, unsigned long GDID, void* packet) {
  PACKET_ZI_GUILD_RELATION* request = static_cast<PACKET_ZI_GUILD_RELATION*>(packet);
  if (GDID == request->opponentGDID) {
    return;
  }

  CIGuildInfo* guild = fn_00508(GDID);
  CIGuildInfo* opponentGuild = fn_00508(request->opponentGDID);
  if (guild == NULL || opponentGuild == NULL) {
    return;
  }

  BOOL isAlly = guild->FindAllyGuild(request->opponentGDID);
  BOOL isOpponentAlly = opponentGuild->FindAllyGuild(GDID);
  if (isAlly == TRUE || isOpponentAlly == TRUE) {
    DeleteRelatedGuild(GDID, request->opponentGDID, 0, 0);
  }

  if (guild->GetAllyCount() >= 3) {
    PACKET_IZ_GUILD_ALLY failPacket;
    failPacket.GDID = request->opponentGDID;
    failPacket.PacketType = 0x2963;
    failPacket.unknown_0006 = request->unknown_0012;
    failPacket.result = 4;
    CZsvrMgr::GetObj()->Send(zsid, sizeof(failPacket), reinterpret_cast<const char*>(&failPacket));
    return;
  }

  if (opponentGuild->GetAllyCount() >= 3) {
    PACKET_IZ_GUILD_ALLY failPacket;
    failPacket.GDID = request->opponentGDID;
    failPacket.PacketType = 0x2963;
    failPacket.unknown_0006 = request->unknown_0012;
    failPacket.result = 3;
    CZsvrMgr::GetObj()->Send(zsid, sizeof(failPacket), reinterpret_cast<const char*>(&failPacket));
    return;
  }

  GUILDALLYINFO* ally = guild->AllocGuildAllyInfo();
  if (ally == NULL) {
    return;
  }
  GUILDALLYINFO* opponentAlly = opponentGuild->AllocGuildAllyInfo();
  if (opponentAlly == NULL) {
    return;
  }

  ally->GDID = GDID;
  memcpy(ally->GuildName, opponentGuild->m_guildName, sizeof(ally->GuildName));
  ally->OpponentGDID = request->opponentGDID;
  ally->Relation = 0;
  if (g_guildInfoDB.InsertGuildAllyInfo(ally) == -1) {
    return;
  }
  guild->AddGuildAllyInfo(ally);

  opponentAlly->GDID = request->opponentGDID;
  memcpy(opponentAlly->GuildName, guild->m_guildName, sizeof(opponentAlly->GuildName));
  opponentAlly->OpponentGDID = GDID;
  opponentAlly->Relation = 0;
  if (g_guildInfoDB.InsertGuildAllyInfo(opponentAlly) == -1) {
    return;
  }
  opponentGuild->AddGuildAllyInfo(opponentAlly);

  PACKET_IZ_GUILD_ALLY allyPacket;
  allyPacket.GDID = GDID;
  allyPacket.PacketType = 0x2963;
  allyPacket.ally = *ally;
  allyPacket.unknown_0006 = request->unknown_000A;
  allyPacket.result = 2;
  guild->fn_00988(-1, sizeof(allyPacket), &allyPacket);

  allyPacket.GDID = request->opponentGDID;
  allyPacket.PacketType = 0x2963;
  allyPacket.ally = *opponentAlly;
  allyPacket.unknown_0006 = request->unknown_0012;
  allyPacket.result = 2;
  opponentGuild->fn_00988(-1, sizeof(allyPacket), &allyPacket);
}

// OFFSET: 0x0041EEAE
// FUNCTION: fn_01051
BOOL CIGuildMgr::fn_01051(unsigned long GDID) {
  CIGuildInfo* guild = fn_00508(GDID);
  if (guild == NULL) {
    return FALSE;
  }
  return guild->ReloadAllyInfo();
}

// OFFSET: 0x0041EECB
// FUNCTION: fn_01053
bool CIGuildMgr::CreateInstance() {
  if (m_cpSelf != NULL) {
    return false;
  }

  m_cpSelf = new (std::nothrow) CIGuildMgr();
  if (m_cpSelf == NULL) {
    return false;
  }

  if (!m_cpSelf->m_bOK) {
    delete m_cpSelf;
    m_cpSelf = NULL;
    return false;
  }

  return true;
}

// OFFSET: 0x0041EF35
// FUNCTION: fn_01054
void CIGuildMgr::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}

// OFFSET: 0x0041EF4D
// FUNCTION: fn_01055
void CIGuildMgr::fn_01055(int zsid, int AID, int GID) {
  unsigned long GDID = g_guildInfoDB.GetGuildId(GID);
  if (GDID == 0) {
    return;
  }

  CIGuildInfo* guild = fn_00508(GDID);
  if (guild == NULL) {
    return;
  }

  int memberExp = guild->GetMemberExp(GID);
  int memberLevel = guild->GetMemberLevel(GID);
  int memberJob = guild->GetMemberJob(GID);
  guild->UpdateMemberStatus(zsid, AID, GID, 0);
  g_guildInfoDB.UpdateGuildMember(GDID, GID, 0, memberExp, memberLevel, memberJob);
  if (guild->GetGuildMemberOnline() == 0) {
    g_guildInfoDB.UpdateGuildInfo(guild);
    fn_01056(guild, 0);
  }
}

// OFFSET: 0x0041EFFA
// FUNCTION: fn_01056
void CIGuildMgr::fn_01056(CIGuildInfo* guild, BOOL isDelete) {
  unsigned long GDID = guild->m_GDID;
  std::set<unsigned long>::iterator it = m_agitGuilds.find(GDID);
  if (it != m_agitGuilds.end()) {
    if (!isDelete) {
      return;
    }
    m_agitGuilds.erase(it);
  }

  if (isDelete != 1) {
    m_inactiveGuilds.push_back(GDID);
    guild->m_isActive = FALSE;
    if (m_inactiveGuilds.size() > 5000) {
      unsigned long oldestGDID = m_inactiveGuilds.front();
      m_inactiveGuilds.pop_front();
      DeleteGuild(oldestGDID);
    }
  } else {
    DeleteGuild(GDID);
  }
}

// OFFSET: 0x0041F087
// FUNCTION: fn_01057
void CIGuildMgr::fn_01057() {
  if (g_guildInfoDB.GetGuildAgit(m_agitGuilds)) {
    for (std::set<unsigned long>::iterator it = m_agitGuilds.begin(); it != m_agitGuilds.end(); ++it) {
      CIGuildInfo* guild = AddGuild(*it);
      if (guild != NULL) {
        guild->fn_00972(-1);
      }
    }
  }
}


// OFFSET: 0x0041F0D6
// FUNCTION: fn_01058
BOOL CIGuildMgr::fn_01058(unsigned long GDID, void* packet) {
  int isNew = 0;
  CIGuildInfo* guild = fn_00508(GDID);
  if (guild == NULL) {
    if (AddGuild(GDID) == NULL) {
      PACKET_IZ_GUILD_NAME* namePacket = (PACKET_IZ_GUILD_NAME*)packet;
      namePacket->GDID = 0;
      namePacket->PacketType = 0x2B02;
      return FALSE;
    }
    isNew = 1;
  }

  PACKET_IZ_GUILD_NAME* namePacket = (PACKET_IZ_GUILD_NAME*)packet;
  namePacket->PacketType = 0x2B02;
  namePacket->GDID = GDID;
  strcpy(namePacket->guildName, guild->m_guildName);
  namePacket->level = (unsigned char)guild->m_level;
  namePacket->exp = guild->m_exp;
  if (isNew == 1) {
    fn_01056(guild, 0);
  }
  return TRUE;
}

// OFFSET: 0x0041F15D
// FUNCTION: fn_01059
void CIGuildMgr::fn_01059() {
  while (!m_inactiveGuilds.empty()) {
    unsigned long GDID = m_inactiveGuilds.front();
    m_inactiveGuilds.pop_front();
    DeleteGuild(GDID);
  }

  for (std::map<DWORD, CGuild*>::iterator it = m_guildInfo.begin(); it != m_guildInfo.end(); ++it) {
    g_guildInfoDB.UpdateGuildInfo(static_cast<CIGuildInfo*>(it->second));
  }
}

// OFFSET: 0x0041F1BD
// FUNCTION: fn_01060
BOOL CIGuildMgr::fn_01060(unsigned long GDID) {
  CIGuildInfo* guild = fn_00508(GDID);
  if (guild == NULL) {
    return FALSE;
  }
  return guild->ReloadGuildInfo();
}

// OFFSET: 0x0041F1D7
// FUNCTION: fn_01061
void CIGuildMgr::fn_01061(unsigned long GDID) {
  CIGuildInfo* guild = fn_00508(GDID);
  if (guild != NULL) {
    g_guildInfoDB.UpdateGuildInfo(guild);
  }
}

// OFFSET: 0x0041F1F5
// FUNCTION: fn_01062
void CIGuildMgr::fn_01062(int GDID, void* packet) {
  PACKET_ZI_GUILD_RELATION* request = static_cast<PACKET_ZI_GUILD_RELATION*>(packet);
  CIGuildInfo* guild = fn_00508(GDID);
  CIGuildInfo* opponentGuild = fn_00508(request->opponentGDID);
  if (guild == NULL) {
    guild = AddGuild(GDID);
    if (guild == NULL) {
      return;
    }
  }
  if (opponentGuild == NULL) {
    opponentGuild = AddGuild(request->opponentGDID);
    if (opponentGuild == NULL) {
      return;
    }
  }

  if (guild->FindHostileGuild(request->opponentGDID)) {
    return;
  }
  if (guild->GetHostileCount() >= 3) {
    return;
  }

  GUILDALLYINFO* hostile = guild->AllocGuildAllyInfo();
  if (hostile == NULL) {
    return;
  }
  hostile->GDID = GDID;
  memcpy(hostile->GuildName, opponentGuild->m_guildName, sizeof(hostile->GuildName));
  hostile->OpponentGDID = request->opponentGDID;
  hostile->Relation = 1;
  g_guildInfoDB.InsertGuildAllyInfo(hostile);
  guild->AddGuildAllyInfo(hostile);

  PACKET_IZ_GUILD_ALLY hostilePacket;
  hostilePacket.GDID = GDID;
  hostilePacket.unknown_0006 = request->unknown_000A;
  hostilePacket.PacketType = 0x2966;
  hostilePacket.ally = *hostile;
  hostilePacket.result = 0;
  CZsvrMgr::GetObj()->SendAll(sizeof(hostilePacket), reinterpret_cast<const char*>(&hostilePacket));
}

// OFFSET: 0x0041F41D
// FUNCTION: fn_01064
bool CIGuildMgr::Init(int count) {
  return m_guildMPool.Init(count);
}

// OFFSET: 0x0041F429
// FUNCTION: fn_01065
void CIGuildMgr::fn_01065(int zsid, std::list<unsigned long>* guilds) {
  for (std::map<DWORD, CGuild*>::iterator it = m_guildInfo.begin(); it != m_guildInfo.end(); ++it) {
    CIGuildInfo* guild = static_cast<CIGuildInfo*>(it->second);
    if (m_agitGuilds.find(guild->m_GDID) != m_agitGuilds.end()) {
      guild->fn_00972(zsid);
      Sleep(5);
    } else {
      guild->DeleteZServer(zsid);
      if (guild->IsZServerExist(zsid) == 1) {
        guilds->push_back(guild->m_GDID);
      }
    }
  }
}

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

    if (!CGuildMgr::AddGuild(guild)) {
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

// OFFSET: 0x0041F58D
// FUNCTION: fn_01067
void CIGuildMgr::EnterMember(int zsid, int GID, int AID) {
  unsigned long GDID = g_guildInfoDB.GetGuildId(GID);
  if (GDID == 0) {
    return;
  }

  CIGuildInfo* guild = fn_00508(GDID);
  if (guild == NULL) {
    guild = AddGuild(GDID);
    if (guild == NULL) {
      g_guildInfoDB.DeleteGuildMInfo(GID);
      return;
    }
  } else if (!guild->m_isActive) {
    guild->m_isActive = TRUE;
    m_inactiveGuilds.remove(GDID);
    guild->fn_00981();
  }

  guild->UpdateMemberStatus(zsid, AID, GID, 1);
  guild->fn_00992(2, zsid, AID, GID, GDID, guild->m_emblemVersion);
}

// OFFSET: 0x0041F639
// FUNCTION: fn_01068
void CIGuildMgr::MakeGuild(int zsid, int AID, int GID, char* guildName) {
  guildName[23] = '\0';
  if (strlen(guildName) >= 24) {
    return;
  }

  if (g_guildInfoDB.GetGuildId(GID) != 0) {
    SendMakeGuildResult(zsid, AID, GID, 1);
    return;
  }

  CIGuildInfo* guild = m_guildMPool.Alloc();
  if (guild == NULL) {
    SendMakeGuildResult(zsid, AID, GID, 2);
    NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildmgr.cpp", 313, "Make Guild Alloc Failed");
    return;
  }

  int GDID = g_guildInfoDB.InsertGuild(GID, guildName);
  if (GDID <= 0) {
    SendMakeGuildResult(zsid, AID, GID, 2);
    NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildmgr.cpp", 321, "Get Guild ID Failed");
    fn_01056(guild, TRUE);
    return;
  }

  guild->Init();
  guild->m_GDID = GDID;
  guild->fn_02225(GID);
  guild->SetGuildName(guildName);
  g_guildInfoDB.UpdateGuildInfo(guild);
  if (!CGuildMgr::AddGuild(guild)) {
    fn_01056(guild, FALSE);
    SendMakeGuildResult(zsid, AID, GID, 2);
    return;
  }

  GUILDINFO info;
  g_guildInfoDB.GetGuildInfo(GDID, &info);
  guild->SetGuildInfo(&info);

  PACKET_IZ_GUILDINFO infoPacket;
  infoPacket.PacketType = 0x2956;
  infoPacket.info = info;
  infoPacket.GDID = GDID;
  CZsvrMgr::GetObj()->Send(zsid, sizeof(infoPacket), reinterpret_cast<const char*>(&infoPacket));

  GUILDMINFO* member = guild->AllocGuildMInfo();
  if (member == NULL) {
    return;
  }

  CUserData* character = g_userMgr.SearchUser(AID, GID);
  if (character == NULL) {
    NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildmgr.cpp", 374, "savageox : Insert Guild Member Failed");
    SendMakeGuildResult(zsid, AID, GID, 2);
    fn_01056(guild, TRUE);
    return;
  }

  member->sex = character->m_sex;
  member->head = character->m_head;
  member->headPalette = character->m_headPalette;
  member->job = character->m_job;
  member->Level = character->m_level;
  guild->InitGuildMInfo(member, AID, GDID, GID, 0, 1, character->m_level, character->m_job, character->m_head, character->m_headPalette, character->m_sex, 0);
  guild->AddGuildMInfo(member);

  PACKET_IZ_GUILD_LIST memberPacket;
  memberPacket.PacketType = 0x2957;
  memberPacket.PacketLength = sizeof(memberPacket) + sizeof(GUILDMINFO);
  memberPacket.GDID = GDID;
  memberPacket.unknown_0008 = 0;
  CZsvrMgr::GetObj()->Send(zsid, sizeof(memberPacket), reinterpret_cast<const char*>(&memberPacket));
  CZsvrMgr::GetObj()->Send(zsid, sizeof(GUILDMINFO), reinterpret_cast<const char*>(member));
  g_guildInfoDB.InsertGuildMInfo(member);

  char positions[0xC00];
  memset(positions, 0, sizeof(positions));
  GUILDMPOSITION* position = guild->AllocGuildMPosition();
  if (position == NULL) {
    NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildmgr.cpp", 414, "savageox : Make Guild Pos Failed");
    SendMakeGuildResult(zsid, AID, GID, 2);
    fn_01056(guild, TRUE);
    return;
  }

  SecureZeroMemory(position, sizeof(GUILDMPOSITION));
  position->GDID = GDID;
  position->Grade = 0;
  position->JoinRight = 1;
  position->PenaltyRight = 1;
  position->StorageRight = 1;
  position->PositionID = 0;
  fn_00309(position->PosName, sizeof(position->PosName), sizeof(position->PosName), "Master");
  position->Service = 0;
  memcpy(positions, position, sizeof(GUILDMPOSITION));
  g_guildInfoDB.InsertGuildMPosition(position);
  guild->AddGuildMPosition(position);

  for (int i = 1; i < 20; ++i) {
    position = guild->AllocGuildMPosition();
    if (position == NULL) {
      NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildmgr.cpp", 440, "savageox : Make Guild Pos Failed");
      SendMakeGuildResult(zsid, AID, GID, 2);
      fn_01056(guild, TRUE);
      return;
    }

    SecureZeroMemory(position, sizeof(GUILDMPOSITION));
    position->GDID = GDID;
    position->JoinRight = 0;
    position->PenaltyRight = 0;
    position->StorageRight = 0;
    fn_00309(position->PosName, sizeof(position->PosName), sizeof(position->PosName), "Position %d", i + 1);
    position->Service = 0;
    position->Grade = i;
    position->PositionID = i;
    memcpy_s(positions + i * sizeof(GUILDMPOSITION), sizeof(positions) - i * sizeof(GUILDMPOSITION), position, sizeof(GUILDMPOSITION));
    g_guildInfoDB.InsertGuildMPosition(position);
    guild->AddGuildMPosition(position);
  }

  PACKET_IZ_GUILD_LIST positionPacket;
  positionPacket.PacketType = 0x295A;
  positionPacket.PacketLength = sizeof(positionPacket) + 20 * sizeof(GUILDMPOSITION);
  positionPacket.GDID = GDID;
  positionPacket.unknown_0008 = 0;
  CZsvrMgr::GetObj()->Send(zsid, sizeof(positionPacket), reinterpret_cast<const char*>(&positionPacket));
  CZsvrMgr::GetObj()->Send(zsid, 20 * sizeof(GUILDMPOSITION), positions);
  g_guildInfoDB.InsertGuildNotice(GDID);
  guild->fn_00992(3, zsid, AID, GID, GDID, 0);

  PACKET_IZ_ACK_MAKE_GUILD resultPacket;
  resultPacket.PacketType = 0x295C;
  resultPacket.GID = GID;
  resultPacket.AID = AID;
  resultPacket.result = 0;
  CZsvrMgr::GetObj()->Send(zsid, sizeof(resultPacket), reinterpret_cast<const char*>(&resultPacket));
  guild->UpdateMemberStatus(zsid, AID, GID, 1);
  if (fn_01283(0)) {
    guild->fn_00971(TRUE);
  }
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

// OFFSET: 0x0041FC23
// FUNCTION: fn_01071
void CIGuildMgr::DeleteRelatedGuild(unsigned long GDID, unsigned long opponentGDID, int relation, BOOL isDeletedFromDB) {
  CIGuildInfo* guild = fn_00508(GDID);
  if (!isDeletedFromDB) {
    if (!g_guildInfoDB.DeleteGuildAllyInfo(GDID, opponentGDID, relation)) {
      return;
    }

    if (guild == NULL) {
      guild = AddGuild(GDID);
      if (guild != NULL) {
        guild->DeleteRelatedGuild(GDID, opponentGDID, relation);
      }
    }

    if (relation == 0) {
      if (!g_guildInfoDB.DeleteGuildAllyInfo(opponentGDID, GDID, 0)) {
        return;
      }

      CIGuildInfo* opponentGuild = fn_00508(opponentGDID);
      if (opponentGuild != NULL) {
        opponentGuild->DeleteRelatedGuild(opponentGDID, GDID, 0);
      }
    }
  }

  if (guild != NULL) {
    guild->DeleteRelatedGuild(GDID, opponentGDID, relation);
  }
}

// OFFSET: 0x0041FCBC
// FUNCTION: fn_01072
void CIGuildMgr::DisorganizeGuild(int zsid, unsigned long GDID, int AID, int GID) {
  CIGuildInfo* guild = fn_00508(GDID);
  if (guild == NULL) {
    guild = AddGuild(GDID);
    if (guild == NULL) {
      g_guildInfoDB.DeleteGuildMInfo(GID);
      return;
    }
  }

  if (guild->DisorganizeGuild(zsid, GDID, AID, GID) == TRUE) {
    fn_01056(guild, TRUE);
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
    for (std::map<DWORD, CGuild*>::iterator it = m_guildInfo.begin(); it != m_guildInfo.end(); ++it) {
      static_cast<CIGuildInfo*>(it->second)->fn_00977(now);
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

  std::map<DWORD, CGuild*>::iterator it = m_guildInfo.find(GDID);
  if (it != m_guildInfo.end()) {
    m_guildInfo.erase(it);
  }

  if (fn_01283(0)) {
    PACKET_IZ_DELETE_GUILD packet;
    packet.PacketType = 0x298C;
    packet.GDID = GDID;
    CZsvrMgr::GetObj()->SendAll(sizeof(packet), reinterpret_cast<const char*>(&packet));
  }
}

// OFFSET: 0x0041FE00
// FUNCTION: fn_01076
void CIGuildMgr::RequestJoinGuild(int zsid, int AID, unsigned long GID, int inviterGID, int inviterAID) {
  if (g_guildInfoDB.GetGuildId(GID) != 0) {
    PACKET_IZ_ACK_JOIN_GUILD ackPacket;
    ackPacket.answer = 0;
    ackPacket.PacketType = 0x2954;
    ackPacket.AID = inviterAID;
    CZsvrMgr::GetObj()->Send(zsid, sizeof(ackPacket), reinterpret_cast<const char*>(&ackPacket));
    return;
  }

  unsigned long GDID = g_guildInfoDB.GetGuildId(inviterGID);
  if (GDID == 0) {
    return;
  }

  CIGuildInfo* guild = fn_00508(GDID);
  if (guild == NULL) {
    guild = AddGuild(0);
    if (guild == NULL) {
      return;
    }
  }

  if (!guild->GetPosJoinRight(guild->GetGuildPosID(inviterGID))) {
    return;
  }

  int maxUserNum = guild->m_maxUserNum;
  if (guild->GetGuildMSize() >= maxUserNum) {
    PACKET_IZ_ACK_JOIN_GUILD ackPacket;
    ackPacket.answer = 3;
    ackPacket.PacketType = 0x2954;
    ackPacket.AID = inviterAID;
    CZsvrMgr::GetObj()->Send(zsid, sizeof(ackPacket), reinterpret_cast<const char*>(&ackPacket));
    return;
  }

  PACKET_IZ_REQ_JOIN_GUILD packet = {0};
  packet.PacketType = 0x2A8B;
  packet.AID = AID;
  packet.GDID = g_guildInfoDB.GetGuildId(inviterGID);
  packet.inviterAID = inviterAID;
  m_joinRequests[GID] = inviterAID;

  std::string guildName = g_guildInfoDB.fn_02623(GDID);
  memcpy_s(packet.guildName, sizeof(packet.guildName), guildName.c_str(), min(guildName.size(), sizeof(packet.guildName)));
  CZsvrMgr::GetObj()->Send(zsid, sizeof(packet), reinterpret_cast<const char*>(&packet));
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
  CZsvrMgr::GetObj()->Send(zsid, sizeof(packet), reinterpret_cast<const char*>(&packet));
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
