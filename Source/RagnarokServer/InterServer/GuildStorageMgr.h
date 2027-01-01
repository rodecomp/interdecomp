#pragma once

#include <deque>
#include <queue>
#include <tuple>

#include "RagnarokServer/shared/N3Inter.h"
#include "RagnarokServer/shared/N3Object.h"

class CGuildStorageMgr : public N3Object, public N3Inter {
public:
  enum {
    MESSAGE_REQ_PERMISSION = 0x730000,
    MESSAGE_ACK_PERMISSION = 0x730001,
    MESSAGE_CLOSE = 0x730002,
    MESSAGE_REFUSE_PERMISSION = 0x730003,
    MESSAGE_CHECK_PERMISSION = 0x730004,
  };

public:
  struct lcMessage {
    /* 0000 */ unsigned int m_Message;
    /* 0004 */ unsigned int m_Param1;
    /* 0008 */ unsigned int m_Param2;
    /* 000C */ unsigned int m_Param3;
    /* 0010 */ unsigned int m_Param4;

    // INLINED
    lcMessage(const unsigned int in_Message, const unsigned int in_Param1, const unsigned int in_Param2, const unsigned int in_Param3,
              const unsigned int in_Param4)
        : m_Message(in_Message), m_Param1(in_Param1), m_Param2(in_Param2), m_Param3(in_Param3), m_Param4(in_Param4) {
    }
  };

private:
  typedef std::tuple<bool, const unsigned int, const unsigned int, const unsigned int, const unsigned int, const unsigned int> lcResult;

  static CGuildStorageMgr* m_cpSelf;
  /* 000C */ bool m_bOK;
  /* 0010 */ std::queue<lcMessage> m_Queue;

public:
  static bool CreateInstance();
  static void DestroyInstance();
  // INLINED
  static CGuildStorageMgr* GetObj() {
    return m_cpSelf;
  }

  // INLINED
  bool isOK() const {
    return m_bOK;
  }
  void Process();
  void PushMessage(const unsigned int in_Message, const unsigned int in_Param1, const unsigned int in_Param2, const unsigned int in_Param3,
                const unsigned int in_Param4);
  virtual void Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam);

private:
  CGuildStorageMgr();
  virtual ~CGuildStorageMgr();

  lcResult PopMessage();
  void OnAckPermission(unsigned long GID, short right, int zsid);
  void OnCheckPermission(unsigned long GDID, unsigned long AID, unsigned long GID);
  void OnRefusePermission(unsigned long GID, int zsid, short result);
  void OnClose(unsigned long GDID, unsigned long GID, int zsid, int flag);
  void OnReqPermission(unsigned long GDID, unsigned long GID, int zsid);
};

static_assert(sizeof(CGuildStorageMgr) == 0x24, "");
