#include "RagnarokServer/InterServer/ServerManager/CMsvrMgr.h"
#include <map>
#include <new>
#include <tuple>

#include "RagnarokServer/InterServer/ServerManager/CMsvrAcceptHandler.h"
#include "RagnarokServer/shared/N3MessageMgr.h"
#include "RagnarokServer/shared/N3SyncObject.h"
#include "RagnarokServer/shared/NCriticalErrorLog.h"
#include "RagnarokServer/shared/NIPAddr.h"
#include "RagnarokServer/shared/NOutputTextMgr.h"

const char* NIPAddapter(const NIPAddr& in_IPAddr);

// GLOBAL: gl_00011
CMsvrMgr* CMsvrMgr::m_cpSelf = NULL;

// GLOBAL: gl_00152
unsigned int g_msvrClientCount = 0;

// OFFSET: 0x00431DD9
// FUNCTION: fn_01665
CMsvrMgr::CMsvrMgr() {
  m_bOK = false;
  N3MessageMgr::GetObj()->Insert(GetMyID(), this);
  m_bOK = true;
}

// OFFSET: 0x00431E4E
// FUNCTION: fn_01666
CMsvrMgr::~CMsvrMgr() {
  N3MessageMgr::GetObj()->Remove(GetMyID(), this);
}

// OFFSET: 0x00431F17
// FUNCTION: fn_01670
bool CMsvrMgr::CreateInstance() {
  if (m_cpSelf != NULL)
    return false;

  m_cpSelf = new (std::nothrow) CMsvrMgr();
  if (m_cpSelf == NULL)
    return false;
  if (!m_cpSelf->isOK()) {
    delete m_cpSelf;
    m_cpSelf = NULL;
    return false;
  }
  return true;
}

// OFFSET: 0x00431F84
// FUNCTION: fn_01671
void CMsvrMgr::Disconnect(int clientId) {
  N3SyncObject sync(m_CS);

  std::map<int, CMClient*>::iterator it = m_clients.find(clientId);
  if (it != m_clients.end()) {
    CMClient* client = it->second;
    client->m_stream->Close("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\servermanager\\cmsvrmgr.cpp", 154, false);
    CMsvrAcceptHandler::GetObj()->Free(client->m_stream);
    Free(client);
    m_clients.erase(it);
  }
}

// OFFSET: 0x00432015
// FUNCTION: fn_01672
void CMsvrMgr::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}

// OFFSET: 0x0043202D
// FUNCTION: fn_01673
int CMsvrMgr::GetClientCount() {
  if (this == NULL) {
    return 0;
  }

  N3SyncObject sync(m_CS);
  return m_clients.size();
}

// OFFSET: 0x0043206A
// FUNCTION: fn_01674
void CMsvrMgr::Process() {
  ProcessMessage();

  N3SyncObject sync(m_CS);
  std::map<int, CMClient*>::iterator it = m_clients.begin();
  while (it != m_clients.end()) {
    CMClient* client = it->second;
    if (client->Process() == -1 && client->m_count < 4) {
      ++it;
      continue;
    }

    NOutputTextMgr::GetObj()->InsertFmt("SVRMGR(%s) disconnected", NIPAddapter(NIPAddr(client->GetIPAddr())));
    NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\servermanager\\cmsvrmgr.cpp", 106, "SVRMGR(%s) disconnected",
                                          NIPAddapter(NIPAddr(client->GetIPAddr())));
    client->m_stream->Close("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\servermanager\\cmsvrmgr.cpp", 109, false);
    CMsvrAcceptHandler::GetObj()->Free(client->m_stream);
    Free(client);
    it = m_clients.erase(it);
  }
  g_msvrClientCount = m_clients.size();
}

// OFFSET: 0x0043219E
// FUNCTION: fn_01675
void CMsvrMgr::ProcessMessage() {
  if (::WaitForSingleObject(m_MessageQueue.GetSemaphoreHandle(), 0) != WAIT_OBJECT_0)
    return;

  std::tr1::tuple<bool, const unsigned int, const unsigned int, const unsigned int> message = m_MessageQueue.Get();
  if (std::tr1::get<0>(message) != true)
    return;

  switch (std::tr1::get<1>(message)) {
  case N3MSGID(N3Object::CMsvrMgr, 0): {
    SOCKET socket = std::tr1::get<2>(message);
    unsigned long ipAddr = std::tr1::get<3>(message);
    if (CMsvrAcceptHandler::GetObj()->OnAccept(socket, ipAddr) == FALSE) {
      ::closesocket(socket);
      NOutputTextMgr::GetObj()->InsertFmt("SVRMGR(%s) connect fail", NIPAddapter(NIPAddr(ipAddr)));
      NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\servermanager\\cmsvrmgr.cpp", 70, "SVRMGR(%s) connect fail",
                                            NIPAddapter(NIPAddr(ipAddr)));
    } else {
      NOutputTextMgr::GetObj()->InsertFmt("SVRMGR(%s) connect", NIPAddapter(NIPAddr(ipAddr)));
      NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\servermanager\\cmsvrmgr.cpp", 75, "SVRMGR(%s) connect",
                                            NIPAddapter(NIPAddr(ipAddr)));
    }
    break;
  }
  default:
    NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\servermanager\\cmsvrmgr.cpp", 81,
                                          "unknown message receive(Msg:0x%X)", std::tr1::get<1>(message));
    break;
  }
}
