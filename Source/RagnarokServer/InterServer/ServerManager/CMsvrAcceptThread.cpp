#include <winsock2.h>
#include <windows.h>
#include <cstdio>
#include <cstring>
#include <new>
#include <string>
#include <tuple>

#include "RagnarokServer/InterServer/ServerManager/CMsvrAcceptThread.h"
#include "RagnarokServer/InterServer/ServerManager/CMsvrMgr.h"
#include "RagnarokServer/shared/N3MessageMgr.h"
#include "RagnarokServer/shared/NCriticalErrorLog.h"
#include "RagnarokServer/shared/NOutputTextMgr.h"

const char* NIPAddapter(const NIPAddr& in_IPAddr);

// GLOBAL: gl_00051
CMsvrAcceptThread* CMsvrAcceptThread::m_cpSelf = NULL;

// FOLDED: fn_00540
void CMsvrAcceptThread::CloseListenSocket() {
  if (m_ListenSocket != INVALID_SOCKET) {
    ::closesocket(m_ListenSocket);
    m_ListenSocket = INVALID_SOCKET;
  }
}

// OFFSET: 0x00431887
// FUNCTION: fn_01654
CMsvrAcceptThread::CMsvrAcceptThread(const unsigned long in_IPAddr, const short in_Port)
    : N3Thread("CMsvrAcceptThread"), m_ListenSocket(INVALID_SOCKET), m_IPAddr(in_IPAddr), m_Port(in_Port) {
  m_bOK = false;
  if (!Listen())
    return;
  m_bOK = true;
}

// OFFSET: 0x0043192A
// FUNCTION: fn_01655
CMsvrAcceptThread::~CMsvrAcceptThread() {
  CloseListenSocket();
}

// OFFSET: 0x004319E6
// FUNCTION: fn_01659
bool CMsvrAcceptThread::Listen() {
  m_ListenSocket = ::WSASocketA(AF_INET, SOCK_STREAM, 0, NULL, 0, WSA_FLAG_OVERLAPPED);
  if (m_ListenSocket == INVALID_SOCKET) {
    ::MessageBoxA(NULL, "WSASocket() failed: listener", "error", MB_OK);
    return false;
  }

  sockaddr_in address;
  memset(&address, 0, sizeof(address));
  address.sin_family = AF_INET;
  address.sin_addr.s_addr = m_IPAddr;
  address.sin_port = ::htons(m_Port);
  if (::bind(m_ListenSocket, reinterpret_cast<sockaddr*>(&address), sizeof(address)) == SOCKET_ERROR) {
    char text[260];
    memset(text, 0, sizeof(text));
    _snprintf_s(text, sizeof(text), _TRUNCATE, "bind fail %s(%d)", NIPAddapter(NIPAddr(m_IPAddr)), m_Port);
    ::MessageBoxA(NULL, text, "ServerManager", MB_OK);
    return false;
  }

  if (::listen(m_ListenSocket, 20) == SOCKET_ERROR) {
    ::MessageBoxA(NULL, "listen() failed: listener", "error", MB_OK);
    return false;
  }

  NOutputTextMgr::GetObj()->InsertFmt("[listen] ServerManager %s:%d", NIPAddapter(NIPAddr(m_IPAddr)), m_Port);
  NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\servermanager\\cmsvracceptthread.cpp", 97,
                                        "[listen] ServerManager %s:%d", NIPAddapter(NIPAddr(m_IPAddr)), m_Port);
  return true;
}

// OFFSET: 0x00431B9E
// FUNCTION: fn_01660
bool CMsvrAcceptThread::CreateInstance(NIPAddr in_IPAddr, const short in_Port) {
  if (m_cpSelf != NULL)
    return false;

  m_cpSelf = new (std::nothrow) CMsvrAcceptThread(in_IPAddr.m_IPAddr, in_Port);
  if (m_cpSelf == NULL)
    return false;
  if (!m_cpSelf->isOK()) {
    delete m_cpSelf;
    m_cpSelf = NULL;
    return false;
  }
  return true;
}

// OFFSET: 0x00431C1E
// FUNCTION: fn_01661
void CMsvrAcceptThread::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}

// OFFSET: 0x00431C36
// FUNCTION: fn_01662
void CMsvrAcceptThread::PostThreadQuitMessage() {
  m_MessageQueue.Put(MSG_QUIT, 0, 0);
}

// OFFSET: 0x00431C48
// FUNCTION: fn_01663
bool CMsvrAcceptThread::Begin() {
  NOutputTextMgr::GetObj()->InsertFmt("MGR wait %s(%d)", NIPAddapter(NIPAddr(m_IPAddr)), m_Port);
  return N3Thread::Begin();
}

// OFFSET: 0x00431C9F
// FUNCTION: fn_01664
unsigned int CMsvrAcceptThread::ThreadFunction() {
  for (;;) {
    if (::WaitForSingleObject(m_MessageQueue.GetSemaphoreHandle(), 0) == WAIT_OBJECT_0) {
      std::tr1::tuple<bool, const unsigned int, const unsigned int, const unsigned int> message = m_MessageQueue.Get();
      if (std::tr1::get<0>(message) == true) {
        if (std::tr1::get<1>(message) == MSG_QUIT)
          return 0;
        NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\servermanager\\cmsvracceptthread.cpp", 132,
                                              "unknown message receive(Msg:0x%X)", std::tr1::get<1>(message));
      }
    }

    fd_set readSet;
    FD_ZERO(&readSet);
    FD_SET(m_ListenSocket, &readSet);
    timeval timeout;
    timeout.tv_sec = 0;
    timeout.tv_usec = 10000;
    int result = ::select(1, &readSet, NULL, NULL, &timeout);
    if (result == SOCKET_ERROR || result <= 0)
      continue;
    if (!FD_ISSET(m_ListenSocket, &readSet))
      continue;

    sockaddr_in address = {};
    int length = sizeof(address);
    SOCKET socket = ::WSAAccept(m_ListenSocket, reinterpret_cast<sockaddr*>(&address), &length, NULL, 0);
    if (socket == INVALID_SOCKET)
      continue;

    N3MessageMgr::GetObj()->Post(CMsvrMgr::GetObj()->GetMyID(), N3MSGID(N3Object::CMsvrMgr, 0), socket, address.sin_addr.s_addr);
  }
}
