#pragma once

class CCommandBroadcaster {
private:
  static CCommandBroadcaster* m_cpSelf;
  /* 0000 */ bool m_bOK;

public:
  static bool CreateInstance();
  static void DestroyInstance();
  // INLINED
  static CCommandBroadcaster* GetObj() {
    return m_cpSelf;
  }

  // INLINED
  bool isOK() const {
    return m_bOK;
  }
  bool Broadcast(const int in_Command, const unsigned int in_DataKey);

private:
  CCommandBroadcaster();
};

static_assert(sizeof(CCommandBroadcaster) == 0x1, "");
