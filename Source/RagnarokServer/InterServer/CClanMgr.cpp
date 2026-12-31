#include <winsock2.h>
#include <windows.h>
#include <sql.h>
#include <sqlext.h>
#include <malloc.h>
#include <string.h>
#include <new>
#include <tuple>
#include <vector>

#include "RagnarokServer/InterServer/AsyncDBWork_CharacterDB/CAddClanMemberADBWork.h"
#include "RagnarokServer/InterServer/AsyncDBWork_CharacterDB/CDeleteClanMemberADBWork.h"
#include "RagnarokServer/InterServer/AsyncDBWork_CharacterDB/CRequestCharacterDBWorkMessage.h"
#include "RagnarokServer/InterServer/AsyncDBWork_CharacterDB/CUpdateClanMemberADBWork.h"
#include "RagnarokServer/InterServer/AsyncDBWork_CharacterDB/CRequestCharacterDBWorkMessage.h"
#include "RagnarokServer/InterServer/AsyncDBWork_CharacterDB/CUpdateClanMemberADBWork.h"
#include "RagnarokServer/InterServer/CClanMgr.h"
#include "RagnarokServer/InterServer/PartyDB.h"
#include "RagnarokServer/InterServer/UserMgr.h"
#include "RagnarokServer/InterServer/ZSvr/CZsvrMgr.h"

class NODBCSessionHandler {
public:
  /* 0004 */ bool m_ready;
  /* 0008 */ void* m_session;
  /* 000C */ SQLHSTMT m_statement;

  NODBCSessionHandler(std::string databaseName);
  virtual ~NODBCSessionHandler();

  SQLRETURN fn_01920(SQLUSMALLINT column, SQLSMALLINT targetType, SQLPOINTER value, SQLLEN bufferLength, SQLLEN* indicator);
  SQLRETURN fn_01921(SQLUSMALLINT parameter, SQLSMALLINT inputOutputType, SQLSMALLINT valueType, SQLSMALLINT parameterType, SQLULEN columnSize,
                     SQLSMALLINT decimalDigits, SQLPOINTER value, SQLLEN bufferLength, SQLLEN* indicator);
  SQLRETURN fn_01922(std::string query);
  SQLRETURN fn_01923();
  void OutputErrorString(const char* file, int line, const char* message);
  void Disconnect();
};

class CCharacterDBManager {
private:
  static CCharacterDBManager* m_cpSelf;

public:
  // INLINED
  static CCharacterDBManager* GetObj() {
    return m_cpSelf;
  }

  CCharacterDBWorkPtr AllocWork(const std::string& in_Name);
  void fn_00818(CCharacterDBWorkPtr in_Work);
};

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

struct PACKET_IZ_CLAN_INFO_LIST {
  /* 0000 */ short m_PacketType;
  /* 0002 */ short m_PacketLength;
  /* 0004 */ unsigned short m_Count;
};

static_assert(sizeof(PACKET_IZ_CLAN_INFO_LIST) == 0x6, "");

struct ClanInfo {
  /* 0000 */ unsigned long m_ClanID;
  /* 0004 */ unsigned short m_OnlineCount;
  /* 0006 */ unsigned short m_MemberCount;
};

static_assert(sizeof(ClanInfo) == 0x8, "");


namespace std {
typedef pair<const unsigned long, list<pair<int, int> > > ClanMembersPair;
typedef _Tree_node<ClanMembersPair, void*> ClanMembersNode;
typedef _Tmap_traits<unsigned long, list<pair<int, int> >, less<unsigned long>, allocator<ClanMembersPair>, 0>
    ClanMembersTraits;
typedef _List_node<pair<int, int>, void*> ClanMemberNode;
typedef _Tree_val<_Tree_simple_types<ClanMembersPair> > ClanMembersTreeVal;

template <>
vector<ClanInfo>::size_type vector<ClanInfo>::_Calculate_growth(const size_type _Newsize) const;
template <>
void vector<ClanInfo>::_Change_array(const pointer _Newvec, const size_type _Newsize, const size_type _Newcapacity);
template <>
void vector<ClanInfo>::_Tidy();
template <>
allocator<ClanInfo>::pointer allocator<ClanInfo>::allocate(const size_type _Count);
template <>
void list<pair<int, int> >::_Incsize(size_type _Count);
template <>
list<pair<int, int> >::iterator list<pair<int, int> >::erase(const_iterator _Where);
template <>
void _Tree<ClanMembersTraits>::_Destroy_if_node(ClanMembersNode* _Newnode);
template <>
void _Tree<ClanMembersTraits>::_Erase(ClanMembersNode* _Rootnode);
template <>
void _Tree<ClanMembersTraits>::clear() noexcept;
template <>
_Tree<ClanMembersTraits>::iterator _Tree<ClanMembersTraits>::erase(const_iterator _First, const_iterator _Last);
template <>
_Tree<ClanMembersTraits>::iterator _Tree<ClanMembersTraits>::erase(const_iterator _Where);
template <>
map<unsigned long, list<pair<int, int> > >::map();
template <>
_Tree<ClanMembersTraits>::~_Tree() noexcept;
template <>
template <>
decltype(auto) vector<ClanInfo>::emplace_back(const ClanInfo& _Val);
template <>
vector<ClanInfo>::~vector() noexcept;
template <>
template <>
void allocator_traits<allocator<ClanMembersPair> >::construct(allocator<ClanMembersPair>&, ClanMembersPair* _Ptr,
                                                               const piecewise_construct_t& _Piecewise,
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
ClanMembersNode* _Tree_comp_alloc<ClanMembersTraits>::_Buynode(const piecewise_construct_t& _Piecewise,
                                                               tuple<const unsigned long&>&& _KeyTuple,
                                                               tuple<>&& _ValueTuple) {
  ClanMembersNode* _Pnode = _Buynode0();
  _Pnode->_Color = _Red;
  _Pnode->_Isnil = false;
  _TRY_BEGIN
  _Alnode_traits::construct(_Getal(), addressof(_Pnode->_Myval), _STD forward<const piecewise_construct_t&>(_Piecewise),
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

// OFFSET: 0x00423306
// FUNCTION: fn_01198
template <>
template <>
ClanInfo* vector<ClanInfo>::_Emplace_reallocate(ClanInfo* const _Whereptr, const ClanInfo& _Val) {
  const size_type _Whereoff = static_cast<size_type>(_Whereptr - this->_Myfirst());
  _Alty& _Al = this->_Getal();
  const size_type _Oldsize = size();
  if (_Oldsize == max_size()) {
    _Xlength();
  }
  const size_type _Newsize = _Oldsize + 1;
  const size_type _Newcapacity = _Calculate_growth(_Newsize);
  const pointer _Newvec = _Al.allocate(_Newcapacity);
  const pointer _Constructed_last = _Newvec + _Whereoff + 1;
  pointer _Constructed_first = _Constructed_last;
  _TRY_BEGIN
  _Alty_traits::construct(_Al, _Unfancy(_Newvec + _Whereoff), _Val);
  _Constructed_first = _Newvec + _Whereoff;
  if (_Whereptr == this->_Mylast()) {
    _Umove_if_noexcept(this->_Myfirst(), this->_Mylast(), _Newvec);
  } else {
    _Umove(this->_Myfirst(), _Whereptr, _Newvec);
    _Constructed_first = _Newvec;
    _Umove(_Whereptr, this->_Mylast(), _Newvec + _Whereoff + 1);
  }
  _CATCH_ALL
  _Destroy(_Constructed_first, _Constructed_last);
  _Al.deallocate(_Newvec, _Newcapacity);
  _RERAISE;
  _CATCH_END
  _Change_array(_Newvec, _Newsize, _Newcapacity);
  return (this->_Myfirst() + _Whereoff);
}

// OFFSET: 0x00423402
// FUNCTION: fn_01200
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

// OFFSET: 0x0042376A
// FUNCTION: fn_01204
template <>
template <>
void allocator_traits<allocator<ClanMembersPair> >::construct(allocator<ClanMembersPair>&, ClanMembersPair* _Ptr,
                                                               const piecewise_construct_t& _Piecewise,
                                                               tuple<const unsigned long&>&& _KeyTuple,
                                                               tuple<>&& _ValueTuple) {
  ::new (static_cast<void*>(_Ptr)) ClanMembersPair(_Piecewise, _STD forward<tuple<const unsigned long&> >(_KeyTuple),
                                                   _STD forward<tuple<> >(_ValueTuple));
}

// OFFSET: 0x00423797
// FUNCTION: fn_01205
template <>
template <>
decltype(auto) vector<ClanInfo>::emplace_back(const ClanInfo& _Val) {
  if (_Has_unused_capacity()) {
    return (_Emplace_back_with_unused_capacity(_Val));
  }
  _Emplace_reallocate(this->_Mylast(), _Val);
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
vector<ClanInfo>::~vector() noexcept {
  _Tidy();
}

// OFFSET: 0x004244FC
// FUNCTION: fn_01232
template <>
vector<ClanInfo>::size_type vector<ClanInfo>::_Calculate_growth(const size_type _Newsize) const {
  const size_type _Oldcapacity = capacity();
  if (_Oldcapacity > max_size() - _Oldcapacity / 2) {
    return (_Newsize);
  }
  const size_type _Geometric = _Oldcapacity + _Oldcapacity / 2;
  if (_Geometric < _Newsize) {
    return (_Newsize);
  }
  return (_Geometric);
}

// OFFSET: 0x00424525
// FUNCTION: fn_01233
template <>
void vector<ClanInfo>::_Change_array(const pointer _Newvec, const size_type _Newsize, const size_type _Newcapacity) {
  this->_Orphan_all();
  if (this->_Myfirst() != pointer()) {
    _Destroy(this->_Myfirst(), this->_Mylast());
    this->_Getal().deallocate(this->_Myfirst(), capacity());
  }
  this->_Myfirst() = _Newvec;
  this->_Mylast() = _Newvec + _Newsize;
  this->_Myend() = _Newvec + _Newcapacity;
}

// OFFSET: 0x0042455E
// FUNCTION: fn_01234
template <>
void _Tree<ClanMembersTraits>::_Destroy_if_node(ClanMembersNode* _Newnode) {
  _Alnode& _Al = this->_Getal();
  _Alnode_traits::destroy(_Al, addressof(_Newnode->_Myval));
  ClanMembersNode::_Freenode0(_Al, _Newnode);
}

// OFFSET: 0x0042457E
// FUNCTION: fn_01235
template <>
void _Tree<ClanMembersTraits>::_Erase(ClanMembersNode* _Rootnode) {
  for (ClanMembersNode* _Pnode = _Rootnode; !_Pnode->_Isnil; _Rootnode = _Pnode) {
    _Erase(_Pnode->_Right);
    _Pnode = _Pnode->_Left;
    _Alnode& _Al = this->_Getal();
    _Alnode_traits::destroy(_Al, addressof(_Rootnode->_Myval));
    ClanMembersNode::_Freenode0(_Al, _Rootnode);
  }
}

// OFFSET: 0x004245C0
// FUNCTION: fn_01236
template <>
void list<pair<int, int> >::_Incsize(size_type _Count) {
  if (max_size() - this->_Mysize() - 1 < _Count) {
    _Xlength_error("list<T> too long");
  }
  this->_Mysize() += _Count;
}

// OFFSET: 0x004245EB
// FUNCTION: fn_01237
template <>
void vector<ClanInfo>::_Tidy() {
  this->_Orphan_all();
  if (this->_Myfirst() != pointer()) {
    _Destroy(this->_Myfirst(), this->_Mylast());
    this->_Getal().deallocate(this->_Myfirst(), capacity());
    this->_Myfirst() = pointer();
    this->_Mylast() = pointer();
    this->_Myend() = pointer();
  }
}

// OFFSET: 0x00424611
// FUNCTION: fn_01238
template <>
allocator<ClanInfo>::pointer allocator<ClanInfo>::allocate(const size_type _Count) {
  return (static_cast<pointer>(_Allocate<_New_alignof<value_type>>(_Get_size_of_n<sizeof(value_type)>(_Count))));
}

// OFFSET: 0x00424632
// FUNCTION: fn_01239
template <>
void _Tree<ClanMembersTraits>::clear() noexcept {
  ClanMembersTreeVal& _My_data = this->_Get_data();
  ClanMembersNode* _Head = _My_data._Myhead;
  _Erase(_My_data._Root());
  _My_data._Root() = _Head;
  _My_data._Lmost() = _Head;
  _My_data._Rmost() = _Head;
  _My_data._Mysize = 0;
}

// OFFSET: 0x0042469B
// FUNCTION: fn_01241
template <>
_Tree<ClanMembersTraits>::iterator _Tree<ClanMembersTraits>::erase(const_iterator _First, const_iterator _Last) {
  if (_First == begin() && _Last == end()) {
    clear();
    return begin();
  }
  while (_First != _Last) {
    erase(_First++);
  }
  return iterator(_First._Ptr, addressof(this->_Get_data()));
}

// OFFSET: 0x004246E8
// FUNCTION: fn_01242
template <>
_Tree<ClanMembersTraits>::iterator _Tree<ClanMembersTraits>::erase(const_iterator _Where) {
  ClanMembersTreeVal& _My_data = this->_Get_data();
  const_iterator _Successor = _Where;
  ++_Successor;
  ClanMembersNode* _Erasednode = _My_data._Extract(_Where);
  _Alnode& _Al = this->_Getal();
  _Alnode_traits::destroy(_Al, addressof(_Erasednode->_Myval));
  ClanMembersNode::_Freenode0(_Al, _Erasednode);
  return iterator(_Successor._Ptr, addressof(_My_data));
}

// OFFSET: 0x0042472A
// FUNCTION: fn_01243
template <>
list<pair<int, int> >::iterator list<pair<int, int> >::erase(const_iterator _Where) {
  _Nodeptr _Pnode = this->_Unlinknode(_Where++);
  this->_Freenode(_Pnode);
  return (this->_Make_iter(_Where));
}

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

// OFFSET: 0x004243C4
// FUNCTION: fn_01230
void CClanMgr::fn_01230(int zoneServerID) {
  std::vector<ClanInfo> clans;
  for (std::map<unsigned long, std::list<std::pair<int, int>>>::iterator clan = m_ClanMembers.begin(); clan != m_ClanMembers.end(); ++clan) {
    ClanInfo info = {0};
    info.m_ClanID = clan->first;
    std::map<unsigned long, std::list<std::pair<int, int>>>::iterator onlineClan = m_OnlineClanMembers.find(info.m_ClanID);
    if (m_OnlineClanMembers.end() != onlineClan) {
      info.m_OnlineCount = onlineClan->second.size();
    } else {
      info.m_OnlineCount = 0;
    }
    info.m_MemberCount = clan->second.size();
    clans.push_back(info);
  }

  if (clans.size() != 0) {
    PACKET_IZ_CLAN_INFO_LIST packet;
    packet.m_PacketType = 0x2AA5;
    packet.m_Count = clans.size();
    int length = packet.m_Count * sizeof(ClanInfo);
    packet.m_PacketLength = sizeof(packet) + length;
    CZsvrMgr::GetObj()->Send(zoneServerID, sizeof(packet), reinterpret_cast<const char*>(&packet));
    CZsvrMgr::GetObj()->Send(zoneServerID, length, reinterpret_cast<const char*>(clans.data()));
  }
}

// OFFSET: 0x00424128
// FUNCTION: fn_01226
void CClanMgr::fn_01226(int GID) {
  for (std::map<unsigned long, std::list<std::pair<int, int>>>::iterator clan = m_OnlineClanMembers.begin(); clan != m_OnlineClanMembers.end(); ++clan) {
    std::list<std::pair<int, int>>& members = clan->second;
    for (std::list<std::pair<int, int>>::iterator member = members.begin(); member != members.end(); ++member) {
      if (member->second == GID) {
        CCharacterDBWorkPtr work = CCharacterDBManager::GetObj()->AllocWork("CUpdateClanMemberADBWork");
        if (work.Get() != NULL) {
          static_cast<CUpdateClanMemberADBWork*>(work.Get())->Set(member->first, GID, clan->first, 1);
          CCharacterDBManager::GetObj()->fn_00818(work);
        }
        return;
      }
    }
  }
}

// OFFSET: 0x00424204
// FUNCTION: fn_01227
void CClanMgr::fn_01227(int clanID, int AID, int GID) {
  CCharacterDBWorkPtr work = CCharacterDBManager::GetObj()->AllocWork("CAddClanMemberADBWork");
  if (work.Get() != NULL) {
    static_cast<CAddClanMemberADBWork*>(work.Get())->Set(AID, GID, clanID);
    CCharacterDBManager::GetObj()->fn_00818(work);
  }
}

// OFFSET: 0x004242A0
// FUNCTION: fn_01228
void CClanMgr::fn_01228(int AID, int clanID, int GID) {
  CCharacterDBWorkPtr work = CCharacterDBManager::GetObj()->AllocWork("CDeleteClanMemberADBWork");
  if (work.Get() != NULL) {
    static_cast<CDeleteClanMemberADBWork*>(work.Get())->Set(AID, GID, clanID);
    CCharacterDBManager::GetObj()->fn_00818(work);
  }
}

// OFFSET: 0x0042433C
// FUNCTION: fn_01229
void CClanMgr::fn_01229(int zoneServerID, int GID) {
  for (std::map<unsigned long, std::list<std::pair<int, int>>>::iterator clan = m_ClanMembers.begin(); clan != m_ClanMembers.end(); ++clan) {
    std::list<std::pair<int, int>>& members = clan->second;
    for (std::list<std::pair<int, int>>::iterator member = members.begin(); member != members.end(); ++member) {
      if (GID == member->second) {
        PACKET_IZ_CLAN_MEMBER packet = {0};
        packet.m_PacketType = 0x2AAB;
        packet.m_ClanID = clan->first;
        packet.m_GID = member->second;
        CZsvrMgr::GetObj()->Send(zoneServerID, sizeof(packet), reinterpret_cast<const char*>(&packet));
      }
    }
  }
}

#pragma pack(push, 1)


struct PACKET_IZ_CLAN_COUNT_UPDATE {
  /* 0000 */ short m_PacketType;
  /* 0002 */ int m_ClanID;
  /* 0006 */ unsigned short m_OnlineCount;
  /* 0008 */ unsigned short m_MemberCount;
};
#pragma pack(pop)

static_assert(sizeof(PACKET_IZ_CLAN_COUNT_UPDATE) == 0xA, "");

// OFFSET: 0x004244B0
// FUNCTION: fn_01231
void CClanMgr::fn_01231(int clanID, unsigned short onlineCount, unsigned short memberCount) {
  PACKET_IZ_CLAN_COUNT_UPDATE packet;
  packet.m_PacketType = 0x2AA4;
  packet.m_ClanID = clanID;
  packet.m_OnlineCount = onlineCount;
  packet.m_MemberCount = memberCount;
  CZsvrMgr::GetObj()->SendAll(sizeof(packet), reinterpret_cast<const char*>(&packet));
}
// OFFSET: 0x00423E43
// FUNCTION: fn_01223
unsigned short CClanMgr::fn_01223(unsigned long clanID, int AID, int GID) {
  std::map<unsigned long, std::list<std::pair<int, int>>>::iterator clan = m_ClanMembers.find(clanID);
  if (clan != m_ClanMembers.end()) {
    std::list<std::pair<int, int>>& members = clan->second;
    members.push_back(std::pair<int, int>(AID, GID));
    return members.size();
  }

  m_ClanMembers[clanID].push_back(std::pair<int, int>(AID, GID));
  return m_ClanMembers[clanID].size();
}

// OFFSET: 0x00423ED3
// FUNCTION: fn_01224
bool CClanMgr::fn_01224() {
  NODBCSessionHandler handler(g_characterDSN);
  std::string query = "{call usp_get_ClanMemberInfo}";
  bool success = false;
  SQLRETURN result = handler.fn_01922(query);
  if (SQL_SUCCESS == result || SQL_SUCCESS_WITH_INFO == result) {
    SQLLEN indicator = 0;
    int clanID = 0;
    int AID = 0;
    int GID = 0;
    handler.fn_01920(1, SQL_C_SLONG, &clanID, 0, &indicator);
    handler.fn_01920(2, SQL_C_SLONG, &AID, 0, &indicator);
    handler.fn_01920(3, SQL_C_SLONG, &GID, 0, &indicator);

    result = handler.fn_01923();
    while (SQL_NO_DATA != result) {
      if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
        handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\cclanmgr.cpp", 76, NULL);
        handler.Disconnect();
        return success;
      }
      m_ClanMembers[clanID].push_back(std::make_pair(AID, GID));
      result = handler.fn_01923();
    }
    success = true;
  } else if (SQL_NO_DATA != result) {
    handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\cclanmgr.cpp", 55, NULL);
    handler.Disconnect();
  }
  return success;
}

// OFFSET: 0x0042404B
// FUNCTION: fn_01225
void CClanMgr::fn_01225(int GID) {
  for (std::map<unsigned long, std::list<std::pair<int, int>>>::iterator clan = m_ClanMembers.begin(); clan != m_ClanMembers.end(); ++clan) {
    std::list<std::pair<int, int>>& members = clan->second;
    for (std::list<std::pair<int, int>>::iterator member = members.begin(); member != members.end(); ++member) {
      if (GID == member->second) {
        CCharacterDBWorkPtr work = CCharacterDBManager::GetObj()->AllocWork("CUpdateClanMemberADBWork");
        if (work.Get() != NULL) {
          static_cast<CUpdateClanMemberADBWork*>(work.Get())->Set(member->first, GID, clan->first, 0);
          CCharacterDBManager::GetObj()->fn_00818(work);
        }
        return;
      }
    }
  }
}
