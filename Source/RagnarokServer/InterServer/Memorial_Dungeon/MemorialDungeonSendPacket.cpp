#include <cstring>
#include <malloc.h>
#include <string>

#include "RagnarokServer/InterServer/ZSvr/CZsvrMgr.h"
#include "RagnarokServer/InterServer/PartyMgr.h"
#include "RagnarokServer/InterServer/UserMgr.h"
#include "RagnarokServer/shared/NCriticalErrorLog.h"
#include "RagnarokServer/shared/NMemoryHelper.h"

#pragma pack(push, 1)
struct PACKET_IZ_MEMORIALDUNGEON_SYNC2 {
  /* 0000 */ short PacketType;
  /* 0002 */ short PacketLength;
  /* 0004 */ unsigned long PartyID;
  /* 0008 */ char PartyName[24];
  /* 0020 */ int ZSID;
  /* 0024 */ unsigned long ObjectID;
  /* 0028 */ int MemorialDungeonID;
  /* 002C */ int Event;
};

struct PACKET_IZ_MEMORIALDUNGEON_MSG2 {
  /* 0000 */ short PacketType;
  /* 0002 */ short PacketLength;
  /* 0004 */ int GID;
  /* 0008 */ int AID;
  /* 000C */ int Code;
};

struct PACKET_IZ_MEMORIALDUNGEON_SUBSCRIPTION_INFO2 {
  /* 0000 */ short PacketType;
  /* 0002 */ short PacketLength;
  /* 0004 */ int GID;
  /* 0008 */ int AID;
  /* 000C */ short Queue;
};

struct PACKET_IZ_MEMORIALDUNGEON_INFO2 {
  /* 0000 */ short PacketType;
  /* 0002 */ short PacketLength;
  /* 0004 */ int GID;
  /* 0008 */ int AID;
  /* 000C */ unsigned long DestroyDate;
  /* 0010 */ unsigned long EnterTimeOutDate;
};

struct PACKET_IZ_MEMORIALDUNGEON_COMMAND {
  /* 0000 */ short PacketType;
  /* 0002 */ int GID;
  /* 0006 */ unsigned long AID;
  /* 000A */ int Command;
};

struct PACKET_IZ_MEMORIALDUNGEON_NOTIFY {
  /* 0000 */ short PacketType;
  /* 0002 */ int GID;
  /* 0006 */ int AID;
  /* 000A */ int Type;
  /* 000E */ int EnterLimitDate;
};

struct PACKET_IZ_MEMORIALDUNGEON_SUBSCRIPTION_NOTIFY {
  /* 0000 */ short PacketType;
  /* 0002 */ int GID;
  /* 0006 */ int AID;
  /* 000A */ short Order;
};
#pragma pack(pop)

static_assert(sizeof(PACKET_IZ_MEMORIALDUNGEON_SYNC2) == 0x30, "");
static_assert(sizeof(PACKET_IZ_MEMORIALDUNGEON_MSG2) == 0x10, "");
static_assert(sizeof(PACKET_IZ_MEMORIALDUNGEON_SUBSCRIPTION_INFO2) == 0x0E, "");
static_assert(sizeof(PACKET_IZ_MEMORIALDUNGEON_INFO2) == 0x14, "");
static_assert(sizeof(PACKET_IZ_MEMORIALDUNGEON_COMMAND) == 0x0E, "");
static_assert(sizeof(PACKET_IZ_MEMORIALDUNGEON_NOTIFY) == 0x12, "");
static_assert(sizeof(PACKET_IZ_MEMORIALDUNGEON_SUBSCRIPTION_NOTIFY) == 0x0C, "");

// OFFSET: 0x0042BFAB
// FUNCTION: fn_01482
void SendMemorialDungeonCommand(int in_ServerType, unsigned long in_AID, int in_GID, int in_Command) {
  PACKET_IZ_MEMORIALDUNGEON_COMMAND packet;
  packet.PacketType = 0x29D9;
  packet.GID = in_GID;
  packet.AID = in_AID;
  packet.Command = in_Command;
  g_userMgr.SendToZoneServer(in_ServerType, in_AID, sizeof(packet), reinterpret_cast<const char*>(&packet));
}

// OFFSET: 0x0042BFF6
// FUNCTION: fn_01483
void SendMemorialDungeonCommand(unsigned long in_AID, int in_GID, int in_Command) {
  PACKET_IZ_MEMORIALDUNGEON_COMMAND packet;
  packet.PacketType = 0x29D9;
  packet.GID = in_GID;
  packet.AID = in_AID;
  packet.Command = in_Command;
  g_userMgr.SendToZoneServer(in_AID, sizeof(packet), reinterpret_cast<const char*>(&packet));
}

// OFFSET: 0x0042C16A
// FUNCTION: fn_01485
void SendMemorialDungeonChange(int in_ServerType, unsigned long in_PartyID, int in_Type, int in_EnterLimitDate) {
  PACKET_IZ_MEMORIALDUNGEON_NOTIFY packet;
  memset(&packet, 0, sizeof(packet));
  packet.PacketType = 0x29D4;
  packet.Type = in_Type;
  packet.EnterLimitDate = in_EnterLimitDate;
  g_partyMgr.Broadcast(in_ServerType, in_PartyID, sizeof(packet), &packet);
}

// OFFSET: 0x0042C2E6
// FUNCTION: fn_01487
void SendMemorialDungeonOrder(int in_ServerType, unsigned long in_PartyID, short in_Order) {
  PACKET_IZ_MEMORIALDUNGEON_SUBSCRIPTION_NOTIFY packet;
  memset(&packet, 0, sizeof(packet));
  packet.PacketType = 0x29D2;
  packet.Order = in_Order;
  g_partyMgr.Broadcast(in_ServerType, in_PartyID, sizeof(packet), &packet);
}

// OFFSET: 0x0042BE88
// FUNCTION: fn_01481
void SendPacket_IZ_MEMORIALDUNGEON_MSG2(const int in_ZSID, const unsigned long in_hPartyID, const int in_Code, const std::string in_Name) {
  const int length = sizeof(PACKET_IZ_MEMORIALDUNGEON_MSG2) + in_Name.size();
  char* buffer = static_cast<char*>(_malloca(length));
  if (buffer == NULL) {
    NCriticalErrorLog::GetObj()->WriteFmt(
        "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\memorial dungeon\\memorialdungeonsendpacket.cpp", 0x4C,
        "Stack Memory Buffer is NULL.");
    return;
  }
  NMemoryHelper helper(buffer, length);
  PACKET_IZ_MEMORIALDUNGEON_MSG2* packet =
      reinterpret_cast<PACKET_IZ_MEMORIALDUNGEON_MSG2*>(helper.Alloc(sizeof(PACKET_IZ_MEMORIALDUNGEON_MSG2)));
  packet->PacketType = 0x2A7B;
  packet->Code = in_Code;
  const int nameLength = in_Name.size();
  if (nameLength != 0) {
    char* name = helper.Alloc(nameLength);
    memcpy_s(name, nameLength, in_Name.c_str(), nameLength);
  }
  packet->PacketLength = static_cast<short>(helper.GetUsedBytes());
  g_partyMgr.BroadcastVar(in_ZSID, in_hPartyID, packet->PacketLength, packet);
  _freea(buffer);
}

// OFFSET: 0x0042C03E
// FUNCTION: fn_01484
void SendPacket_IZ_MEMORIALDUNGEON_INFO2(const int in_ZSID, const unsigned long in_hPartyID, const std::string in_Name, const unsigned long in_DestroyDate,
              const unsigned long in_EnterTimeOutDate) {
  const int length = sizeof(PACKET_IZ_MEMORIALDUNGEON_INFO2) + in_Name.size();
  char* buffer = static_cast<char*>(_malloca(length));
  if (buffer == NULL) {
    NCriticalErrorLog::GetObj()->WriteFmt(
        "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\memorial dungeon\\memorialdungeonsendpacket.cpp", 0x89,
        "Stack Memory Buffer is NULL.");
    return;
  }
  NMemoryHelper helper(buffer, length);
  PACKET_IZ_MEMORIALDUNGEON_INFO2* packet =
      reinterpret_cast<PACKET_IZ_MEMORIALDUNGEON_INFO2*>(helper.Alloc(sizeof(PACKET_IZ_MEMORIALDUNGEON_INFO2)));
  packet->PacketType = 0x2A7D;
  packet->DestroyDate = in_DestroyDate;
  packet->EnterTimeOutDate = in_EnterTimeOutDate;
  const int nameLength = in_Name.size();
  if (nameLength != 0) {
    char* name = helper.Alloc(nameLength);
    memcpy_s(name, nameLength, in_Name.c_str(), nameLength);
  }
  packet->PacketLength = static_cast<short>(helper.GetUsedBytes());
  g_partyMgr.BroadcastVar(in_ZSID, in_hPartyID, packet->PacketLength, packet);
  _freea(buffer);
}

// OFFSET: 0x0042C1C1
// FUNCTION: fn_01486
void SendPacket_IZ_MEMORIALDUNGEON_SUBSCRIPTION_INFO2(const int in_ZSID, const unsigned long in_hPartyID, const short in_Queue, const std::string in_Name) {
  const int length = sizeof(PACKET_IZ_MEMORIALDUNGEON_SUBSCRIPTION_INFO2) + in_Name.size();
  char* buffer = static_cast<char*>(_malloca(length));
  if (buffer == NULL) {
    NCriticalErrorLog::GetObj()->WriteFmt(
        "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\memorial dungeon\\memorialdungeonsendpacket.cpp", 0x6C,
        "Stack Memory Buffer is NULL.");
    return;
  }
  NMemoryHelper helper(buffer, length);
  PACKET_IZ_MEMORIALDUNGEON_SUBSCRIPTION_INFO2* packet =
      reinterpret_cast<PACKET_IZ_MEMORIALDUNGEON_SUBSCRIPTION_INFO2*>(helper.Alloc(sizeof(PACKET_IZ_MEMORIALDUNGEON_SUBSCRIPTION_INFO2)));
  packet->PacketType = 0x2A7C;
  packet->Queue = in_Queue;
  const int nameLength = in_Name.size();
  if (nameLength != 0) {
    char* name = helper.Alloc(nameLength);
    memcpy_s(name, nameLength, in_Name.c_str(), nameLength);
  }
  packet->PacketLength = static_cast<short>(helper.GetUsedBytes());
  g_partyMgr.BroadcastVar(in_ZSID, in_hPartyID, packet->PacketLength, packet);
  _freea(buffer);
}

// OFFSET: 0x0042C339
// FUNCTION: fn_01488
void SendPacket_IZ_MEMORIALDUNGEON_SYNC2(const int in_RequestZSID, const int in_TargetZSID, const unsigned long in_ObjectID, const std::string in_MemorialDungeonName,
              const unsigned long in_hPartyID, const std::string in_PartyName, const int in_ZSID, const int in_MemorialDungeonID,
              const int in_Event) {
  const int length = sizeof(PACKET_IZ_MEMORIALDUNGEON_SYNC2) + in_MemorialDungeonName.size();
  char* buffer = static_cast<char*>(_malloca(length));
  if (buffer == NULL) {
    NCriticalErrorLog::GetObj()->WriteFmt(
        "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\memorial dungeon\\memorialdungeonsendpacket.cpp", 0x1E,
        "Stack Memory Buffer is NULL.");
    return;
  }
  NMemoryHelper helper(buffer, length);
  PACKET_IZ_MEMORIALDUNGEON_SYNC2* packet =
      reinterpret_cast<PACKET_IZ_MEMORIALDUNGEON_SYNC2*>(helper.Alloc(sizeof(PACKET_IZ_MEMORIALDUNGEON_SYNC2)));
  packet->PacketType = 0x2A7A;
  packet->PartyID = in_hPartyID;
  if (!in_PartyName.empty()) {
    memcpy_s(packet->PartyName, sizeof(packet->PartyName), in_PartyName.c_str(), sizeof(packet->PartyName));
  }
  packet->ZSID = in_ZSID;
  packet->ObjectID = in_ObjectID;
  packet->MemorialDungeonID = in_MemorialDungeonID;
  packet->Event = in_Event;
  const int nameLength = in_MemorialDungeonName.size();
  if (nameLength != 0) {
    char* name = helper.Alloc(nameLength);
    memcpy_s(name, nameLength, in_MemorialDungeonName.c_str(), nameLength);
  }
  packet->PacketLength = static_cast<short>(helper.GetUsedBytes());
  if (in_TargetZSID == -1) {
    CZsvrMgr::GetObj()->SendAll(in_RequestZSID, packet->PacketLength, reinterpret_cast<const char*>(packet));
  } else {
    CZsvrMgr::GetObj()->Send(in_RequestZSID, in_TargetZSID, packet->PacketLength, reinterpret_cast<const char*>(packet));
  }
  _freea(buffer);
}
