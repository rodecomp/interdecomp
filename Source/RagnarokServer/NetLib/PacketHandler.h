#pragma once

class CPacketQueue;

class CPacketHandler {
public:
  /* 0004 */ CPacketQueue* m_recvQueue;

  CPacketHandler();

  virtual int OnProcess() = 0;
  virtual int OnRecvHook(int length, char* data);
  virtual void OnRecvOverflow(int length);
  virtual void OnRecv(int length);
  virtual void OnClose();
  virtual void OnCloseByReason(int reason);
  virtual void SetLastError(int error);
  virtual void AddSendBytes(int length);
  virtual void SetQueue(CPacketQueue* queue) = 0;
};

static_assert(sizeof(CPacketHandler) == 0x08, "");
