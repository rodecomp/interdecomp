#pragma once

#include "RagnarokServer/NetLib/PacketHandler.h"

class CMClient;
struct PACKET_MI_REQ_EDIT_EXP;
struct PACKET_MI_REQ_EDIT_EXP2;

class CMCPacketHandler : public CPacketHandler {
public:
  /* 0008 */ short m_oldHeader;
  /* 000C */ CMClient* m_client;

  CMCPacketHandler();
  virtual int OnProcess();
  virtual void OnClose();
  virtual void SetQueue(CPacketQueue* queue);
  virtual ~CMCPacketHandler();

  int DispatchPacket(short header, int length);
  void OnAllyGuildInit(int length);
  void OnEnter(int length);
  void OnGetGuildInfo(int length);
  void OnGuildInfoInit(int length);
  void OnReqServerState(int length);
  void OnShotdown(int length);
  void OnMI_MSG(const char* data);
  void OnMI_REQ_EDIT_EXP2(const PACKET_MI_REQ_EDIT_EXP2* packet);
  void OnMI_REQ_EDIT_EXP(const PACKET_MI_REQ_EDIT_EXP* packet);
  void SendControlFail(int errorCode, bool addError);
  void SetMyOwner(CMClient* client);
};

static_assert(sizeof(CMCPacketHandler) == 0x10, "");
