#include <winsock2.h>
#include <windows.h>
#include <timeapi.h>
#include <cstddef>
#include <map>
#include <new>
#include <vector>

#include "RagnarokServer/shared/N3Inter.h"
#include "RagnarokServer/shared/N3MessageQueue.h"
#include "RagnarokServer/shared/N3Object.h"
#include "RagnarokServer/shared/N3Thread.h"
#include "RagnarokServer/shared/NCriticalErrorLog.h"
#include "RagnarokServer/shared/NIPAddr.h"
#include "RagnarokServer/shared/NOutputTextMgr.h"

const char* fn_02420(const NIPAddr& in_IPAddr);


class CZsvrAcceptThread : public N3Thread, public N3Inter, public N3Object {
public:
  class lCSession {
  public:
    /* 0004 */ SOCKET m_Socket;
    /* 0008 */ unsigned long m_AcceptTime;
    /* 000C */ unsigned long m_IPAddr;
    /* 0010 */ bool m_bAuth;
    /* 0014 */ int m_ZSID;
    /* 0018 */ int m_ErrorCnt;
    /* 001C */ std::vector<unsigned char> m_RecvBuffer;

    lCSession(const SOCKET in_Socket, const unsigned long in_IPAddr);
    lCSession(const lCSession& in_Session);
    virtual ~lCSession();
  };

  static CZsvrAcceptThread* m_cpSelf;

public:
  static bool CreateInstance(const unsigned long in_IPAddr, const short in_Port);
  static void DestroyInstance();

private:
  /* 0038 */ bool m_bOK;
  /* 003C */ N3MessageQueue m_MessageQueue;
  /* 0074 */ SOCKET m_ListenSocket;
  /* 0078 */ fd_set m_ReadSet;
  /* 017C */ unsigned long m_IPAddr;
  /* 0180 */ short m_Port;
  /* 0184 */ std::map<SOCKET, lCSession> m_Sessions;

  CZsvrAcceptThread(const unsigned long in_IPAddr, const short in_Port);
  virtual ~CZsvrAcceptThread();

  virtual unsigned int ThreadFunction();
  virtual void PostThreadQuitMessage();
  virtual void Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam);

  bool CreateListenSocket();
  void CloseListenSocket();

public:
  // INLINED
  bool isOK() const {
    return m_bOK;
  }
  bool Begin();
};

// GLOBAL: gl_00045
CZsvrAcceptThread* CZsvrAcceptThread::m_cpSelf = NULL;

// OFFSET: 0x0040BF09
// FUNCTION: fn_00525
CZsvrAcceptThread::CZsvrAcceptThread(const unsigned long in_IPAddr, const short in_Port)
    : N3Thread("CZsvrAcceptThread"), m_ListenSocket(INVALID_SOCKET), m_IPAddr(in_IPAddr), m_Port(in_Port) {
  m_bOK = false;
  if (CreateListenSocket())
    m_bOK = true;
}

// OFFSET: 0x0040C185
// FUNCTION: fn_00532
CZsvrAcceptThread::~CZsvrAcceptThread() {
  CloseListenSocket();
}

// OFFSET: 0x0040C019
// FUNCTION: fn_00527
CZsvrAcceptThread::lCSession::lCSession(const SOCKET in_Socket, const unsigned long in_IPAddr)
    : m_Socket(in_Socket), m_AcceptTime(timeGetTime()), m_IPAddr(in_IPAddr), m_bAuth(false), m_ZSID(0), m_ErrorCnt(0) {
}

// OFFSET: 0x0040BFC1
// FUNCTION: fn_00526
CZsvrAcceptThread::lCSession::lCSession(const lCSession& in_Session)
    : m_Socket(in_Session.m_Socket),
      m_AcceptTime(in_Session.m_AcceptTime),
      m_IPAddr(in_Session.m_IPAddr),
      m_bAuth(in_Session.m_bAuth),
      m_ZSID(in_Session.m_ZSID),
      m_ErrorCnt(in_Session.m_ErrorCnt),
      m_RecvBuffer(in_Session.m_RecvBuffer) {
}

// OFFSET: 0x0040C223
// FUNCTION: fn_00533
CZsvrAcceptThread::lCSession::~lCSession() {
}

// OFFSET: 0x0040C2F7
// FUNCTION: fn_00538
bool CZsvrAcceptThread::CreateListenSocket() {
  static_assert(sizeof(lCSession) == 0x28, "");
  static_assert(sizeof(CZsvrAcceptThread) == 0x18C, "");

  m_ListenSocket = WSASocketA(AF_INET, SOCK_STREAM, 0, NULL, 0, WSA_FLAG_OVERLAPPED);
  if (m_ListenSocket == INVALID_SOCKET) {
    MessageBoxA(NULL, "WSASocket() failed: listener", "error", MB_OK);
    return false;
  }

  sockaddr_in addr;
  memset(&addr, 0, sizeof(addr));
  addr.sin_family = AF_INET;
  addr.sin_addr.s_addr = m_IPAddr;
  addr.sin_port = htons(m_Port);

  if (bind(m_ListenSocket, (sockaddr*)&addr, sizeof(addr)) == SOCKET_ERROR) {
    MessageBoxA(NULL, "bind() failed: listener", "error", MB_OK);
    return false;
  }

  if (listen(m_ListenSocket, 20) == SOCKET_ERROR) {
    MessageBoxA(NULL, "listen() failed: listener", "error", MB_OK);
    return false;
  }

  FD_ZERO(&m_ReadSet);
  FD_SET(m_ListenSocket, &m_ReadSet);

  NOutputTextMgr::GetObj()->InsertFmt("[listen] ZSVR %s:%d", fn_02420(NIPAddr(m_IPAddr)), m_Port);
  NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\czsvracceptthread.cpp", 109,
                                        "[listen] ZSVR %s:%d", fn_02420(NIPAddr(m_IPAddr)), m_Port);
  return true;
}

// OFFSET: 0x0040C447
// FUNCTION: fn_00539
bool CZsvrAcceptThread::CreateInstance(const unsigned long in_IPAddr, const short in_Port) {
  if (m_cpSelf != NULL)
    return false;

  m_cpSelf = new (std::nothrow) CZsvrAcceptThread(in_IPAddr, in_Port);
  if (m_cpSelf == NULL)
    return false;

  if (!m_cpSelf->isOK()) {
    delete m_cpSelf;
    m_cpSelf = NULL;
    return false;
  }
  return true;
}

// OFFSET: 0x0040C4BA
// FUNCTION: fn_00540
void CZsvrAcceptThread::CloseListenSocket() {
  if (m_ListenSocket != INVALID_SOCKET) {
    closesocket(m_ListenSocket);
    m_ListenSocket = INVALID_SOCKET;
  }
}

// OFFSET: 0x0040C4D2
// FUNCTION: fn_00541
void CZsvrAcceptThread::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}

// OFFSET: 0x0040C4EA
// FUNCTION: fn_00542
void CZsvrAcceptThread::PostThreadQuitMessage() {
  m_MessageQueue.Put(N3MSGID(N3Object::CZsvrAcceptThread, 0), 0, 0);
}

// OFFSET: 0x0040C4FC
// FUNCTION: fn_00543
bool CZsvrAcceptThread::Begin() {
  NOutputTextMgr::GetObj()->InsertFmt("ZSVR wait %s(%d)", fn_02420(NIPAddr(m_IPAddr)), m_Port);
  return N3Thread::Begin();
}



namespace std {
// OFFSET: 0x0040BC20
// FUNCTION: fn_00518
template <>
template <>
typename _Tree<_Tmap_traits<SOCKET, CZsvrAcceptThread::lCSession, less<SOCKET>, allocator<pair<const SOCKET, CZsvrAcceptThread::lCSession>>, false>>::_Nodeptr _Tree<_Tmap_traits<SOCKET, CZsvrAcceptThread::lCSession, less<SOCKET>, allocator<pair<const SOCKET, CZsvrAcceptThread::lCSession>>, false>>::_Buynode<const pair<const SOCKET, CZsvrAcceptThread::lCSession>&>(const pair<const SOCKET, CZsvrAcceptThread::lCSession>& _Val) {
  _Nodeptr _Pnode = _Buynode0();
  _Pnode->_Color = _Red;
  _Pnode->_Isnil = false;
  _TRY_BEGIN
  _Alnode_traits::construct(_Getal(), _STD addressof(_Pnode->_Myval), _Val);
  _CATCH_ALL
  _Freenode0(_Pnode);
  _RERAISE;
  _CATCH_END
  return (_Pnode);
}
// OFFSET: 0x0040BD92
// FUNCTION: fn_00521
template <>
template <>
typename _Tree<_Tmap_traits<SOCKET, CZsvrAcceptThread::lCSession, less<SOCKET>, allocator<pair<const SOCKET, CZsvrAcceptThread::lCSession>>, false>>::_Pairib _Tree<_Tmap_traits<SOCKET, CZsvrAcceptThread::lCSession, less<SOCKET>, allocator<pair<const SOCKET, CZsvrAcceptThread::lCSession>>, false>>::_Insert_nohint<const pair<const SOCKET, CZsvrAcceptThread::lCSession>&, _Not_a_node_tag>(bool _Leftish, const pair<const SOCKET, CZsvrAcceptThread::lCSession>& _Val, _Not_a_node_tag _Newnode) {
  auto& _My_data = this->_Get_data();
  _TRY_BEGIN
  _Nodeptr _Wherenode = _My_data._Myhead;
  _Nodeptr _Trynode = _Wherenode->_Parent;
  bool _Addleft = true;
  while (!_Trynode->_Isnil) {
    _Wherenode = _Trynode;
    if (_Leftish) {
      _Addleft = !_DEBUG_LT_PRED(this->_Getcomp(), this->_Key(_Trynode), this->_Kfn(_Val));
    } else {
      _Addleft = _DEBUG_LT_PRED(this->_Getcomp(), this->_Kfn(_Val), this->_Key(_Trynode));
    }
    _Trynode = _Addleft ? _Trynode->_Left : _Trynode->_Right;
  }
  {
    iterator _Where = iterator(_Wherenode, _STD addressof(_My_data));
    if (!_Addleft) {
    } else if (_Where == begin()) {
      return (_Pairib(_Insert_at(true, _Wherenode, _Val, _Newnode), true));
    } else {
      --_Where;
    }
    if (_DEBUG_LT_PRED(this->_Getcomp(), this->_Key(_Where._Ptr), this->_Kfn(_Val))) {
      return (_Pairib(_Insert_at(_Addleft, _Wherenode, _Val, _Newnode), true));
    } else {
      _Destroy_if_node(_Newnode);
      return (_Pairib(_Where, false));
    }
  }
  _CATCH_ALL
  _Destroy_if_node(_Newnode);
  _RERAISE;
  _CATCH_END
}

}
