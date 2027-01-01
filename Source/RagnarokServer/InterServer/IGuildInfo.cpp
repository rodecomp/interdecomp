#include <winsock2.h>
#include <windows.h>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <map>
#include <utility>
#include <vector>

#include "RagnarokServer/InterServer/ExpParameter.h"
#include "RagnarokServer/InterServer/GuildPacket.h"
#include "RagnarokServer/InterServer/IGuildInfo.h"
#include "RagnarokServer/InterServer/IGuildInfoDB.h"
#include "RagnarokServer/InterServer/IGuildMgr.h"
#include "RagnarokServer/InterServer/InterServer.h"
#include "RagnarokServer/InterServer/UserMgr.h"
#include "RagnarokServer/InterServer/ZSvr/CZsvrMgr.h"
#include "RagnarokServer/shared/NCriticalErrorLog.h"

namespace std {
typedef pair<const unsigned long, CIGuildInfo::JoinRequest> JoinRequestPair;
typedef _Tree_node<JoinRequestPair, void*> JoinRequestNode;
typedef _Tmap_traits<unsigned long, CIGuildInfo::JoinRequest, less<unsigned long>, allocator<JoinRequestPair>, 1>
    JoinRequestTraits;
typedef _Tree_val<_Tree_simple_types<JoinRequestPair> > JoinRequestTreeVal;
typedef pair<const unsigned long, CIGuildInfo::ZServerInfo> ZServerPair;
typedef _Tree_node<ZServerPair, void*> ZServerNode;
typedef _Tmap_traits<unsigned long, CIGuildInfo::ZServerInfo, less<unsigned long>, allocator<ZServerPair>, 0>
    ZServerTraits;
typedef _Tree_val<_Tree_simple_types<ZServerPair> > ZServerTreeVal;

template <>
template <>
JoinRequestNode* _Tree_comp_alloc<JoinRequestTraits>::_Buynode(const JoinRequestPair& _Val);
template <>
template <>
pair<_Tree_const_iterator<JoinRequestTreeVal>, _Tree_const_iterator<JoinRequestTreeVal> >
_Tree<JoinRequestTraits>::_Eqrange(const unsigned long& _Keyval) const;
template <>
template <>
_Tree_iterator<JoinRequestTreeVal> _Tree<JoinRequestTraits>::_Insert_at(
    bool _Addleft, JoinRequestNode* _Wherenode, const JoinRequestPair& _Val, _Not_a_node_tag _Node);
template <>
template <>
pair<_Tree_iterator<ZServerTreeVal>, bool> _Tree<ZServerTraits>::_Insert_nohint(
    bool _Leftish, const ZServerPair& _Val, _Not_a_node_tag _Newnode);
template <>
template <>
pair<_Tree_iterator<JoinRequestTreeVal>, bool> _Tree<JoinRequestTraits>::_Insert_nohint(
    bool _Leftish, const JoinRequestPair& _Val, _Not_a_node_tag _Newnode);

template <>
multimap<unsigned long, CIGuildInfo::JoinRequest>::multimap();
template <>
_Tree<JoinRequestTraits>::~_Tree() noexcept;
template <>
_Tree_comp_alloc<JoinRequestTraits>::~_Tree_comp_alloc() noexcept;

template <>
JoinRequestNode* _Tree_comp_alloc<JoinRequestTraits>::_Buyheadnode();
template <>
JoinRequestNode* _Tree_comp_alloc<JoinRequestTraits>::_Buynode0();
template <>
void _Tree<JoinRequestTraits>::_Erase(JoinRequestNode* _Rootnode);
template <>
void _Tree_comp_alloc<JoinRequestTraits>::_Freenode0(JoinRequestNode* _Pnode);
template <>
void _Tree<JoinRequestTraits>::clear() noexcept;
template <>
void allocator<JoinRequestNode>::deallocate(JoinRequestNode* _Ptr, size_t _Count);
template <>
_Tree<JoinRequestTraits>::iterator _Tree<JoinRequestTraits>::erase(const_iterator _First, const_iterator _Last);
template <>
_Tree<JoinRequestTraits>::iterator _Tree<JoinRequestTraits>::erase(const_iterator _Where);

// OFFSET: 0x0041BB37
// FUNCTION: fn_00994
template <>
JoinRequestNode* _Tree_comp_alloc<JoinRequestTraits>::_Buyheadnode() {
  _Alnode& _Al = _Getal();
  JoinRequestNode* _Pnode = _Al.allocate(1);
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

// OFFSET: 0x0041BB84
// FUNCTION: fn_00995
template <>
JoinRequestNode* _Tree_comp_alloc<JoinRequestTraits>::_Buynode0() {
  _Alnode& _Al = _Getal();
  JoinRequestNode* _Pnode = _Al.allocate(1);
  JoinRequestTreeVal& _My_data = _Get_data();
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

// OFFSET: 0x0041BBD7
// FUNCTION: fn_00996
template <>
void _Tree<JoinRequestTraits>::_Erase(JoinRequestNode* _Rootnode) {
  for (JoinRequestNode* _Pnode = _Rootnode; !_Pnode->_Isnil; _Rootnode = _Pnode) {
    _Erase(_Pnode->_Right);
    _Pnode = _Pnode->_Left;
    _Alnode& _Al = this->_Getal();
    _Alnode_traits::destroy(_Al, addressof(_Rootnode->_Myval));
    JoinRequestNode::_Freenode0(_Al, _Rootnode);
  }
}

// OFFSET: 0x0041BC0F
// FUNCTION: fn_00997
template <>
void _Tree_comp_alloc<JoinRequestTraits>::_Freenode0(JoinRequestNode* _Pnode) {
  JoinRequestNode::_Freenode0(_Getal(), _Pnode);
}

// OFFSET: 0x0041BC22
// FUNCTION: fn_00998
template <>
void _Tree<JoinRequestTraits>::clear() noexcept {
  JoinRequestTreeVal& _My_data = this->_Get_data();
  JoinRequestNode* _Head = _My_data._Myhead;
  _Erase(_My_data._Root());
  _My_data._Root() = _Head;
  _My_data._Lmost() = _Head;
  _My_data._Rmost() = _Head;
  _My_data._Mysize = 0;
}

// OFFSET: 0x0041BC73
// FUNCTION: fn_00999
template <>
void allocator<JoinRequestNode>::deallocate(JoinRequestNode* _Ptr, size_t _Count) {
  _Deallocate<8, 0>(_Ptr, _Count * sizeof(JoinRequestNode));
}

// OFFSET: 0x0041BC89
// FUNCTION: fn_01000
template <>
_Tree<JoinRequestTraits>::iterator _Tree<JoinRequestTraits>::erase(const_iterator _First, const_iterator _Last) {
  if (_First == begin() && _Last == end()) {
    clear();
    return begin();
  }
  while (_First != _Last) {
    erase(_First++);
  }
  return iterator(_First._Ptr, addressof(this->_Get_data()));
}

// OFFSET: 0x0041BCD6
// FUNCTION: fn_01001
template <>
_Tree<JoinRequestTraits>::iterator _Tree<JoinRequestTraits>::erase(const_iterator _Where) {
  auto& _My_data = this->_Get_data();
  const_iterator _Successor = _Where;
  ++_Successor;
  JoinRequestNode* _Erasednode = _My_data._Extract(_Where);
  _Alnode& _Al = this->_Getal();
  _Alnode_traits::destroy(_Al, addressof(_Erasednode->_Myval));
  JoinRequestNode::_Freenode0(_Al, _Erasednode);
  return iterator(_Successor._Ptr, addressof(_My_data));
}

// OFFSET: 0x004192EC
// FUNCTION: fn_00938
template <>
template <>
JoinRequestNode* _Tree_comp_alloc<JoinRequestTraits>::_Buynode(const JoinRequestPair& _Val) {
  JoinRequestNode* _Pnode = _Buynode0();
  _Pnode->_Color = _Red;
  _Pnode->_Isnil = false;
  _TRY_BEGIN
  _Alnode_traits::construct(_Getal(), addressof(_Pnode->_Myval), _STD forward<const JoinRequestPair&>(_Val));
  _CATCH_ALL
  _Freenode0(_Pnode);
  _RERAISE;
  _CATCH_END
  return (_Pnode);
}

// OFFSET: 0x00419336
// FUNCTION: fn_00939
template <>
template <>
pair<_Tree_const_iterator<JoinRequestTreeVal>, _Tree_const_iterator<JoinRequestTreeVal> >
_Tree<JoinRequestTraits>::_Eqrange(const unsigned long& _Keyval) const {
  const JoinRequestTreeVal& _My_data = this->_Get_data();
  JoinRequestNode* _Pnode = _My_data._Root();
  JoinRequestNode* _Lonode = _My_data._Myhead;
  JoinRequestNode* _Hinode = _My_data._Myhead;
  while (!_Pnode->_Isnil) {
    if (_DEBUG_LT_PRED(this->_Getcomp(), this->_Key(_Pnode), _Keyval)) {
      _Pnode = _Pnode->_Right;
    } else {
      if (_Hinode->_Isnil && _DEBUG_LT_PRED(this->_Getcomp(), _Keyval, this->_Key(_Pnode))) {
        _Hinode = _Pnode;
      }
      _Lonode = _Pnode;
      _Pnode = _Pnode->_Left;
    }
  }
  _Pnode = _Hinode->_Isnil ? _My_data._Root() : _Hinode->_Left;
  while (!_Pnode->_Isnil) {
    if (_DEBUG_LT_PRED(this->_Getcomp(), _Keyval, this->_Key(_Pnode))) {
      _Hinode = _Pnode;
      _Pnode = _Pnode->_Left;
    } else {
      _Pnode = _Pnode->_Right;
    }
  }
  _Tree_const_iterator<JoinRequestTreeVal> _First =
      _Tree_const_iterator<JoinRequestTreeVal>(_Lonode, addressof(_My_data));
  _Tree_const_iterator<JoinRequestTreeVal> _Last =
      _Tree_const_iterator<JoinRequestTreeVal>(_Hinode, addressof(_My_data));
  return (pair<_Tree_const_iterator<JoinRequestTreeVal>, _Tree_const_iterator<JoinRequestTreeVal> >(_First, _Last));
}

// OFFSET: 0x004193A3
// FUNCTION: fn_00940
template <>
template <>
_Tree_iterator<JoinRequestTreeVal> _Tree<JoinRequestTraits>::_Insert_at(
    bool _Addleft, JoinRequestNode* _Wherenode, const JoinRequestPair& _Val, _Not_a_node_tag _Node) {
  JoinRequestTreeVal& _My_data = this->_Get_data();
  if (max_size() - 1 <= _My_data._Mysize) {
    _Destroy_if_node(_Node);
    _Xlength_error("map/set<T> too long");
  }
  JoinRequestNode* _Newnode = _Buy_if_not_node(_Node, _STD forward<const JoinRequestPair&>(_Val));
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
  for (JoinRequestNode* _Pnode = _Newnode; _Pnode->_Parent->_Color == this->_Red;) {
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
  return (_Tree_iterator<JoinRequestTreeVal>(_Newnode, addressof(_My_data)));
}

// OFFSET: 0x004194C5
// FUNCTION: fn_00941
template <>
template <>
pair<_Tree_iterator<ZServerTreeVal>, bool> _Tree<ZServerTraits>::_Insert_nohint(
    bool _Leftish, const ZServerPair& _Val, _Not_a_node_tag _Newnode) {
  ZServerTreeVal& _My_data = this->_Get_data();
  _TRY_BEGIN
  ZServerNode* _Wherenode = _My_data._Myhead;
  ZServerNode* _Trynode = _Wherenode->_Parent;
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
  _Tree_iterator<ZServerTreeVal> _Where = _Tree_iterator<ZServerTreeVal>(_Wherenode, addressof(_My_data));
  if (!_Addleft) {
  } else if (_Where == begin()) {
    return (pair<_Tree_iterator<ZServerTreeVal>, bool>(
        _Insert_at(true, _Wherenode, _STD forward<const ZServerPair&>(_Val), _Newnode), true));
  } else {
    --_Where;
  }
  if (_DEBUG_LT_PRED(this->_Getcomp(), this->_Key(_Where._Ptr), this->_Kfn(_Val))) {
    return (pair<_Tree_iterator<ZServerTreeVal>, bool>(
        _Insert_at(_Addleft, _Wherenode, _STD forward<const ZServerPair&>(_Val), _Newnode), true));
  } else {
    _Destroy_if_node(_Newnode);
    return (pair<_Tree_iterator<ZServerTreeVal>, bool>(_Where, false));
  }
  _CATCH_ALL
  _Destroy_if_node(_Newnode);
  _RERAISE;
  _CATCH_END
}

// OFFSET: 0x0041957D
// FUNCTION: fn_00942
template <>
template <>
pair<_Tree_iterator<JoinRequestTreeVal>, bool> _Tree<JoinRequestTraits>::_Insert_nohint(
    bool _Leftish, const JoinRequestPair& _Val, _Not_a_node_tag _Newnode) {
  JoinRequestTreeVal& _My_data = this->_Get_data();
  _TRY_BEGIN
  JoinRequestNode* _Wherenode = _My_data._Myhead;
  JoinRequestNode* _Trynode = _Wherenode->_Parent;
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
  return (pair<_Tree_iterator<JoinRequestTreeVal>, bool>(
      _Insert_at(_Addleft, _Wherenode, _STD forward<const JoinRequestPair&>(_Val), _Newnode), true));
  _CATCH_ALL
  _Destroy_if_node(_Newnode);
  _RERAISE;
  _CATCH_END
}

// OFFSET: 0x004195FD
// FUNCTION: fn_00943
template <>
multimap<unsigned long, CIGuildInfo::JoinRequest>::multimap() : _Mybase(key_compare()) {
}

// OFFSET: 0x004196CF
// FUNCTION: fn_00946
template <>
_Tree<JoinRequestTraits>::~_Tree() noexcept {
  _Tidy();
}

// OFFSET: 0x00419728
// FUNCTION: fn_00947
template <>
_Tree_comp_alloc<JoinRequestTraits>::~_Tree_comp_alloc() noexcept {
  _Freeheadnode(_Get_data()._Myhead);
}

}

#pragma pack(push, 1)
struct PACKET_ZI_REQ_BAN_GUILD {
  /* 0000 */ short PacketType;
  /* 0002 */ int GDID;
  /* 0006 */ int AID;
  /* 000A */ int GID;
  /* 000E */ int MyGID;
  /* 0012 */ char CharName[24];
  /* 002A */ char Reason[40];
};

struct PACKET_ZI_REQ_LEAVE_GUILD {
  /* 0000 */ short PacketType;
  /* 0002 */ int GDID;
  /* 0006 */ int AID;
  /* 000A */ int GID;
  /* 000E */ char Reason[40];
};

struct PACKET_ZI_GUILD_NOTICE {
  /* 0000 */ short PacketType;
  /* 0002 */ int GDID;
  /* 0006 */ char Subject[60];
  /* 0042 */ char Notice[120];
};

struct PACKET_IZ_ACK_BAN_GUILD {
  /* 0000 */ short PacketType;
  /* 0002 */ int GDID;
  /* 0006 */ int AID;
  /* 000A */ int GID;
  /* 000E */ char Reason[40];
};

struct PACKET_IZ_ACK_LEAVE_GUILD {
  /* 0000 */ short PacketType;
  /* 0002 */ int GDID;
  /* 0006 */ int AID;
  /* 000A */ int GID;
  /* 000E */ char Reason[40];
};

struct PACKET_IZ_UPDATE_CHARSTAT {
  /* 0000 */ short PacketType;
  /* 0002 */ int GDID;
  /* 0006 */ int GID;
  /* 000A */ int AID;
  /* 000E */ int status;
  /* 0012 */ short sex;
  /* 0014 */ short head;
  /* 0016 */ short headPalette;
  /* 0018 */ short job;
  /* 001A */ int Level;
};

struct PACKET_IZ_DELETE_RELATED_GUILD {
  /* 0000 */ short PacketType;
  /* 0002 */ int GDID;
  /* 0006 */ int OpponentGDID;
  /* 000A */ int Relation;
};

struct PACKET_IZ_REQ_DISORGANIZE_GUILD_RESULT {
  /* 0000 */ short PacketType;
  /* 0002 */ int GDID;
  /* 0006 */ int AID;
  /* 000A */ int GID;
  /* 000E */ int result;
};

struct PACKET_IZ_GUILD_NOTICE {
  /* 0000 */ short PacketType;
  /* 0002 */ int GDID;
  /* 0006 */ char Subject[60];
  /* 0042 */ char Notice[120];
};

struct PACKET_ZI_REQ_JOIN_GUILD {
  /* 0000 */ short PacketType;
  /* 0002 */ int GDID;
  /* 0006 */ int AID;
  /* 000A */ int GID;
};

struct PACKET_ZI_GUILD_EXP {
  /* 0000 */ short PacketType;
  /* 0002 */ int GDID;
  /* 0006 */ int GID;
  /* 000A */ int Exp;
};

struct PACKET_IZ_GUILD_EXP {
  /* 0000 */ short PacketType;
  /* 0002 */ int GDID;
  /* 0006 */ int GID;
  /* 000A */ int Exp;
  /* 000E */ int MaxUserNum;
};

struct PACKET_ZI_GUILD_SKILL {
  /* 0000 */ short PacketType;
  /* 0002 */ unsigned short PacketLength;
  /* 0004 */ int GDID;
  /* 0008 */ int SkillPoint;
  /* 000C */ char Data[1];
};

struct GUILD_MEMBER_POSITION {
  /* 0000 */ int AID;
  /* 0004 */ int GID;
  /* 0008 */ int PositionID;
};

struct PACKET_ZI_REQ_CHANGE_MEMBERPOS {
  /* 0000 */ short PacketType;
  /* 0002 */ short PacketLength;
  /* 0004 */ int GDID;
  /* 0008 */ int AID;
  /* 000C */ int GID;
  /* 0010 */ GUILD_MEMBER_POSITION Members[1];
};

struct PACKET_ZI_REQ_CHANGE_POSITIONINFO {
  /* 0000 */ short PacketType;
  /* 0002 */ short PacketLength;
  /* 0004 */ int GDID;
  /* 0008 */ int AID;
  /* 000C */ GuildPositionUpdate Positions[1];
};

struct PACKET_ZI_CHANGE_GUILD_MONEY {
  /* 0000 */ short PacketType;
  /* 0002 */ int GDID;
  /* 0006 */ int AID;
  /* 000A */ int GID;
  /* 000E */ char unknown_000E[16];
  /* 001E */ unsigned char Type;
  /* 001F */ int Money;
};

struct PACKET_IZ_ADD_GUILD_MEMBER {
  /* 0000 */ short PacketType;
  /* 0002 */ int GDID;
  /* 0006 */ GUILDMINFO Info;
};

struct PACKET_IZ_GUILD_SKILL {
  /* 0000 */ short PacketType;
  /* 0002 */ short PacketLength;
  /* 0004 */ int GDID;
  /* 0008 */ int unknown_0008;
  /* 000C */ int SkillPoint;
};

struct PACKET_IZ_ACK_CHANGE_GUILD {
  /* 0000 */ short PacketType;
  /* 0002 */ short PacketLength;
  /* 0004 */ int GDID;
  /* 0008 */ int AID;
  /* 000C */ char Data[3060];
};

struct PACKET_IZ_GUILD_STORAGE_PERMISSION {
  /* 0000 */ short PacketType;
  /* 0002 */ short unknown_0002;
  /* 0004 */ int GID;
  /* 0008 */ char unknown_0008;
};

struct PACKET_IZ_GUILD_MONEY {
  /* 0000 */ short PacketType;
  /* 0002 */ int GDID;
  /* 0006 */ int Money;
};

struct PACKET_IZ_ACK_CHANGE_GUILD_MONEY {
  /* 0000 */ short PacketType;
  /* 0002 */ int GDID;
  /* 0006 */ int AID;
  /* 000A */ int GID;
  /* 000E */ char unknown_000E[16];
  /* 001E */ unsigned char Type;
  /* 001F */ int Money;
  /* 0023 */ char Result;
};

struct PACKET_IZ_UPDATE_GDID {
  /* 0000 */ short PacketType;
  /* 0002 */ char Type;
  /* 0003 */ int GDID;
  /* 0007 */ int EmblemVersion;
  /* 000B */ int unknown_000B;
  /* 000F */ int GID;
  /* 0013 */ int AID;
  /* 0017 */ int Right;
  /* 001B */ bool IsMaster;
  /* 001C */ char GuildName[24];
};

struct PACKET_IZ_GUILD_MEMBER_MAP_CHANGE {
  /* 0000 */ short PacketType;
  /* 0002 */ int GDID;
  /* 0006 */ int AID;
  /* 000A */ char MapName[16];
};
#pragma pack(pop)

struct GUILD_SKILL {
  /* 0000 */ short SKID;
  /* 0002 */ short Level;
};

// GLOBAL: gl_00263
GUILD_SKILL g_guildSkillTable[19] = {
    {10000, 0},
    {10001, 0},
    {10002, 0},
    {10003, 0},
    {10004, 0},
    {10005, 0},
    {10006, 0},
    {10007, 0},
    {10008, 0},
    {10009, 0},
    {10014, 0},
    {10010, 0},
    {10011, 0},
    {10012, 0},
    {10013, 0},
    {10016, 0},
    {10017, 0},
    {10018, 0},
    {10019, 0},
};

int GetGuildWarEnabled(int in_Type);

int CompareMemberPosition(const void* left, const void* right);

template <class T> class CMemoryMgrObject {
public:
  /* 0000 */ CMemoryMgr<T>& m_memoryMgr;
  /* 0004 */ T* m_object;

  // INLINED
  CMemoryMgrObject(CMemoryMgr<T>& memoryMgr) : m_memoryMgr(memoryMgr), m_object(memoryMgr.Alloc()) {}

  // OFFSET: 0x00419688
  // FUNCTION: fn_00945
  ~CMemoryMgrObject() {
    if (m_object != NULL) {
      m_memoryMgr.Free(m_object);
      m_object = NULL;
    }
  }
};

// OFFSET: 0x00419628
// FUNCTION: fn_00944
CIGuildInfo::CIGuildInfo() : unknown_0398(0) {
}

// OFFSET: 0x0041979E
// FUNCTION: fn_00949
CIGuildInfo::~CIGuildInfo() {
}

// OFFSET: 0x0041984A
// FUNCTION: fn_00951
void CIGuildInfo::AddZServerUser(unsigned long zsid) {
  if (m_isBroadcastAll == 1) {
    return;
  }

  if (IsZServerExist(zsid) == TRUE) {
    std::map<unsigned long, ZServerInfo>::iterator it = m_zServers.find(zsid);
    if (m_zServers.end() != it) {
      ++it->second.userCount;
    }
  } else {
    ZServerInfo info;
    info.zsid = zsid;
    info.userCount = 1;
    m_zServers.insert(std::pair<const unsigned long, ZServerInfo>(zsid, info));
    SendGuildInfo(zsid);
  }
}

// OFFSET: 0x004198BF
// FUNCTION: fn_00952
BOOL CIGuildInfo::LoadGuildInfo(unsigned long GDID) {
  GUILDINFO info;
  BOOL result = g_guildInfoDB.GetGuildInfo(GDID, &info);
  if (info.Level >= 50) {
    info.Level = 50;
  }
  SetGuildInfo(&info);
  g_guildInfoDB.GetGuildNotice(GDID, &m_guildNotice);
  if (result) {
    result = LoadMemberInfo(GDID);
  }
  LoadAllyInfo(GDID);
  LoadBanishInfo(GDID);
  if (result) {
    result = LoadPositionInfo(GDID);
  }

  if (GetGuildWarEnabled(0) && result) {
    LoadSkillInfo(FALSE);
  }

  return result;
}

// OFFSET: 0x0041997A
// FUNCTION: fn_00953
void CIGuildInfo::BanMember(PACKET_ZI_REQ_BAN_GUILD* packet) {
  if (!GetPosPenaltyRight(GetGuildPosID(packet->MyGID))) {
    return;
  }

  for (std::vector<GUILDMINFO*>::iterator it = m_guildMInfo.begin(); it != m_guildMInfo.end(); ++it) {
    GUILDMINFO* member = *it;
    if (member->GID != packet->GID) {
      continue;
    }

    if (member->PositionID == 0) {
      return;
    }

    if (GetGuildBanishSize() >= 1) {
      int GID = DeleteFirstBanishInfo();
      if (GID == 0) {
        return;
      }
      g_guildInfoDB.DeleteGuildBanishInfo(m_GDID, GID);
    }

    {
      CMemoryMgrObject<GUILDBANISHINFO> banishInfo(m_GuildBanishInfoMPool);
      if (banishInfo.m_object == NULL) {
        return;
      }

      if (!g_guildInfoDB.DeleteGuildMInfo(packet->GID)) {
        GuildErrorLog("Guild Ban DB Failed\n", 591, "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfo.cpp");
        return;
      }

      banishInfo.m_object->AID = packet->AID;
      banishInfo.m_object->GDID = m_GDID;
      banishInfo.m_object->GID = packet->GID;
      memcpy(banishInfo.m_object->Reason, packet->Reason, sizeof(packet->Reason));
      if (!FindBanishMember(packet->GID)) {
        g_guildInfoDB.InsertGuildBanishInfo(banishInfo.m_object);
        AddGuildBanishInfo(banishInfo.m_object);
        banishInfo.m_object = NULL;
      }
    }

    UpdateMemberMap(packet->AID, "\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0");

    PACKET_IZ_ACK_BAN_GUILD ack;
    ack.PacketType = 0x2EF7;
    ack.AID = packet->AID;
    ack.GDID = packet->GDID;
    ack.GID = packet->GID;
    memcpy(ack.Reason, packet->Reason, sizeof(ack.Reason));
    SendPacket(-1, sizeof(ack), &ack);

    CUserData* user = g_userMgr.SearchUser(packet->AID, packet->GID);
    if (user != NULL) {
      RemoveZServerUser(user->m_zoneServerID);
    }

    m_GuildMInfoMPool.Free(member);
    m_guildMInfo.erase(it);
    return;
  }
}

// OFFSET: 0x00419B5B
// FUNCTION: fn_00954
BOOL CIGuildInfo::UpdateMemberStatus(int zsid, unsigned long AID, int GID, int status) {
  CUserData* user = g_userMgr.SearchUser(AID, GID);
  if (user == NULL) {
    return FALSE;
  }

  PACKET_IZ_UPDATE_CHARSTAT packet;
  packet.PacketType = 0x295E;
  packet.GDID = m_GDID;
  packet.GID = GID;
  packet.AID = AID;
  packet.sex = user->m_sex;
  packet.head = user->m_head;
  packet.headPalette = user->m_headPalette;
  packet.job = user->m_job;
  packet.Level = user->m_level;
  packet.status = status;
  CGuild::UpdateMemberStatus(status, GID, user->m_job, user->m_level, user->m_sex, user->m_head, user->m_headPalette, 0);

  if (status == 1) {
    AddZServerUser(zsid);
    SendPacket(-1, sizeof(packet), &packet);
  } else {
    SendPacket(-1, sizeof(packet), &packet);
    RemoveZServerUser(zsid);
  }

  return TRUE;
}

// OFFSET: 0x00419C3D
// FUNCTION: fn_00955
void CIGuildInfo::DeleteJoinRequest(unsigned long GDID, int AID, int GID) {
  typedef std::multimap<unsigned long, JoinRequest>::iterator iterator;
  std::pair<iterator, iterator> range = m_joinRequests.equal_range(GDID);
  for (iterator it = range.first; it != range.second; ++it) {
    JoinRequest& request = it->second;
    if (request.AID == AID && request.GID == GID) {
      m_joinRequests.erase(it);
      return;
    }
  }
}

// OFFSET: 0x00419C9A
// FUNCTION: fn_00956
BOOL CIGuildInfo::DeleteMember(int GID) {
  for (std::vector<GUILDMINFO*>::iterator it = m_guildMInfo.begin(); it != m_guildMInfo.end(); ++it) {
    if ((*it)->GID == GID) {
      if (!g_guildInfoDB.DeleteGuildMInfo(GID)) {
        return FALSE;
      }

      m_GuildMInfoMPool.Free(*it);
      m_guildMInfo.erase(it);
      return TRUE;
    }
  }

  return FALSE;
}

// OFFSET: 0x00419CFA
// FUNCTION: fn_00957
BOOL CIGuildInfo::LeaveMember(int zsid, PACKET_ZI_REQ_LEAVE_GUILD* packet) {
  for (std::vector<GUILDMINFO*>::iterator it = m_guildMInfo.begin(); it != m_guildMInfo.end(); ++it) {
    if ((*it)->GID == packet->GID) {
      if ((*it)->PositionID == 0 && GetGuildMSize() >= 2) {
        return FALSE;
      }

      if (!g_guildInfoDB.DeleteGuildMInfo(packet->GID)) {
        return FALSE;
      }

      char mapName[16];
      strcpy(mapName, "");
      UpdateMemberMap(packet->AID, mapName);

      PACKET_IZ_ACK_LEAVE_GUILD ack;
      ack.PacketType = 0x2EF8;
      ack.AID = packet->AID;
      ack.GDID = m_GDID;
      ack.GID = packet->GID;
      memcpy(ack.Reason, packet->Reason, sizeof(ack.Reason));
      SendPacket(-1, sizeof(ack), &ack);
      RemoveZServerUser(zsid);

      m_GuildMInfoMPool.Free(*it);
      m_guildMInfo.erase(it);
      return TRUE;
    }
  }

  return FALSE;
}

// OFFSET: 0x00419DF1
// FUNCTION: fn_00958
BOOL CIGuildInfo::DeleteRelatedGuild(int GDID, int opponentGDID, int relation) {
  DeleteGuildAllyInfo(opponentGDID, relation);

  PACKET_IZ_DELETE_RELATED_GUILD packet;
  packet.GDID = GDID;
  packet.PacketType = 0x2969;
  packet.OpponentGDID = opponentGDID;
  packet.Relation = relation;
  SendPacket(-1, sizeof(packet), &packet);
  return TRUE;
}

// OFFSET: 0x00419E4B
// FUNCTION: fn_00959
BOOL CIGuildInfo::DisorganizeGuild(int zsid, int GDID, int AID, int GID) {
  if (GetGuildMSize() >= 2) {
    PACKET_IZ_REQ_DISORGANIZE_GUILD_RESULT packet;
    packet.AID = AID;
    packet.GDID = GDID;
    packet.GID = GID;
    packet.PacketType = 0x294B;
    packet.result = 2;
    SendPacket(zsid, sizeof(packet), &packet);
    return FALSE;
  }

  DeleteMember(GID);
  UpdateCharGDID(1, zsid, AID, GID, 0, 0);

  if (!g_guildInfoDB.DeleteGuildAllyInfo(GDID)) {
    return FALSE;
  }
  if (!g_guildInfoDB.DeleteGuildBanishInfo(GDID)) {
    return FALSE;
  }
  if (!g_guildInfoDB.DeleteGuildMPosition(GDID)) {
    return FALSE;
  }
  if (!g_guildInfoDB.DeleteGuild(GDID)) {
    return FALSE;
  }
  if (!g_guildInfoDB.DeleteGuildNotice(GDID)) {
    return FALSE;
  }
  if (!g_guildInfoDB.DeleteGuildSkill(GDID)) {
    return FALSE;
  }
  if (!g_guildInfoDB.DeleteGuildStorage(GDID)) {
    return FALSE;
  }

  for (std::vector<GUILDALLYINFO*>::iterator it = m_guildAllyInfo.begin(); it != m_guildAllyInfo.end(); ++it) {
    if (*it != NULL && (*it)->Relation == 0) {
      CIGuildMgr::GetObj()->DeleteRelatedGuild((*it)->OpponentGDID, GDID, 0, 1);
    }
  }

  PACKET_IZ_REQ_DISORGANIZE_GUILD_RESULT packet;
  packet.AID = AID;
  packet.GDID = GDID;
  packet.GID = GID;
  packet.PacketType = 0x294B;
  packet.result = 0;
  SendPacket(zsid, sizeof(packet), &packet);
  return TRUE;
}

// OFFSET: 0x00419FA2
// FUNCTION: fn_00960
BOOL CIGuildInfo::IsZServerExist(unsigned long zsid) {
  if (m_isBroadcastAll == 1) {
    return TRUE;
  }

  if (m_zServers.end() == m_zServers.find(zsid)) {
    return FALSE;
  }

  return TRUE;
}

// OFFSET: 0x0041A031
// FUNCTION: fn_00962
void CIGuildInfo::LoadAllyInfo(int GDID) {
  int size = 0;
  char buffer[3072] = {0};
  if (!g_guildInfoDB.GetGuildAllyInfo(GDID, &size, reinterpret_cast<GUILDALLYINFO*>(buffer))) {
    return;
  }

  unsigned int count = size / sizeof(GUILDALLYINFO);
  m_GuildAllyInfoMPool.Reset();
  for (int i = 0; i < count; ++i) {
    GUILDALLYINFO* info = m_GuildAllyInfoMPool.Alloc();
    if (info != NULL) {
      memcpy(info, &buffer[i * sizeof(GUILDALLYINFO)], sizeof(GUILDALLYINFO));
      AddGuildAllyInfo(info);
      if (i + 1 >= 6) {
        break;
      }
    }
  }
}

// OFFSET: 0x0041A10B
// FUNCTION: fn_00963
void CIGuildInfo::LoadBanishInfo(int GDID) {
  int size = 0;
  char buffer[4440] = {0};
  if (!g_guildInfoDB.GetGuildBanishInfo(GDID, &size, reinterpret_cast<GUILDBANISHINFO*>(buffer))) {
    return;
  }

  unsigned int count = size / sizeof(GUILDBANISHINFO);
  if (count < 1) {
    return;
  }

  for (int i = 0; i < count; ++i) {
    if (GetGuildBanishSize() >= 1) {
      int GID = DeleteFirstBanishInfo();
      if (GID == 0) {
        continue;
      }
      g_guildInfoDB.DeleteGuildBanishInfo(m_GDID, GID);
    }

    GUILDBANISHINFO* info = m_GuildBanishInfoMPool.Alloc();
    if (info != NULL) {
      memcpy(info, &buffer[i * sizeof(GUILDBANISHINFO)], sizeof(GUILDBANISHINFO));
      AddGuildBanishInfo(info);
      if (i + 1 >= 2) {
        break;
      }
    }
  }
}

// OFFSET: 0x0041A201
// FUNCTION: fn_00964
void CIGuildInfo::UpdateNotice(PACKET_ZI_GUILD_NOTICE* packet) {
  if (!g_guildInfoDB.UpdateGuildNotice(m_GDID, packet->Subject, packet->Notice)) {
    return;
  }

  memcpy(m_guildNotice.Notice, packet->Notice, sizeof(m_guildNotice.Notice));
  memcpy(m_guildNotice.Subject, packet->Subject, sizeof(m_guildNotice.Subject));
  m_guildNotice.GDID = m_GDID;

  PACKET_IZ_GUILD_NOTICE notice;
  notice.GDID = m_GDID;
  memcpy(notice.Notice, packet->Notice, sizeof(notice.Notice));
  memcpy(notice.Subject, packet->Subject, sizeof(notice.Subject));
  notice.PacketType = 0x2960;
  SendPacket(-1, sizeof(notice), &notice);
}

// OFFSET: 0x0041A2B2
// FUNCTION: fn_00965
BOOL CIGuildInfo::LoadMemberInfo(int GDID) {
  int size = 0;
  char buffer[8816] = {0};
  if (!g_guildInfoDB.GetGuildMInfo(GDID, &size, reinterpret_cast<GUILDMINFO*>(buffer))) {
    return FALSE;
  }

  unsigned int count = size / sizeof(GUILDMINFO);
  if (count < 1) {
    return FALSE;
  }

  if (count > 76) {
    count = 76;
  }

  if (m_GuildMInfoMPool.GetAllocSize() != 0) {
    NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfo.cpp", 283, "GetMInfo Size Error : %d ",
                             m_GuildMInfoMPool.GetAllocSize());
    m_GuildMInfoMPool.Reset();
  }

  int masterGID = 0;
  for (int i = 0; i < count; ++i) {
    GUILDMINFO* info = m_GuildMInfoMPool.Alloc();
    if (info == NULL) {
      NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfo.cpp", 297, "m_GuildMInfoMPool Over Size");
      break;
    }

    memcpy(info, &buffer[i * sizeof(GUILDMINFO)], sizeof(GUILDMINFO));
    if (info->MemberExp < 0) {
      info->MemberExp = 0;
    }
    info->headPalette = 0;
    info->sex = 0;
    info->head = 0;
    info->status = 0;
    AddGuildMInfo(info);
    if (info->PositionID == 0) {
      masterGID = info->GID;
    }
  }

  if (masterGID != m_masterGID) {
    if (m_masterGID != 0) {
      NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfo.cpp", 323,
                               "Guild : [%d] SetMasterGID [%d] -> [%d]", GDID, m_masterGID, masterGID);
    }
    fn_02225(masterGID);
    g_guildInfoDB.UpdateGuildInfo(this);
  }

  return TRUE;
}

// OFFSET: 0x0041A46B
// FUNCTION: fn_00966
BOOL CIGuildInfo::LoadPositionInfo(int GDID) {
  int size = 0;
  char buffer[3072] = {0};
  if (g_guildInfoDB.GetGuildMPosition(GDID, &size, reinterpret_cast<GUILDMPOSITION*>(buffer))) {
    unsigned int count = size / sizeof(GUILDMPOSITION);
    if (count >= 1) {
      for (int i = 0; i < count; ++i) {
        GUILDMPOSITION* info = m_GuildMPositionMPool.Alloc();
        if (info != NULL) {
          memcpy(info, &buffer[i * sizeof(GUILDMPOSITION)], sizeof(GUILDMPOSITION));
          AddGuildMPosition(info);
          if (i + 1 >= MAXGUILD_MPOSITION) {
            break;
          }
        }
      }
      return TRUE;
    }
  }
  return FALSE;
}

// OFFSET: 0x0041A54B
// FUNCTION: fn_00967
void CIGuildInfo::GuildErrorLog(const char* message, int line, const char* file) {
  if (message != NULL) {
    FILE* fp = fopen("GuildError.txt", "a");
    if (fp != NULL) {
      SYSTEMTIME localTime;
      GetLocalTime(&localTime);
      fprintf(fp, "file:%s, line:%d Error:%u day_%u:%u:%u %s \n", file, line, localTime.wDay, localTime.wHour, localTime.wMinute,
              localTime.wSecond, message);
      fclose(fp);
    }
  }
}

// OFFSET: 0x0041A5C7
// FUNCTION: fn_00968
void CIGuildInfo::Init() {
  m_packetHandler.m_guildInfo = this;
  m_lastUpdateTime = timeGetTime();
  CGuild::Init();
  m_zServers.clear();
  m_isBroadcastAll = 0;
  unknown_0384 = 1;
  m_isActive = TRUE;
}

// OFFSET: 0x0041A606
// FUNCTION: fn_00969
bool CIGuildInfo::FindJoinRequest(unsigned long GDID, int AID, int GID) {
  typedef std::multimap<unsigned long, JoinRequest>::iterator iterator;
  std::pair<iterator, iterator> range = m_joinRequests.equal_range(GDID);
  for (iterator it = range.first; it != range.second; ++it) {
    JoinRequest& request = it->second;
    if (request.AID == AID && request.GID == GID) {
      return true;
    }
  }

  return false;
}

// OFFSET: 0x0041A657
// FUNCTION: fn_00970
void CIGuildInfo::AckJoinGuild(int zsid, int GID, int AID, char answer) {
  int inviterAID = CIGuildMgr::GetObj()->PopJoinRequest(GID);
  if (inviterAID == 0) {
    return;
  }

  CIGuildInfo* guild = CIGuildMgr::GetObj()->AddGuild(m_GDID);
  if (!guild->FindJoinRequest(m_GDID, AID, GID)) {
    PACKET_IZ_ACK_JOIN_GUILD packet;
    packet.PacketType = 0x2954;
    packet.Answer = 1;
    packet.AID = inviterAID;
    SendPacket(zsid, sizeof(packet), &packet);
    return;
  }

  guild->DeleteJoinRequest(m_GDID, AID, GID);

  if (answer == 0) {
    PACKET_IZ_ACK_JOIN_GUILD packet;
    packet.PacketType = 0x2954;
    packet.Answer = 1;
    packet.AID = inviterAID;
    SendPacket(zsid, sizeof(packet), &packet);
    return;
  }

  if (g_guildInfoDB.GetGuildId(GID) != 0) {
    PACKET_IZ_ACK_JOIN_GUILD packet;
    packet.PacketType = 0x2954;
    packet.Answer = 0;
    packet.AID = inviterAID;
    SendPacket(zsid, sizeof(packet), &packet);
    return;
  }

  int maxUserNum = m_maxUserNum;
  if (GetGuildMSize() >= maxUserNum) {
    PACKET_IZ_ACK_JOIN_GUILD packet;
    packet.PacketType = 0x2954;
    packet.Answer = 3;
    packet.AID = AID;
    SendPacket(zsid, sizeof(packet), &packet);
    return;
  }

  GUILDMINFO* member = AllocGuildMInfo();
  if (member == NULL) {
    return;
  }

  CUserData* user = g_userMgr.SearchUser(AID, GID);
  if (user == NULL) {
    return;
  }

  if (0 >= user->m_level) {
    return;
  }

  memset(member, 0, sizeof(GUILDMINFO));
  InitGuildMInfo(member, AID, m_GDID, GID, GUILD_DEFAULT_POSITION, 1, user->m_level, user->m_job, user->m_head, user->m_headPalette, user->m_sex, 0);
  g_guildInfoDB.InsertGuildMInfo(member);
  AddGuildMInfo(member);

  PACKET_IZ_ADD_GUILD_MEMBER memberPacket;
  memberPacket.GDID = m_GDID;
  memberPacket.PacketType = 0x2967;
  memberPacket.Info = *member;
  SendPacket(-1, sizeof(memberPacket), &memberPacket);
  UpdateMemberStatus(zsid, AID, GID, 1);
  UpdateCharGDID(0, zsid, AID, GID, m_GDID, m_emblemVersion);

  PACKET_IZ_ACK_JOIN_GUILD ack;
  ack.PacketType = 0x2954;
  ack.Answer = 2;
  ack.InviterAID = inviterAID;
  ack.GDID = m_GDID;
  ack.AID = AID;
  SendPacket(zsid, sizeof(ack), &ack);
}

// OFFSET: 0x0041A983
// FUNCTION: fn_00972
void CIGuildInfo::SendGuildInfo(int zsid) {
  PACKET_IZ_GUILDINFO infoPacket;
  infoPacket.PacketType = 0x2956;
  infoPacket.GDID = m_GDID;
  infoPacket.info.GDID = m_GDID;
  infoPacket.info.Level = m_level;
  strcpy(infoPacket.info.Name, m_guildName);
  infoPacket.info.MasterGID = m_masterGID;
  infoPacket.info.MaxUserNum = m_maxUserNum;
  infoPacket.info.Honor = m_honor;
  infoPacket.info.Virtue = m_virtue;
  infoPacket.info.Type = m_type;
  infoPacket.info.Class = m_class;
  infoPacket.info.Money = m_money;
  infoPacket.info.ArenaWin = m_arenaWin;
  infoPacket.info.ArenaLose = m_arenaLose;
  infoPacket.info.ArenaDrawn = m_arenaDrawn;
  strcpy(infoPacket.info.ManageLand, m_manageLand);
  infoPacket.info.Exp = m_exp;
  infoPacket.info.EmblemVersion = m_emblemVersion;
  infoPacket.info.LastMasterChangeTime = m_lastMasterChangeTime;
  infoPacket.info.Point = m_point;
  strcpy(infoPacket.info.Desc, m_desc);
  SendPacket(zsid, sizeof(infoPacket), &infoPacket);

  PACKET_IZ_GUILD_NOTICE notice;
  notice.PacketType = 0x2960;
  notice.GDID = m_GDID;
  memcpy(notice.Notice, m_guildNotice.Notice, sizeof(notice.Notice));
  memcpy(notice.Subject, m_guildNotice.Subject, sizeof(notice.Subject));
  SendPacket(zsid, sizeof(notice), &notice);

  char members[MAXGUILD_MINFO * sizeof(GUILDMINFO)];
  int size = 0;
  int memberCount = 0;
  for (std::vector<GUILDMINFO*>::iterator it = m_guildMInfo.begin(); it != m_guildMInfo.end(); ++it) {
    memcpy(&members[size], *it, sizeof(GUILDMINFO));
    size += sizeof(GUILDMINFO);
    ++memberCount;
    if (memberCount >= MAXGUILD_MINFO) {
      break;
    }
  }
  qsort(members, m_guildMInfo.size(), sizeof(GUILDMINFO), CompareMemberPosition);

  PACKET_IZ_GUILD_LIST memberPacket;
  memberPacket.PacketType = 0x2957;
  memberPacket.PacketLength = size + sizeof(memberPacket);
  memberPacket.GDID = m_GDID;
  SendPacket(zsid, sizeof(memberPacket), &memberPacket);
  SendPacket(zsid, size, members);

  char buffer[10240];
  size = 0;
  for (std::vector<GUILDALLYINFO*>::iterator it = m_guildAllyInfo.begin(); it != m_guildAllyInfo.end(); ++it) {
    memcpy(&buffer[size], *it, sizeof(GUILDALLYINFO));
    size += sizeof(GUILDALLYINFO);
  }

  PACKET_IZ_GUILD_LIST allyPacket;
  allyPacket.PacketType = 0x2958;
  allyPacket.PacketLength = size + sizeof(allyPacket);
  allyPacket.GDID = m_GDID;
  SendPacket(zsid, sizeof(allyPacket), &allyPacket);
  SendPacket(zsid, size, buffer);

  size = 0;
  for (std::vector<GUILDBANISHINFO*>::iterator it = m_guildBanishInfo.begin(); it != m_guildBanishInfo.end(); ++it) {
    memcpy(&buffer[size], *it, sizeof(GUILDBANISHINFO));
    size += sizeof(GUILDBANISHINFO);
  }

  PACKET_IZ_GUILD_LIST banishPacket;
  banishPacket.PacketType = 0x2959;
  banishPacket.PacketLength = size + sizeof(banishPacket);
  banishPacket.GDID = m_GDID;
  SendPacket(zsid, sizeof(banishPacket), &banishPacket);
  SendPacket(zsid, size, buffer);

  size = 0;
  for (std::vector<GUILDMPOSITION*>::iterator it = m_guildMPosition.begin(); it != m_guildMPosition.end(); ++it) {
    memcpy(&buffer[size], *it, sizeof(GUILDMPOSITION));
    size += sizeof(GUILDMPOSITION);
  }

  PACKET_IZ_GUILD_LIST positionPacket;
  positionPacket.GDID = m_GDID;
  positionPacket.PacketLength = size + sizeof(positionPacket);
  positionPacket.PacketType = 0x295A;
  SendPacket(zsid, sizeof(positionPacket), &positionPacket);
  SendPacket(zsid, size, buffer);

  SendSkillInfo(zsid);
}

// OFFSET: 0x0041AD64
// FUNCTION: fn_00973
void CIGuildInfo::SendSkillInfo(int zsid) {
  if (GetGuildWarEnabled(0)) {
    PACKET_IZ_GUILD_SKILL packet;
    packet.PacketLength = m_skillDataLength + sizeof(packet);
    packet.unknown_0008 = 1;
    packet.PacketType = 0x2984;
    packet.SkillPoint = m_skillPoint;
    packet.GDID = m_GDID;
    SendPacket(zsid, sizeof(packet), &packet);
    SendPacket(zsid, m_skillDataLength, m_skillData);
  }
}

// OFFSET: 0x0041ADEA
// FUNCTION: fn_00974
void CIGuildInfo::OnAddExp(PACKET_ZI_GUILD_EXP* packet) {
  if (packet->Exp < 0) {
    return;
  }

  int level = m_level;
  if (level >= 50) {
    return;
  }

  int exp = AddGuildExp(packet->GID, packet->Exp);
  int nextExp = g_unknown4e3088.GetGuildNextExp(level);
  if (exp >= nextExp) {
    m_level = level + 1;
    ++m_skillPoint;
    m_exp = exp - nextExp;
    g_guildInfoDB.UpdateGuildInfo(this);
    SendGuildInfo(-1);
  } else {
    PACKET_IZ_GUILD_EXP sendPacket;
    sendPacket.PacketType = 0x296E;
    sendPacket.Exp = packet->Exp;
    sendPacket.GDID = packet->GDID;
    sendPacket.GID = packet->GID;
    sendPacket.MaxUserNum = m_maxUserNum;
    SendPacket(-1, sizeof(sendPacket), &sendPacket);
  }
}

// OFFSET: 0x0041AE9E
// FUNCTION: fn_00975
void CIGuildInfo::UpdateSkillInfo(PACKET_ZI_GUILD_SKILL* packet) {
  if (packet != NULL) {
    memcpy(m_skillData, packet->Data, packet->PacketLength - 12);
    m_skillDataLength = packet->PacketLength - 12;
    m_skillPoint = packet->SkillPoint;
    SaveSkillInfo();
    SendSkillInfo(-1);
  }
}

// OFFSET: 0x0041AEF3
// FUNCTION: fn_00976
void CIGuildInfo::AddJoinRequest(PACKET_ZI_REQ_JOIN_GUILD* packet) {
  AddJoinRequest(packet->GDID, packet->AID, packet->GID);
}

// OFFSET: 0x0041AF0B
// FUNCTION: fn_00977
void CIGuildInfo::Process(unsigned long now) {
  if (!m_isActive) {
    return;
  }

  if (now > m_lastUpdateTime + 3000000 || now < m_lastUpdateTime) {
    g_guildInfoDB.UpdateGuildInfo(this);
    m_lastUpdateTime = now;
  }
}

// OFFSET: 0x0041AF49
// FUNCTION: fn_00978
void CIGuildInfo::ChangeMemberPosition(PACKET_ZI_REQ_CHANGE_MEMBERPOS* packet, unsigned short length) {
  if (packet == NULL) {
    return;
  }

  int size = length - 16;
  int count = size / sizeof(GUILD_MEMBER_POSITION);
  if (size % sizeof(GUILD_MEMBER_POSITION) != 0) {
    return;
  }

  if (count < 1 || count > 9) {
    return;
  }

  int storageGID = 0;
  int storageZsid = 0;
  std::pair<bool, unsigned long> permission = g_guildInfoDB.GetGuildStorePermission(packet->GDID);
  if (permission.first == true) {
    storageGID = permission.second;
    for (std::vector<GUILDMINFO*>::iterator it = m_guildMInfo.begin(); it != m_guildMInfo.end(); ++it) {
      if (storageGID == (*it)->GID) {
        CUserData* user = g_userMgr.SearchUser((*it)->AID, storageGID);
        if (user != NULL) {
          storageZsid = user->m_zoneServerID;
        }
      }
    }
  }

  char buffer[3072];
  PACKET_IZ_ACK_CHANGE_GUILD* ack = reinterpret_cast<PACKET_IZ_ACK_CHANGE_GUILD*>(buffer);
  memset(ack->Data, 0, sizeof(ack->Data));
  ack->GDID = m_GDID;
  ack->AID = packet->AID;
  ack->PacketLength = size + 12;
  ack->PacketType = 0x2943;

  for (int i = 0; i < count; ++i) {
    GUILD_MEMBER_POSITION member;
    memcpy(&member, &packet->Members[i], sizeof(member));
    if (m_masterGID == member.GID) {
      return;
    }

    if (member.PositionID == 0) {
      if (count != 1) {
        return;
      }

      if (!g_guildInfoDB.ChangeGuildMaster(GetGDID(), GetGuildPosID(member.GID), member.GID, 0)) {
        return;
      }

      GUILD_MEMBER_POSITION master;
      master.AID = GetMemberAID(m_masterGID);
      master.GID = m_masterGID;
      master.PositionID = GetGuildPosID(member.GID);

      if (storageGID == member.GID || storageGID == m_masterGID) {
        PACKET_IZ_GUILD_STORAGE_PERMISSION permissionPacket;
        permissionPacket.PacketType = 0x2AC9;
        permissionPacket.unknown_0002 = 2;
        permissionPacket.GID = storageGID;
        permissionPacket.unknown_0008 = 0;
        CZsvrMgr::GetObj()->Send(storageZsid, sizeof(permissionPacket), reinterpret_cast<const char*>(&permissionPacket));
      }

      UpdateMemberChangePos(member.GID, member.PositionID);
      memcpy(ack->Data, &member, sizeof(member));
      UpdateMemberChangePos(master.GID, master.PositionID);
      memcpy(&ack->Data[sizeof(member)], &master, sizeof(master));
      ack->PacketLength += sizeof(master);
      SendPacket(-1, ack->PacketLength, buffer);

      m_lastMasterChangeTime = _time32(NULL);
      fn_02225(member.GID);
      g_guildInfoDB.UpdateGuildInfo(this);
      SendGuildInfo(-1);
      return;
    }

    if (!g_guildInfoDB.UpdateGuildMInfoPosition(m_GDID, member.GID, member.PositionID)) {
      return;
    }

    if (storageGID == member.GID) {
      PACKET_IZ_GUILD_STORAGE_PERMISSION permissionPacket;
      permissionPacket.PacketType = 0x2AC9;
      permissionPacket.unknown_0002 = 2;
      permissionPacket.GID = storageGID;
      permissionPacket.unknown_0008 = 0;
      CZsvrMgr::GetObj()->Send(storageZsid, sizeof(permissionPacket), reinterpret_cast<const char*>(&permissionPacket));
    }

    UpdateMemberChangePos(member.GID, member.PositionID);
    memcpy(&ack->Data[i * sizeof(member)], &member, sizeof(member));
  }

  SendPacket(-1, ack->PacketLength, buffer);
}

// OFFSET: 0x0041B2CE
// FUNCTION: fn_00979
void CIGuildInfo::ChangePositionInfo(PACKET_ZI_REQ_CHANGE_POSITIONINFO* packet, unsigned short length) {
  char buffer[3072] = {0};
  int size = length - 12;
  int count = size / sizeof(GuildPositionUpdate);
  int remain = size % sizeof(GuildPositionUpdate);
  int storageGID = 0;
  int storagePositionID = 0;
  int storageZsid = 0;
  std::pair<bool, unsigned long> permission = g_guildInfoDB.GetGuildStorePermission(packet->GDID);
  if (permission.first == true) {
    storageGID = permission.second;
    for (std::vector<GUILDMINFO*>::iterator it = m_guildMInfo.begin(); it != m_guildMInfo.end(); ++it) {
      if (storageGID == (*it)->GID) {
        storagePositionID = (*it)->PositionID;
        CUserData* user = g_userMgr.SearchUser((*it)->AID, storageGID);
        if (user != NULL) {
          storageZsid = user->m_zoneServerID;
        }
      }
    }
  }

  if (remain != 0) {
    return;
  }

  if (count < 1) {
    return;
  }

  for (int i = 0; i < count; ++i) {
    GuildPositionUpdate position;
    memcpy(&position, &packet->Positions[i], sizeof(position));

    int joinRight = position.field_0004 & 1;
    int penaltyRight = (static_cast<unsigned int>(position.field_0004) >> 4) & 1;
    int storageRight = 0;
    if (position.field_0004 & 0x100) {
      storageRight = 1;
    } else if (storageGID != 0 && storageZsid != 0 && storagePositionID == position.field_0000) {
      PACKET_IZ_GUILD_STORAGE_PERMISSION permissionPacket;
      permissionPacket.PacketType = 0x2AC9;
      permissionPacket.unknown_0002 = 2;
      permissionPacket.GID = storageGID;
      permissionPacket.unknown_0008 = 0;
      CZsvrMgr::GetObj()->Send(storageZsid, sizeof(permissionPacket), reinterpret_cast<const char*>(&permissionPacket));
    }

    if (position.field_000C > 50) {
      position.field_000C = 50;
    }

    if (!g_guildInfoDB.UpdateGuildMPosition(m_GDID, &position, storageRight, joinRight, penaltyRight)) {
      return;
    }

    UpdateMemberPosition(position.field_0000, position.name, position.field_000C, storageRight, joinRight, penaltyRight);
  }

  PACKET_IZ_ACK_CHANGE_GUILD* ack = reinterpret_cast<PACKET_IZ_ACK_CHANGE_GUILD*>(buffer);
  ack->GDID = m_GDID;
  ack->AID = packet->AID;
  ack->PacketLength = size + 12;
  ack->PacketType = 0x294D;
  memcpy(ack->Data, packet->Positions, size);
  SendPacket(-1, ack->PacketLength, buffer);
}

// OFFSET: 0x0041B567
// FUNCTION: fn_00980
void CIGuildInfo::ChangeMoney(PACKET_ZI_CHANGE_GUILD_MONEY* packet) {
  if (packet->AID == -1) {
    PACKET_IZ_GUILD_MONEY moneyPacket;
    moneyPacket.GDID = packet->GDID;
    moneyPacket.PacketType = 0x2979;
    int money = m_money - packet->Money;
    m_money = money;
    moneyPacket.Money = money;
    SendPacket(-1, sizeof(moneyPacket), &moneyPacket);
    return;
  }

  int result = UpdateMoney(packet->Money, packet->Type);

  PACKET_IZ_ACK_CHANGE_GUILD_MONEY ack;
  ack.PacketType = 0x2977;
  ack.GDID = packet->GDID;
  ack.AID = packet->AID;
  ack.GID = packet->GID;
  memcpy(ack.unknown_000E, packet->unknown_000E, sizeof(ack.unknown_000E));
  ack.Type = packet->Type;
  ack.Money = packet->Money;
  ack.Result = result;
  int zsid = g_userMgr.SearchZoneServerID(packet->AID);
  CZsvrMgr::GetObj()->Send(zsid, sizeof(ack), reinterpret_cast<const char*>(&ack));

  if (result == 1) {
    PACKET_IZ_GUILD_MONEY moneyPacket;
    moneyPacket.GDID = packet->GDID;
    moneyPacket.PacketType = 0x2979;
    moneyPacket.Money = m_money;
    SendPacket(-1, sizeof(moneyPacket), &moneyPacket);
  }
}

// OFFSET: 0x0041B646
// FUNCTION: fn_00981
int CIGuildInfo::RefreshGuildInfo() {
  GUILDINFO info;
  int result = g_guildInfoDB.GetGuildInfo(m_GDID, &info);
  if (info.Level >= 50) {
    info.Level = 50;
  }
  SetGuildInfo(&info);
  return result;
}

// OFFSET: 0x0041B6A5
// FUNCTION: fn_00982
BOOL CIGuildInfo::ReloadAllyInfo() {
  int size = 0;
  char buffer[3072] = {0};
  if (!g_guildInfoDB.GetGuildAllyInfo(m_GDID, &size, reinterpret_cast<GUILDALLYINFO*>(buffer))) {
    return FALSE;
  }

  unsigned int count = size / sizeof(GUILDALLYINFO);
  DeleteAllyInfo();
  for (int i = 0; i < count; ++i) {
    GUILDALLYINFO* info = m_GuildAllyInfoMPool.Alloc();
    if (info != NULL) {
      memcpy(info, &buffer[i * sizeof(GUILDALLYINFO)], sizeof(GUILDALLYINFO));
      AddGuildAllyInfo(info);
      if (i + 1 >= 6) {
        return FALSE;
      }
    }
  }

  SendGuildInfo(-1);
  return TRUE;
}

// OFFSET: 0x0041B788
// FUNCTION: fn_00983
BOOL CIGuildInfo::ReloadGuildInfo() {
  GUILDINFO info;
  if (!g_guildInfoDB.GetGuildInfo(m_GDID, &info)) {
    return FALSE;
  }

  if (info.Level > m_level || info.Exp > m_exp) {
    SetGuildInfo(&info);
  }

  SendGuildInfo(-1);
  return TRUE;
}

// OFFSET: 0x0041B7F0
// FUNCTION: fn_00984
void CIGuildInfo::RemoveZServerUser(unsigned long zsid) {
  if (m_isBroadcastAll == 1) {
    return;
  }

  std::map<unsigned long, ZServerInfo>::iterator it = m_zServers.find(zsid);
  if (m_zServers.end() != it) {
    --it->second.userCount;
  }
}

// OFFSET: 0x0041B872
// FUNCTION: fn_00986
void CIGuildInfo::DeleteZServer(unsigned long zsid) {
  if (!IsZServerExist(zsid)) {
    return;
  }

  std::map<unsigned long, ZServerInfo>::iterator it = m_zServers.find(zsid);
  if (m_zServers.end() != it) {
    m_zServers.erase(it);
  }
}

// OFFSET: 0x0041B8FD
// FUNCTION: fn_00988
void CIGuildInfo::SendPacket(int zsid, short length, void* buffer) {
  if (m_isBroadcastAll == 1) {
    CZsvrMgr::GetObj()->SendAll(length, static_cast<const char*>(buffer));
    return;
  }

  if (zsid == -1) {
    for (std::map<unsigned long, ZServerInfo>::iterator it = m_zServers.begin(); it != m_zServers.end(); ++it) {
      CZsvrMgr::GetObj()->Send(it->first, length, static_cast<const char*>(buffer));
    }
  } else {
    CZsvrMgr::GetObj()->Send(zsid, length, static_cast<const char*>(buffer));
  }
}

// OFFSET: 0x0041B96D
// FUNCTION: fn_00989
void CIGuildInfo::SetBroadcastAll(int isBroadcastAll) {
  m_isBroadcastAll = isBroadcastAll;
  SendGuildInfo(-1);
}

// OFFSET: 0x0041B984
// FUNCTION: fn_00990
bool CIGuildInfo::AddJoinRequest(unsigned long GDID, int AID, int GID) {
  typedef std::multimap<unsigned long, JoinRequest>::iterator iterator;
  std::pair<iterator, iterator> range = m_joinRequests.equal_range(GDID);
  for (iterator it = range.first; it != range.second; ++it) {
    JoinRequest& request = it->second;
    if (request.AID == AID && request.GID == GID) {
      return false;
    }
  }

  JoinRequest request = {AID, GID};
  m_joinRequests.insert(std::pair<const unsigned long, JoinRequest>(GDID, request));
  return true;
}

// OFFSET: 0x0041B9F7
// FUNCTION: fn_00991
int CompareMemberPosition(const void* left, const void* right) {
  return static_cast<const GUILDMINFO*>(left)->PositionID - static_cast<const GUILDMINFO*>(right)->PositionID;
}

// OFFSET: 0x0041BA08
// FUNCTION: fn_00992
void CIGuildInfo::UpdateCharGDID(char type, int zsid, int AID, int GID, int GDID, int emblemVersion) {
  PACKET_IZ_UPDATE_GDID packet;
  packet.PacketType = 0x295D;
  packet.Type = type;
  packet.GDID = GDID;
  packet.GID = GID;
  packet.AID = AID;

  if (GDID != 0) {
    packet.Right = 0;
    packet.EmblemVersion = emblemVersion;
    const char* guildName = m_guildName;
    if (guildName != NULL) {
      memcpy(packet.GuildName, guildName, sizeof(packet.GuildName));
    }

    int positionID = GetGuildPosID(GID);
    int joinRight = GetPosJoinRight(positionID);
    int penaltyRight = GetPosPenaltyRight(positionID);
    if (IsMaster(GID)) {
      packet.Right |= 0x11;
      packet.IsMaster = true;
    } else {
      if (joinRight != 0) {
        packet.Right |= 1;
      }
      if (penaltyRight != 0) {
        packet.Right |= 0x10;
      }
      packet.IsMaster = false;
    }
  } else {
    packet.Right = 0;
    packet.EmblemVersion = 0;
    packet.IsMaster = false;
    packet.GuildName[0] = '\0';
  }

  SendPacket(zsid, sizeof(packet), &packet);
}

// OFFSET: 0x0041BADF
// FUNCTION: fn_00993
void CIGuildInfo::UpdateMemberMap(int AID, const char* mapName) {
  PACKET_IZ_GUILD_MEMBER_MAP_CHANGE packet;
  packet.PacketType = 0x2991;
  packet.AID = AID;
  packet.GDID = m_GDID;
  memcpy(packet.MapName, mapName, sizeof(packet.MapName));
  SendPacket(-1, sizeof(packet), &packet);
}

// OFFSET: 0x0040F6F4
// FUNCTION: fn_00679
void CIGuildInfo::OutGuildInfo(int unused) {
}

// OFFSET: 0x0041A884
// FUNCTION: fn_00971
BOOL CIGuildInfo::LoadSkillInfo(BOOL isBroadcast) {
  m_skillDataLength = g_guildSkillDB.GetGuildSkill(m_GDID, m_skillData, &m_skillPoint);
  if (m_skillDataLength != 0 && m_skillDataLength != sizeof(g_guildSkillTable)) {
    int length = 5 * sizeof(GUILD_SKILL);
    for (int i = 5; i < 19; i++) {
      memcpy(m_skillData + length, &g_guildSkillTable[i], sizeof(GUILD_SKILL));
      length += sizeof(GUILD_SKILL);
    }
    m_skillDataLength = length;
    SaveSkillInfo();
  }

  if (m_skillDataLength == 0) {
    m_skillPoint = m_level - 1;
    g_guildSkillDB.InsertGuildSkill(m_GDID, m_skillPoint);
    int length = 0;
    for (int i = 0; i < 19; i++) {
      memcpy(m_skillData + length, &g_guildSkillTable[i], sizeof(GUILD_SKILL));
      length += sizeof(GUILD_SKILL);
    }
    m_skillDataLength = length;
    SaveSkillInfo();
  }

  int level = 0;
  memcpy(&level, m_skillData + 4 * sizeof(GUILD_SKILL) + 2, sizeof(short));
  m_maxUserNum = level * 6 + 16;
  if (isBroadcast) {
    SendSkillInfo(-1);
  }
  return TRUE;
}

// OFFSET: 0x0041B8C6
// FUNCTION: fn_00987
void CIGuildInfo::SaveSkillInfo() {
  if (m_GDID > 0 && m_skillPoint < 100) {
    unknown_0384 = g_guildSkillDB.UpdateGuildSkill(m_GDID, m_skillData, m_skillDataLength, m_skillPoint);
  }
}
