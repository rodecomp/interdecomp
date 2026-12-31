#include "RagnarokServer/InterServer/Instant_Map/InstantMapPacket.h"

#include <cstring>

class CZsvrMgr {
  static CZsvrMgr* m_cpSelf;

public:
  // INLINED
  static CZsvrMgr* GetObj() {
    return m_cpSelf;
  }

  void fn_00634(int in_ZSID, short in_Length, const char* in_Buffer);
};

// OFFSET: 0x00434210
// FUNCTION: fn_01741
void fn_01741(int in_TargetZSID, int in_ZSID, int in_MapID, int in_MapType, std::string in_MapName, bool in_bPlayerEnter) {
  PACKET_IZ_INSTANTMAP_ADD packet = {0};
  packet.PacketType = 0x2AB0;
  packet.ZSID = in_ZSID;
  packet.MapID = in_MapID;
  packet.MapType = in_MapType;
  packet.PlayerEnter = in_bPlayerEnter;
  strncpy_s(packet.MapName, in_MapName.c_str(), _TRUNCATE);
  packet.MapName[sizeof(packet.MapName) - 1] = '\0';
  CZsvrMgr::GetObj()->fn_00634(in_TargetZSID, sizeof(packet), reinterpret_cast<const char*>(&packet));
}

// OFFSET: 0x00434294
// FUNCTION: fn_01742
void fn_01742(int in_ZSID, unsigned int in_ID, std::string in_MapName, int in_MapID, int in_MapType, unsigned int in_Param) {
  PACKET_IZ_INSTANTMAP_CREATE_REQ packet;
  packet.PacketType = 0x2EFF;
  packet.ID = in_ID;
  strncpy(packet.MapName, in_MapName.c_str(), sizeof(packet.MapName));
  packet.MapName[sizeof(packet.MapName) - 1] = '\0';
  packet.MapID = in_MapID;
  packet.MapType = in_MapType;
  packet.Param = in_Param;
  CZsvrMgr::GetObj()->fn_00634(in_ZSID, sizeof(packet), reinterpret_cast<const char*>(&packet));
}

// OFFSET: 0x00434309
// FUNCTION: fn_01743
void fn_01743(int in_ZSID, int in_MapID, std::string in_MapName) {
  PACKET_IZ_INSTANTMAP_DESTROY_REQ packet = {0};
  packet.PacketType = 0x29C5;
  strncpy(packet.MapName, in_MapName.c_str(), sizeof(packet.MapName));
  packet.MapName[sizeof(packet.MapName) - 1] = '\0';
  packet.MapID = in_MapID;
  CZsvrMgr::GetObj()->fn_00634(in_ZSID, sizeof(packet), reinterpret_cast<const char*>(&packet));
}
