#include <windows.h>
#include <cstring>
#include <new>
#include <string>

#include "RagnarokServer/NetLib/PacketQueue.h"
#include "RagnarokServer/shared/NCriticalErrorLog.h"
#include "RagnarokServer/shared/N3MessageMgr.h"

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


struct PACKET_ZS_00688 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long GDID;
  /* 0006 */ int unknown_0006;
  /* 000A */ int unknown_000A;
};

struct PACKET_ZS_00690 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long unknown_0002;
  /* 0006 */ unsigned long unknown_0006;
  /* 000A */ char unknown_000A[16];
};

struct PACKET_ZS_00707 {
  /* 0000 */ short header;
  /* 0002 */ short unknown_0002;
  /* 0004 */ unsigned long AID;
};

struct PACKET_ZS_00713 {
  /* 0000 */ short header;
  /* 0002 */ int unknown_0002;
};

struct PACKET_ZS_00714 {
  /* 0000 */ short header;
  /* 0002 */ char unknown_0002[52];
};

struct PACKET_ZS_00718 {
  /* 0000 */ short header;
  /* 0002 */ int unknown_0002;
  /* 0006 */ short unknown_0006;
  /* 0008 */ char unknown_0008[16];
};

struct PACKET_ZS_00719 {
  /* 0000 */ short header;
  /* 0002 */ int unknown_0002;
  /* 0006 */ char unknown_0006[36];
};

struct PACKET_ZS_00720 {
  /* 0000 */ short header;
  /* 0002 */ int unknown_0002;
  /* 0006 */ char unknown_0006[20];
};

struct PACKET_ZS_00724 {
  /* 0000 */ short header;
  /* 0002 */ short unknown_0002;
  /* 0004 */ int unknown_0004;
  /* 0008 */ int unknown_0008;
  /* 000C */ char unknown_000C[24];
};

struct PACKET_ZS_00739 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long GID;
  /* 0006 */ int unknown_0006;
  /* 000A */ char unknown_000A[24];
};

struct PACKET_ZS_00748 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long unknown_0002;
  /* 0006 */ char unknown_0006[16];
  /* 0016 */ int unknown_0016;
  /* 001A */ unsigned char unknown_001A;
};

struct PACKET_ZS_00749 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long unknown_0002;
  /* 0006 */ int unknown_0006;
  /* 000A */ int unknown_000A;
};

struct PACKET_ZS_SEND_00713 {
  /* 0000 */ short header;
  /* 0002 */ int unknown_0002;
  /* 0006 */ int unknown_0006;
};

struct PACKET_ZS_SEND_00718 {
  /* 0000 */ short header;
  /* 0002 */ char unknown_0002[16];
};

struct PACKET_ZS_SEND_00719 {
  /* 0000 */ short header;
  /* 0002 */ char unknown_0002[36];
};

struct PACKET_ZS_SEND_00720 {
  /* 0000 */ short header;
  /* 0002 */ char unknown_0002[20];
};

struct PACKET_ZS_SEND_00739 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long unknown_0002;
  /* 0006 */ unsigned long unknown_0006;
  /* 000A */ int unknown_000A;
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
  BOOL fn_00444();
  void fn_00446(int unknown1, int unknown2);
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
  void fn_01050(int zsid, int unknown1, char* packet);
  void fn_01062(int unknown1, char* packet);
  void ChangeAgitGuild(unsigned long oldGDID, unsigned long newGDID);
};

// GLOBAL: gl_00123
CIGuildMgr g_iGuildMgr;

class CZSObject2f8c {
public:
  /* 0000 */ char unknown_0000[0x40];

  void fn_01337(unsigned long unknown1, unsigned long unknown2, unsigned long unknown3);
  int fn_01343();
  void* fn_01349(const char* characterName, unsigned long GID);
  int fn_01350(unsigned long AID);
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
  virtual void fn_00580();
  virtual void fn_00581();
  virtual void fn_00582();
  virtual void fn_00584(const char* path, int line, int unknown, DWORD time);
  virtual void fn_00586();
  virtual void fn_00585(int length, char* data);
  int fn_00583();

  /* 0004 */ char unknown_0004[0x34];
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


class CMsvrMgr {
  static CMsvrMgr* m_cpSelf;

public:
  // INLINED
  static CMsvrMgr* GetObj() {
    return m_cpSelf;
  }

  void fn_00872(int unknown1, short length, void* buffer);
};

class CMemorialDungeonMgr {
  static CMemorialDungeonMgr* m_cpSelf;

public:
  // INLINED
  static CMemorialDungeonMgr* GetObj() {
    return m_cpSelf;
  }

  void fn_01601(int zsid);
};

class CZSMgr2ec8 {
public:
  void fn_01172(std::string unknown1, int unknown2);
  void fn_01177(int zsid);
};

// GLOBAL: gl_00131
CZSMgr2ec8* g_zsMgr2ec8;

class CZSMgr3104 {
public:
  void fn_00789(short unknown1, void* unknown2);
};

// GLOBAL: gl_00132
CZSMgr3104* g_zsMgr3104;

// GLOBAL: gl_00133
int g_unknown4e2ef4;

class CZSUnknown681 {
public:
  /* 0000 */ char unknown_0000[8];
  /* 0008 */ int m_unknown0008;
  /* 000C */ char unknown_000C[4];
  /* 0010 */ __int64 m_unknown0010;
  /* 0018 */ __int64 m_unknown0018;

  int fn_00681(__int64 unknown1);
};

class CZSUnknown724 {
public:
  /* 0000 */ char unknown_0000[4];
  /* 0004 */ std::string m_unknown0004;
  /* 001C */ char unknown_001C[16];

  void* fn_00663(int unknown1, std::string unknown2, int unknown3);
};

class CZSUnknown748 {
public:
  /* 0000 */ char unknown_0000[0x20];

  CZSUnknown748(std::string unknown1, int unknown2, unsigned char unknown3);
};

std::string fn_00800(DWORD unknown1);

class CZPacketHandler : public CPacketHandler {
public:
  /* 0008 */ CZClient* m_client;

  void fn_00685(int length);
  void fn_00686(short header, int length);
  void fn_00688(int length);
  void fn_00690(int length);
  void fn_00691(DWORD unknown1);
  void fn_00707(const PACKET_ZS_00707* packet);
  void fn_00710(int length);
  void fn_00713(int length);
  void fn_00714(int length);
  void fn_00715(int length);
  void fn_00718(int length);
  void fn_00719(int length);
  void fn_00720(int length);
  void fn_00724(int length);
  void fn_00728(int length);
  void fn_00739(const PACKET_ZS_00739* packet);
  void fn_00744(char* packet);
  void fn_00748(const PACKET_ZS_00748* packet);
  void fn_00749(const PACKET_ZS_00749* packet);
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


// OFFSET: 0x00410DFA
// FUNCTION: fn_00681
int CZSUnknown681::fn_00681(__int64 unknown1) {
  __int64 unknown2 = m_unknown0018 + unknown1;
  if (unknown2 > m_unknown0010) {
    return 0;
  }
  int result = m_unknown0008 + static_cast<int>(m_unknown0018);
  m_unknown0018 = unknown2;
  return result;
}

// OFFSET: 0x00410FD4
// FUNCTION: fn_00685
void CZPacketHandler::fn_00685(int length) {
  char packet[0xC00];
  m_recvQueue->GetData(length, packet);
  CIGuildMgr::GetObj()->fn_01050(m_client->m_zsid, *reinterpret_cast<int*>(packet + 2), packet);
}



// OFFSET: 0x004111A1
// FUNCTION: fn_00690
void CZPacketHandler::fn_00690(int length) {
  PACKET_ZS_00690 packet;
  m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
  CIGuildMgr::GetObj()->ChangeAgitGuild(packet.unknown_0002, packet.unknown_0006);
  PACKET_ZS_00690 sendPacket;
  sendPacket.header = 0x298D;
  sendPacket.unknown_0002 = packet.unknown_0002;
  sendPacket.unknown_0006 = packet.unknown_0006;
  memcpy(sendPacket.unknown_000A, packet.unknown_000A, 16);
  CZsvrMgr::GetObj()->fn_00622(sizeof(sendPacket), &sendPacket);
}

// OFFSET: 0x00411216
// FUNCTION: fn_00691
void CZPacketHandler::fn_00691(DWORD unknown1) {
  NCriticalErrorLog::GetObj()->WriteFmtAlways("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\zspackethandler.cpp", 129,
                                              "StreamObject Close : %d : %s", unknown1, fn_00800(unknown1).c_str());
  OnClose();
}

// OFFSET: 0x00411B5B
// FUNCTION: fn_00707
void CZPacketHandler::fn_00707(const PACKET_ZS_00707* packet) {
  if (packet->AID != 0) {
    int zsid = g_zsObject2f8c.fn_01350(packet->AID);
    if (zsid != 0) {
      PACKET_ZS_00707 sendPacket;
      sendPacket.header = 0x2A95;
      sendPacket.unknown_0002 = packet->unknown_0002;
      sendPacket.AID = packet->AID;
      CZsvrMgr::GetObj()->fn_00634(zsid, sizeof(sendPacket), reinterpret_cast<const char*>(&sendPacket));
    }
  }
}

// OFFSET: 0x00411D7C
// FUNCTION: fn_00710
void CZPacketHandler::fn_00710(int length) {
  char packet[0xD8];
  m_recvQueue->GetData(length, packet);
  CIGuildMgr::GetObj()->fn_01062(*reinterpret_cast<int*>(packet + 2), packet);
}

// OFFSET: 0x00411F23
// FUNCTION: fn_00713
void CZPacketHandler::fn_00713(int length) {
  PACKET_ZS_00713 packet;
  m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
  if (g_unknown4e2ef4 == 1) {
    PACKET_ZS_SEND_00713 sendPacket;
    sendPacket.header = 0x291D;
    sendPacket.unknown_0002 = packet.unknown_0002;
    sendPacket.unknown_0006 = g_zsObject2f8c.fn_01343();
    m_client->fn_00585(sizeof(sendPacket), reinterpret_cast<char*>(&sendPacket));
  }
}

// OFFSET: 0x00411F86
// FUNCTION: fn_00714
void CZPacketHandler::fn_00714(int length) {
  PACKET_ZS_00714 packet;
  m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
  PACKET_ZS_00714 sendPacket;
  sendPacket.header = 0x29EF;
  memcpy(sendPacket.unknown_0002, packet.unknown_0002, 24);
  *reinterpret_cast<int*>(sendPacket.unknown_0002 + 24) = *reinterpret_cast<int*>(packet.unknown_0002 + 24);
  *reinterpret_cast<int*>(sendPacket.unknown_0002 + 28) = *reinterpret_cast<int*>(packet.unknown_0002 + 28);
  memcpy(sendPacket.unknown_0002 + 32, packet.unknown_0002 + 32, 16);
  *reinterpret_cast<int*>(sendPacket.unknown_0002 + 48) = *reinterpret_cast<int*>(packet.unknown_0002 + 48);
  CZsvrMgr::GetObj()->fn_00622(sizeof(sendPacket), &sendPacket);
}

// OFFSET: 0x00411FFF
// FUNCTION: fn_00715
void CZPacketHandler::fn_00715(int length) {
  PACKET_ZS_00714 packet;
  m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
  PACKET_ZS_00714 sendPacket;
  sendPacket.header = 0x29F1;
  memcpy(sendPacket.unknown_0002, packet.unknown_0002, 24);
  *reinterpret_cast<int*>(sendPacket.unknown_0002 + 24) = *reinterpret_cast<int*>(packet.unknown_0002 + 24);
  *reinterpret_cast<int*>(sendPacket.unknown_0002 + 28) = *reinterpret_cast<int*>(packet.unknown_0002 + 28);
  memcpy(sendPacket.unknown_0002 + 32, packet.unknown_0002 + 32, 16);
  *reinterpret_cast<int*>(sendPacket.unknown_0002 + 48) = *reinterpret_cast<int*>(packet.unknown_0002 + 48);
  CZsvrMgr::GetObj()->fn_00622(sizeof(sendPacket), &sendPacket);
}


// OFFSET: 0x004121A6
// FUNCTION: fn_00719
void CZPacketHandler::fn_00719(int length) {
  PACKET_ZS_00719 packet;
  m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
  PACKET_ZS_SEND_00719 sendPacket;
  sendPacket.header = 0x2B08;
  memcpy(sendPacket.unknown_0002, packet.unknown_0006, 36);
  CMsvrMgr::GetObj()->fn_00872(packet.unknown_0002, sizeof(sendPacket), &sendPacket);
}



// OFFSET: 0x00412912
// FUNCTION: fn_00728
void CZPacketHandler::fn_00728(int length) {
  g_zsMgr2ec8->fn_01177(m_client->m_zsid);
  CMemorialDungeonMgr::GetObj()->fn_01601(m_client->m_zsid);
  m_client->fn_00584("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\zspackethandler.cpp", 3382, 4, timeGetTime());
  NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\zspackethandler.cpp", 3384,
                                        "\xc1\xa4\xbb\xf3\xc1\xbe\xb7\xe1 : %d", m_client->m_zsid);
}

// OFFSET: 0x00412E04
// FUNCTION: fn_00739
void CZPacketHandler::fn_00739(const PACKET_ZS_00739* packet) {
  unsigned long* user = static_cast<unsigned long*>(g_zsObject2f8c.fn_01349(packet->unknown_000A, packet->GID));
  if (user != NULL) {
    PACKET_ZS_SEND_00739 sendPacket;
    sendPacket.header = 0x2EFB;
    sendPacket.unknown_0002 = user[0];
    sendPacket.unknown_0006 = user[1];
    sendPacket.unknown_000A = packet->unknown_0006;
    CZsvrMgr::GetObj()->fn_00634(static_cast<int>(user[2]), sizeof(sendPacket), reinterpret_cast<const char*>(&sendPacket));
  }
}


// OFFSET: 0x0041334D
// FUNCTION: fn_00748
void CZPacketHandler::fn_00748(const PACKET_ZS_00748* packet) {
  CZSUnknown748* unknown = new (std::nothrow) CZSUnknown748(std::string(packet->unknown_0006), packet->unknown_0016, packet->unknown_001A);
  if (unknown != NULL) {
    N3MessageMgr::GetObj()->Post(packet->unknown_0002, 0x90004, reinterpret_cast<unsigned int>(unknown), 0);
  }
}

// OFFSET: 0x004133C9
// FUNCTION: fn_00749
void CZPacketHandler::fn_00749(const PACKET_ZS_00749* packet) {
  N3MessageMgr::GetObj()->Post(packet->unknown_0002, 0x90005, packet->unknown_0006, packet->unknown_000A);
  NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\zspackethandler.cpp", 3347,
                                        "\xc0\xce\xbd\xba\xc5\xcf\xc6\xae\xb8\xca: \xc1\xb8\xbc\xad\xb9\xf6(%d)\xbf\xa1\xbc\xad \xbf\xc0\xb7\xf9\xb8\xa6 \xb3\xd1\xb0\xdc\xc1\xd6\xbe\xfa\xb4\xd9.",
                                        m_client->fn_00583());
}
