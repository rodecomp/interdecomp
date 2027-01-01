#include "RagnarokServer/InterServer/Memorial_Dungeon/MemorialDungeon.h"

#include <windows.h>
#include <ctime>
#include <list>
#include <tuple>
#include <utility>

#include "RagnarokServer/InterServer/Instant_Map/InstantMapMgr.h"
#include "RagnarokServer/InterServer/Memorial_Dungeon/MemorialDungeonConfig.h"
#include "RagnarokServer/InterServer/Memorial_Dungeon/MemorialDungeonDBLogMgr.h"
#include "RagnarokServer/InterServer/Memorial_Dungeon/MemorialDungeonFactorGenerator.h"
#include "RagnarokServer/InterServer/Memorial_Dungeon/MemorialDungeonMgr.h"
#include "RagnarokServer/InterServer/PartyMgr.h"
#include "RagnarokServer/shared/CMemorialDungeonFileLog.h"
#include "RagnarokServer/shared/MemorialDungeonName.h"
#include "RagnarokServer/shared/N3MessageMgr.h"
#include "RagnarokServer/shared/NCriticalErrorLog.h"

namespace std {
typedef pair<const unsigned int, int> MDTimerPair;
typedef _Tree_node<MDTimerPair, void*> MDTimerNode;
typedef _Tmap_traits<unsigned int, int, less<unsigned int>, allocator<MDTimerPair>, 1> MDTimerTraits;
typedef _Tree_val<_Tree_simple_types<MDTimerPair> > MDTimerTreeVal;
typedef pair<const unsigned long, CMemorialDungeon::CPlayer> MDPlayerPair;
typedef _Tree_node<MDPlayerPair, void*> MDPlayerNode;
typedef _Tmap_traits<unsigned long, CMemorialDungeon::CPlayer, less<unsigned long>, allocator<MDPlayerPair>, 0> MDPlayerTraits;
typedef _Tree_val<_Tree_simple_types<MDPlayerPair> > MDPlayerTreeVal;
typedef pair<const string, CMemorialDungeon::CMapInfo> MDMapPair;
typedef _Tree_node<MDMapPair, void*> MDMapNode;
typedef _Tmap_traits<string, CMemorialDungeon::CMapInfo, less<string>, allocator<MDMapPair>, 0> MDMapTraits;
typedef _Tree_val<_Tree_simple_types<MDMapPair> > MDMapTreeVal;

template <>
_Tree<MDMapTraits>::~_Tree() noexcept;
template <>
template <>
MDPlayerNode* _Tree_comp_alloc<MDPlayerTraits>::_Buynode(const MDPlayerPair& _Val);
template <>
template <>
MDMapNode* _Tree_comp_alloc<MDMapTraits>::_Buynode(const MDMapPair& _Val);
template <>
template <>
_Tree_iterator<MDTimerTreeVal> _Tree<MDTimerTraits>::_Insert_at(bool _Addleft, MDTimerNode* _Wherenode, const MDTimerPair& _Val, _Not_a_node_tag _Node);
template <>
template <>
_Tree_iterator<MDPlayerTreeVal> _Tree<MDPlayerTraits>::_Insert_at(bool _Addleft, MDPlayerNode* _Wherenode, const MDPlayerPair& _Val, _Not_a_node_tag _Node);
template <>
template <>
_Tree_iterator<MDMapTreeVal> _Tree<MDMapTraits>::_Insert_at(bool _Addleft, MDMapNode* _Wherenode, const MDMapPair& _Val, _Not_a_node_tag _Node);
template <>
template <>
MDTimerNode* _Tree_comp_alloc<MDTimerTraits>::_Buynode(const MDTimerPair& _Val);
template <>
template <>
pair<_Tree_iterator<MDPlayerTreeVal>, bool> _Tree<MDPlayerTraits>::_Insert_nohint(bool _Leftish, const MDPlayerPair& _Val, _Not_a_node_tag _Newnode);
template <>
template <>
pair<_Tree_iterator<MDTimerTreeVal>, bool> _Tree<MDTimerTraits>::_Insert_nohint(bool _Leftish, const MDTimerPair& _Val, _Not_a_node_tag _Newnode);


// OFFSET: 0x0042C4B6
// FUNCTION: fn_01489
template <>
template <>
MDMapPair::pair(string&& _Val1, CMemorialDungeon::CMapInfo&& _Val2) noexcept
    : first(forward<string>(_Val1)), second(forward<CMemorialDungeon::CMapInfo>(_Val2)) {
}

// OFFSET: 0x0042DC58
// FUNCTION: fn_01526
template <>
MDPlayerNode* _Tree_comp_alloc<MDPlayerTraits>::_Buynode0() {
  _Alnode& _Al = _Getal();
  MDPlayerNode* _Pnode = _Al.allocate(1);
  MDPlayerTreeVal& _My_data = _Get_data();
  _TRY_BEGIN
  _Alnode_traits::construct(_Al, addressof(_Pnode->_Left), _My_data._Myhead);
  _Alnode_traits::construct(_Al, addressof(_Pnode->_Parent), _My_data._Myhead);
  _Alnode_traits::construct(_Al, addressof(_Pnode->_Right), _My_data._Myhead);
  _CATCH_ALL
  _Al.deallocate(_Pnode, 1);
  _RERAISE;
  _CATCH_END
  return (_Pnode);
}

// OFFSET: 0x0042DCAB
// FUNCTION: fn_01527
template <>
void _Tree<MDPlayerTraits>::_Erase(MDPlayerNode* _Rootnode) {
  for (MDPlayerNode* _Pnode = _Rootnode; !_Pnode->_Isnil; _Rootnode = _Pnode) {
    _Erase(_Pnode->_Right);
    _Pnode = _Pnode->_Left;
    _Alnode& _Al = this->_Getal();
    _Alnode_traits::destroy(_Al, addressof(_Rootnode->_Myval));
    MDPlayerNode::_Freenode0(_Al, _Rootnode);
  }
}

// OFFSET: 0x0042DCED
// FUNCTION: fn_01528
template <>
void _Tree<MDMapTraits>::_Erase(MDMapNode* _Rootnode) {
  for (MDMapNode* _Pnode = _Rootnode; !_Pnode->_Isnil; _Rootnode = _Pnode) {
    _Erase(_Pnode->_Right);
    _Pnode = _Pnode->_Left;
    _Alnode& _Al = this->_Getal();
    _Alnode_traits::destroy(_Al, addressof(_Rootnode->_Myval));
    MDMapNode::_Freenode0(_Al, _Rootnode);
  }
}

// OFFSET: 0x0042DD38
// FUNCTION: fn_01529
template <>
void _Tree_comp_alloc<MDPlayerTraits>::_Freenode0(MDPlayerNode* _Pnode) {
  MDPlayerNode::_Freenode0(_Getal(), _Pnode);
}

// FOLDED: fn_01491
template <>
template <>
MDTimerNode* _Tree_comp_alloc<MDTimerTraits>::_Buynode(const MDTimerPair& _Val) {
  MDTimerNode* _Pnode = _Buynode0();
  _Pnode->_Color = _Red;
  _Pnode->_Isnil = false;
  _TRY_BEGIN
  _Alnode_traits::construct(_Getal(), addressof(_Pnode->_Myval), forward<const MDTimerPair&>(_Val));
  _CATCH_ALL
  _Freenode0(_Pnode);
  _RERAISE;
  _CATCH_END
  return _Pnode;
}

// OFFSET: 0x0042C724
// FUNCTION: fn_01494
template <>
template <>
_Tree_iterator<MDTimerTreeVal> _Tree<MDTimerTraits>::_Insert_at(bool _Addleft, MDTimerNode* _Wherenode, const MDTimerPair& _Val, _Not_a_node_tag _Node) {
  MDTimerTreeVal& _My_data = this->_Get_data();
  if (max_size() - 1 <= _My_data._Mysize) {
    _Destroy_if_node(_Node);
    _Xlength_error("map/set<T> too long");
  }
  MDTimerNode* _Newnode = _Buy_if_not_node(_Node, forward<const MDTimerPair&>(_Val));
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
  for (MDTimerNode* _Pnode = _Newnode; _Pnode->_Parent->_Color == this->_Red;) {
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
  return _Tree_iterator<MDTimerTreeVal>(_Newnode, addressof(_My_data));
}

// OFFSET: 0x0042C50F
// FUNCTION: fn_01490
template <>
template <>
MDPlayerNode* _Tree_comp_alloc<MDPlayerTraits>::_Buynode(const MDPlayerPair& _Val) {
  MDPlayerNode* _Pnode = _Buynode0();
  _Pnode->_Color = _Red;
  _Pnode->_Isnil = false;
  _TRY_BEGIN
  _Alnode_traits::construct(_Getal(), addressof(_Pnode->_Myval), forward<const MDPlayerPair&>(_Val));
  _CATCH_ALL
  _Freenode0(_Pnode);
  _RERAISE;
  _CATCH_END
  return _Pnode;
}

// OFFSET: 0x0042C602
// FUNCTION: fn_01493
template <>
template <>
_Tree_iterator<MDPlayerTreeVal> _Tree<MDPlayerTraits>::_Insert_at(bool _Addleft, MDPlayerNode* _Wherenode, const MDPlayerPair& _Val, _Not_a_node_tag _Node) {
  MDPlayerTreeVal& _My_data = this->_Get_data();
  if (max_size() - 1 <= _My_data._Mysize) {
    _Destroy_if_node(_Node);
    _Xlength_error("map/set<T> too long");
  }
  MDPlayerNode* _Newnode = _Buy_if_not_node(_Node, forward<const MDPlayerPair&>(_Val));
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
  for (MDPlayerNode* _Pnode = _Newnode; _Pnode->_Parent->_Color == this->_Red;) {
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
  return _Tree_iterator<MDPlayerTreeVal>(_Newnode, addressof(_My_data));
}

// OFFSET: 0x0042C5B2
// FUNCTION: fn_01492
template <>
template <>
MDMapNode* _Tree_comp_alloc<MDMapTraits>::_Buynode(const MDMapPair& _Val) {
  MDMapNode* _Pnode = _Buynode0();
  _Pnode->_Color = _Red;
  _Pnode->_Isnil = false;
  _TRY_BEGIN
  _Alnode_traits::construct(_Getal(), addressof(_Pnode->_Myval), forward<const MDMapPair&>(_Val));
  _CATCH_ALL
  _Freenode0(_Pnode);
  _RERAISE;
  _CATCH_END
  return _Pnode;
}

// OFFSET: 0x0042C846
// FUNCTION: fn_01495
template <>
template <>
_Tree_iterator<MDMapTreeVal> _Tree<MDMapTraits>::_Insert_at(bool _Addleft, MDMapNode* _Wherenode, const MDMapPair& _Val, _Not_a_node_tag _Node) {
  MDMapTreeVal& _My_data = this->_Get_data();
  if (max_size() - 1 <= _My_data._Mysize) {
    _Destroy_if_node(_Node);
    _Xlength_error("map/set<T> too long");
  }
  MDMapNode* _Newnode = _Buy_if_not_node(_Node, forward<const MDMapPair&>(_Val));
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
  for (MDMapNode* _Pnode = _Newnode; _Pnode->_Parent->_Color == this->_Red;) {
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
  return _Tree_iterator<MDMapTreeVal>(_Newnode, addressof(_My_data));
}

// OFFSET: 0x0042C968
// FUNCTION: fn_01497
template <>
template <>
pair<_Tree_iterator<MDPlayerTreeVal>, bool> _Tree<MDPlayerTraits>::_Insert_nohint(bool _Leftish, const MDPlayerPair& _Val, _Not_a_node_tag _Newnode) {
  MDPlayerTreeVal& _My_data = this->_Get_data();
  _TRY_BEGIN
  MDPlayerNode* _Wherenode = _My_data._Myhead;
  MDPlayerNode* _Trynode = _Wherenode->_Parent;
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
  _Tree_iterator<MDPlayerTreeVal> _Where = _Tree_iterator<MDPlayerTreeVal>(_Wherenode, addressof(_My_data));
  if (!_Addleft) {
  } else if (_Where == begin()) {
    return pair<_Tree_iterator<MDPlayerTreeVal>, bool>(_Insert_at(true, _Wherenode, forward<const MDPlayerPair&>(_Val), _Newnode), true);
  } else {
    --_Where;
  }
  if (_DEBUG_LT_PRED(this->_Getcomp(), this->_Key(_Where._Ptr), this->_Kfn(_Val))) {
    return pair<_Tree_iterator<MDPlayerTreeVal>, bool>(_Insert_at(_Addleft, _Wherenode, forward<const MDPlayerPair&>(_Val), _Newnode), true);
  } else {
    _Destroy_if_node(_Newnode);
    return pair<_Tree_iterator<MDPlayerTreeVal>, bool>(_Where, false);
  }
  _CATCH_ALL
  _Destroy_if_node(_Newnode);
  _RERAISE;
  _CATCH_END
}

// OFFSET: 0x0042CA20
// FUNCTION: fn_01498
template <>
template <>
pair<_Tree_iterator<MDTimerTreeVal>, bool> _Tree<MDTimerTraits>::_Insert_nohint(bool _Leftish, const MDTimerPair& _Val, _Not_a_node_tag _Newnode) {
  MDTimerTreeVal& _My_data = this->_Get_data();
  _TRY_BEGIN
  MDTimerNode* _Wherenode = _My_data._Myhead;
  MDTimerNode* _Trynode = _Wherenode->_Parent;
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
  return pair<_Tree_iterator<MDTimerTreeVal>, bool>(_Insert_at(_Addleft, _Wherenode, forward<const MDTimerPair&>(_Val), _Newnode), true);
  _CATCH_ALL
  _Destroy_if_node(_Newnode);
  _RERAISE;
  _CATCH_END
}


// OFFSET: 0x0042DD4B
// FUNCTION: fn_01530
template <>
void _Tree<MDPlayerTraits>::clear() noexcept {
  MDPlayerTreeVal& _My_data = this->_Get_data();
  MDPlayerNode* _Head = _My_data._Myhead;
  _Erase(_My_data._Root());
  _My_data._Root() = _Head;
  _My_data._Lmost() = _Head;
  _My_data._Rmost() = _Head;
  _My_data._Mysize = 0;
}

// OFFSET: 0x0042DE3A
// FUNCTION: fn_01533
template <>
_Tree<MDPlayerTraits>::iterator _Tree<MDPlayerTraits>::erase(const_iterator _Where) {
  auto& _My_data = this->_Get_data();
  const_iterator _Successor = _Where;
  ++_Successor;
  MDPlayerNode* _Erasednode = _My_data._Extract(_Where);
  _Alnode& _Al = this->_Getal();
  _Alnode_traits::destroy(_Al, addressof(_Erasednode->_Myval));
  MDPlayerNode::_Freenode0(_Al, _Erasednode);
  return iterator(_Successor._Ptr, addressof(_My_data));
}

// OFFSET: 0x0042DDED
// FUNCTION: fn_01532
template <>
_Tree<MDPlayerTraits>::iterator _Tree<MDPlayerTraits>::erase(const_iterator _First, const_iterator _Last) {
  if (_First == begin() && _Last == end()) {
    clear();
    return begin();
  }
  while (_First != _Last) {
    erase(_First++);
  }
  return iterator(_First._Ptr, addressof(this->_Get_data()));
}

// OFFSET: 0x0042DD9C
// FUNCTION: fn_01531
template <>
void _Tree<MDMapTraits>::clear() noexcept {
  MDMapTreeVal& _My_data = this->_Get_data();
  MDMapNode* _Head = _My_data._Myhead;
  _Erase(_My_data._Root());
  _My_data._Root() = _Head;
  _My_data._Lmost() = _Head;
  _My_data._Rmost() = _Head;
  _My_data._Mysize = 0;
}

// OFFSET: 0x0042DEC9
// FUNCTION: fn_01535
template <>
_Tree<MDMapTraits>::iterator _Tree<MDMapTraits>::erase(const_iterator _Where) {
  auto& _My_data = this->_Get_data();
  const_iterator _Successor = _Where;
  ++_Successor;
  MDMapNode* _Erasednode = _My_data._Extract(_Where);
  _Alnode& _Al = this->_Getal();
  _Alnode_traits::destroy(_Al, addressof(_Erasednode->_Myval));
  MDMapNode::_Freenode0(_Al, _Erasednode);
  return iterator(_Successor._Ptr, addressof(_My_data));
}

// OFFSET: 0x0042DE7C
// FUNCTION: fn_01534
template <>
_Tree<MDMapTraits>::iterator _Tree<MDMapTraits>::erase(const_iterator _First, const_iterator _Last) {
  if (_First == begin() && _Last == end()) {
    clear();
    return begin();
  }
  while (_First != _Last) {
    erase(_First++);
  }
  return iterator(_First._Ptr, addressof(this->_Get_data()));
}

// OFFSET: 0x0042CB99
// FUNCTION: fn_01501
template <>
map<string, CMemorialDungeon::CMapInfo>::map() : _Mybase(key_compare()) {
}

// OFFSET: 0x0042D000
// FUNCTION: fn_01505
template <>
_Tree<MDMapTraits>::~_Tree() noexcept {
  _Tidy();
}
}

void SendPacket_IZ_MEMORIALDUNGEON_MSG2(const int in_ZSID, const unsigned long in_hPartyID, const int in_Code, const std::string in_Name);
void SendPacket_IZ_MEMORIALDUNGEON_SYNC2(const int in_RequestZSID, const int in_TargetZSID, const unsigned long in_ID, const std::string in_MemorialDungeonName,
              const unsigned long in_hPartyID, const std::string in_PartyName, const int in_ZSID, const int in_MemorialDungeonID,
              const int in_Code);
void SendMemorialDungeonCommand(int in_ServerType, unsigned long in_AID, int in_unknown_0002, int in_unknown_000A);
void SendMemorialDungeonChange(int in_ServerType, unsigned long in_PartyID, int in_unknown_000A, int in_unknown_000E);

// OFFSET: 0x0042CC19
// FUNCTION: fn_01503
CMemorialDungeon::CMemorialDungeon(const std::string in_MemorialDungeonName, const std::string in_Name, const unsigned long in_hPartyID,
                                   const std::string in_PartyName, const int in_ZSID, const int in_RequestZSID)
    : m_MemorialDungeonName(in_MemorialDungeonName),
      m_Name(in_Name),
      m_hPartyID(in_hPartyID),
      m_PartyName(in_PartyName),
      m_MemorialDungeonID(CMemorialDungeonFactorGenerator::GetObj()->Alloc()),
      m_ZSID(in_ZSID),
      m_DestroyTime(0),
      m_RequestZSID(in_RequestZSID),
      m_State(STATE_CREATE),
      m_MessageHandler(&CMemorialDungeon::ProcessCreate) {
  m_bOK = false;
  N3MessageMgr::GetObj()->Insert(GetMyID(), this);
  if (m_MemorialDungeonID < 0)
    return;

  CParty* party = g_partyMgr.SearchParty(m_hPartyID);
  if (party == NULL) {
    SendPacket_IZ_MEMORIALDUNGEON_MSG2(in_RequestZSID, in_hPartyID, 0, in_MemorialDungeonName);
    return;
  }
  if (party->GetOnlineMemberCount() != party->GetMemberCount()) {
    SendPacket_IZ_MEMORIALDUNGEON_MSG2(in_RequestZSID, in_hPartyID, 8, in_MemorialDungeonName);
    return;
  }

  std::pair<bool, CMemorialDungeonConfig::CInfo> info = CMemorialDungeonConfig::GetObj()->GetInfo(m_MemorialDungeonName);
  if (!info.first)
    return;

  for (std::list<CMemorialDungeonConfig::CMap>::iterator itor = info.second.m_MapList.begin(); itor != info.second.m_MapList.end(); ++itor) {
    if (!m_Maps.insert(MAPCONTAINER::value_type(GetInstantMapName(m_MemorialDungeonID, itor->m_MapName), CMapInfo(itor->m_Count))).second)
      return;
  }

  m_LiveTimeMinute = info.second.m_LiveTimeMinute;
  m_MapName = GetInstantMapName(m_MemorialDungeonID, info.second.m_EnterMap.m_MapName);
  m_EnterX = info.second.m_EnterMap.m_X;
  m_EnterY = info.second.m_EnterMap.m_Y;
  m_MaxPlayer = info.second.m_LimitNumber;
  N3MessageMgr::GetObj()->Post(GetMyID(), N3MSGID(N3Object::CMemorialDungeon, 4), 0, 0);
  m_bOK = true;
}

// OFFSET: 0x0042D10F
// FUNCTION: fn_01509
CMemorialDungeon::~CMemorialDungeon() {
  CMemorialDungeonFactorGenerator::GetObj()->Free(m_MemorialDungeonID);
  N3MessageMgr::GetObj()->Remove(GetMyID(), this);
}

// FOLDED: fn_01280
std::string CMemorialDungeon::GetMemorialDungeonName() {
  return m_MemorialDungeonName;
}

// OFFSET: 0x0042D2BF
// FUNCTION: fn_01515
std::string CMemorialDungeon::GetPartyName() {
  return m_PartyName;
}

// OFFSET: 0x0042D3B0
// FUNCTION: fn_01517
void CMemorialDungeon::PlayerLeave(const unsigned long in_AID, const unsigned long in_GID) {
  PLAYERCONTAINERITOR itor = m_Players.find(in_AID);
  if (itor != m_Players.end())
    m_Players.erase(itor);

  if (m_Players.size() <= 0) {
    const unsigned int currentTime = _time32(NULL);
    const unsigned int destroyTime = currentTime + CMemorialDungeonConfig::GetObj()->GetNoPlayerMinute() * 60;
    InsertTimer(destroyTime, TIMER_NO_PLAYER);
    SendMemorialDungeonChange(m_RequestZSID, m_hPartyID, 0, destroyTime);
  }
}

// OFFSET: 0x0042D42A
// FUNCTION: fn_01518
void CMemorialDungeon::PlayerKick(const unsigned long in_GID, const unsigned long in_AID) {
  PLAYERCONTAINERITOR itor = m_Players.find(in_AID);
  if (itor != m_Players.end())
    SendMemorialDungeonCommand(m_RequestZSID, itor->second.m_GID, itor->second.m_AID, 0);
}

// OFFSET: 0x0042D470
// FUNCTION: fn_01519
void CMemorialDungeon::Process() {
  std::tr1::tuple<bool, const unsigned int, const unsigned int, const unsigned int> message = m_MessageQueue.Get();
  if (std::tr1::get<0>(message) == true)
    (this->*m_MessageHandler)(std::tr1::get<1>(message), std::tr1::get<2>(message), std::tr1::get<3>(message));

  ProcessTimer();
}

// OFFSET: 0x0042D4AC
// FUNCTION: fn_01520
void CMemorialDungeon::ProcessCreate(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam) {
  switch (in_Msg) {
    case N3MSGID(N3Object::CMemorialDungeon, 4): {
      for (MAPCONTAINER::iterator itor = m_Maps.begin(); itor != m_Maps.end(); ++itor) {
        if (itor->second.m_bCreated == true)
          continue;
        CMemorialDungeonFileLog::GetObj()->WriteLog(
            "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\memorial dungeon\\memorialdungeon.cpp", 181, GetMyID(),
            m_hPartyID, "request instant map create TargetZSID(%d) [%s]", m_ZSID, itor->first.c_str());
        std::pair<bool, std::string> result =
            CInstantMapMgr::GetObj()->RequestCreate(GetMyID(), m_ZSID, itor->first, itor->second.m_MapType, m_hPartyID);
        if (!result.first) {
          CMemorialDungeonFileLog::GetObj()->WriteLog(
              "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\memorial dungeon\\memorialdungeon.cpp", 189, GetMyID(),
              m_hPartyID, "faile instant map create TargetZSID(%d) [%s]", m_ZSID, itor->first.c_str());
          NCriticalErrorLog::GetObj()->WriteFmt(
              "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\memorial dungeon\\memorialdungeon.cpp", 190,
              "[MD] TargetZSID(%d), MapName(%s) MapType(%d)", m_ZSID, itor->first.c_str(), itor->second.m_MapType);
          NCriticalErrorLog::GetObj()->WriteFmt(
              "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\memorial dungeon\\memorialdungeon.cpp", 191,
              "[MD] fail %s", result.second.c_str());
          m_State = STATE_DESTROY;
          CMemorialDungeonMgr::GetObj()->CreateResult(m_hPartyID, false);
          m_MessageHandler = &CMemorialDungeon::ProcessDestroy;
          N3MessageMgr::GetObj()->Post(GetMyID(), N3MSGID(N3Object::CMemorialDungeon, 5), 0, 0);
          return;
        }
        itor->second.m_bCreated = true;
        return;
      }
      CMemorialDungeonFileLog::GetObj()->WriteLog(
          "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\memorial dungeon\\memorialdungeon.cpp", 206, GetMyID(),
          m_hPartyID, "complete create all instant map");
      unsigned int currentTime = _time32(NULL);
      InsertTimer(currentTime + m_LiveTimeMinute * 60, TIMER_LIVE_TIME);

      currentTime = _time32(NULL);
      InsertTimer(currentTime + CMemorialDungeonConfig::GetObj()->GetNoPlayerMinute() * 60, TIMER_NO_PLAYER);

      SendPacket_IZ_MEMORIALDUNGEON_SYNC2(m_RequestZSID, -1, GetMyID(), m_MemorialDungeonName, m_hPartyID, m_PartyName, m_ZSID, m_MemorialDungeonID, 0);
      m_DestroyTime = ++g_memorialDungeonSeq;
      CMemorialDungeonMgr::GetObj()->CreateResult(m_hPartyID, true);
      m_MessageHandler = &CMemorialDungeon::ProcessRun;
      m_State = STATE_RUN;
      break;
    }
    case N3MSGID(N3Object::CMemorialDungeon, 3):
      m_State = STATE_DESTROY;
      m_MessageHandler = &CMemorialDungeon::ProcessDestroy;
      N3MessageMgr::GetObj()->Post(GetMyID(), N3MSGID(N3Object::CMemorialDungeon, 5), 0, 0);
      break;
    case N3MSGID(N3Object::CMemorialDungeon, 0):
      Sleep(0);
      break;
    case N3MSGID(N3Object::CInstantMap, 2): {
      std::string mapName = CInstantMapMgr::GetObj()->GetMapName(in_wParam);
      MAPCONTAINER::iterator itor = m_Maps.find(mapName);
      if (itor != m_Maps.end()) {
        N3MessageMgr::GetObj()->Post(GetMyID(), N3MSGID(N3Object::CMemorialDungeon, 4), 0, 0);
      } else {
        NCriticalErrorLog::GetObj()->WriteFmt(
            "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\memorial dungeon\\memorialdungeon.cpp", 242,
            "notify programmer..");
      }
      break;
    }
    case N3MSGID(N3Object::CInstantMap, 1):
    case N3MSGID(N3Object::CInstantMap, 6):
      m_State = STATE_DESTROY;
      CMemorialDungeonMgr::GetObj()->CreateResult(m_hPartyID, false);
      m_MessageHandler = &CMemorialDungeon::ProcessDestroy;
      N3MessageMgr::GetObj()->Post(GetMyID(), N3MSGID(N3Object::CMemorialDungeon, 5), 0, 0);
      NCriticalErrorLog::GetObj()->WriteFmt(
          "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\memorial dungeon\\memorialdungeon.cpp", 254,
          "[MD] fail MSG(0x%08X) TargetZSID(%d) Name(%s)", in_Msg, m_ZSID, m_MemorialDungeonName.c_str());
      break;
    default:
      NCriticalErrorLog::GetObj()->WriteFmt(
          "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\memorial dungeon\\memorialdungeon.cpp", 260,
          "unknown message receive(Msg:0x%X)", in_Msg);
      break;
  }
}

// OFFSET: 0x0042D8E6
// FUNCTION: fn_01521
void CMemorialDungeon::ProcessDestroy(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam) {
  switch (static_cast<int>(in_Msg)) {
    case N3MSGID(N3Object::CInstantMap, 1):
    case N3MSGID(N3Object::CInstantMap, 2):
    case N3MSGID(N3Object::CInstantMap, 6):
      break;
    case N3MSGID(N3Object::CMemorialDungeon, 0):
      Sleep(0);
      break;
    case N3MSGID(N3Object::CMemorialDungeon, 5):
      for (MAPCONTAINER::iterator itor = m_Maps.begin(); itor != m_Maps.end(); ++itor) {
        if (itor->second.m_bCreated) {
          CInstantMapMgr::GetObj()->RequestDestroy(GetMyID(), itor->first);
          itor->second.m_bCreated = false;
        }
      }
      m_State = STATE_DESTROYED;
      if (m_DestroyTime == 0)
        return;
      SendPacket_IZ_MEMORIALDUNGEON_SYNC2(m_RequestZSID, -1, GetMyID(), m_MemorialDungeonName, m_hPartyID, m_PartyName, m_ZSID, m_MemorialDungeonID, 1);
      break;
    default:
      NCriticalErrorLog::GetObj()->WriteFmt(
          "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\memorial dungeon\\memorialdungeon.cpp", 302,
          "unknown message receive(Msg:0x%08X)", in_Msg);
      break;
  }
}

// OFFSET: 0x0042DA30
// FUNCTION: fn_01522
void CMemorialDungeon::ProcessRun(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam) {
  switch (in_Msg) {
    case N3MSGID(N3Object::CMemorialDungeon, 3):
      m_State = STATE_DESTROY;
      m_MessageHandler = &CMemorialDungeon::ProcessDestroy;
      N3MessageMgr::GetObj()->Post(GetMyID(), N3MSGID(N3Object::CMemorialDungeon, 5), 0, 0);
      break;
    case N3MSGID(N3Object::CMemorialDungeon, 0):
      Sleep(0);
      break;
    default:
      NCriticalErrorLog::GetObj()->WriteFmt(
          "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\memorial dungeon\\memorialdungeon.cpp", 152,
          "unknown message receive(Msg:0x%X)", in_Msg);
      break;
  }
}

// OFFSET: 0x0042DAA3
// FUNCTION: fn_01523
void CMemorialDungeon::InsertTimer(const unsigned int in_Time, const int in_Type) {
  m_Timers.insert(TIMERCONTAINER::value_type(in_Time, in_Type));
}

// OFFSET: 0x0042DAD1
// FUNCTION: fn_01524
unsigned long CMemorialDungeon::GetTimerTime(const int in_Type) {
  for (TIMERCONTAINERITOR itor = m_Timers.begin(); itor != m_Timers.end(); ++itor) {
    if (in_Type == itor->second)
      return itor->first;
  }
  return 0;
}

// OFFSET: 0x0042DB0A
// FUNCTION: fn_01525
void CMemorialDungeon::ProcessTimer() {
  if (m_State != STATE_RUN)
    return;

  const unsigned int currentTime = _time32(NULL);
  TIMERCONTAINERITOR itor = m_Timers.begin();
  while (itor != m_Timers.end()) {
    if (itor->first > currentTime)
      break;

    switch (itor->second) {
      case TIMER_LIVE_TIME:
        CMemorialDungeonDBLogMgr::GetObj()->Add(5, GetMemorialDungeonName(), GetPartyName(), m_hPartyID, m_ZSID);
        SendMemorialDungeonChange(m_RequestZSID, m_hPartyID, 1, 0);
        m_State = STATE_DESTROY;
        m_MessageHandler = &CMemorialDungeon::ProcessDestroy;
        N3MessageMgr::GetObj()->Post(GetMyID(), N3MSGID(N3Object::CMemorialDungeon, 5), 0, 0);
        break;
      case TIMER_NO_PLAYER:
        CMemorialDungeonDBLogMgr::GetObj()->Add(6, GetMemorialDungeonName(), GetPartyName(), m_hPartyID, m_ZSID);
        SendMemorialDungeonChange(m_RequestZSID, m_hPartyID, 2, 0);
        m_State = STATE_DESTROY;
        m_MessageHandler = &CMemorialDungeon::ProcessDestroy;
        N3MessageMgr::GetObj()->Post(GetMyID(), N3MSGID(N3Object::CMemorialDungeon, 5), 0, 0);
        break;
    }
    itor = m_Timers.erase(itor);
  }
}

// OFFSET: 0x0042D2FB
// FUNCTION: fn_01516
void CMemorialDungeon::PlayerEnter(const unsigned long in_AID, const unsigned long in_GID) {
  m_Players.insert(PLAYERCONTAINER::value_type(in_AID, CPlayer(in_AID, in_GID)));

  TIMERCONTAINERITOR itor = m_Timers.begin();
  while (itor != m_Timers.end()) {
    if (itor->second == TIMER_NO_PLAYER) {
      itor = m_Timers.erase(itor);
      SendMemorialDungeonChange(m_RequestZSID, m_hPartyID, 0, 0);
    } else {
      ++itor;
    }
  }
}
