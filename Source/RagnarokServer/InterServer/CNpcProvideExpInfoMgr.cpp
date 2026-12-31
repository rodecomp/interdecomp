#include <windows.h>
#include <deque>
#include <set>

class N3Inter {
public:
  virtual void OnMessage(int message, int param, int dataKey) = 0;
  virtual ~N3Inter();
  virtual void SetField50() = 0;
};

class N3Object {
public:
  virtual ~N3Object();

  /* 0004 */ unsigned int m_id;
};

class N3MessageQueue {
public:
  struct lcMessage {
    /* 0000 */ int message;
    /* 0004 */ int param;
    /* 0008 */ int dataKey;
  };

  /* 0004 */ CRITICAL_SECTION m_lock;
  /* 001C */ std::deque<lcMessage> m_messages;
  /* 0030 */ HANDLE m_semaphore;
  /* 0034 */ bool m_isInitialized;

  virtual ~N3MessageQueue();

  void Push(int message, int param, int dataKey);
};

class CNpcProvideExpInfoMgr : public N3Inter, public N3Object {
public:
  struct lcInfo {
    /* 0000 */ int index;
    /* 0004 */ int field_0004;
    /* 0008 */ int field_0008;
    /* 000C */ int field_000C;
    /* 0010 */ DWORD expireTime;

    // INLINED
    bool operator<(const lcInfo& other) const { return this->expireTime < other.expireTime; }
  };

  /* 000C */ std::multiset<lcInfo> m_infos;
  /* 0014 */ int m_lastIndex;
  /* 0018 */ N3MessageQueue m_messageQueue;
  /* 0050 */ bool field_0050;
  /* 0051 */ bool m_isInitialized;

  virtual void OnMessage(int message, int param, int dataKey);
  virtual ~CNpcProvideExpInfoMgr();
  virtual void SetField50();
};

// OFFSET: 0x00416287
// FUNCTION: fn_00825
void CNpcProvideExpInfoMgr::SetField50() {
  this->field_0050 = true;
}

// OFFSET: 0x00416438
// FUNCTION: fn_00828
void CNpcProvideExpInfoMgr::OnMessage(int message, int param, int dataKey) {
  this->m_messageQueue.Push(message, param, dataKey);
}
