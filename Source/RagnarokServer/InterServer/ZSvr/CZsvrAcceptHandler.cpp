#include "RagnarokServer/InterServer/ZSvr/CZsvrAcceptHandler.h"
#include <new>

#include "RagnarokServer/InterServer/ZSvr/CZsvrMgr.h"
#include "RagnarokServer/shared/CServerInfoMgr.h"

// GLOBAL: gl_00148
CZsvrAcceptHandler* CZsvrAcceptHandler::m_cpSelf = NULL;

// OFFSET: 0x004322EF
// FUNCTION: fn_01676
CZsvrAcceptHandler::CZsvrAcceptHandler() {
  m_bOK = true;
}

// OFFSET: 0x0043232E
// FUNCTION: fn_01677
CZsvrAcceptHandler::~CZsvrAcceptHandler() {
}

// OFFSET: 0x004323DC
// FUNCTION: fn_01680
bool CZsvrAcceptHandler::CreateInstance() {
  if (m_cpSelf != NULL)
    return false;

  m_cpSelf = new (std::nothrow) CZsvrAcceptHandler();
  if (m_cpSelf == NULL)
    return false;
  if (!m_cpSelf->isOK()) {
    delete m_cpSelf;
    m_cpSelf = NULL;
    return false;
  }
  return true;
}

// OFFSET: 0x00432446
// FUNCTION: fn_01681
void CZsvrAcceptHandler::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}

// OFFSET: 0x0043245E
// FUNCTION: fn_01682
BOOL CZsvrAcceptHandler::Init(const bool in_bIncludePrivate, int count) {
  m_ZoneServerIPAddrs = CServerInfoMgr::GetObj()->GetZoneServerIPAddrs(in_bIncludePrivate);
  return m_streamMPool.Init(count) == true;
}

// OFFSET: 0x004324B3
// FUNCTION: fn_01683
bool CZsvrAcceptHandler::OnAccept(SOCKET socket, int zsid, unsigned long ipAddr) {
  if (socket == INVALID_SOCKET || zsid == -1)
    return false;
  if (m_ZoneServerIPAddrs.find(ipAddr) == m_ZoneServerIPAddrs.end())
    return false;

  if (CZsvrMgr::GetObj()->GetStream(zsid) != NULL)
    CZsvrMgr::GetObj()->Disconnect(zsid);

  CAsyncStream* stream = m_streamMPool.Alloc();
  if (stream == NULL)
    return false;

  stream->SetSendQueueSize(0x7D0000);
  stream->SetReceiveQueueSize(0x7D0000);

  CZServer* zsvr = CZsvrMgr::GetObj()->Alloc();
  if (zsvr == NULL) {
    m_streamMPool.Free(stream);
    return false;
  }

  stream->Init(reinterpret_cast<CAsyncStreamHandler*>(&zsvr->m_PacketHandler));
  zsvr->Init(zsid, stream);
  CZsvrMgr::GetObj()->Add(zsid, zsvr, ipAddr);
  if (!stream->Open(socket)) {
    CZsvrMgr::GetObj()->Disconnect(zsid);
    return false;
  }
  return true;
}
