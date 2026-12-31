#pragma once

#include "RagnarokServer/shared/Guild/Guild.h"

#pragma pack(push, 1)
struct PACKET_IZ_ACK_JOIN_GUILD {
  /* 0000 */ short PacketType;
  /* 0002 */ int AID;
  /* 0006 */ int InviterAID;
  /* 000A */ int GDID;
  /* 000E */ char Answer;
};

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
#pragma pack(pop)

static_assert(sizeof(PACKET_IZ_ACK_JOIN_GUILD) == 0xF, "");
static_assert(sizeof(PACKET_IZ_GUILD_LIST) == 0xC, "");
