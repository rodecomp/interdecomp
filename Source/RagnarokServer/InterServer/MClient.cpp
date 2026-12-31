#include "RagnarokServer/InterServer/MClient.h"
#include <windows.h>
#include <timeapi.h>
#include <cstring>
#include <string>

class CManagerAuth {
  static CManagerAuth* m_cpSelf;

public:
  // INLINED
  static CManagerAuth* GetObj() {
    return m_cpSelf;
  }

  bool fn_00340(std::string id, std::string password);
};

// GLOBAL: gl_00153
CMClient g_mClient;

// OFFSET: 0x004168C2
// FUNCTION: fn_00839
CMClient::CMClient() {
  m_ipAddr = 0;
}

// OFFSET: 0x004168FE
// FUNCTION: fn_00840
CMClient::~CMClient() {
}

// OFFSET: 0x00416974
// FUNCTION: fn_00842
int CMClient::fn_00842(char* id, char* password) {
  if (!CManagerAuth::GetObj()->fn_00340(id, password)) {
    return 0;
  }

  strncpy_s(m_id, sizeof(m_id), id, sizeof(m_id));
  strncpy_s(m_password, sizeof(m_password), password, sizeof(m_password));
  return 1;
}

// OFFSET: 0x004169EF
// FUNCTION: fn_00843
const char* CMClient::fn_00843() {
  return m_id;
}

// OFFSET: 0x004169F3
// FUNCTION: fn_00844
int CMClient::fn_00844() {
  return m_clientId;
}

// OFFSET: 0x004169F7
// FUNCTION: fn_00845
void CMClient::Init(CAsyncStream* stream, unsigned long ipAddr) {
  this->fn_00850(0);
  m_packetHandler.fn_00891(this);
  m_count = 0;
  m_time = 0;
  m_stream = stream;
  m_ipAddr = ipAddr;
  m_lastPacketTime = timeGetTime();
}

// OFFSET: 0x00416A2F
// FUNCTION: fn_00846
int CMClient::fn_00846() {
  return m_state;
}

// OFFSET: 0x00416A33
// FUNCTION: fn_00847
int CMClient::Process() {
  if (timeGetTime() - m_lastPacketTime < 60000 && m_packetHandler.OnProcess() == -1) {
    return -1;
  }
  return 0;
}

// OFFSET: 0x00416A5A
// FUNCTION: fn_00848
void CMClient::fn_00848(unsigned long time) {
  m_lastPacketTime = time;
}

// OFFSET: 0x00416A67
// FUNCTION: fn_00849
void CMClient::fn_00849(int clientId) {
  m_clientId = clientId;
}
