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
  void fn_00880(int length);
  void fn_00881(int length);
  void fn_00882(int length);
  void fn_00883(int length);
  void OnReqServerState(int length);
  void fn_00885(int length);
  void fn_00886(const char* data);
  void fn_00887(const PACKET_MI_REQ_EDIT_EXP2* packet);
  void fn_00888(const PACKET_MI_REQ_EDIT_EXP* packet);
  void SendControlFail(int errorCode, bool addError);
  void fn_00891(CMClient* client);
};

static_assert(sizeof(CMCPacketHandler) == 0x10, "");
