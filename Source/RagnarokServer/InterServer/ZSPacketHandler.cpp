#include <windows.h>
#include <cstring>
#include <new>
#include <string>
#include <ctime>
#include <malloc.h>

#include "RagnarokServer/InterServer/PartyMgr.h"
#include "RagnarokServer/InterServer/UserMgr.h"
#include "RagnarokServer/NetLib/PacketQueue.h"
#include "RagnarokServer/shared/NCriticalErrorLog.h"
#include "RagnarokServer/shared/N3MessageMgr.h"
#include "RagnarokServer/shared/N3DataTransferMgr.h"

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

struct PACKET_ZS_00696 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long unknown_0002;
  /* 0006 */ char unknown_0006[24];
};

struct PACKET_ZS_00697 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long unknown_0002;
  /* 0006 */ int unknown_0006;
  /* 000A */ int unknown_000A;
};

struct PACKET_ZS_00730 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long unknown_0002;
  /* 0006 */ char unknown_0006[24];
};

struct PACKET_ZS_00756 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long unknown_0002;
  /* 0006 */ unsigned long unknown_0006;
  /* 000A */ char unknown_000A[24];
  /* 0022 */ int unknown_0022;
};

struct PACKET_ZS_00757 {
  /* 0000 */ short header;
  /* 0002 */ int unknown_0002;
  /* 0006 */ int unknown_0006;
  /* 000A */ int unknown_000A;
};

struct PACKET_ZS_SEND_00757 {
  /* 0000 */ short header;
  /* 0002 */ unsigned char unknown_0002;
  /* 0003 */ int unknown_0003;
  /* 0007 */ int unknown_0007;
};

struct PACKET_ZS_00745 {
  /* 0000 */ short header;
  /* 0002 */ int unknown_0002;
  /* 0006 */ int unknown_0006;
  /* 000A */ char unknown_000A[24];
};

struct PACKET_ZS_00743 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long AID;
  /* 0006 */ unsigned long GID;
  /* 000A */ char unknown_000A[16];
  /* 001A */ int unknown_001A;
  /* 001E */ int unknown_001E;
};

struct PACKET_ZS_00755 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long AID;
  /* 0006 */ unsigned long GID;
  /* 000A */ char unknown_000A[16];
  /* 001A */ int unknown_001A;
  /* 001E */ int unknown_001E;
};

struct PACKET_ZS_00740 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long AID;
  /* 0006 */ unsigned long GID;
  /* 000A */ char unknown_000A[24];
};

struct PACKET_ZS_00729 {
  /* 0000 */ short header;
  /* 0002 */ int unknown_0002;
  /* 0006 */ char unknown_0006[24];
  /* 001E */ int unknown_001E;
  /* 0022 */ char unknown_0022;
};

struct PACKET_ZS_SEND_00743 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long GID;
  /* 0006 */ char unknown_0006[16];
  /* 0016 */ int unknown_0016;
  /* 001A */ int unknown_001A;
};

struct PACKET_ZS_SEND_00740 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long GID;
  /* 0006 */ char unknown_0006[24];
};

struct PACKET_ZS_SEND_00729 {
  /* 0000 */ short header;
  /* 0002 */ int unknown_0002;
  /* 0006 */ int unknown_0006;
  /* 000A */ char unknown_000A;
};

struct PACKET_ZS_00704 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long unknown_0002;
  /* 0006 */ int unknown_0006;
  /* 000A */ char unknown_000A[24];
  /* 0022 */ unsigned char unknown_0022;
  /* 0023 */ unsigned char unknown_0023;
};

struct PACKET_ZS_SEND_00704 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long unknown_0002;
  /* 0006 */ unsigned long unknown_0006;
  /* 000A */ char unknown_000A[24];
  /* 0022 */ unsigned char unknown_0022;
};

struct PACKET_ZS_00717 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long unknown_0002;
  /* 0006 */ unsigned long unknown_0006;
  /* 000A */ char unknown_000A[24];
};

struct PACKET_ZS_00751 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long unknown_0002;
  /* 0006 */ unsigned long unknown_0006;
  /* 000A */ char unknown_000A[24];
  /* 0022 */ char unknown_0022[24];
};

struct PACKET_ZS_SEND_00751 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long unknown_0002;
  /* 0006 */ char unknown_0006[24];
  /* 001E */ char unknown_001E[24];
};

struct PACKET_ZS_00738 {
  /* 0000 */ short header;
  /* 0002 */ short length;
  /* 0004 */ int unknown_0004;
  /* 0008 */ int unknown_0008;
  /* 000C */ char unknown_000C[1];
};

struct PACKET_ZS_00700 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long GDID;
  /* 0006 */ unsigned long unknown_0006;
  /* 000A */ int unknown_000A;
  /* 000E */ int unknown_000E;
  /* 0012 */ short unknown_0012;
};

struct PACKET_ZS_00682 {
  /* 0000 */ short header;
  /* 0002 */ __time32_t unknown_0002;
  /* 0006 */ __time32_t unknown_0006;
};

struct PACKET_ZS_00754 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long unknown_0002;
  /* 0006 */ unsigned long unknown_0006;
  /* 000A */ char unknown_000A[24];
  /* 0022 */ char unknown_0022[24];
  /* 003A */ unsigned char unknown_003A;
  /* 003B */ short unknown_003B;
  /* 003D */ short unknown_003D;
};

struct PACKET_ZS_SEND_00754 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long unknown_0002;
  /* 0006 */ char unknown_0006[24];
  /* 001E */ char unknown_001E[24];
  /* 0036 */ unsigned char unknown_0036;
  /* 0037 */ short unknown_0037;
  /* 0039 */ short unknown_0039;
};

struct PACKET_ZS_00698 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long unknown_0002;
  /* 0006 */ unsigned long unknown_0006;
  /* 000A */ char unknown_000A[24];
};

struct PACKET_ZS_00733 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long unknown_0002;
  /* 0006 */ unsigned short unknown_0006;
};

struct PACKET_ZS_SEND_00733 {
  /* 0000 */ unsigned long unknown_0000;
  /* 0004 */ unsigned long unknown_0004;
  /* 0008 */ short unknown_0008;
};

struct PACKET_ZS_00742 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long unknown_0002;
  /* 0006 */ unsigned long unknown_0006;
  /* 000A */ char unknown_000A[24];
};

struct PACKET_ZS_SEND_00742 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long unknown_0002;
  /* 0006 */ unsigned long unknown_0006;
  /* 000A */ char unknown_000A[24];
};

struct PACKET_ZS_SEND2_00742 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long unknown_0002;
  /* 0006 */ unsigned char unknown_0006;
  /* 0007 */ char unknown_0007[24];
};

struct PACKET_ZS_HEADER {
  /* 0000 */ short header;
};
#pragma pack(pop)

class CIGuildInfo {
public:
  /* 0000 */ char unknown_0000[0x178];
  /* 0178 */ int m_unknown0178;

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
  void fn_01061(unsigned long unknown1);
  void fn_00494(unsigned long unknown1, unsigned long unknown2, char* unknown3);
  void fn_01068(int zsid, unsigned long unknown1, int unknown2, unsigned long* unknown3);
  void fn_01071(unsigned long unknown1, unsigned long unknown2, int unknown3, int unknown4);
  void fn_01072(int zsid, unsigned long unknown1, int unknown2, int unknown3);
  void fn_01076(int zsid, int unknown1, unsigned long unknown2, int unknown3, int unknown4);
  void fn_01050(int zsid, int unknown1, char* packet);
  void fn_01062(int unknown1, char* packet);
  void ChangeAgitGuild(unsigned long oldGDID, unsigned long newGDID);
};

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
  void fn_00592(std::string unknown1);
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
  /* 0000 */ char unknown_0000[5];
  /* 0005 */ unsigned char m_unknown0005;

  // INLINED
  static CMemorialDungeonMgr* GetObj() {
    return m_cpSelf;
  }

  void fn_01601(int zsid);
  void fn_01592(unsigned long unknown1, int unknown2);
  void fn_01607(unsigned long unknown1, unsigned long unknown2, std::string unknown3);
};

class CZSMgr2ec8 {
public:
  void fn_01172(std::string unknown1, int unknown2);
  void fn_01177(int zsid);
  int fn_01178(std::string unknown1);
  void fn_01180(unsigned long unknown1);
};

class CZSMgr2ecc {
public:
  void fn_01217(int unknown1, int unknown2, char* unknown3, int unknown4);
  void fn_01226(unsigned long unknown1);
};

// GLOBAL: gl_00142
CZSMgr2ecc* g_zsMgr2ecc;

class CZSMgr2e94 {
public:
  void fn_00363(int unknown1, unsigned int unknown2);
};

// GLOBAL: gl_00143
CZSMgr2e94* g_zsMgr2e94;

// GLOBAL: gl_00144
int g_unknown4e2f24;

// GLOBAL: gl_00145
double g_unknown4e2f28;

// GLOBAL: gl_00146
double g_unknown4e2f30;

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
  void fn_00682(int length);
  void fn_00696(int length);
  void fn_00697();
  void fn_00698(int length);
  void fn_00700(int length);
  void fn_00704(int length);
  void fn_00717(int length);
  void fn_00729(const PACKET_ZS_00729* packet);
  void fn_00730(const PACKET_ZS_00730* packet);
  void fn_00733(PACKET_ZS_00733 packet);
  void fn_00738(int length);
  void fn_00740(const PACKET_ZS_00740* packet);
  void fn_00742(const PACKET_ZS_00742* packet);
  void fn_00743(const PACKET_ZS_00743* packet);
  void fn_00745(const PACKET_ZS_00745* packet);
  void fn_00751(const PACKET_ZS_00751* packet);
  void fn_00754(const PACKET_ZS_00754* packet);
  void fn_00755(const PACKET_ZS_00755* packet);
  void fn_00756(const PACKET_ZS_00756* packet);
  void fn_00757(const PACKET_ZS_00757* packet);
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
  CParty* party = g_partyMgr.SearchParty(packet.GDID);
  if (party != NULL) {
    party->fn_00456(packet.unknown_000A, 1);
  }
}

// OFFSET: 0x00411157
// FUNCTION: fn_00689
void CZPacketHandler::fn_00689(int length) {
  PACKET_ZS_00689 packet;
  m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
  CParty* party = g_partyMgr.SearchParty(packet.GDID);
  if (party != NULL) {
    party->fn_00447(packet.unknown_0006, packet.unknown_000A);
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
  g_userMgr.fn_01337(packet.unknown_0002, packet.unknown_0006, packet.unknown_000A);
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
  g_partyMgr.fn_00494(packet.unknown_0002, packet.unknown_0006, packet.unknown_000A);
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
    int zsid = g_userMgr.SearchZoneServerID(packet->AID);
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
    sendPacket.unknown_0006 = g_userMgr.GetUserCount();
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
  CUserData* user = g_userMgr.SearchUserByName(packet->unknown_000A, packet->GID);
  if (user != NULL) {
    PACKET_ZS_SEND_00739 sendPacket;
    sendPacket.header = 0x2EFB;
    sendPacket.unknown_0002 = user->m_AID;
    sendPacket.unknown_0006 = user->m_GID;
    sendPacket.unknown_000A = packet->unknown_0006;
    CZsvrMgr::GetObj()->fn_00634(user->m_zoneServerID, sizeof(sendPacket), reinterpret_cast<const char*>(&sendPacket));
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


// OFFSET: 0x004113D4
// FUNCTION: fn_00697
void CZPacketHandler::fn_00697() {
  PACKET_ZS_00697 packet = {};
  m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
  CIGuildInfo* guild = CIGuildMgr::GetObj()->fn_00508(packet.unknown_0002);
  if (guild != NULL) {
    guild->m_unknown0178 = packet.unknown_0006;
    CIGuildMgr::GetObj()->fn_01061(packet.unknown_0002);
    PACKET_ZS_00697 sendPacket;
    sendPacket.header = 0x2F32;
    sendPacket.unknown_0002 = packet.unknown_0002;
    sendPacket.unknown_0006 = packet.unknown_0006;
    sendPacket.unknown_000A = packet.unknown_000A;
    CZsvrMgr::GetObj()->fn_00622(sizeof(sendPacket), &sendPacket);
  }
}

// OFFSET: 0x00412A0F
// FUNCTION: fn_00730
void CZPacketHandler::fn_00730(const PACKET_ZS_00730* packet) {
  int zsid = g_userMgr.SearchZoneServerID(packet->unknown_0002);
  if (zsid != 0) {
    PACKET_ZS_00730 sendPacket = {};
    sendPacket.header = 0x2EFD;
    sendPacket.unknown_0002 = packet->unknown_0002;
    memcpy_s(sendPacket.unknown_0006, 24, packet->unknown_0006, 24);
    CZsvrMgr::GetObj()->fn_00634(zsid, sizeof(sendPacket), reinterpret_cast<const char*>(&sendPacket));
  }
}

// OFFSET: 0x00413901
// FUNCTION: fn_00756
void CZPacketHandler::fn_00756(const PACKET_ZS_00756* packet) {
  if (packet->unknown_0022 == 2) {
    CParty* party = g_partyMgr.SearchPartyByName(packet->unknown_000A);
    if (party == NULL) {
      return;
    }
    CMemorialDungeonMgr::GetObj()->fn_01592(party->fn_00433(), packet->unknown_0022);
  } else {
    CUserData* user = g_userMgr.SearchUser(packet->unknown_0006, packet->unknown_0002);
    if (user == NULL) {
      return;
    }
    CParty* party = g_partyMgr.SearchParty(user->m_groupID);
    if (party == NULL) {
      return;
    }
    CMemorialDungeonMgr::GetObj()->fn_01592(user->m_groupID, packet->unknown_0022);
  }
}



// OFFSET: 0x004130BB
// FUNCTION: fn_00743
void CZPacketHandler::fn_00743(const PACKET_ZS_00743* packet) {
  int zsid = g_userMgr.SearchZoneServerID(packet->GID, packet->AID);
  if (zsid != 0) {
    PACKET_ZS_SEND_00743 sendPacket = {};
    sendPacket.header = 0x2A64;
    sendPacket.GID = packet->GID;
    strncpy_s(sendPacket.unknown_0006, sizeof(sendPacket.unknown_0006), packet->unknown_000A, _TRUNCATE);
    sendPacket.unknown_0016 = packet->unknown_001A;
    sendPacket.unknown_001A = packet->unknown_001E;
    CZsvrMgr::GetObj()->fn_00634(zsid, sizeof(sendPacket), reinterpret_cast<const char*>(&sendPacket));
  }
}

// OFFSET: 0x00413873
// FUNCTION: fn_00755
void CZPacketHandler::fn_00755(const PACKET_ZS_00755* packet) {
  int zsid = g_userMgr.SearchZoneServerID(packet->GID, packet->AID);
  if (zsid != 0) {
    PACKET_ZS_SEND_00743 sendPacket = {};
    sendPacket.header = 0x2A66;
    sendPacket.GID = packet->GID;
    strncpy_s(sendPacket.unknown_0006, sizeof(sendPacket.unknown_0006), packet->unknown_000A, _TRUNCATE);
    sendPacket.unknown_0016 = packet->unknown_001A;
    sendPacket.unknown_001A = packet->unknown_001E;
    CZsvrMgr::GetObj()->fn_00634(zsid, sizeof(sendPacket), reinterpret_cast<const char*>(&sendPacket));
  }
}

// OFFSET: 0x00412E6C
// FUNCTION: fn_00740
void CZPacketHandler::fn_00740(const PACKET_ZS_00740* packet) {
  int zsid = g_userMgr.SearchZoneServerID(packet->GID, packet->AID);
  if (zsid == 0) {
    g_zsMgr2ec8->fn_01180(packet->GID);
  } else {
    PACKET_ZS_SEND_00740 sendPacket = {};
    sendPacket.header = 0x2A4F;
    sendPacket.GID = packet->GID;
    strncpy_s(sendPacket.unknown_0006, sizeof(sendPacket.unknown_0006), packet->unknown_000A, _TRUNCATE);
    CZsvrMgr::GetObj()->fn_00634(zsid, sizeof(sendPacket), reinterpret_cast<const char*>(&sendPacket));
  }
}

// OFFSET: 0x0041297D
// FUNCTION: fn_00729
void CZPacketHandler::fn_00729(const PACKET_ZS_00729* packet) {
  char characterName[24] = {};
  _snprintf_s(characterName, sizeof(characterName), _TRUNCATE, "%s", packet->unknown_0006);
  unsigned long AID = 0;
  int zsid = g_userMgr.SearchZoneServerID(characterName, &AID);
  if (zsid != -1) {
    PACKET_ZS_SEND_00729 sendPacket;
    sendPacket.header = 0x2EE8;
    sendPacket.unknown_0002 = packet->unknown_0002;
    sendPacket.unknown_0006 = packet->unknown_001E;
    sendPacket.unknown_000A = packet->unknown_0022;
    CZsvrMgr::GetObj()->fn_00634(zsid, sizeof(sendPacket), reinterpret_cast<const char*>(&sendPacket));
  }
}


// OFFSET: 0x00412090
// FUNCTION: fn_00717
void CZPacketHandler::fn_00717(int length) {
  PACKET_ZS_00717 packet;
  m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
  CUserData* user = g_userMgr.SearchUser(packet.unknown_0002, packet.unknown_0006);
  if (user != NULL) {
    m_client->fn_00592(std::string(user->m_mapName));
    CMemorialDungeonMgr::GetObj()->fn_01607(user->m_GID, user->m_AID, std::string(user->m_mapName));
  }
  g_userMgr.fn_01346(m_client->m_zsid, packet.unknown_0002, packet.unknown_0006, packet.unknown_000A);
}

// OFFSET: 0x004134EF
// FUNCTION: fn_00751
void CZPacketHandler::fn_00751(const PACKET_ZS_00751* packet) {
  int zsid = g_userMgr.SearchZoneServerID(packet->unknown_0006, packet->unknown_0002);
  if (zsid == 0) {
    g_zsMgr2ec8->fn_01180(packet->unknown_0006);
  } else {
    PACKET_ZS_SEND_00751 sendPacket = {};
    sendPacket.header = 0x2A59;
    sendPacket.unknown_0002 = packet->unknown_0006;
    strncpy_s(sendPacket.unknown_0006, 24, packet->unknown_000A, _TRUNCATE);
    strncpy_s(sendPacket.unknown_001E, 24, packet->unknown_0022, _TRUNCATE);
    CZsvrMgr::GetObj()->fn_00634(zsid, sizeof(sendPacket), reinterpret_cast<const char*>(&sendPacket));
  }
}

// OFFSET: 0x00412D65
// FUNCTION: fn_00738
void CZPacketHandler::fn_00738(int length) {
  PACKET_ZS_00738* packet = static_cast<PACKET_ZS_00738*>(_malloca(length));
  if (packet != NULL) {
    m_recvQueue->GetData(length, reinterpret_cast<char*>(packet));
    if (packet->length == length) {
      g_zsMgr2ecc->fn_01217(packet->unknown_0004, packet->unknown_0008, packet->unknown_000C, packet->length - 0xC);
    }
    _freea(packet);
  }
}



// OFFSET: 0x004137BF
// FUNCTION: fn_00754
void CZPacketHandler::fn_00754(const PACKET_ZS_00754* packet) {
  int zsid = g_userMgr.SearchZoneServerID(packet->unknown_0006, packet->unknown_0002);
  if (zsid == 0) {
    g_zsMgr2ec8->fn_01180(packet->unknown_0006);
  } else {
    PACKET_ZS_SEND_00754 sendPacket = {};
    sendPacket.header = 0x2A89;
    sendPacket.unknown_0002 = packet->unknown_0006;
    strncpy_s(sendPacket.unknown_0006, sizeof(sendPacket.unknown_0006), packet->unknown_000A, _TRUNCATE);
    strncpy_s(sendPacket.unknown_001E, sizeof(sendPacket.unknown_001E), packet->unknown_0022, _TRUNCATE);
    sendPacket.unknown_0036 = packet->unknown_003A;
    sendPacket.unknown_0037 = packet->unknown_003B;
    sendPacket.unknown_0039 = packet->unknown_003D;
    CZsvrMgr::GetObj()->fn_00634(zsid, sizeof(sendPacket), reinterpret_cast<const char*>(&sendPacket));
  }
}

// OFFSET: 0x0041145F
// FUNCTION: fn_00698
void CZPacketHandler::fn_00698(int length) {
  PACKET_ZS_00698 packet;
  m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
  CUserData* user = g_userMgr.SearchUser(packet.unknown_0002, packet.unknown_0006);
  if (user != NULL) {
    m_client->fn_00592(std::string(user->m_mapName));
    CMemorialDungeonMgr::GetObj()->fn_01607(user->m_GID, user->m_AID, std::string(user->m_mapName));
  }
  g_userMgr.fn_01339(m_client->fn_00583(), packet.unknown_000A);
  g_zsMgr2ec8->fn_01180(packet.unknown_0006);
  g_zsMgr2ecc->fn_01226(packet.unknown_0006);
}


