#pragma once

#include <string>

#pragma pack(push, 1)
struct PACKET_IZ_INSTANTMAP_ADD {
  /* 0000 */ short PacketType;
  /* 0002 */ int ZSID;
  /* 0006 */ char MapName[16];
  /* 0016 */ int MapID;
  /* 001A */ int MapType;
  /* 001E */ bool PlayerEnter;
};

struct PACKET_IZ_INSTANTMAP_REMOVE {
  /* 0000 */ short PacketType;
  /* 0002 */ int ZSID;
  /* 0006 */ int MapID;
  /* 000A */ char MapName[16];
};

struct PACKET_IZ_INSTANTMAP_PLAYER_ENTER {
  /* 0000 */ short PacketType;
  /* 0002 */ int MapID;
  /* 0006 */ bool PlayerEnter;
};
struct PACKET_IZ_INSTANTMAP_CREATE_REQ {
  /* 0000 */ short PacketType;
  /* 0002 */ unsigned int ID;
  /* 0006 */ char MapName[16];
  /* 0016 */ int MapID;
  /* 001A */ int MapType;
  /* 001E */ unsigned int Param;
};

struct PACKET_IZ_INSTANTMAP_DESTROY_REQ {
  /* 0000 */ short PacketType;
  /* 0002 */ char MapName[16];
  /* 0012 */ int MapID;
};
#pragma pack(pop)

static_assert(sizeof(PACKET_IZ_INSTANTMAP_ADD) == 0x1F, "");
static_assert(sizeof(PACKET_IZ_INSTANTMAP_REMOVE) == 0x1A, "");
static_assert(sizeof(PACKET_IZ_INSTANTMAP_PLAYER_ENTER) == 0x07, "");
static_assert(sizeof(PACKET_IZ_INSTANTMAP_CREATE_REQ) == 0x22, "");
static_assert(sizeof(PACKET_IZ_INSTANTMAP_DESTROY_REQ) == 0x16, "");

void SendPacket_IZ_INSTANTMAP_ADD3(int in_TargetZSID, int in_ZSID, int in_MapID, int in_MapType, std::string in_MapName, bool in_bPlayerEnter);
void SendPacket_IZ_INSTANTMAP_CREATE_REQ(int in_ZSID, unsigned int in_ID, std::string in_MapName, int in_MapID, int in_MapType, unsigned int in_Param);
void SendPacket_IZ_INSTNATMAP_DESTROY(int in_ZSID, int in_MapID, std::string in_MapName);
