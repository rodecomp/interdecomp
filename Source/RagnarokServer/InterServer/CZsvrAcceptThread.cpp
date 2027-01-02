#include <winsock2.h>
#include <windows.h>
#include <timeapi.h>
#include <cstddef>
#include <mmsystem.h>
#include <map>
#include <new>
#include <vector>

#include "RagnarokServer/InterServer/ZSvr/CZsvrMgr.h"
#include "RagnarokServer/shared/CServerInfoMgr.h"
#include "RagnarokServer/shared/N3DataTransferMgr.h"
#include "RagnarokServer/shared/N3Inter.h"
#include "RagnarokServer/shared/N3MessageMgr.h"
#include "RagnarokServer/shared/N3MessageQueue.h"
#include "RagnarokServer/shared/N3Object.h"
#include "RagnarokServer/shared/N3Thread.h"
#include "RagnarokServer/shared/NCriticalErrorLog.h"
#include "RagnarokServer/shared/NIPAddr.h"
#include "RagnarokServer/shared/NOutputTextMgr.h"

const char* NIPAddapter(const NIPAddr& in_IPAddr);


#pragma pack(push, 1)
struct ZsvrAuthPacket {
  /* 0000 */ short m_PacketType;
  /* 0002 */ unsigned long m_IPAddr;
  /* 0006 */ short m_Port;
  /* 0008 */ int m_ZSID;
};
#pragma pack(pop)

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
    // OFFSET: 0x0040C223
    // FUNCTION: fn_00533
    virtual ~lCSession() {
    }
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

namespace std {
typedef _Tree_node<pair<const SOCKET, CZsvrAcceptThread::lCSession>, void*> CZsvrSessionNode;
typedef _Tmap_traits<SOCKET, CZsvrAcceptThread::lCSession, less<SOCKET>,
                     allocator<pair<const SOCKET, CZsvrAcceptThread::lCSession> >, 0>
    CZsvrSessionTraits;
typedef _Tree_val<_Tree_simple_types<pair<const SOCKET, CZsvrAcceptThread::lCSession> > > CZsvrSessionTreeVal;

// OFFSET: 0x0040C0C0
// FUNCTION: fn_00529
template <>
_Tree_comp_alloc<CZsvrSessionTraits>::~_Tree_comp_alloc() noexcept {
  _Freeheadnode(_Get_data()._Myhead);
}

// OFFSET: 0x0040C067
// FUNCTION: fn_00528
template <>
_Tree<CZsvrSessionTraits>::~_Tree() noexcept {
  _Tidy();
}

// OFFSET: 0x0040BE4A
// FUNCTION: fn_00522
template <>
map<SOCKET, CZsvrAcceptThread::lCSession>::map() : _Mybase(key_compare()) {
}

}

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

  NOutputTextMgr::GetObj()->InsertFmt("[listen] ZSVR %s:%d", NIPAddapter(NIPAddr(m_IPAddr)), m_Port);
  NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\czsvracceptthread.cpp", 109,
                                        "[listen] ZSVR %s:%d", NIPAddapter(NIPAddr(m_IPAddr)), m_Port);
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
  NOutputTextMgr::GetObj()->InsertFmt("ZSVR wait %s(%d)", NIPAddapter(NIPAddr(m_IPAddr)), m_Port);
  return N3Thread::Begin();
}



namespace std {
// OFFSET: 0x0040CF3D
// FUNCTION: fn_00550
template <>
void allocator<CZsvrSessionNode>::deallocate(CZsvrSessionNode* _Ptr, size_t _Count) {
  _Deallocate<8, 0>(_Ptr, _Count * sizeof(CZsvrSessionNode));
}

// OFFSET: 0x0040CDF9
// FUNCTION: fn_00545
template <>
CZsvrSessionNode* _Tree_comp_alloc<CZsvrSessionTraits>::_Buyheadnode() {
  _Alnode& _Al = _Getal();
  CZsvrSessionNode* _Pnode = _Al.allocate(1);
  _TRY_BEGIN
  _Alnode_traits::construct(_Al, addressof(_Pnode->_Left), _Pnode);
  _Alnode_traits::construct(_Al, addressof(_Pnode->_Parent), _Pnode);
  _Alnode_traits::construct(_Al, addressof(_Pnode->_Right), _Pnode);
  _CATCH_ALL
  _Al.deallocate(_Pnode, 1);
  _RERAISE;
  _CATCH_END
  _Pnode->_Color = _Black;
  _Pnode->_Isnil = true;
  return _Pnode;
}

// OFFSET: 0x0040CE46
// FUNCTION: fn_00546
template <>
CZsvrSessionNode* _Tree_comp_alloc<CZsvrSessionTraits>::_Buynode0() {
  _Alnode& _Al = _Getal();
  CZsvrSessionNode* _Pnode = _Al.allocate(1);
  CZsvrSessionTreeVal& _My_data = _Get_data();
  _TRY_BEGIN
  _Alnode_traits::construct(_Al, addressof(_Pnode->_Left), _My_data._Myhead);
  _Alnode_traits::construct(_Al, addressof(_Pnode->_Parent), _My_data._Myhead);
  _Alnode_traits::construct(_Al, addressof(_Pnode->_Right), _My_data._Myhead);
  _CATCH_ALL
  _Al.deallocate(_Pnode, 1);
  _RERAISE;
  _CATCH_END
  return _Pnode;
}

// OFFSET: 0x0040CE99
// FUNCTION: fn_00547
template <>
void _Tree<CZsvrSessionTraits>::_Erase(CZsvrSessionNode* _Rootnode) {
  for (CZsvrSessionNode* _Pnode = _Rootnode; !_Pnode->_Isnil; _Rootnode = _Pnode) {
    _Erase(_Pnode->_Right);
    _Pnode = _Pnode->_Left;
    _Alnode& _Al = this->_Getal();
    _Alnode_traits::destroy(_Al, addressof(_Rootnode->_Myval));
    _Al.deallocate(_Rootnode, 1);
  }
}

// OFFSET: 0x0040CED9
// FUNCTION: fn_00548
template <>
void _Tree_comp_alloc<CZsvrSessionTraits>::_Freenode0(CZsvrSessionNode* _Pnode) {
  CZsvrSessionNode::_Freenode0(_Getal(), _Pnode);
}

// OFFSET: 0x0040CEEC
// FUNCTION: fn_00549
template <>
void _Tree<CZsvrSessionTraits>::clear() noexcept {
  CZsvrSessionTreeVal& _My_data = this->_Get_data();
  CZsvrSessionNode* _Head = _My_data._Myhead;
  _Erase(_My_data._Root());
  _My_data._Root() = _Head;
  _My_data._Lmost() = _Head;
  _My_data._Rmost() = _Head;
  _My_data._Mysize = 0;
}

// OFFSET: 0x0040CFA0
// FUNCTION: fn_00552
template <>
_Tree<CZsvrSessionTraits>::iterator _Tree<CZsvrSessionTraits>::erase(const_iterator _Where) {
  auto& _My_data = this->_Get_data();
  const_iterator _Successor = _Where;
  ++_Successor;
  CZsvrSessionNode* _Erasednode = _My_data._Extract(_Where);
  _Alnode& _Al = this->_Getal();
  _Alnode_traits::destroy(_Al, addressof(_Erasednode->_Myval));
  _Al.deallocate(_Erasednode, 1);
  return iterator(_Successor._Ptr, addressof(_My_data));
}

// OFFSET: 0x0040CF53
// FUNCTION: fn_00551
template <>
_Tree<CZsvrSessionTraits>::iterator _Tree<CZsvrSessionTraits>::erase(const_iterator _First, const_iterator _Last) {
  if (_First == begin() && _Last == end()) {
    clear();
    return begin();
  }
  while (_First != _Last) {
    erase(_First++);
  }
  return iterator(_First._Ptr, addressof(this->_Get_data()));
}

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
// OFFSET: 0x0040BC70
// FUNCTION: fn_00519
template <>
template <>
typename _Tree<_Tmap_traits<SOCKET, CZsvrAcceptThread::lCSession, less<SOCKET>, allocator<pair<const SOCKET, CZsvrAcceptThread::lCSession>>, false>>::iterator _Tree<_Tmap_traits<SOCKET, CZsvrAcceptThread::lCSession, less<SOCKET>, allocator<pair<const SOCKET, CZsvrAcceptThread::lCSession>>, false>>::_Insert_at<const pair<const SOCKET, CZsvrAcceptThread::lCSession>&, _Not_a_node_tag>(bool _Addleft, _Nodeptr _Wherenode, const pair<const SOCKET, CZsvrAcceptThread::lCSession>& _Val, _Not_a_node_tag _Node) {
  auto& _My_data = this->_Get_data();
  if (max_size() - 1 <= _My_data._Mysize) {
    _Destroy_if_node(_Node);
    _Xlength_error("map/set<T> too long");
  }
  _Nodeptr _Newnode = _Buynode(_Val);
  ++_My_data._Mysize;
  _Newnode->_Parent = _Wherenode;
  if (_Wherenode == _My_data._Myhead) {
    _My_data._Root() = _Newnode;
    _My_data._Lmost() = _Newnode;
    _My_data._Rmost() = _Newnode;
  } else if (_Addleft) {
    _Wherenode->_Left = _Newnode;
    if (_Wherenode == _My_data._Lmost()) {
      _My_data._Lmost() = _Newnode;
    }
  } else {
    _Wherenode->_Right = _Newnode;
    if (_Wherenode == _My_data._Rmost()) {
      _My_data._Rmost() = _Newnode;
    }
  }
  for (_Nodeptr _Pnode = _Newnode; _Pnode->_Parent->_Color == this->_Red;) {
    if (_Pnode->_Parent == _Pnode->_Parent->_Parent->_Left) {
      _Wherenode = _Pnode->_Parent->_Parent->_Right;
      if (_Wherenode->_Color == this->_Red) {
        _Pnode->_Parent->_Color = this->_Black;
        _Wherenode->_Color = this->_Black;
        _Pnode->_Parent->_Parent->_Color = this->_Red;
        _Pnode = _Pnode->_Parent->_Parent;
      } else {
        if (_Pnode == _Pnode->_Parent->_Right) {
          _Pnode = _Pnode->_Parent;
          _My_data._Lrotate(_Pnode);
        }
        _Pnode->_Parent->_Color = this->_Black;
        _Pnode->_Parent->_Parent->_Color = this->_Red;
        _My_data._Rrotate(_Pnode->_Parent->_Parent);
      }
    } else {
      _Wherenode = _Pnode->_Parent->_Parent->_Left;
      if (_Wherenode->_Color == this->_Red) {
        _Pnode->_Parent->_Color = this->_Black;
        _Wherenode->_Color = this->_Black;
        _Pnode->_Parent->_Parent->_Color = this->_Red;
        _Pnode = _Pnode->_Parent->_Parent;
      } else {
        if (_Pnode == _Pnode->_Parent->_Left) {
          _Pnode = _Pnode->_Parent;
          _My_data._Rrotate(_Pnode);
        }
        _Pnode->_Parent->_Color = this->_Black;
        _Pnode->_Parent->_Parent->_Color = this->_Red;
        _My_data._Lrotate(_Pnode->_Parent->_Parent);
      }
    }
  }
  _My_data._Root()->_Color = this->_Black;
  return (iterator(_Newnode, _STD addressof(_My_data)));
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

// OFFSET: 0x0040C559
// FUNCTION: fn_00544
unsigned int CZsvrAcceptThread::ThreadFunction() {
  while (true) {
    if (WaitForSingleObject(m_MessageQueue.GetSemaphoreHandle(), 0) == WAIT_OBJECT_0) {
      std::tr1::tuple<bool, const unsigned int, const unsigned int, const unsigned int> message = m_MessageQueue.Get();
      if (std::tr1::get<0>(message) == true) {
        switch (std::tr1::get<1>(message)) {
        case N3MSGID(N3Object::CZsvrAcceptThread, 0):
          return 0;
        default:
          NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\czsvracceptthread.cpp", 147, "unknown message receive(Msg:0x%X)", std::tr1::get<1>(message));
          break;
        }
      }
    }

    fd_set readSet = m_ReadSet;
    timeval timeout;
    timeout.tv_sec = 0;
    timeout.tv_usec = 10000;
    int result = select(readSet.fd_count, &readSet, NULL, NULL, &timeout);
    if (result == SOCKET_ERROR)
      continue;
    if (result == 0)
      continue;

    if (result > 0) {
      if (FD_ISSET(m_ListenSocket, &readSet)) {
        sockaddr_in addr = {0};
        int addrLength = sizeof(addr);
        SOCKET socket = WSAAccept(m_ListenSocket, (sockaddr*)&addr, &addrLength, NULL, 0);
        if (socket == INVALID_SOCKET)
          continue;

        if (!m_Sessions.insert(std::pair<const SOCKET, lCSession>(socket, lCSession(socket, addr.sin_addr.s_addr))).second) {
          NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\czsvracceptthread.cpp", 184, "ZSVR(%s) auth fail: unknown", NIPAddapter(NIPAddr(addr.sin_addr.s_addr)));
          closesocket(socket);
        } else {
          FD_SET(socket, &m_ReadSet);
          NOutputTextMgr::GetObj()->InsertFmt("ZSVR(%s) accept", NIPAddapter(NIPAddr(addr.sin_addr.s_addr)));
          NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\czsvracceptthread.cpp", 191, "ZSVR(%s) accept", NIPAddapter(NIPAddr(addr.sin_addr.s_addr)));
        }
      }

      for (std::map<SOCKET, lCSession>::iterator it = m_Sessions.begin(); it != m_Sessions.end(); ++it) {
        lCSession& session = it->second;
        if (FD_ISSET(session.m_Socket, &readSet)) {
          char buffer[sizeof(ZsvrAuthPacket)] = {0};
          int length = recv(session.m_Socket, buffer, sizeof(buffer), 0);
          if (length <= 0) {
            ++session.m_ErrorCnt;
            NOutputTextMgr::GetObj()->InsertFmt("ZSVR(%s) auth fail : disconnect", NIPAddapter(NIPAddr(session.m_IPAddr)));
            NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\czsvracceptthread.cpp", 206, "ZSVR(%s) auth fail : disconnect", NIPAddapter(NIPAddr(session.m_IPAddr)));
          } else {
            session.m_RecvBuffer.insert(session.m_RecvBuffer.end(), buffer, buffer + length);
          }
        }
      }
    }

    unsigned long now = timeGetTime();
    for (std::map<SOCKET, lCSession>::iterator it = m_Sessions.begin(); it != m_Sessions.end(); ++it) {
      lCSession& session = it->second;
      if (session.m_RecvBuffer.size() > sizeof(ZsvrAuthPacket)) {
        NOutputTextMgr::GetObj()->InsertFmt("ZSVR(%s) auth fail : auth packet size error", NIPAddapter(NIPAddr(session.m_IPAddr)));
        NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\czsvracceptthread.cpp", 226, "ZSVR(%s) auth fail : auth packet size error", NIPAddapter(NIPAddr(session.m_IPAddr)));
        ++session.m_ErrorCnt;
      } else if (session.m_RecvBuffer.size() == sizeof(ZsvrAuthPacket)) {
        const ZsvrAuthPacket* packet = (const ZsvrAuthPacket*)session.m_RecvBuffer.data();
        if (0x2A3B == packet->m_PacketType) {
          unsigned long publicIP = CServerInfoMgr::GetObj()->GetServerIPAddr(packet->m_ZSID);
          unsigned long privateIP = CServerInfoMgr::GetObj()->GetServerPrivateIPAddr(packet->m_ZSID);
          if (session.m_IPAddr == publicIP || session.m_IPAddr == privateIP) {
            session.m_bAuth = true;
            session.m_ZSID = packet->m_ZSID;
            NOutputTextMgr::GetObj()->InsertFmt("ZSVR(%s) auth success", NIPAddapter(NIPAddr(session.m_IPAddr)));
            NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\czsvracceptthread.cpp", 251, "ZSVR(%s) auth success", NIPAddapter(NIPAddr(session.m_IPAddr)));
          } else {
            NOutputTextMgr::GetObj()->InsertFmt("ZSVR(%s) auth fail : not registered ip addr", NIPAddapter(NIPAddr(session.m_IPAddr)));
            NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\czsvracceptthread.cpp", 256, "ZSVR(%s) auth fail : not registered ip addr", NIPAddapter(NIPAddr(session.m_IPAddr)));
            ++session.m_ErrorCnt;
          }
        } else {
          NOutputTextMgr::GetObj()->InsertFmt("ZSVR(%s) auth fail : unknown auth packet", NIPAddapter(NIPAddr(session.m_IPAddr)));
          NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\czsvracceptthread.cpp", 263, "ZSVR(%s) auth fail : unknown auth packet", NIPAddapter(NIPAddr(session.m_IPAddr)));
          ++session.m_ErrorCnt;
        }
      } else if (session.m_AcceptTime + 10000 < now) {
        NOutputTextMgr::GetObj()->InsertFmt("ZSVR(%s) auth timeout", NIPAddapter(NIPAddr(session.m_IPAddr)));
        NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\czsvracceptthread.cpp", 270, "ZSVR(%s) auth timeout", NIPAddapter(NIPAddr(session.m_IPAddr)));
        ++session.m_ErrorCnt;
      }
    }

    for (std::map<SOCKET, lCSession>::iterator it = m_Sessions.begin(); it != m_Sessions.end();) {
      lCSession& session = it->second;
      if (session.m_ErrorCnt <= 0 && session.m_bAuth != true) {
        ++it;
        continue;
      }

      if (session.m_bAuth == true) {
        std::vector<unsigned char> data;
        data.insert(data.end(), (unsigned char*)&session.m_IPAddr, (unsigned char*)&session.m_IPAddr + sizeof(session.m_IPAddr));
        data.insert(data.end(), (unsigned char*)&session.m_ZSID, (unsigned char*)&session.m_ZSID + sizeof(session.m_ZSID));
        N3MessageMgr::GetObj()->Post(CZsvrMgr::GetObj()->GetMyID(), N3MSGID(N3Object::CZsvrMgr, 0), session.m_Socket,
                                     N3DataTransferMgr::GetObj()->Put(data));
      } else {
        closesocket(session.m_Socket);
      }
      FD_CLR(session.m_Socket, &m_ReadSet);
      it = m_Sessions.erase(it);
    }
  }
}
