#include "RagnarokServer/InterServer/Instant_Map/InstantMapPacket.h"

#include <cstring>

#include "RagnarokServer/InterServer/ZSvr/CZsvrMgr.h"

// OFFSET: 0x00434210
// FUNCTION: fn_01741
void SendPacket_IZ_INSTANTMAP_ADD3(int in_TargetZSID, int in_ZSID, int in_MapID, int in_MapType, std::string in_MapName, bool in_bPlayerEnter) {
  PACKET_IZ_INSTANTMAP_ADD packet = {0};
  packet.PacketType = 0x2AB0;
  packet.ZSID = in_ZSID;
  packet.MapID = in_MapID;
  packet.MapType = in_MapType;
  packet.PlayerEnter = in_bPlayerEnter;
  strncpy_s(packet.MapName, in_MapName.c_str(), _TRUNCATE);
  packet.MapName[sizeof(packet.MapName) - 1] = '\0';
  CZsvrMgr::GetObj()->Send(in_TargetZSID, sizeof(packet), reinterpret_cast<const char*>(&packet));
}

// OFFSET: 0x00434294
// FUNCTION: fn_01742
void SendPacket_IZ_INSTANTMAP_CREATE_REQ(int in_ZSID, unsigned int in_ID, std::string in_MapName, int in_MapID, int in_MapType, unsigned int in_Param) {
  PACKET_IZ_INSTANTMAP_CREATE_REQ packet;
  packet.PacketType = 0x2EFF;
  packet.ID = in_ID;
  strncpy(packet.MapName, in_MapName.c_str(), sizeof(packet.MapName));
  packet.MapName[sizeof(packet.MapName) - 1] = '\0';
  packet.MapID = in_MapID;
  packet.MapType = in_MapType;
  packet.Param = in_Param;
  CZsvrMgr::GetObj()->Send(in_ZSID, sizeof(packet), reinterpret_cast<const char*>(&packet));
}

// OFFSET: 0x00434309
// FUNCTION: fn_01743
void SendPacket_IZ_INSTNATMAP_DESTROY(int in_ZSID, int in_MapID, std::string in_MapName) {
  PACKET_IZ_INSTANTMAP_DESTROY_REQ packet = {0};
  packet.PacketType = 0x29C5;
  strncpy(packet.MapName, in_MapName.c_str(), sizeof(packet.MapName));
  packet.MapName[sizeof(packet.MapName) - 1] = '\0';
  packet.MapID = in_MapID;
  CZsvrMgr::GetObj()->Send(in_ZSID, sizeof(packet), reinterpret_cast<const char*>(&packet));
}
