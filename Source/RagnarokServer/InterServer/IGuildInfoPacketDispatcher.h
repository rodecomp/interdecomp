#pragma once

class CIGuildInfo;

class CIGuildInfoPacketDispatcher {
public:
  /* 0004 */ CIGuildInfo* m_guildInfo;

  CIGuildInfoPacketDispatcher();
  virtual ~CIGuildInfoPacketDispatcher();

  int DispatchPacket(int zsid, unsigned long GDID, short packetType, unsigned short length, char* buffer);

private:
  void OnGuildExp(unsigned long GDID, short packetType, unsigned short length, char* buffer);
  void OnChangeMaxUserNum(unsigned long GDID, short packetType, unsigned short length, char* buffer);
  void OnGuildChat(int zsid, unsigned long GDID, short packetType, unsigned short length, char* buffer);
  void OnGuildNotice(unsigned long GDID, short packetType, unsigned short length, char* buffer);
  void OnGuildSkill(unsigned long GDID, short packetType, unsigned short length, char* buffer);
  void OnAckJoinGuild(int zsid, unsigned long GDID, short packetType, unsigned short length, char* buffer);
  void OnBanGuild(int zsid, unsigned long GDID, short packetType, unsigned short length, char* buffer);
  void OnChangeMemberPosition(unsigned long GDID, short packetType, unsigned short length, char* buffer);
  void OnChangePositionInfo(unsigned long GDID, short packetType, unsigned short length, char* buffer);
  void OnLeaveGuild(int zsid, unsigned long GDID, short packetType, unsigned short length, char* buffer);
  void OnChangeGuildMoney(unsigned long GDID, short packetType, unsigned short length, char* buffer);
  void OnReqJoinGuild(char* buffer);
};

static_assert(sizeof(CIGuildInfoPacketDispatcher) == 8, "");
