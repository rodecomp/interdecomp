#pragma once

class CMClient;
class CPacketQueue;
struct PACKET_MI_REQ_EDIT_EXP;
struct PACKET_MI_REQ_EDIT_EXP2;

class CPacketHandler {
public:
  /* 0004 */ CPacketQueue* m_recvQueue;

  CPacketHandler();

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

class CMCPacketHandler : public CPacketHandler {
public:
  /* 0008 */ short m_oldHeader;
  /* 000C */ CMClient* m_client;

  CMCPacketHandler();
  virtual int OnProcess();
  virtual int OnRecvHook(int length, char* data);
  virtual void OnRecvOverflow(int length);
  virtual void OnRecv(int length);
  virtual void OnClose();
  virtual void SetLastError(int error);
  virtual void AddSendBytes(int length);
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
