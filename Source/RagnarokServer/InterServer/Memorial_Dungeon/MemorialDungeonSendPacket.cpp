#include <cstring>

#include "RagnarokServer/InterServer/PartyMgr.h"
#include "RagnarokServer/InterServer/UserMgr.h"

#pragma pack(push, 1)
struct PACKET_IZ_MEMORIALDUNGEON_29D9 {
  /* 0000 */ short PacketType;
  /* 0002 */ int unknown_0002;
  /* 0006 */ unsigned long AID;
  /* 000A */ int unknown_000A;
};

struct PACKET_IZ_MEMORIALDUNGEON_29D4 {
  /* 0000 */ short PacketType;
  /* 0002 */ int unknown_0002;
  /* 0006 */ int unknown_0006;
  /* 000A */ int unknown_000A;
  /* 000E */ int unknown_000E;
};

struct PACKET_IZ_MEMORIALDUNGEON_29D2 {
  /* 0000 */ short PacketType;
  /* 0002 */ int unknown_0002;
  /* 0006 */ int unknown_0006;
  /* 000A */ short Order;
};
#pragma pack(pop)

static_assert(sizeof(PACKET_IZ_MEMORIALDUNGEON_29D9) == 0x0E, "");
static_assert(sizeof(PACKET_IZ_MEMORIALDUNGEON_29D4) == 0x12, "");
static_assert(sizeof(PACKET_IZ_MEMORIALDUNGEON_29D2) == 0x0C, "");

// OFFSET: 0x0042BFAB
// FUNCTION: fn_01482
void SendMemorialDungeonCommand(int in_ServerType, unsigned long in_AID, int in_unknown_0002, int in_unknown_000A) {
  PACKET_IZ_MEMORIALDUNGEON_29D9 packet;
  packet.PacketType = 0x29D9;
  packet.unknown_0002 = in_unknown_0002;
  packet.AID = in_AID;
  packet.unknown_000A = in_unknown_000A;
  g_userMgr.SendToZoneServer(in_ServerType, in_AID, sizeof(packet), reinterpret_cast<const char*>(&packet));
}

// OFFSET: 0x0042BFF6
// FUNCTION: fn_01483
void SendMemorialDungeonCommand(unsigned long in_AID, int in_unknown_0002, int in_unknown_000A) {
  PACKET_IZ_MEMORIALDUNGEON_29D9 packet;
  packet.PacketType = 0x29D9;
  packet.unknown_0002 = in_unknown_0002;
  packet.AID = in_AID;
  packet.unknown_000A = in_unknown_000A;
  g_userMgr.SendToZoneServer(in_AID, sizeof(packet), reinterpret_cast<const char*>(&packet));
}

// OFFSET: 0x0042C16A
// FUNCTION: fn_01485
void SendMemorialDungeonChange(int in_ServerType, unsigned long in_PartyID, int in_unknown_000A, int in_unknown_000E) {
  PACKET_IZ_MEMORIALDUNGEON_29D4 packet;
  memset(&packet, 0, sizeof(packet));
  packet.PacketType = 0x29D4;
  packet.unknown_000A = in_unknown_000A;
  packet.unknown_000E = in_unknown_000E;
  g_partyMgr.fn_00511(in_ServerType, in_PartyID, sizeof(packet), &packet);
}

// OFFSET: 0x0042C2E6
// FUNCTION: fn_01487
void SendMemorialDungeonOrder(int in_ServerType, unsigned long in_PartyID, short in_Order) {
  PACKET_IZ_MEMORIALDUNGEON_29D2 packet;
  memset(&packet, 0, sizeof(packet));
  packet.PacketType = 0x29D2;
  packet.Order = in_Order;
  g_partyMgr.fn_00511(in_ServerType, in_PartyID, sizeof(packet), &packet);
}
