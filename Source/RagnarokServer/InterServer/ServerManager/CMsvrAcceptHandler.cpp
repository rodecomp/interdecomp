#include "RagnarokServer/InterServer/ServerManager/CMsvrAcceptHandler.h"
#include <new>

#include "RagnarokServer/InterServer/ServerManager/CMsvrMgr.h"

// GLOBAL: gl_00128
CMsvrAcceptHandler* CMsvrAcceptHandler::m_cpSelf = NULL;

// OFFSET: 0x00431453
// FUNCTION: fn_01641
CMsvrAcceptHandler::CMsvrAcceptHandler() {
  m_bOK = true;
}

// OFFSET: 0x00431549
// FUNCTION: fn_01644
CMsvrAcceptHandler::~CMsvrAcceptHandler() {
}

// OFFSET: 0x00431659
// FUNCTION: fn_01649
bool CMsvrAcceptHandler::CreateInstance() {
  if (m_cpSelf != NULL)
    return false;

  m_cpSelf = new (std::nothrow) CMsvrAcceptHandler();
  if (m_cpSelf == NULL)
    return false;
  if (!m_cpSelf->isOK()) {
    delete m_cpSelf;
    m_cpSelf = NULL;
    return false;
  }
  return true;
}

// OFFSET: 0x004316C4
// FUNCTION: fn_01650
void CMsvrAcceptHandler::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}

// OFFSET: 0x004317F0
// FUNCTION: fn_01652
BOOL CMsvrAcceptHandler::Init(int count) {
  return m_streamMPool.Init(count) == true;
}

// OFFSET: 0x0043180B
// FUNCTION: fn_01653
BOOL CMsvrAcceptHandler::OnAccept(SOCKET socket, unsigned long ipAddr) {
  CAsyncStream* stream = m_streamMPool.Alloc();
  if (stream == NULL)
    return FALSE;

  CMClient* client = CMsvrMgr::GetObj()->Alloc();
  if (client == NULL) {
    m_streamMPool.Free(stream);
    return FALSE;
  }

  stream->Init(reinterpret_cast<CAsyncStreamHandler*>(&client->m_packetHandler));
  client->Init(stream, ipAddr);
  int clientId = CMsvrMgr::GetObj()->Add(client);
  if (!stream->Open(socket)) {
    CMsvrMgr::GetObj()->Disconnect(clientId);
    return FALSE;
  }
  return TRUE;
}
