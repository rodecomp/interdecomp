#include <cstring>
#include <malloc.h>
#include <string>

#include "RagnarokServer/InterServer/ZSvr/CZsvrMgr.h"
#include "RagnarokServer/InterServer/PartyMgr.h"
#include "RagnarokServer/InterServer/UserMgr.h"
#include "RagnarokServer/shared/NCriticalErrorLog.h"
#include "RagnarokServer/shared/NMemoryHelper.h"

class CZSUnknown681 {
public:
  /* 0000 */ char unknown_0000[8];
  /* 0008 */ int m_unknown0008;
  /* 000C */ char unknown_000C[4];
  /* 0010 */ __int64 m_unknown0010;
  /* 0018 */ __int64 m_unknown0018;

  int Get(__int64 unknown1);
};

#pragma pack(push, 1)
struct PACKET_IZ_MEMORIALDUNGEON_2A7A {
  /* 0000 */ short PacketType;
  /* 0002 */ short PacketLength;
  /* 0004 */ unsigned long PartyID;
  /* 0008 */ char PartyName[24];
  /* 0020 */ int ZSID;
  /* 0024 */ unsigned long ObjectID;
  /* 0028 */ int MemorialDungeonID;
  /* 002C */ int unknown_002C;
};

struct PACKET_IZ_MEMORIALDUNGEON_2A7B {
  /* 0000 */ short PacketType;
  /* 0002 */ short PacketLength;
  /* 0004 */ int unknown_0004;
  /* 0008 */ int unknown_0008;
  /* 000C */ int Code;
};

struct PACKET_IZ_MEMORIALDUNGEON_2A7C {
  /* 0000 */ short PacketType;
  /* 0002 */ short PacketLength;
  /* 0004 */ int unknown_0004;
  /* 0008 */ int unknown_0008;
  /* 000C */ short Queue;
};

struct PACKET_IZ_MEMORIALDUNGEON_2A7D {
  /* 0000 */ short PacketType;
  /* 0002 */ short PacketLength;
  /* 0004 */ int unknown_0004;
  /* 0008 */ int unknown_0008;
  /* 000C */ unsigned long unknown_000C;
  /* 0010 */ unsigned long unknown_0010;
};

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

static_assert(sizeof(PACKET_IZ_MEMORIALDUNGEON_2A7A) == 0x30, "");
static_assert(sizeof(PACKET_IZ_MEMORIALDUNGEON_2A7B) == 0x10, "");
static_assert(sizeof(PACKET_IZ_MEMORIALDUNGEON_2A7C) == 0x0E, "");
static_assert(sizeof(PACKET_IZ_MEMORIALDUNGEON_2A7D) == 0x14, "");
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
  g_partyMgr.Broadcast(in_ServerType, in_PartyID, sizeof(packet), &packet);
}

// OFFSET: 0x0042C2E6
// FUNCTION: fn_01487
void SendMemorialDungeonOrder(int in_ServerType, unsigned long in_PartyID, short in_Order) {
  PACKET_IZ_MEMORIALDUNGEON_29D2 packet;
  memset(&packet, 0, sizeof(packet));
  packet.PacketType = 0x29D2;
  packet.Order = in_Order;
  g_partyMgr.Broadcast(in_ServerType, in_PartyID, sizeof(packet), &packet);
}

// OFFSET: 0x0042BE88
// FUNCTION: fn_01481
void SendPacket_IZ_MEMORIALDUNGEON_MSG2(const int in_ZSID, const unsigned long in_hPartyID, const int in_Code, const std::string in_Name) {
  const int length = sizeof(PACKET_IZ_MEMORIALDUNGEON_2A7B) + in_Name.size();
  char* buffer = static_cast<char*>(_malloca(length));
  if (buffer == NULL) {
    NCriticalErrorLog::GetObj()->WriteFmt(
        "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\memorial dungeon\\memorialdungeonsendpacket.cpp", 0x4C,
        "Stack Memory Buffer is NULL.");
    return;
  }
  NMemoryHelper helper(buffer, length);
  PACKET_IZ_MEMORIALDUNGEON_2A7B* packet =
      reinterpret_cast<PACKET_IZ_MEMORIALDUNGEON_2A7B*>(reinterpret_cast<CZSUnknown681*>(&helper)->Get(sizeof(PACKET_IZ_MEMORIALDUNGEON_2A7B)));
  packet->PacketType = 0x2A7B;
  packet->Code = in_Code;
  const int nameLength = in_Name.size();
  if (nameLength != 0) {
    char* name = reinterpret_cast<char*>(reinterpret_cast<CZSUnknown681*>(&helper)->Get(nameLength));
    memcpy_s(name, nameLength, in_Name.c_str(), nameLength);
  }
  packet->PacketLength = static_cast<short>(helper.m_AllocatedSize);
  const short& sendLength = packet->PacketLength;
  g_partyMgr.BroadcastVar(in_ZSID, in_hPartyID, sendLength, packet);
  _freea(buffer);
}

// OFFSET: 0x0042C03E
// FUNCTION: fn_01484
void SendPacket_IZ_MEMORIALDUNGEON_INFO2(const int in_ZSID, const unsigned long in_hPartyID, const std::string in_Name, const unsigned long in_Value1,
              const unsigned long in_Value2) {
  const int length = sizeof(PACKET_IZ_MEMORIALDUNGEON_2A7D) + in_Name.size();
  char* buffer = static_cast<char*>(_malloca(length));
  if (buffer == NULL) {
    NCriticalErrorLog::GetObj()->WriteFmt(
        "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\memorial dungeon\\memorialdungeonsendpacket.cpp", 0x89,
        "Stack Memory Buffer is NULL.");
    return;
  }
  NMemoryHelper helper(buffer, length);
  PACKET_IZ_MEMORIALDUNGEON_2A7D* packet =
      reinterpret_cast<PACKET_IZ_MEMORIALDUNGEON_2A7D*>(reinterpret_cast<CZSUnknown681*>(&helper)->Get(sizeof(PACKET_IZ_MEMORIALDUNGEON_2A7D)));
  packet->PacketType = 0x2A7D;
  packet->unknown_000C = in_Value1;
  packet->unknown_0010 = in_Value2;
  const int nameLength = in_Name.size();
  if (nameLength != 0) {
    char* name = reinterpret_cast<char*>(reinterpret_cast<CZSUnknown681*>(&helper)->Get(nameLength));
    memcpy_s(name, nameLength, in_Name.c_str(), nameLength);
  }
  packet->PacketLength = static_cast<short>(helper.m_AllocatedSize);
  const short& sendLength = packet->PacketLength;
  g_partyMgr.BroadcastVar(in_ZSID, in_hPartyID, sendLength, packet);
  _freea(buffer);
}

// OFFSET: 0x0042C1C1
// FUNCTION: fn_01486
void SendPacket_IZ_MEMORIALDUNGEON_SUBSCRIPTION_INFO2(const int in_ZSID, const unsigned long in_hPartyID, const short in_Queue, const std::string in_Name) {
  const int length = sizeof(PACKET_IZ_MEMORIALDUNGEON_2A7C) + in_Name.size();
  char* buffer = static_cast<char*>(_malloca(length));
  if (buffer == NULL) {
    NCriticalErrorLog::GetObj()->WriteFmt(
        "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\memorial dungeon\\memorialdungeonsendpacket.cpp", 0x6C,
        "Stack Memory Buffer is NULL.");
    return;
  }
  NMemoryHelper helper(buffer, length);
  PACKET_IZ_MEMORIALDUNGEON_2A7C* packet =
      reinterpret_cast<PACKET_IZ_MEMORIALDUNGEON_2A7C*>(reinterpret_cast<CZSUnknown681*>(&helper)->Get(sizeof(PACKET_IZ_MEMORIALDUNGEON_2A7C)));
  packet->PacketType = 0x2A7C;
  packet->Queue = in_Queue;
  const int nameLength = in_Name.size();
  if (nameLength != 0) {
    char* name = reinterpret_cast<char*>(reinterpret_cast<CZSUnknown681*>(&helper)->Get(nameLength));
    memcpy_s(name, nameLength, in_Name.c_str(), nameLength);
  }
  packet->PacketLength = static_cast<short>(helper.m_AllocatedSize);
  const short& sendLength = packet->PacketLength;
  g_partyMgr.BroadcastVar(in_ZSID, in_hPartyID, sendLength, packet);
  _freea(buffer);
}

// OFFSET: 0x0042C339
// FUNCTION: fn_01488
void SendPacket_IZ_MEMORIALDUNGEON_SYNC2(const int in_RequestZSID, const int in_TargetZSID, const unsigned long in_ObjectID, const std::string in_MemorialDungeonName,
              const unsigned long in_hPartyID, const std::string in_PartyName, const int in_ZSID, const int in_MemorialDungeonID,
              const int in_Value) {
  const int length = sizeof(PACKET_IZ_MEMORIALDUNGEON_2A7A) + in_MemorialDungeonName.size();
  char* buffer = static_cast<char*>(_malloca(length));
  if (buffer == NULL) {
    NCriticalErrorLog::GetObj()->WriteFmt(
        "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\memorial dungeon\\memorialdungeonsendpacket.cpp", 0x1E,
        "Stack Memory Buffer is NULL.");
    return;
  }
  NMemoryHelper helper(buffer, length);
  PACKET_IZ_MEMORIALDUNGEON_2A7A* packet =
      reinterpret_cast<PACKET_IZ_MEMORIALDUNGEON_2A7A*>(reinterpret_cast<CZSUnknown681*>(&helper)->Get(sizeof(PACKET_IZ_MEMORIALDUNGEON_2A7A)));
  packet->PacketType = 0x2A7A;
  packet->PartyID = in_hPartyID;
  if (!in_PartyName.empty()) {
    memcpy_s(packet->PartyName, sizeof(packet->PartyName), in_PartyName.c_str(), sizeof(packet->PartyName));
  }
  packet->ZSID = in_ZSID;
  packet->ObjectID = in_ObjectID;
  packet->MemorialDungeonID = in_MemorialDungeonID;
  packet->unknown_002C = in_Value;
  const int nameLength = in_MemorialDungeonName.size();
  if (nameLength != 0) {
    char* name = reinterpret_cast<char*>(reinterpret_cast<CZSUnknown681*>(&helper)->Get(nameLength));
    memcpy_s(name, nameLength, in_MemorialDungeonName.c_str(), nameLength);
  }
  packet->PacketLength = static_cast<short>(helper.m_AllocatedSize);
  const short& sendLength = packet->PacketLength;
  if (in_TargetZSID == -1) {
    CZsvrMgr::GetObj()->SendAll(in_RequestZSID, sendLength, reinterpret_cast<const char*>(packet));
  } else {
    CZsvrMgr::GetObj()->Send(in_RequestZSID, in_TargetZSID, sendLength, reinterpret_cast<const char*>(packet));
  }
  _freea(buffer);
}
