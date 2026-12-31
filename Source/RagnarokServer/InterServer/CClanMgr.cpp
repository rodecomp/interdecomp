#include <winsock2.h>
#include <windows.h>
#include <malloc.h>
#include <string.h>
#include <new>
#include <tuple>
#include <vector>

#include "RagnarokServer/InterServer/CClanMgr.h"
#include "RagnarokServer/InterServer/UserMgr.h"
#include "RagnarokServer/InterServer/ZSvr/CZsvrMgr.h"

#pragma pack(push, 1)
struct PACKET_IZ_CLAN_MEMBER {
  /* 0000 */ short m_PacketType;
  /* 0002 */ int m_ClanID;
  /* 0006 */ int m_GID;
};
#pragma pack(pop)

static_assert(sizeof(PACKET_IZ_CLAN_MEMBER) == 0xA, "");

struct PACKET_IZ_CLAN_MESSAGE {
  /* 0000 */ short m_PacketType;
  /* 0002 */ short m_PacketLength;
  /* 0004 */ unsigned long m_ClanID;
};

static_assert(sizeof(PACKET_IZ_CLAN_MESSAGE) == 0x8, "");


namespace std {
typedef pair<const unsigned long, list<pair<int, int> > > ClanMembersPair;
typedef _Tree_node<ClanMembersPair, void*> ClanMembersNode;
typedef _Tmap_traits<unsigned long, list<pair<int, int> >, less<unsigned long>, allocator<ClanMembersPair>, 0>
    ClanMembersTraits;
typedef _List_node<pair<int, int>, void*> ClanMemberNode;
typedef _Tree_val<_Tree_simple_types<ClanMembersPair> > ClanMembersTreeVal;

template <>
map<unsigned long, list<pair<int, int> > >::map();
template <>
_Tree<ClanMembersTraits>::~_Tree() noexcept;
template <>
void vector<pair<int, int> >::push_back(const pair<int, int>& _Val);
template <>
vector<pair<int, int> >::~vector() noexcept;
template <>
template <>
void allocator_traits<allocator<ClanMembersPair> >::construct(allocator<ClanMembersPair>&, ClanMembersPair* _Ptr,
                                                               piecewise_construct_t&& _Piecewise,
                                                               tuple<const unsigned long&>&& _KeyTuple,
                                                               tuple<>&& _ValueTuple);
template <>
template <>
_Tree_iterator<ClanMembersTreeVal> _Tree<ClanMembersTraits>::_Insert_hint(
    _Tree_const_iterator<ClanMembersTreeVal> _Where, ClanMembersPair& _Val, ClanMembersNode* _Newnode);
template <>
template <>
pair<_Tree_iterator<ClanMembersTreeVal>, bool> _Tree<ClanMembersTraits>::_Insert_nohint(
    bool _Leftish, ClanMembersPair& _Val, ClanMembersNode* _Newnode);
template <>
template <>
pair<_Tree_iterator<ClanMembersTreeVal>, bool> map<unsigned long, list<pair<int, int> > >::_Try_emplace(
    const unsigned long& _Keyval);

// OFFSET: 0x0040F425
// FUNCTION: fn_00666
template <>
_List_alloc<_List_base_types<pair<int, int>, allocator<pair<int, int> > > >::~_List_alloc() noexcept {
  _Freeheadnode(_Myhead());
}

// OFFSET: 0x0040F241
// FUNCTION: fn_00659
template <>
_List_buy<pair<int, int>, allocator<pair<int, int> > >::_List_buy() : _Mybase() {
}

// OFFSET: 0x0040F4E7
// FUNCTION: fn_00669
template <>
list<pair<int, int> >::~list() noexcept {
  _Tidy();
}

// OFFSET: 0x00423253
// FUNCTION: fn_01196
template <>
template <>
ClanMembersNode* _Tree_comp_alloc<ClanMembersTraits>::_Buynode(piecewise_construct_t&& _Piecewise,
                                                               tuple<const unsigned long&>&& _KeyTuple,
                                                               tuple<>&& _ValueTuple) {
  ClanMembersNode* _Pnode = _Buynode0();
  _Pnode->_Color = _Red;
  _Pnode->_Isnil = false;
  _TRY_BEGIN
  _Alnode_traits::construct(_Getal(), addressof(_Pnode->_Myval), _STD forward<piecewise_construct_t>(_Piecewise),
                            _STD forward<tuple<const unsigned long&> >(_KeyTuple),
                            _STD forward<tuple<> >(_ValueTuple));
  _CATCH_ALL
  _Freenode0(_Pnode);
  _RERAISE;
  _CATCH_END
  return (_Pnode);
}

// OFFSET: 0x004232B0
// FUNCTION: fn_01197
template <>
template <>
ClanMemberNode* _List_buy<pair<int, int>, allocator<pair<int, int> > >::_Buynode(ClanMemberNode* _Next,
                                                                                 ClanMemberNode* _Prev,
                                                                                 const pair<int, int>& _Val) {
  ClanMemberNode* _Pnode = this->_Buynode0(_Next, _Prev);
  _Alnode& _Al = this->_Getal();
  _TRY_BEGIN
  _Alnode_traits::construct(_Al, addressof(_Pnode->_Myval), _Val);
  _CATCH_ALL
  _Al.deallocate(_Pnode, 1);
  _RERAISE;
  _CATCH_END
  return (_Pnode);
}

// OFFSET: 0x00423402
// FUNCTION: fn_01200
template <>
map<unsigned long, list<pair<int, int> > >::map();
template <>
_Tree<ClanMembersTraits>::~_Tree() noexcept;
template <>
void vector<pair<int, int> >::push_back(const pair<int, int>& _Val);
template <>
vector<pair<int, int> >::~vector() noexcept;
template <>
template <>
void allocator_traits<allocator<ClanMembersPair> >::construct(allocator<ClanMembersPair>&, ClanMembersPair* _Ptr,
                                                               piecewise_construct_t&& _Piecewise,
                                                               tuple<const unsigned long&>&& _KeyTuple,
                                                               tuple<>&& _ValueTuple);
template <>
template <>
_Tree_iterator<ClanMembersTreeVal> _Tree<ClanMembersTraits>::_Insert_at<ClanMembersPair&, ClanMembersNode*>(bool _Addleft,
                                                                               ClanMembersNode* _Wherenode,
                                                                               ClanMembersPair& _Val,
                                                                               ClanMembersNode* _Newnode) {
  ClanMembersTreeVal& _My_data = this->_Get_data();
  if (max_size() - 1 <= _My_data._Mysize) {
    _Destroy_if_node(_Newnode);
    _Xlength_error("map/set<T> too long");
  }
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
  for (ClanMembersNode* _Pnode = _Newnode; _Pnode->_Parent->_Color == this->_Red;) {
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
  return (_Tree_iterator<ClanMembersTreeVal>(_Newnode, addressof(_My_data)));
}

// OFFSET: 0x00423527
// FUNCTION: fn_01201
template <>
template <>
_Tree_iterator<ClanMembersTreeVal> _Tree<ClanMembersTraits>::_Insert_hint(
    _Tree_const_iterator<ClanMembersTreeVal> _Where, ClanMembersPair& _Val, ClanMembersNode* _Newnode) {
  _Tree_const_iterator<ClanMembersTreeVal> _Next;
  bool _Leftish = false;
  ClanMembersTreeVal& _My_data = this->_Get_data();
  _TRY_BEGIN
  if (size() == 0) {
    return (_Insert_at(true, _My_data._Myhead, _STD forward<ClanMembersPair&>(_Val), _Newnode));
  } else {
    if (_Where == begin()) {
      if (_DEBUG_LT_PRED(this->_Getcomp(), this->_Kfn(_Val), this->_Key(_Where._Ptr))) {
        return (_Insert_at(true, _Where._Ptr, _STD forward<ClanMembersPair&>(_Val), _Newnode));
      }
    } else if (_Where == end()) {
      if (_DEBUG_LT_PRED(this->_Getcomp(), this->_Key(_My_data._Rmost()), this->_Kfn(_Val))) {
        return (_Insert_at(false, _My_data._Rmost(), _STD forward<ClanMembersPair&>(_Val), _Newnode));
      }
    } else if (_DEBUG_LT_PRED(this->_Getcomp(), this->_Kfn(_Val), this->_Key(_Where._Ptr)) &&
               _DEBUG_LT_PRED(this->_Getcomp(), this->_Key((--(_Next = _Where))._Ptr), this->_Kfn(_Val))) {
      if (_Next._Ptr->_Right->_Isnil) {
        return (_Insert_at(false, _Next._Ptr, _STD forward<ClanMembersPair&>(_Val), _Newnode));
      } else {
        return (_Insert_at(true, _Where._Ptr, _STD forward<ClanMembersPair&>(_Val), _Newnode));
      }
    } else if (_DEBUG_LT_PRED(this->_Getcomp(), this->_Key(_Where._Ptr), this->_Kfn(_Val)) &&
               (++(_Next = _Where) == end() ||
                _DEBUG_LT_PRED(this->_Getcomp(), this->_Kfn(_Val), this->_Key(_Next._Ptr)))) {
      if (_Where._Ptr->_Right->_Isnil) {
        return (_Insert_at(false, _Where._Ptr, _STD forward<ClanMembersPair&>(_Val), _Newnode));
      } else {
        return (_Insert_at(true, _Next._Ptr, _STD forward<ClanMembersPair&>(_Val), _Newnode));
      }
    }
  }
  _CATCH_ALL
  _Destroy_if_node(_Newnode);
  _RERAISE;
  _CATCH_END
  return (_Insert_nohint(_Leftish, _STD forward<ClanMembersPair&>(_Val), _Newnode).first);
}

// OFFSET: 0x00423636
// FUNCTION: fn_01202
template <>
template <>
pair<_Tree_iterator<ClanMembersTreeVal>, bool> _Tree<ClanMembersTraits>::_Insert_nohint(
    bool _Leftish, ClanMembersPair& _Val, ClanMembersNode* _Newnode) {
  ClanMembersTreeVal& _My_data = this->_Get_data();
  _TRY_BEGIN
  ClanMembersNode* _Wherenode = _My_data._Myhead;
  ClanMembersNode* _Trynode = _Wherenode->_Parent;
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
  _Tree_iterator<ClanMembersTreeVal> _Where = _Tree_iterator<ClanMembersTreeVal>(_Wherenode, addressof(_My_data));
  if (!_Addleft) {
  } else if (_Where == begin()) {
    return (pair<_Tree_iterator<ClanMembersTreeVal>, bool>(
        _Insert_at(true, _Wherenode, _STD forward<ClanMembersPair&>(_Val), _Newnode), true));
  } else {
    --_Where;
  }
  if (_DEBUG_LT_PRED(this->_Getcomp(), this->_Key(_Where._Ptr), this->_Kfn(_Val))) {
    return (pair<_Tree_iterator<ClanMembersTreeVal>, bool>(
        _Insert_at(_Addleft, _Wherenode, _STD forward<ClanMembersPair&>(_Val), _Newnode), true));
  } else {
    _Destroy_if_node(_Newnode);
    return (pair<_Tree_iterator<ClanMembersTreeVal>, bool>(_Where, false));
  }
  _CATCH_ALL
  _Destroy_if_node(_Newnode);
  _RERAISE;
  _CATCH_END
}

// OFFSET: 0x00423705
// FUNCTION: fn_01203
template <>
template <>
pair<_Tree_iterator<ClanMembersTreeVal>, bool> map<unsigned long, list<pair<int, int> > >::_Try_emplace(
    const unsigned long& _Keyval) {
  _Tree_iterator<ClanMembersTreeVal> _Where = _Mybase::lower_bound(_Keyval);
  if (_Where == _Mybase::end() || _DEBUG_LT_PRED(_Mybase::_Getcomp(), _Keyval, _Mybase::_Key(_Where._Ptr)))
    return (pair<_Tree_iterator<ClanMembersTreeVal>, bool>(
        _Mybase::emplace_hint(_Where, piecewise_construct, _STD forward_as_tuple(_Keyval), _STD forward_as_tuple()),
        true));
  else
    return (pair<_Tree_iterator<ClanMembersTreeVal>, bool>(_Where, false));
}



// OFFSET: 0x004237C4
// FUNCTION: fn_01206
template <>
map<unsigned long, list<pair<int, int> > >::map() : _Mybase(key_compare()) {
}

// OFFSET: 0x0042382A
// FUNCTION: fn_01208
template <>
_Tree<ClanMembersTraits>::~_Tree() noexcept {
  _Tidy();
}

// OFFSET: 0x004238FE
// FUNCTION: fn_01211
template <>
vector<pair<int, int> >::~vector() noexcept {
  _Tidy();
}

template void vector<pair<int, int> >::push_back(const pair<int, int>&);
template vector<pair<int, int> >::~vector();

}

// GLOBAL: gl_00142
CClanMgr* CClanMgr::m_cpSelf = NULL;

// OFFSET: 0x004237EF
// FUNCTION: fn_01207
CClanMgr::CClanMgr() : m_bOK(false) {
  m_bOK = true;
}

// OFFSET: 0x00423932
// FUNCTION: fn_01212
CClanMgr::~CClanMgr() {
}

// OFFSET: 0x004239E4
// FUNCTION: fn_01214
void CClanMgr::AddClanMember(int clanID, int AID, int GID) {
  unsigned short memberCount = fn_01223(clanID, AID, GID);
  unsigned short onlineCount = InsertOnlineMember(clanID, AID, GID);

  PACKET_IZ_CLAN_MEMBER packet;
  packet.m_PacketType = 0x2AA8;
  packet.m_ClanID = clanID;
  packet.m_GID = GID;
  int zoneServerID = g_userMgr.SearchZoneServerID(GID, AID);
  CZsvrMgr::GetObj()->Send(zoneServerID, sizeof(packet), reinterpret_cast<const char*>(&packet));
  fn_01231(clanID, onlineCount, memberCount);
}

// OFFSET: 0x00423A6C
// FUNCTION: fn_01215
void CClanMgr::DeleteClanMember(int AID, int clanID, int GID) {
  unsigned short memberCount = RemoveMember(clanID, GID);
  unsigned short onlineCount = RemoveOnlineMember(clanID, GID);

  PACKET_IZ_CLAN_MEMBER packet;
  packet.m_PacketType = 0x2AA9;
  packet.m_ClanID = clanID;
  packet.m_GID = GID;
  int zoneServerID = g_userMgr.SearchZoneServerID(GID, AID);
  CZsvrMgr::GetObj()->Send(zoneServerID, sizeof(packet), reinterpret_cast<const char*>(&packet));
  fn_01231(clanID, onlineCount, memberCount);
}

// OFFSET: 0x00423AEE
// FUNCTION: fn_01216
void CClanMgr::UpdateClanMember(int clanID, int AID, int GID, int type) {
  std::map<unsigned long, std::list<std::pair<int, int>>>& clans = m_ClanMembers;
  if (type == 0) {
    unsigned short onlineCount = InsertOnlineMember(clanID, AID, GID);
    fn_01231(clanID, onlineCount, clans[clanID].size());
  } else if (type == 1) {
    unsigned short onlineCount = RemoveOnlineMember(clanID, GID);
    fn_01231(clanID, onlineCount, clans[clanID].size());
  }
}

// OFFSET: 0x00423B50
// FUNCTION: fn_01217
void CClanMgr::SendClanMessage(unsigned long clanID, int GID, const char* message, int length) {
  if (m_OnlineClanMembers.find(clanID) == m_OnlineClanMembers.end())
    return;

  int packetLength = sizeof(PACKET_IZ_CLAN_MESSAGE) + length;
  PACKET_IZ_CLAN_MESSAGE* packet = static_cast<PACKET_IZ_CLAN_MESSAGE*>(_malloca(packetLength));
  if (packet == NULL)
    return;

  packet->m_PacketType = 0x2AA7;
  packet->m_ClanID = clanID;
  memcpy_s(packet + 1, length, message, length);
  packet->m_PacketLength = packetLength;
  CZsvrMgr::GetObj()->SendAll(packet->m_PacketLength, reinterpret_cast<const char*>(packet));
  _freea(packet);
}

// OFFSET: 0x00423C1C
// FUNCTION: fn_01218
bool CClanMgr::CreateInstance() {
  if (m_cpSelf != NULL)
    return false;

  m_cpSelf = new (std::nothrow) CClanMgr();
  if (m_cpSelf == NULL)
    return false;
  if (m_cpSelf->isOK() && m_cpSelf->fn_01224())
    return true;

  delete m_cpSelf;
  m_cpSelf = NULL;
  return false;
}

// OFFSET: 0x00423CA3
// FUNCTION: fn_01219
unsigned short CClanMgr::RemoveOnlineMember(unsigned long clanID, int GID) {
  std::map<unsigned long, std::list<std::pair<int, int>>>::iterator clan = m_OnlineClanMembers.find(clanID);
  if (clan != m_OnlineClanMembers.end()) {
    std::list<std::pair<int, int>>& members = clan->second;
    for (std::list<std::pair<int, int>>::iterator member = members.begin(); member != members.end(); ++member) {
      if (member->second == GID) {
        members.erase(member);
        break;
      }
    }
    return members.size();
  }
  return 0;
}

// OFFSET: 0x00423CFB
// FUNCTION: fn_01220
unsigned short CClanMgr::RemoveMember(unsigned long clanID, int GID) {
  std::map<unsigned long, std::list<std::pair<int, int>>>::iterator clan = m_ClanMembers.find(clanID);
  if (clan != m_ClanMembers.end()) {
    std::list<std::pair<int, int>>& members = clan->second;
    for (std::list<std::pair<int, int>>::iterator member = members.begin(); member != members.end(); ++member) {
      if (member->second == GID) {
        members.erase(member);
        break;
      }
    }
    return members.size();
  }
  return 0;
}

// OFFSET: 0x00423D53
// FUNCTION: fn_01221
void CClanMgr::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}

// OFFSET: 0x00423D78
// FUNCTION: fn_01222
unsigned short CClanMgr::InsertOnlineMember(unsigned long clanID, int AID, int GID) {
  if (m_ClanMembers.find(clanID) != m_ClanMembers.end()) {
    std::map<unsigned long, std::list<std::pair<int, int>>>::iterator clan = m_OnlineClanMembers.find(clanID);
    if (clan != m_OnlineClanMembers.end()) {
      std::list<std::pair<int, int>>& members = clan->second;
      for (std::list<std::pair<int, int>>::iterator member = members.begin(); member != members.end(); ++member) {
        if (member->second == GID)
          return members.size();
      }
      members.push_back(std::pair<int, int>(AID, GID));
      return members.size();
    }

    m_OnlineClanMembers[clanID].push_back(std::pair<int, int>(AID, GID));
    return m_OnlineClanMembers[clanID].size();
  }
  return 0;
}

