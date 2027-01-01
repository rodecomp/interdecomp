#include <winsock2.h>
#include <windows.h>

#include "RagnarokServer/InterServer/IGuildInfo.h"
#include "RagnarokServer/InterServer/IGuildInfoDB.h"
#include "RagnarokServer/InterServer/IGuildInfoPacketDispatcher.h"
#include "RagnarokServer/InterServer/ZSvr/CZsvrMgr.h"

#pragma pack(push, 1)
struct PACKET_ZI_CHANGE_GUILD_MAXUSERNUM {
  /* 0000 */ short PacketType;
  /* 0002 */ int GDID;
  /* 0006 */ int MaxUserNum;
};

struct PACKET_ZI_GUILD_CHAT {
  /* 0000 */ short PacketType;
  /* 0002 */ unsigned short PacketLength;
  /* 0004 */ int GDID;
  /* 0008 */ char Text[1];
};

struct PACKET_ZI_ACK_JOIN_GUILD {
  /* 0000 */ short PacketType;
  /* 0002 */ int GDID;
  /* 0006 */ int AID;
  /* 000A */ int GID;
  /* 000E */ unsigned char Answer;
};

struct PACKET_IZ_CHANGE_GUILD_MAXUSERNUM {
  /* 0000 */ short PacketType;
  /* 0002 */ int GDID;
  /* 0006 */ int MaxUserNum;
};

struct PACKET_IZ_GUILD_CHAT {
  /* 0000 */ short PacketType;
  /* 0002 */ unsigned short PacketLength;
  /* 0004 */ int GDID;
};
#pragma pack(pop)

// OFFSET: 0x00418FC2
// FUNCTION: fn_00922
CIGuildInfoPacketDispatcher::CIGuildInfoPacketDispatcher() {
}

// OFFSET: 0x00418FCB
// FUNCTION: fn_00923
CIGuildInfoPacketDispatcher::~CIGuildInfoPacketDispatcher() {
}

// OFFSET: 0x00418FF4
// FUNCTION: fn_00925
int CIGuildInfoPacketDispatcher::DispatchPacket(int zsid, unsigned long GDID, short packetType, unsigned short length, char* buffer) {
  switch (packetType) {
  case 0x296D:
    OnGuildExp(GDID, packetType, length, buffer);
    break;
  case 0x2942:
    OnChangeMemberPosition(GDID, packetType, length, buffer);
    break;
  case 0x2946:
    OnLeaveGuild(zsid, GDID, packetType, length, buffer);
    break;
  case 0x294C:
    OnChangePositionInfo(GDID, packetType, length, buffer);
    break;
  case 0x295F:
    OnGuildNotice(GDID, packetType, length, buffer);
    break;
  case 0x296B:
    OnGuildChat(zsid, GDID, packetType, length, buffer);
    break;
  case 0x2976:
    OnChangeGuildMoney(GDID, packetType, length, buffer);
    break;
  case 0x2985:
    OnGuildSkill(GDID, packetType, length, buffer);
    break;
  case 0x298A:
    OnChangeMaxUserNum(GDID, packetType, length, buffer);
    break;
  case 0x2948:
  case 0x2A21:
    OnBanGuild(zsid, GDID, packetType, length, buffer);
    break;
  case 0x2A8C:
    OnReqJoinGuild(buffer);
    break;
  case 0x2953:
  case 0x2A23:
  case 0x2EF9:
    OnAckJoinGuild(zsid, GDID, packetType, length, buffer);
    break;
  case 0x2947:
  case 0x2A22:
    break;
  }

  return -1;
}

// OFFSET: 0x0041915A
// FUNCTION: fn_00926
void CIGuildInfoPacketDispatcher::OnGuildExp(unsigned long GDID, short packetType, unsigned short length, char* buffer) {
  m_guildInfo->OnAddExp(reinterpret_cast<PACKET_ZI_GUILD_EXP*>(buffer));
}

// OFFSET: 0x0041916C
// FUNCTION: fn_00927
void CIGuildInfoPacketDispatcher::OnChangeMaxUserNum(unsigned long GDID, short packetType, unsigned short length, char* buffer) {
  PACKET_ZI_CHANGE_GUILD_MAXUSERNUM* packet = reinterpret_cast<PACKET_ZI_CHANGE_GUILD_MAXUSERNUM*>(buffer);
  int maxUserNum = m_guildInfo->m_maxUserNum;
  m_guildInfo->m_maxUserNum = packet->MaxUserNum;
  if (g_guildInfoDB.UpdateGuildInfo(m_guildInfo) == -1) {
    m_guildInfo->m_maxUserNum = maxUserNum;
    m_guildInfo->SendGuildInfo(-1);
  } else {
    PACKET_IZ_CHANGE_GUILD_MAXUSERNUM sendPacket;
    sendPacket.GDID = m_guildInfo->m_GDID;
    sendPacket.MaxUserNum = packet->MaxUserNum;
    sendPacket.PacketType = 0x298B;
    m_guildInfo->SendPacket(-1, sizeof(sendPacket), &sendPacket);
  }
}

// OFFSET: 0x004191E6
// FUNCTION: fn_00928
void CIGuildInfoPacketDispatcher::OnGuildChat(int zsid, unsigned long GDID, short packetType, unsigned short length, char* buffer) {
  PACKET_ZI_GUILD_CHAT* packet = reinterpret_cast<PACKET_ZI_GUILD_CHAT*>(buffer);
  int size = packet->PacketLength - sizeof(PACKET_IZ_GUILD_CHAT);

  PACKET_IZ_GUILD_CHAT sendPacket;
  sendPacket.GDID = packet->GDID;
  sendPacket.PacketLength = size + sizeof(sendPacket);
  sendPacket.PacketType = 0x296C;
  CZsvrMgr::GetObj()->SendAll(sizeof(sendPacket), reinterpret_cast<const char*>(&sendPacket));
  CZsvrMgr::GetObj()->SendAll(size, packet->Text);
}

// OFFSET: 0x00419239
// FUNCTION: fn_00929
void CIGuildInfoPacketDispatcher::OnGuildNotice(unsigned long GDID, short packetType, unsigned short length, char* buffer) {
  m_guildInfo->UpdateNotice(reinterpret_cast<PACKET_ZI_GUILD_NOTICE*>(buffer));
}

// OFFSET: 0x0041924B
// FUNCTION: fn_00930
void CIGuildInfoPacketDispatcher::OnGuildSkill(unsigned long GDID, short packetType, unsigned short length, char* buffer) {
  m_guildInfo->UpdateSkillInfo(reinterpret_cast<PACKET_ZI_GUILD_SKILL*>(buffer));
}

// OFFSET: 0x0041925D
// FUNCTION: fn_00931
void CIGuildInfoPacketDispatcher::OnAckJoinGuild(int zsid, unsigned long GDID, short packetType, unsigned short length, char* buffer) {
  PACKET_ZI_ACK_JOIN_GUILD* packet = reinterpret_cast<PACKET_ZI_ACK_JOIN_GUILD*>(buffer);
  m_guildInfo->AckJoinGuild(zsid, packet->GID, packet->AID, packet->Answer);
}

// OFFSET: 0x0041927D
// FUNCTION: fn_00932
void CIGuildInfoPacketDispatcher::OnBanGuild(int zsid, unsigned long GDID, short packetType, unsigned short length, char* buffer) {
  m_guildInfo->BanMember(reinterpret_cast<PACKET_ZI_REQ_BAN_GUILD*>(buffer));
}

// OFFSET: 0x0041928F
// FUNCTION: fn_00933
void CIGuildInfoPacketDispatcher::OnChangeMemberPosition(unsigned long GDID, short packetType, unsigned short length, char* buffer) {
  m_guildInfo->ChangeMemberPosition(reinterpret_cast<PACKET_ZI_REQ_CHANGE_MEMBERPOS*>(buffer), length);
}

// OFFSET: 0x004192A4
// FUNCTION: fn_00934
void CIGuildInfoPacketDispatcher::OnChangePositionInfo(unsigned long GDID, short packetType, unsigned short length, char* buffer) {
  m_guildInfo->ChangePositionInfo(reinterpret_cast<PACKET_ZI_REQ_CHANGE_POSITIONINFO*>(buffer), length);
}

// OFFSET: 0x004192B9
// FUNCTION: fn_00935
void CIGuildInfoPacketDispatcher::OnLeaveGuild(int zsid, unsigned long GDID, short packetType, unsigned short length, char* buffer) {
  m_guildInfo->LeaveMember(zsid, reinterpret_cast<PACKET_ZI_REQ_LEAVE_GUILD*>(buffer));
}

// OFFSET: 0x004192CE
// FUNCTION: fn_00936
void CIGuildInfoPacketDispatcher::OnChangeGuildMoney(unsigned long GDID, short packetType, unsigned short length, char* buffer) {
  m_guildInfo->ChangeMoney(reinterpret_cast<PACKET_ZI_CHANGE_GUILD_MONEY*>(buffer));
}

// OFFSET: 0x004192E0
// FUNCTION: fn_00937
void CIGuildInfoPacketDispatcher::OnReqJoinGuild(char* buffer) {
  m_guildInfo->AddJoinRequest(reinterpret_cast<PACKET_ZI_REQ_JOIN_GUILD*>(buffer));
}
