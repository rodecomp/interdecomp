#include "RagnarokServer/InterServer/MClient.h"
#include <windows.h>
#include <timeapi.h>
#include <cstring>
#include <string>

#include "RagnarokServer/InterServer/CManagerAuth.h"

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
int CMClient::Authenticate(char* id, char* password) {
  if (!CManagerAuth::GetObj()->IsAdministrator(id, password)) {
    return 0;
  }

  strncpy_s(m_id, sizeof(m_id), id, sizeof(m_id));
  strncpy_s(m_password, sizeof(m_password), password, sizeof(m_password));
  return 1;
}

// OFFSET: 0x004169EF
// FUNCTION: fn_00843
const char* CMClient::GetID() {
  return m_id;
}

// OFFSET: 0x004169F3
// FUNCTION: fn_00844
int CMClient::GetClientID() {
  return m_clientId;
}

// OFFSET: 0x004169F7
// FUNCTION: fn_00845
void CMClient::Init(CAsyncStream* stream, unsigned long ipAddr) {
  this->SetState(0);
  m_packetHandler.SetMyOwner(this);
  m_count = 0;
  m_time = 0;
  m_stream = stream;
  m_ipAddr = ipAddr;
  m_lastPacketTime = timeGetTime();
}

// OFFSET: 0x00416A2F
// FUNCTION: fn_00846
int CMClient::GetState() {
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
void CMClient::SetLastPacketTime(unsigned long time) {
  m_lastPacketTime = time;
}

// OFFSET: 0x00416A67
// FUNCTION: fn_00849
void CMClient::SetClientID(int clientId) {
  m_clientId = clientId;
}

// OFFSET: 0x00416A74
// FUNCTION: fn_00850
void CMClient::SetState(int state) {
  m_state = state;
}
