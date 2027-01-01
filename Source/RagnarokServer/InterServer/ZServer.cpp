#include "RagnarokServer/InterServer/ZServer.h"
#include <timeapi.h>
#include <cstddef>
#include <cstring>
#include <new>
#include <utility>
#include <vector>

#include "RagnarokServer/InterServer/IGuildMgr.h"
#include "RagnarokServer/InterServer/Ranking/CRankingMgr.h"
#include "RagnarokServer/InterServer/Statistics/MapStatisticLogMgr.h"
#include "RagnarokServer/InterServer/Statistics/ZSvrStatisticLogMgr.h"
#include "RagnarokServer/shared/CMapInfoMgr.h"
#include "RagnarokServer/shared/CServerInfoMgr.h"
#include "RagnarokServer/shared/NCriticalErrorLog.h"

int GetGuildWarEnabled(int in_Type);

namespace std {
typedef pair<const string, int> ZServerMapPair;
typedef _Tree_node<ZServerMapPair, void*> ZServerMapNode;
typedef _Tmap_traits<string, int, less<string>, allocator<ZServerMapPair>, false> ZServerMapTraits;
typedef _Tree_val<_Tree_simple_types<ZServerMapPair> > ZServerMapTreeVal;

// OFFSET: 0x0040CFE0
// FUNCTION: fn_00553
template <>
template <>
inline pair<string, int>::pair(string&& _Val1, int&& _Val2) noexcept : first(_STD forward<string>(_Val1)), second(_STD forward<int>(_Val2)) {
}

// OFFSET: 0x0040D31F
// FUNCTION: fn_00559
template <>
inline pair<string, int> make_pair(string&& _Val1, int&& _Val2) {
  return (pair<string, int>(_STD forward<string>(_Val1), _STD forward<int>(_Val2)));
}

// OFFSET: 0x0040D4D2
// FUNCTION: fn_00566
template <>
_Tree_comp_alloc<ZServerMapTraits>::~_Tree_comp_alloc() noexcept {
  _Freeheadnode(_Get_data()._Myhead);
}

// OFFSET: 0x0040D479
// FUNCTION: fn_00565
template <>
_Tree<ZServerMapTraits>::~_Tree() noexcept {
  _Tidy();
}

// OFFSET: 0x0040D37C
// FUNCTION: fn_00561
template <>
map<string, int>::map() : _Mybase(key_compare()) {
}

// OFFSET: 0x0040DEC7
// FUNCTION: fn_00599
template <>
void _Tree<ZServerMapTraits>::_Destroy_if_node(ZServerMapNode* _Newnode) {
  _Alnode& _Al = this->_Getal();
  _Alnode_traits::destroy(_Al, addressof(_Newnode->_Myval));
  ZServerMapNode::_Freenode0(_Al, _Newnode);
}




// OFFSET: 0x0040D083
// FUNCTION: fn_00555
template <>
template <>
_Tree_iterator<ZServerMapTreeVal> _Tree<ZServerMapTraits>::_Insert_at(bool _Addleft, ZServerMapNode* _Wherenode,
                                                                      const ZServerMapPair& _Val,
                                                                      ZServerMapNode* _Node) {
  ZServerMapTreeVal& _My_data = this->_Get_data();
  if (max_size() - 1 <= _My_data._Mysize) {
    _Destroy_if_node(_Node);
    _Xlength_error("map/set<T> too long");
  }
  ZServerMapNode* _Newnode = _Buy_if_not_node(_Node, _Val);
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
  for (ZServerMapNode* _Pnode = _Newnode; _Pnode->_Parent->_Color == this->_Red;) {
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
  return (_Tree_iterator<ZServerMapTreeVal>(_Newnode, addressof(_My_data)));
}

// OFFSET: 0x0040D1A8
// FUNCTION: fn_00556
template <>
template <>
pair<_Tree_iterator<ZServerMapTreeVal>, bool> _Tree<ZServerMapTraits>::_Insert_nohint(bool _Leftish,
                                                                                      const ZServerMapPair& _Val,
                                                                                      ZServerMapNode* _Newnode) {
  ZServerMapTreeVal& _My_data = this->_Get_data();
  _TRY_BEGIN
  ZServerMapNode* _Wherenode = _My_data._Myhead;
  ZServerMapNode* _Trynode = _Wherenode->_Parent;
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
  _Tree_iterator<ZServerMapTreeVal> _Where = _Tree_iterator<ZServerMapTreeVal>(_Wherenode, addressof(_My_data));
  if (!_Addleft) {
  } else if (_Where == begin()) {
    return (pair<_Tree_iterator<ZServerMapTreeVal>, bool>(_Insert_at(true, _Wherenode, _Val, _Newnode), true));
  } else {
    --_Where;
  }
  if (_DEBUG_LT_PRED(this->_Getcomp(), this->_Key(_Where._Ptr), this->_Kfn(_Val))) {
    return (pair<_Tree_iterator<ZServerMapTreeVal>, bool>(_Insert_at(_Addleft, _Wherenode, _Val, _Newnode), true));
  } else {
    _Destroy_if_node(_Newnode);
    return (pair<_Tree_iterator<ZServerMapTreeVal>, bool>(_Where, false));
  }
  _CATCH_ALL
  _Destroy_if_node(_Newnode);
  _RERAISE;
  _CATCH_END
}

// OFFSET: 0x0040DFA3
// FUNCTION: fn_00603
template <>
void allocator<ZServerMapNode>::deallocate(ZServerMapNode* _Ptr, size_t _Count) {
  _Deallocate<8, 0>(_Ptr, _Count * sizeof(ZServerMapNode));
}

// OFFSET: 0x0040DE27
// FUNCTION: fn_00597
template <>
ZServerMapNode* _Tree_comp_alloc<ZServerMapTraits>::_Buyheadnode() {
  _Alnode& _Al = _Getal();
  ZServerMapNode* _Pnode = _Al.allocate(1);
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

// OFFSET: 0x0040DE74
// FUNCTION: fn_00598
template <>
ZServerMapNode* _Tree_comp_alloc<ZServerMapTraits>::_Buynode0() {
  _Alnode& _Al = _Getal();
  ZServerMapNode* _Pnode = _Al.allocate(1);
  ZServerMapTreeVal& _My_data = _Get_data();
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

// OFFSET: 0x0040DEF4
// FUNCTION: fn_00600
template <>
void _Tree<ZServerMapTraits>::_Erase(ZServerMapNode* _Rootnode) {
  for (ZServerMapNode* _Pnode = _Rootnode; !_Pnode->_Isnil; _Rootnode = _Pnode) {
    _Erase(_Pnode->_Right);
    _Pnode = _Pnode->_Left;
    _Alnode& _Al = this->_Getal();
    _Alnode_traits::destroy(_Al, addressof(_Rootnode->_Myval));
    _Al.deallocate(_Rootnode, 1);
  }
}

// OFFSET: 0x0040DF3F
// FUNCTION: fn_00601
template <>
void _Tree_comp_alloc<ZServerMapTraits>::_Freenode0(ZServerMapNode* _Pnode) {
  ZServerMapNode::_Freenode0(_Getal(), _Pnode);
}


// OFFSET: 0x0040D033
// FUNCTION: fn_00554
template <>
template <>
inline ZServerMapNode* _Tree_comp_alloc<ZServerMapTraits>::_Buynode(pair<string, int>&& _Val) {
  ZServerMapNode* _Pnode = _Buynode0();
  _Pnode->_Color = _Red;
  _Pnode->_Isnil = false;
  _TRY_BEGIN
  _Alnode_traits::construct(_Getal(), addressof(_Pnode->_Myval), _STD forward<pair<string, int> >(_Val));
  _CATCH_ALL
  _Freenode0(_Pnode);
  _RERAISE;
  _CATCH_END
  return _Pnode;
}

// OFFSET: 0x0040D2F8
// FUNCTION: fn_00558
template <>
template <>
inline pair<_Tree_iterator<ZServerMapTreeVal>, bool> _Tree<ZServerMapTraits>::emplace(pair<string, int>&& _Val) {
  ZServerMapNode* _Newnode = this->_Buynode(_STD forward<pair<string, int> >(_Val));
  return (_Insert_nohint(false, _Newnode->_Myval, _Newnode));
}

// OFFSET: 0x0040DF52
// FUNCTION: fn_00602
template <>
void _Tree<ZServerMapTraits>::clear() noexcept {
  ZServerMapTreeVal& _My_data = this->_Get_data();
  ZServerMapNode* _Head = _My_data._Myhead;
  _Erase(_My_data._Root());
  _My_data._Root() = _Head;
  _My_data._Lmost() = _Head;
  _My_data._Rmost() = _Head;
  _My_data._Mysize = 0;
}

// OFFSET: 0x0040E006
// FUNCTION: fn_00605
template <>
_Tree<ZServerMapTraits>::iterator _Tree<ZServerMapTraits>::erase(const_iterator _Where) {
  auto& _My_data = this->_Get_data();
  const_iterator _Successor = _Where;
  ++_Successor;
  ZServerMapNode* _Erasednode = _My_data._Extract(_Where);
  _Alnode& _Al = this->_Getal();
  _Alnode_traits::destroy(_Al, addressof(_Erasednode->_Myval));
  _Al.deallocate(_Erasednode, 1);
  return iterator(_Successor._Ptr, addressof(_My_data));
}

// OFFSET: 0x0040DFB9
// FUNCTION: fn_00604
template <>
_Tree<ZServerMapTraits>::iterator _Tree<ZServerMapTraits>::erase(const_iterator _First, const_iterator _Last) {
  if (_First == begin() && _Last == end()) {
    clear();
    return begin();
  }
  while (_First != _Last) {
    erase(_First++);
  }
  return iterator(_First._Ptr, addressof(this->_Get_data()));
}

typedef pair<const int, CZServer*> ZServerPtrPair;
typedef _Tree_node<ZServerPtrPair, void*> ZServerPtrNode;
typedef _Tmap_traits<int, CZServer*, less<int>, allocator<ZServerPtrPair>, false> ZServerPtrTraits;
typedef _Tree_val<_Tree_simple_types<ZServerPtrPair> > ZServerPtrTreeVal;

// OFFSET: 0x0040E234
// FUNCTION: fn_00608
template <>
template <>
inline ZServerPtrNode* _Tree<ZServerPtrTraits>::_Lbound(const int& _Keyval) const {
  ZServerPtrNode* _Wherenode = this->_Get_data()._Myhead;
  ZServerPtrNode* _Pnode = _Wherenode->_Parent;
  while (!_Pnode->_Isnil) {
    if (_Compare(this->_Key(_Pnode), _Keyval)) {
      _Pnode = _Pnode->_Right;
    } else {
      _Wherenode = _Pnode;
      _Pnode = _Pnode->_Left;
    }
  }
  return _Wherenode;
}

// OFFSET: 0x0040E161
// FUNCTION: fn_00607
template <>
template <>
inline pair<_Tree_iterator<ZServerPtrTreeVal>, bool> _Tree<ZServerPtrTraits>::_Insert_nohint(bool _Leftish, ZServerPtrPair& _Val,
                                                                                             ZServerPtrNode* _Newnode) {
  auto& _My_data = this->_Get_data();
  _TRY_BEGIN
  ZServerPtrNode* _Wherenode = _My_data._Myhead;
  ZServerPtrNode* _Trynode = _Wherenode->_Parent;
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
  iterator _Where = iterator(_Wherenode, addressof(_My_data));
  if (!_Addleft) {
  } else if (_Where == begin()) {
    return (pair<iterator, bool>(_Insert_at(true, _Wherenode, _Val, _Newnode), true));
  } else {
    --_Where;
  }
  if (_DEBUG_LT_PRED(this->_Getcomp(), this->_Key(_Where._Ptr), this->_Kfn(_Val))) {
    return (pair<iterator, bool>(_Insert_at(_Addleft, _Wherenode, _Val, _Newnode), true));
  } else {
    _Destroy_if_node(_Newnode);
    return (pair<iterator, bool>(_Where, false));
  }
  _CATCH_ALL
  _Destroy_if_node(_Newnode);
  _RERAISE;
  _CATCH_END
}

// OFFSET: 0x0040E052
// FUNCTION: fn_00606
template <>
template <>
inline _Tree_iterator<ZServerPtrTreeVal> _Tree<ZServerPtrTraits>::_Insert_hint(_Tree_const_iterator<ZServerPtrTreeVal> _Where, ZServerPtrPair& _Val,
                                                                               ZServerPtrNode* _Newnode) {
  const_iterator _Next;
  bool _Leftish = false;
  auto& _My_data = this->_Get_data();
  _TRY_BEGIN
  if (size() == 0) {
    return (_Insert_at(true, _My_data._Myhead, _Val, _Newnode));
  } else if (_Where == begin()) {
    if (_DEBUG_LT_PRED(this->_Getcomp(), this->_Kfn(_Val), this->_Key(_Where._Ptr))) {
      return (_Insert_at(true, _Where._Ptr, _Val, _Newnode));
    }
  } else if (_Where == end()) {
    if (_DEBUG_LT_PRED(this->_Getcomp(), this->_Key(_My_data._Rmost()), this->_Kfn(_Val))) {
      return (_Insert_at(false, _My_data._Rmost(), _Val, _Newnode));
    }
  } else if (_DEBUG_LT_PRED(this->_Getcomp(), this->_Kfn(_Val), this->_Key(_Where._Ptr)) &&
             _DEBUG_LT_PRED(this->_Getcomp(), this->_Key((--(_Next = _Where))._Ptr), this->_Kfn(_Val))) {
    if (_Next._Ptr->_Right->_Isnil) {
      return (_Insert_at(false, _Next._Ptr, _Val, _Newnode));
    } else {
      return (_Insert_at(true, _Where._Ptr, _Val, _Newnode));
    }
  } else if (_DEBUG_LT_PRED(this->_Getcomp(), this->_Key(_Where._Ptr), this->_Kfn(_Val)) &&
             (++(_Next = _Where) == end() || _DEBUG_LT_PRED(this->_Getcomp(), this->_Kfn(_Val), this->_Key(_Next._Ptr)))) {
    if (_Where._Ptr->_Right->_Isnil) {
      return (_Insert_at(false, _Where._Ptr, _Val, _Newnode));
    } else {
      return (_Insert_at(true, _Next._Ptr, _Val, _Newnode));
    }
  }
  _CATCH_ALL
  _Destroy_if_node(_Newnode);
  _RERAISE;
  _CATCH_END
  return (_Insert_nohint(_Leftish, _Val, _Newnode).first);
}

// OFFSET: 0x0040E261
// FUNCTION: fn_00609
template <>
template <>
pair<_Tree_iterator<ZServerPtrTreeVal>, bool> map<int, CZServer*>::_Try_emplace(const int& _Keyval) {
  _Tree_iterator<ZServerPtrTreeVal> _Where = _Mybase::lower_bound(_Keyval);
  if (_Where == _Mybase::end() || _DEBUG_LT_PRED(_Mybase::_Getcomp(), _Keyval, _Mybase::_Key(_Where._Ptr))) {
    return (pair<_Tree_iterator<ZServerPtrTreeVal>, bool>(
        _Mybase::emplace_hint(_Where, piecewise_construct, _STD forward_as_tuple(_Keyval), _STD forward_as_tuple()), true));
  } else {
    return (pair<_Tree_iterator<ZServerPtrTreeVal>, bool>(_Where, false));
  }
}

struct _Mutex_count_pair {
  /* 0000 */ int _Count;

  _Mutex_count_pair() : _Count(0) {
  }
};
typedef pair<void* const, _Mutex_count_pair> ZServerMutexPair;
typedef _Tree_node<ZServerMutexPair, void*> ZServerMutexNode;
typedef _Tmap_traits<void*, _Mutex_count_pair, less<void*>, allocator<ZServerMutexPair>, false> ZServerMutexTraits;
typedef _Tree_val<_Tree_simple_types<ZServerMutexPair> > ZServerMutexTreeVal;



}


enum {
  HEADER_ZI_CONNECT = 0x29C8,
  HEADER_IZ_INSTANTMAP_RESULT = 0x2A47,
  HEADER_IZ_LIVE_PING = 0x2A8F,
};

#pragma pack(push, 1)
struct PACKET_ZI_CONNECT {
  /* 0000 */ short header;
};

struct PACKET_IZ_LIVE_PING {
  /* 0000 */ short header;
};

struct PACKET_IZ_INSTANTMAP_RESULT {
  /* 0000 */ short header;
  /* 0002 */ int mapID;
  /* 0006 */ unsigned char result;
  /* 0007 */ char mapName[24];
};
#pragma pack(pop)

static_assert(sizeof(PACKET_IZ_INSTANTMAP_RESULT) == 0x1F, "");

class CAsyncStream {
public:
  /* 0004 */ char unknown_0004[0x34];
  /* 0038 */ CPacketQueue m_receiveQueue;

  virtual ~CAsyncStream();

  void Send(int size, const char* data);
};

namespace {
class lcZSVRLivePing : public N3SchedulerTask<CZServer> {
public:
  // INLINED
  lcZSVRLivePing() : N3SchedulerTask<CZServer>(1, timeGetTime() + 3000) {
  }
  virtual bool operator()(CZServer* in_pObject);

};

// OFFSET: 0x0040D610
// FUNCTION: fn_00571
bool lcZSVRLivePing::operator()(CZServer* in_pObject) {
  const unsigned long now = timeGetTime();
  if (in_pObject->m_PacketHandler.m_LastRecvTime + 18000 < now) {
    in_pObject->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\zserver.cpp", 119, 4, timeGetTime());
  } else if (in_pObject->m_LastSendTime + 3000 < now) {
    PACKET_IZ_LIVE_PING packet;
    packet.header = HEADER_IZ_LIVE_PING;
    in_pObject->Send(sizeof(packet), reinterpret_cast<const char*>(&packet));
  }
  m_Time += 3000;
  return false;
}
}

namespace std {
// OFFSET: 0x0040D28B
// FUNCTION: fn_00557
template <>
template <>
inline void shared_ptr<N3SchedulerTask<CZServer> >::_Setp(lcZSVRLivePing* _Px, false_type) {
  _TRY_BEGIN
  _Set_ptr_rep_and_enable_shared(_Px, new _Ref_count<lcZSVRLivePing>(_Px));
  _CATCH_ALL
  delete _Px;
  _RERAISE;
  _CATCH_END
}
}

// OFFSET: 0x0040D3A7
// FUNCTION: fn_00562
CZServer::CZServer() : m_IPAddr(0), m_LastSendTime(timeGetTime()) {
  m_ZSID = -1;
}

// OFFSET: 0x0040D58D
// FUNCTION: fn_00570
CZServer::~CZServer() {
}

// OFFSET: 0x0040D760
// FUNCTION: fn_00577
void CZServer::AddErrorCnt(const char* in_pFileName, const int in_Line, const unsigned long in_Cnt, const unsigned long in_Time) {
  NCriticalErrorLog::GetObj()->WriteFmt(in_pFileName, in_Line, "in_Cnt(%d)", in_Cnt);
  CClient::AddErrorCnt(in_pFileName, in_Line, in_Cnt, in_Time);
}

// OFFSET: 0x0040D79A
// FUNCTION: fn_00578
void CZServer::AddInstantMap(const int in_MapID, const std::string in_MapName, const int in_Type) {
  CMapInfo mapInfo;
  mapInfo.ZSID = m_ZSID;
  mapInfo.type = in_Type;
  mapInfo.MapID = in_MapID;
  mapInfo.bPlayerEnter = true;
  strncpy_s(mapInfo.Name, sizeof(mapInfo.Name), in_MapName.c_str(), _TRUNCATE);
  mapInfo.Name[sizeof(mapInfo.Name) - 1] = '\0';
  CMapInfoMgr::GetObj()->InstantMapAdd(mapInfo);
  m_Maps.insert(std::make_pair(in_MapName, 0));
  ++m_InstantMapCnt;
}

// OFFSET: 0x0040D85B
// FUNCTION: fn_00579
void CZServer::EnterMap(const std::string in_MapName) {
  std::map<std::string, int>::iterator iter = m_Maps.find(in_MapName);
  if (iter != m_Maps.end()) {
    ++iter->second;
    ++unknown_0070;
  }
}

// OFFSET: 0x0040D89F
// FUNCTION: fn_00580
void CZServer::OnClose() {
  m_Scheduler.Remove(1);
  m_Scheduler.Reset();
}

// OFFSET: 0x0040D90E
// FUNCTION: fn_00582
int CClient::GetType() {
  return 4;
}

// FOLDED: fn_00582
int CClient::GetClientType() {
  return 4;
}

// OFFSET: 0x0040D912
// FUNCTION: fn_00583
int CZServer::GetZSID() {
  return m_ZSID;
}

// OFFSET: 0x0040D91E
// FUNCTION: fn_00585
void CClient::Init() {
  m_time = timeGetTime();
}

// OFFSET: 0x0040D92C
// FUNCTION: fn_00586
void CZServer::Init(const int in_SID, CAsyncStream* in_pStream) {
  m_PacketHandler.SetMyOwner(this);
  m_ZSID = -1;
  m_stream = in_pStream;
  m_count = 0;
  m_IPAddr = 0;
  m_time = 0;
  m_bNeedGuildInit = 1;
  m_GuildInitTime = timeGetTime() + 1000;
  m_bGuildInfoSent = 1;
  m_GuildList.clear();
  m_Maps.clear();

  std::vector<int> mapIDs = CMapInfoMgr::GetObj()->GetMapIDList();
  for (std::vector<int>::iterator iter = mapIDs.begin(); iter != mapIDs.end(); ++iter) {
    std::pair<bool, CMapInfo> result = CMapInfoMgr::GetObj()->GetMapInfo(*iter);
    if (!result.first)
      continue;
    if (result.second.ZSID != in_SID)
      continue;
    m_Maps.insert(std::make_pair(std::string(result.second.Name), 0));
  }

  unknown_0070 = 0;
  m_UsedMemoryKBytes = 0;
  unknown_0078 = 0;
  m_InstantMapCnt = 0;
  m_ConnectSeq = 0;
  m_bRefuseCreateInstantMap = 1;

  PACKET_ZI_CONNECT packet;
  packet.header = HEADER_ZI_CONNECT;
  in_pStream->m_receiveQueue.resetANDinsert(sizeof(packet), reinterpret_cast<const char*>(&packet));
  m_HSID = CServerInfoMgr::GetObj()->GetDestinationSID(in_SID, CServerInfoMgr::TargetOneSID);
  m_LastSendTime = timeGetTime();
  m_Scheduler.Reset();
  lcZSVRLivePing* task = new (std::nothrow) lcZSVRLivePing;
  m_Scheduler.Insert(N3Scheduler<CZServer>::TaskPtr(task));
}

// OFFSET: 0x0040DB56
// FUNCTION: fn_00587
void CZServer::SetConnectSeq() {
  m_ConnectSeq = ++g_memorialDungeonSeq;
}

// OFFSET: 0x0040DB68
// FUNCTION: fn_00588
int CZServer::Process() {
  if (GetGuildWarEnabled(0) != 0) {
    if (m_bNeedGuildInit != 0) {
      if (m_GuildInitTime < timeGetTime()) {
        CIGuildMgr::GetObj()->InitZServerGuildInfo(m_ZSID, &m_GuildList);
        m_bNeedGuildInit = 0;
        if (m_GuildList.size() != 0) {
          m_bGuildInfoSent = 0;
        }
        CRankingMgr::GetObj()->SendAllRankLists();
      }
    }
    if (m_bGuildInfoSent == 0) {
      unsigned long GDID = m_GuildList.front();
      m_GuildList.pop_front();
      CIGuildMgr::GetObj()->SendGuildInfo(m_ZSID, GDID);
      if (m_GuildList.size() == 0) {
        m_bGuildInfoSent = 1;
      }
    }
  }
  m_Scheduler.Process(this);
  return m_PacketHandler.OnProcess() == -1 ? -1 : 0;
}

// OFFSET: 0x0040DC0A
// FUNCTION: fn_00589
void CZServer::WriteMapStatistic(const long in_Time) {
  std::map<std::string, int> maps;
  for (std::map<std::string, int>::iterator iter = m_Maps.begin(); iter != m_Maps.end(); ++iter) {
    maps.insert(std::make_pair(iter->first, iter->second));
  }
  CMAPStatisticLogMgr::GetObj()->Add(in_Time, m_ZSID, maps);
}

// OFFSET: 0x0040DCB7
// FUNCTION: fn_00590
void CZServer::WriteZSvrStatistic(const long in_Time) {
  CZSVRStatisticLogMgr::GetObj()->Add(in_Time, m_ZSID, unknown_0070, unknown_0078, m_UsedMemoryKBytes, m_Maps.size(), m_InstantMapCnt);
}

// OFFSET: 0x0040DCDE
// FUNCTION: fn_00591
void CZServer::RemoveInstantMap(const std::string in_MapName) {
  std::map<std::string, int>::iterator iter = m_Maps.find(in_MapName);
  if (iter != m_Maps.end()) {
    m_Maps.erase(iter);
    --m_InstantMapCnt;
  }
}

// OFFSET: 0x0040DD2C
// FUNCTION: fn_00592
void CZServer::LeaveMap(const std::string in_MapName) {
  std::map<std::string, int>::iterator iter = m_Maps.find(in_MapName);
  if (iter != m_Maps.end()) {
    --iter->second;
    --unknown_0070;
  }
}

// OFFSET: 0x0040DD70
// FUNCTION: fn_00593
void CClient::Send(const int in_Length, const char* in_pData) {
  m_stream->Send(in_Length, in_pData);
}

// OFFSET: 0x0040DD7C
// FUNCTION: fn_00594
void CZServer::Send(const int in_Length, const char* in_pData) {
  m_stream->Send(in_Length, in_pData);
  m_LastSendTime = timeGetTime();
}

// OFFSET: 0x0040DD9E
// FUNCTION: fn_00595
void CZServer::SendInstantMapResult(const int in_MapID, const unsigned char in_Result, const std::string in_MapName) {
  PACKET_IZ_INSTANTMAP_RESULT packet = {0};
  packet.header = HEADER_IZ_INSTANTMAP_RESULT;
  packet.mapID = in_MapID;
  packet.result = in_Result;
  strncpy_s(packet.mapName, sizeof(packet.mapName), in_MapName.c_str(), _TRUNCATE);
  Send(sizeof(packet), reinterpret_cast<const char*>(&packet));
}

// OFFSET: 0x0040F3BC
// FUNCTION: fn_00664
CZSPacketHandler::CZSPacketHandler() {
  m_LastRecvTime = timeGetTime();
}

// OFFSET: 0x0040F5FC
// FUNCTION: fn_00673
CZSPacketHandler::~CZSPacketHandler() {
}
