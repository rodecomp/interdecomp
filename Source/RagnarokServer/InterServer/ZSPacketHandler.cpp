#include <windows.h>

#include "RagnarokServer/NetLib/PacketQueue.h"
#include "RagnarokServer/shared/NCriticalErrorLog.h"

#pragma pack(push, 1)
struct PACKET_ZS_00684 {
  /* 0000 */ short header;
  /* 0002 */ char unknown_0002[8];
};

struct PACKET_ZS_00687 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long GDID;
  /* 0006 */ int unknown_0006;
  /* 000A */ int unknown_000A;
};

struct PACKET_ZS_00689 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long GDID;
  /* 0006 */ int unknown_0006;
  /* 000A */ int unknown_000A;
};

struct PACKET_ZS_00693 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long unknown_0002;
  /* 0006 */ unsigned long unknown_0006;
  /* 000A */ unsigned long unknown_000A;
};

struct PACKET_ZS_00694 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long unknown_0002;
  /* 0006 */ unsigned long unknown_0006;
  /* 000A */ int unknown_000A;
};

struct PACKET_ZS_00699 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long unknown_0002;
  /* 0006 */ unsigned long unknown_0006;
  /* 000A */ char unknown_000A[24];
};

struct PACKET_ZS_00705 {
  /* 0000 */ short header;
  /* 0002 */ int unknown_0002;
  /* 0006 */ unsigned long unknown_0006;
  /* 000A */ unsigned long unknown_000A[6];
};

struct PACKET_ZS_00709 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long unknown_0002;
  /* 0006 */ int unknown_0006;
  /* 000A */ int unknown_000A;
  /* 000E */ char unknown_000E[40];
};

struct PACKET_ZS_00712 {
  /* 0000 */ short header;
  /* 0002 */ int unknown_0002;
  /* 0006 */ int unknown_0006;
  /* 000A */ int unknown_000A;
  /* 000E */ unsigned long unknown_000E;
};

struct PACKET_ZS_00725 {
  /* 0000 */ short header;
  /* 0002 */ char unknown_0002[4];
};

struct PACKET_ZS_00734 {
  /* 0000 */ short header;
  /* 0002 */ unsigned short length;
  /* 0004 */ int unknown_0004;
  /* 0008 */ unsigned long GDID;
  /* 000C */ char unknown_000C[1];
};

struct PACKET_ZS_00735 {
  /* 0000 */ short header;
  /* 0002 */ int unknown_0002;
  /* 0006 */ int unknown_0006;
};

struct PACKET_ZS_00736 {
  /* 0000 */ short header;
  /* 0002 */ int unknown_0002;
  /* 0006 */ char unknown_0006;
};

struct PACKET_ZS_00737 {
  /* 0000 */ short header;
  /* 0002 */ int unknown_0002;
};

struct PACKET_ZS_00747 {
  /* 0000 */ short header;
  /* 0002 */ int unknown_0002;
  /* 0006 */ char unknown_0006;
};

struct PACKET_ZS_HEADER {
  /* 0000 */ short header;
};
#pragma pack(pop)

class CIGuildInfo {
public:
  void fn_00447(int unknown1, int unknown2);
  void fn_00448(int unknown1, int length, char* buffer);
  void fn_00456(int unknown1, char unknown2);
};

class CIGuildMgr {
  static CIGuildMgr* m_cpSelf;

public:
  /* 0000 */ char unknown_0000[0x4C];

  // INLINED
  static CIGuildMgr* GetObj() {
    return m_cpSelf;
  }

  CIGuildInfo* fn_00508(unsigned long GDID);
  void fn_00494(unsigned long unknown1, unsigned long unknown2, char* unknown3);
  void fn_01068(int zsid, unsigned long unknown1, int unknown2, unsigned long* unknown3);
  void fn_01071(unsigned long unknown1, unsigned long unknown2, int unknown3, int unknown4);
  void fn_01072(int zsid, unsigned long unknown1, int unknown2, int unknown3);
  void fn_01076(int zsid, int unknown1, unsigned long unknown2, int unknown3, int unknown4);
};

// GLOBAL: gl_00123
CIGuildMgr g_iGuildMgr;

class CZSObject2f8c {
public:
  /* 0000 */ char unknown_0000[0x40];

  void fn_01337(unsigned long unknown1, unsigned long unknown2, unsigned long unknown3);
};

// GLOBAL: gl_00124
CZSObject2f8c g_zsObject2f8c;

class CZsvrMgr {
  static CZsvrMgr* m_cpSelf;

public:
  // INLINED
  static CZsvrMgr* GetObj() {
    return m_cpSelf;
  }

  virtual ~CZsvrMgr();

  void fn_00622(short length, void* buffer);
  void fn_00634(int zsid, short length, const char* data);
};

class CZClient {
public:
  /* 0000 */ char unknown_0000[0x38];
  /* 0038 */ int m_zsid;
  /* 003C */ char unknown_003C[0x44];
  /* 0080 */ int m_unknown0080;
};

class CPacketHandler {
public:
  /* 0004 */ CPacketQueue* m_recvQueue;

  virtual int OnProcess() = 0;
  virtual int OnRecvHook(int length, char* data) = 0;
  virtual void OnRecvOverflow(int length) = 0;
  virtual void OnRecv(int length) = 0;
  virtual void OnClose();
  virtual void OnCloseByReason(int reason);
  virtual void SetLastError(int error) = 0;
  virtual void AddSendBytes(int length) = 0;
  virtual void SetQueue(CPacketQueue* queue) = 0;
};

class CZPacketHandler : public CPacketHandler {
public:
  /* 0008 */ CZClient* m_client;

  void fn_00684(int length);
  void fn_00687(int length);
  void fn_00689(int length);
  void fn_00692();
  void fn_00693(int length);
  void fn_00694(int length);
  void fn_00695(int length);
  void fn_00699(int length);
  void fn_00705(int length);
  void fn_00709(int length);
  void fn_00712(int length);
  void fn_00716(int length);
  void fn_00725(int length);
  void fn_00726(char* packet);
  void fn_00732(char* packet);
  void fn_00734(const PACKET_ZS_00734* packet);
  void fn_00735(const PACKET_ZS_00735* packet);
  void fn_00736(const PACKET_ZS_00736* packet);
  void fn_00737(const PACKET_ZS_00737* packet);
  void fn_00747(const PACKET_ZS_00747* packet);
};

// OFFSET: 0x00410FA8
// FUNCTION: fn_00684
void CZPacketHandler::fn_00684(int length) {
  PACKET_ZS_00684 packet;
  m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
}

// OFFSET: 0x004110A4
// FUNCTION: fn_00687
void CZPacketHandler::fn_00687(int length) {
  PACKET_ZS_00687 packet;
  m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
  CIGuildInfo* guild = g_iGuildMgr.fn_00508(packet.GDID);
  if (guild != NULL) {
    guild->fn_00456(packet.unknown_000A, 1);
  }
}

// OFFSET: 0x00411157
// FUNCTION: fn_00689
void CZPacketHandler::fn_00689(int length) {
  PACKET_ZS_00689 packet;
  m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
  CIGuildInfo* guild = g_iGuildMgr.fn_00508(packet.GDID);
  if (guild != NULL) {
    guild->fn_00447(packet.unknown_0006, packet.unknown_000A);
  }
}

// OFFSET: 0x00411279
// FUNCTION: fn_00692
void CZPacketHandler::fn_00692() {
  PACKET_ZS_HEADER packet;
  packet.header = 0x29C9;
  m_recvQueue->resetANDinsert(sizeof(packet), reinterpret_cast<const char*>(&packet));
}

// OFFSET: 0x00411296
// FUNCTION: fn_00693
void CZPacketHandler::fn_00693(int length) {
  PACKET_ZS_00693 packet;
  m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
  g_zsObject2f8c.fn_01337(packet.unknown_0002, packet.unknown_0006, packet.unknown_000A);
}

// OFFSET: 0x004112D5
// FUNCTION: fn_00694
void CZPacketHandler::fn_00694(int length) {
  PACKET_ZS_00694 packet;
  m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
  CIGuildMgr::GetObj()->fn_01071(packet.unknown_0002, packet.unknown_0006, packet.unknown_000A, 0);
}

// OFFSET: 0x00411317
// FUNCTION: fn_00695
void CZPacketHandler::fn_00695(int length) {
  PACKET_ZS_HEADER packet;
  m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
  PACKET_ZS_HEADER sendPacket = packet;
  sendPacket.header = 0x292F;
  CZsvrMgr::GetObj()->fn_00622(sizeof(sendPacket), &sendPacket);
}

// OFFSET: 0x00411516
// FUNCTION: fn_00699
void CZPacketHandler::fn_00699(int length) {
  PACKET_ZS_00699 packet;
  m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
  g_iGuildMgr.fn_00494(packet.unknown_0002, packet.unknown_0006, packet.unknown_000A);
}

// OFFSET: 0x004119FC
// FUNCTION: fn_00705
void CZPacketHandler::fn_00705(int length) {
  PACKET_ZS_00705 packet;
  m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
  CIGuildMgr::GetObj()->fn_01068(m_client->m_zsid, packet.unknown_0006, packet.unknown_0002, packet.unknown_000A);
}

// OFFSET: 0x00411D32
// FUNCTION: fn_00709
void CZPacketHandler::fn_00709(int length) {
  PACKET_ZS_00709 packet;
  m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
  CIGuildMgr::GetObj()->fn_01072(m_client->m_zsid, packet.unknown_0002, packet.unknown_0006, packet.unknown_000A);
}

// OFFSET: 0x00411ED6
// FUNCTION: fn_00712
void CZPacketHandler::fn_00712(int length) {
  PACKET_ZS_00712 packet;
  m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
  CIGuildMgr::GetObj()->fn_01076(m_client->m_zsid, packet.unknown_0002, packet.unknown_000E, packet.unknown_0006, packet.unknown_000A);
}

// OFFSET: 0x00412078
// FUNCTION: fn_00716
void CZPacketHandler::fn_00716(int length) {
  struct Packet {
    int unknown_0000;
    int unknown_0004;
  } packet;
  m_recvQueue->GetData(length, reinterpret_cast<char*>(&packet));
}

// OFFSET: 0x00412769
// FUNCTION: fn_00725
void CZPacketHandler::fn_00725(int length) {
  struct Packet {
    int unknown_0000;
    int unknown_0004;
  } packet;
  m_recvQueue->GetData(6, reinterpret_cast<char*>(&packet));
  NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\zspackethandler.cpp", 1673,
                                        "ZoneProcess Connected:%d", m_client->m_zsid);
}

// OFFSET: 0x004127A7
// FUNCTION: fn_00726
void CZPacketHandler::fn_00726(char* packet) {
  *reinterpret_cast<short*>(packet) = 0x2F0A;
  CZsvrMgr::GetObj()->fn_00622(0x20, packet);
}



// OFFSET: 0x00412CC0
// FUNCTION: fn_00735
void CZPacketHandler::fn_00735(const PACKET_ZS_00735* packet) {
  PACKET_ZS_00735 sendPacket;
  sendPacket.header = 0x2F18;
  sendPacket.unknown_0002 = packet->unknown_0002;
  sendPacket.unknown_0006 = packet->unknown_0006;
  CZsvrMgr::GetObj()->fn_00622(sizeof(sendPacket), &sendPacket);
}

// OFFSET: 0x00412D07
// FUNCTION: fn_00736
void CZPacketHandler::fn_00736(const PACKET_ZS_00736* packet) {
  PACKET_ZS_00736 sendPacket;
  sendPacket.header = 0x2AE7;
  sendPacket.unknown_0002 = packet->unknown_0002;
  sendPacket.unknown_0006 = packet->unknown_0006;
  CZsvrMgr::GetObj()->fn_00622(sizeof(sendPacket), &sendPacket);
}

// OFFSET: 0x00412D39
// FUNCTION: fn_00737
void CZPacketHandler::fn_00737(const PACKET_ZS_00737* packet) {
  PACKET_ZS_00737 sendPacket;
  sendPacket.header = 0x2F1A;
  sendPacket.unknown_0002 = packet->unknown_0002;
  CZsvrMgr::GetObj()->fn_00622(sizeof(sendPacket), &sendPacket);
}

