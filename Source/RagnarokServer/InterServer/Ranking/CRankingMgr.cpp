#include "RagnarokServer/InterServer/ZSvr/CZsvrMgr.h"
#include <algorithm>
#include <cstddef>
#include <cstring>
#include <list>
#include <map>
#include <new>
#include <string>
#include <tuple>
#include <windows.h>
#include <sql.h>
#include <sqlext.h>

#include "RagnarokServer/InterServer/PartyDB.h"
#include "RagnarokServer/InterServer/Ranking/CRankingMgr.h"
#include "RagnarokServer/InterServer/UserMgr.h"
#include "RagnarokServer/shared/NODBCSessionHandler.h"

namespace std {
// OFFSET: 0x0040F4A1
// FUNCTION: fn_00668
_Tuple_val<MakerRankInfo>::~_Tuple_val() {
}

// OFFSET: 0x0040ED95
// FUNCTION: fn_00643
template <>
inline void _Advance1<MakerRankInfoIter, MakerRankInfoList::difference_type>(MakerRankInfoIter& _Where, MakerRankInfoList::difference_type _Off,
                                                                        bidirectional_iterator_tag) {
  for (; 0 < _Off; --_Off) {
    ++_Where;
  }
  for (; _Off < 0; ++_Off) {
    --_Where;
  }
}

// OFFSET: 0x0040F184
// FUNCTION: fn_00655
template <>
inline MakerRankInfoIter next<MakerRankInfoIter>(MakerRankInfoIter _First, _Iter_diff_t<MakerRankInfoIter> _Off) {
  advance(_First, _Off);
  return (_First);
}

// OFFSET: 0x0040EE10
// FUNCTION: fn_00645
template <>
inline MakerRankInfoList::_Unchecked_iterator _Find_unchecked<MakerRankInfoList::_Unchecked_iterator, MakerRankInfo>(
    const MakerRankInfoList::_Unchecked_iterator _First, const MakerRankInfoList::_Unchecked_iterator _Last, const MakerRankInfo& _Val) {
  return (_Find_unchecked1(_First, _Last, _Val, false_type{}));
}

// OFFSET: 0x0040F122
// FUNCTION: fn_00653
template <>
inline MakerRankInfoIter find<MakerRankInfoIter, MakerRankInfo>(MakerRankInfoIter _First, const MakerRankInfoIter _Last, const MakerRankInfo& _Val) {
  _Adl_verify_range(_First, _Last);
  _Seek_wrapped(_First, _Find_unchecked(_Get_unwrapped(_First), _Get_unwrapped(_Last), _Val));
  return (_First);
}

// OFFSET: 0x0040EDBD
// FUNCTION: fn_00644
template <>
template <>
inline MakerRankInfoNode* _List_buy<MakerRankInfo, allocator<MakerRankInfo> >::_Buynode<const MakerRankInfo&>(MakerRankInfoNode* _Next,
                                                                                                     MakerRankInfoNode* _Prev,
                                                                                                     const MakerRankInfo& _Val) {
  MakerRankInfoNode* _Pnode = this->_Buynode0(_Next, _Prev);
  _Alnode& _Al = this->_Getal();
  _TRY_BEGIN
  _Alnode_traits::construct(_Al, addressof(_Pnode->_Myval), _Val);
  _CATCH_ALL
  _Al.deallocate(_Pnode, 1);
  _RERAISE;
  _CATCH_END
  return (_Pnode);
}

// OFFSET: 0x0040EE34
// FUNCTION: fn_00646
template <>
template <>
inline void MakerRankInfoList::_Insert<const MakerRankInfo&>(_Unchecked_const_iterator _Where, const MakerRankInfo& _Val) {
  const _Nodeptr _Rightnode = _Where._Ptr;
  const _Nodeptr _Leftnode = _Rightnode->_Prev;
  const _Nodeptr _Newnode = this->_Buynode(_Rightnode, _Leftnode, _Val);
  _Incsize(1);
  _Rightnode->_Prev = _Newnode;
  _Leftnode->_Next = _Newnode;
}

// OFFSET: 0x0040F01A
// FUNCTION: fn_00651
template <>
template <>
inline MakerRankInfoIter MakerRankInfoList::_Sort<less<> >(MakerRankInfoIter _First, MakerRankInfoIter _Last, less<>& _Pred, size_type _Size) {
  if (_Size < 2)
    return (_First);
  MakerRankInfoIter _Mid = next(_First, static_cast<difference_type>(_Size >> 1));
  _First = _Sort(_First, _Mid, _Pred, _Size >> 1);
  _Mid = _Sort(_Mid, _Last, _Pred, _Size - (_Size >> 1));
  MakerRankInfoIter _Newfirst = _First;
  for (bool _Initial_loop = true;; _Initial_loop = false) {
    if (_Pred(*_Mid, *_First)) {
      if (_Initial_loop)
        _Newfirst = _Mid;
      splice(_First, *this, _Mid++);
      if (_Mid == _Last)
        return (_Newfirst);
    } else {
      ++_First;
      if (_First == _Mid)
        return (_Newfirst);
    }
  }
}

// OFFSET: 0x0040F1A3
// FUNCTION: fn_00656
template <>
template <>
inline void MakerRankInfoList::sort<less<> >(less<> _Pred) {
  _Sort(begin(), end(), _Pred, this->_Mysize());
}

// OFFSET: 0x00432B06
// FUNCTION: fn_01694
template <>
template <>
_List_buy<MakerRankInfo, allocator<MakerRankInfo> >::_List_buy(allocator<_List_node<MakerRankInfo, void*> >&& _Al)
    : _Mybase(_STD forward<allocator<_List_node<MakerRankInfo, void*> > >(_Al)) {
}

// OFFSET: 0x00432D5E
// FUNCTION: fn_01698
template <>
_List_buy<MakerRankInfo, allocator<MakerRankInfo> >::_List_buy() : _Mybase() {
}

// OFFSET: 0x0040F0D2
// FUNCTION: fn_00652
template <>
bool _Traits_equal<char_traits<char> >(const char* _Left, const size_t _Left_size, const char* _Right, const size_t _Right_size) noexcept {
  return (_Left_size == _Right_size && char_traits<char>::compare(_Left, _Right, _Left_size) == 0);
}

typedef tuple<MakerRankInfo, MakerRankInfo> MakerRankInfoPair;
typedef tuple<bool, MakerRankInfo, MakerRankInfo> MakerRankUpdateResult;
typedef _Tmap_traits<int, MakerRankList, less<int>, allocator<pair<const int, MakerRankList> >, false> MakerRankListTraits;

// OFFSET: 0x0040EC9D
// FUNCTION: fn_00639
template <>
template <>
MakerRankInfoPair::tuple(_Exact_args_t, MakerRankInfo& _This_arg, MakerRankInfo& _Rest_arg)
    : _Mybase(_Exact_args_t{}, _Rest_arg), _Myfirst(_This_arg) {
}

// OFFSET: 0x0040ECDC
// FUNCTION: fn_00640
template <>
template <>
MakerRankInfoPair::tuple(_Exact_args_t, MakerRankInfo&& _This_arg, MakerRankInfo&& _Rest_arg)
    : _Mybase(_Exact_args_t{}, _STD forward<MakerRankInfo>(_Rest_arg)), _Myfirst(_STD forward<MakerRankInfo>(_This_arg)) {
}

// OFFSET: 0x0040ED1B
// FUNCTION: fn_00641
template <>
template <>
MakerRankUpdateResult::tuple(_Exact_args_t, bool&& _This_arg, MakerRankInfo& _Rest_arg0, MakerRankInfo& _Rest_arg1)
    : _Mybase(_Exact_args_t{}, _Rest_arg0, _Rest_arg1), _Myfirst(_STD forward<bool>(_This_arg)) {
}

// OFFSET: 0x0040ED58
// FUNCTION: fn_00642
template <>
template <>
MakerRankUpdateResult::tuple(_Exact_args_t, bool&& _This_arg, MakerRankInfo&& _Rest_arg0, MakerRankInfo&& _Rest_arg1)
    : _Mybase(_Exact_args_t{}, _STD forward<MakerRankInfo>(_Rest_arg0), _STD forward<MakerRankInfo>(_Rest_arg1)), _Myfirst(_STD forward<bool>(_This_arg)) {
}

// OFFSET: 0x0040EEEF
// FUNCTION: fn_00648
// OFFSET: 0x0040EE68
// FUNCTION: fn_00647
template <>
template <class _Fty, class... _ArgTys>
basic_string<char>& basic_string<char>::_Reallocate_grow_by(const size_type _Size_increase, _Fty _Fn, _ArgTys... _Args) {
  auto& _My_data = this->_Get_data();
  const size_type _Old_size = _My_data._Mysize;
  if (max_size() - _Old_size < _Size_increase)
    _Xlen();
  const size_type _New_size = _Old_size + _Size_increase;
  const size_type _Old_capacity = _My_data._Myres;
  const size_type _New_capacity = _Calculate_growth(_New_size);
  auto& _Al = this->_Getal();
  const pointer _New_ptr = _Al.allocate(_New_capacity + 1);
  _My_data._Orphan_all();
  _My_data._Mysize = _New_size;
  _My_data._Myres = _New_capacity;
  char* const _Raw_new = _Unfancy(_New_ptr);
  if (this->_BUF_SIZE <= _Old_capacity) {
    const pointer _Old_ptr = _My_data._Bx._Ptr;
    _Fn(_Raw_new, _Unfancy(_Old_ptr), _Old_size, _Args...);
    _Al.deallocate(_Old_ptr, _Old_capacity + 1);
    _My_data._Bx._Ptr = _New_ptr;
  } else {
    _Fn(_Raw_new, _My_data._Bx._Buf, _Old_size, _Args...);
    _Alty_traits::construct(_Al, _STD addressof(_My_data._Bx._Ptr), _New_ptr);
  }
  return (*this);
}

// OFFSET: 0x0040EF7F
// FUNCTION: fn_00649
template <>
template <>
basic_string<char>& basic_string<char>::_Replace_range(const const_iterator _First, const const_iterator _Last,
                                                       const char* const _First2, const char* const _Last2, true_type) {
  return (replace(static_cast<size_type>(_First - cbegin()), static_cast<size_type>(_Last - _First), _First2,
                  static_cast<size_type>(_Last2 - _First2)));
}

// OFFSET: 0x0040F144
// FUNCTION: fn_00654
template <>
template <>
basic_string<char>::iterator basic_string<char>::insert(const const_iterator _Where, const char* const _First, const char* const _Last) {
  const difference_type _Off = _Where - begin();
  replace(_Where, _Where, _First, _Last);
  return (begin() + _Off);
}

template void basic_string<char>::reserve(const size_type);

typedef pair<const int, MakerRankList> MakerRankListPair;
typedef _Tree_node<MakerRankListPair, void*> MakerRankListNode;
typedef _Tree_val<_Tree_simple_types<MakerRankListPair> > MakerRankListTreeVal;

// OFFSET: 0x00432B35
// FUNCTION: fn_01695
template <>
template <>
MakerRankListNode* _Tree_comp_alloc<MakerRankListTraits>::_Buynode(MakerRankListPair&& _Val) {
  MakerRankListNode* _Pnode = _Buynode0();
  _Pnode->_Color = _Red;
  _Pnode->_Isnil = false;
  _TRY_BEGIN
  _Alnode_traits::construct(_Getal(), addressof(_Pnode->_Myval), forward<MakerRankListPair>(_Val));
  _CATCH_ALL
  _Freenode0(_Pnode);
  _RERAISE;
  _CATCH_END
  return _Pnode;
}

// OFFSET: 0x00432D8B
// FUNCTION: fn_01699
template <>
list<MakerRankInfo>::list(list&& _Right) : _Mybase(move(_Right._Getal())) {
  _Assign_rv(move(_Right), true_type());
}

// OFFSET: 0x00432B85
// FUNCTION: fn_01696
template <>
template <>
_Tree_iterator<MakerRankListTreeVal> _Tree<MakerRankListTraits>::_Insert_at(bool _Addleft, MakerRankListNode* _Wherenode, MakerRankListPair&& _Val,
                                                          _Not_a_node_tag _Node) {
  MakerRankListTreeVal& _My_data = this->_Get_data();
  if (max_size() - 1 <= _My_data._Mysize) {
    _Destroy_if_node(_Node);
    _Xlength_error("map/set<T> too long");
  }
  MakerRankListNode* _Newnode = _Buy_if_not_node(_Node, _STD forward<MakerRankListPair>(_Val));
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
  for (MakerRankListNode* _Pnode = _Newnode; _Pnode->_Parent->_Color == this->_Red;) {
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
  return (_Tree_iterator<MakerRankListTreeVal>(_Newnode, addressof(_My_data)));
}

// OFFSET: 0x00432CA7
// FUNCTION: fn_01697
template <>
template <>
pair<_Tree_iterator<MakerRankListTreeVal>, bool> _Tree<MakerRankListTraits>::_Insert_nohint(bool _Leftish, MakerRankListPair&& _Val,
                                                                          _Not_a_node_tag _Newnode) {
  MakerRankListTreeVal& _My_data = this->_Get_data();
  _TRY_BEGIN
  MakerRankListNode* _Wherenode = _My_data._Myhead;
  MakerRankListNode* _Trynode = _Wherenode->_Parent;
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
  _Tree_iterator<MakerRankListTreeVal> _Where = _Tree_iterator<MakerRankListTreeVal>(_Wherenode, addressof(_My_data));
  if (!_Addleft) {
  } else if (_Where == begin()) {
    return (pair<_Tree_iterator<MakerRankListTreeVal>, bool>(
        _Insert_at(true, _Wherenode, _STD forward<MakerRankListPair>(_Val), _Newnode), true));
  } else {
    --_Where;
  }
  if (_DEBUG_LT_PRED(this->_Getcomp(), this->_Key(_Where._Ptr), this->_Kfn(_Val))) {
    return (pair<_Tree_iterator<MakerRankListTreeVal>, bool>(
        _Insert_at(_Addleft, _Wherenode, _STD forward<MakerRankListPair>(_Val), _Newnode), true));
  } else {
    _Destroy_if_node(_Newnode);
    return (pair<_Tree_iterator<MakerRankListTreeVal>, bool>(_Where, false));
  }
  _CATCH_ALL
  _Destroy_if_node(_Newnode);
  _RERAISE;
  _CATCH_END
}

// OFFSET: 0x00433715
// FUNCTION: fn_01720
template <>
void _Tree<MakerRankListTraits>::_Erase(MakerRankListNode* _Rootnode) {
  for (MakerRankListNode* _Pnode = _Rootnode; !_Pnode->_Isnil; _Rootnode = _Pnode) {
    _Erase(_Pnode->_Right);
    _Pnode = _Pnode->_Left;
    auto& _Al = this->_Getal();
    _Alnode_traits::destroy(_Al, addressof(_Rootnode->_Myval));
    _Node::_Freenode0(_Al, _Rootnode);
  }
}

// OFFSET: 0x00433775
// FUNCTION: fn_01722
template <>
void _Tree<MakerRankListTraits>::clear() noexcept {
  MakerRankListTreeVal& _My_data = this->_Get_data();
  MakerRankListNode* _Head = _My_data._Myhead;
  _Erase(_My_data._Root());
  _My_data._Root() = _Head;
  _My_data._Lmost() = _Head;
  _My_data._Rmost() = _Head;
  _My_data._Mysize = 0;
}

// OFFSET: 0x0043386B
// FUNCTION: fn_01725
template <>
_Tree_iterator<MakerRankListTreeVal> _Tree<MakerRankListTraits>::erase(_Tree_const_iterator<MakerRankListTreeVal> _Where) {
  MakerRankListTreeVal& _My_data = this->_Get_data();
  _Tree_const_iterator<MakerRankListTreeVal> _Successor = _Where;
  ++_Successor;
  MakerRankListNode* _Erasednode = _My_data._Extract(_Where);
  auto& _Al = this->_Getal();
  _Alnode_traits::destroy(_Al, addressof(_Erasednode->_Myval));
  _Node::_Freenode0(_Al, _Erasednode);
  return (_Tree_iterator<MakerRankListTreeVal>(_Successor._Ptr, addressof(_My_data)));
}

// OFFSET: 0x0043381E
// FUNCTION: fn_01724
template <>
_Tree_iterator<MakerRankListTreeVal> _Tree<MakerRankListTraits>::erase(_Tree_const_iterator<MakerRankListTreeVal> _First,
                                                                      _Tree_const_iterator<MakerRankListTreeVal> _Last) {
  if (_First == begin() && _Last == end()) {
    clear();
    return (begin());
  }
  while (_First != _Last) {
    erase(_First++);
  }
  return (_Tree_iterator<MakerRankListTreeVal>(_First._Ptr, addressof(this->_Get_data())));
}

// OFFSET: 0x00432EA7
// FUNCTION: fn_01704
template <>
_Tree<MakerRankListTraits>::~_Tree() noexcept {
  _Tidy();
}

// OFFSET: 0x00432DCB
// FUNCTION: fn_01700
template <>
map<int, MakerRankList>::map() : _Mybase(key_compare()) {
}

// OFFSET: 0x0041562D
// FUNCTION: fn_00795
template <>
void list<MakerRankInfo>::_Splice_same(const_iterator _Where, list& _Right, const_iterator _First, const_iterator _Last,
                                       size_type _Count) {
  if (this != _STD addressof(_Right)) {
    _Incsize(_Count);
    _Right._Mysize() -= _Count;
  }
  _First._Ptr->_Prev->_Next = _Last._Ptr;
  _Last._Ptr->_Prev->_Next = _Where._Ptr;
  _Where._Ptr->_Prev->_Next = _First._Ptr;
  _Nodeptr _Pnode = _Where._Ptr->_Prev;
  _Where._Ptr->_Prev = _Last._Ptr->_Prev;
  _Last._Ptr->_Prev = _First._Ptr->_Prev;
  _First._Ptr->_Prev = _Pnode;
}

// OFFSET: 0x00433755
// FUNCTION: fn_01721
template <>
void list<MakerRankInfo>::_Freenode(_List_node<MakerRankInfo, void*>* _Pnode) {
  auto& _Al = this->_Getal();
  _Alnode_traits::destroy(_Al, addressof(_Pnode->_Myval));
  _Node::_Freenode0(_Al, _Pnode);
}

// OFFSET: 0x004337C6
// FUNCTION: fn_01723
template <>
void list<MakerRankInfo>::clear() noexcept {
  auto& _My_data = this->_Get_data();
  _List_node<MakerRankInfo, void*>* _Pnode = _My_data._Myhead->_Next;
  _My_data._Myhead->_Next = _My_data._Myhead;
  _My_data._Myhead->_Prev = _My_data._Myhead;
  _My_data._Mysize = 0;
  while (_Pnode != _My_data._Myhead) {
    _List_node<MakerRankInfo, void*>* _Pnext = _Pnode->_Next;
    _Freenode(_Pnode);
    _Pnode = _Pnext;
  }
}

// OFFSET: 0x00432F00
// FUNCTION: fn_01705
template <>
list<MakerRankInfo>::~list() noexcept {
  _Tidy();
}

}

#pragma pack(push, 1)
struct MAKER_RANK_DATA {
  /* 0000 */ int charId[10];
  /* 0028 */ char charName[10][24];
  /* 0118 */ int point[10];
};

struct PACKET_IZ_RANK_LIST {
  /* 0000 */ short header;
  /* 0002 */ short type;
  /* 0004 */ MAKER_RANK_DATA data;
};

struct PACKET_IZ_RANK_2AB6 {
  /* 0000 */ short header;
  /* 0002 */ int charId;
  /* 0006 */ int type;
};

struct PACKET_IZ_RANK_2AB7 {
  /* 0000 */ short header;
  /* 0002 */ int charId;
};
#pragma pack(pop)

static_assert(sizeof(MAKER_RANK_DATA) == 0x140, "");
static_assert(sizeof(PACKET_IZ_RANK_LIST) == 0x144, "");
static_assert(sizeof(PACKET_IZ_RANK_2AB6) == 0xA, "");
static_assert(sizeof(PACKET_IZ_RANK_2AB7) == 0x6, "");

// GLOBAL: gl_00132
CRankingMgr* CRankingMgr::m_cpSelf = NULL;

// OFFSET: 0x0040F2CA
// FUNCTION: fn_00661
MakerRankInfo::MakerRankInfo(MakerRankInfo&&) noexcept = default;

// OFFSET: 0x0040F36C
// FUNCTION: fn_00663
MakerRankInfo::MakerRankInfo(int in_CharId, std::string in_CharName, int in_Point) : charId(in_CharId), charName(in_CharName), point(in_Point) {
}

// OFFSET: 0x00432E2B
// FUNCTION: fn_01702
CRankingMgr::CRankingMgr() {
  m_bOK = false;
  if (Init())
    m_bOK = true;
}

// OFFSET: 0x0043300D
// FUNCTION: fn_01709
CRankingMgr::~CRankingMgr() {
}

// OFFSET: 0x004330A7
// FUNCTION: fn_01711
bool CRankingMgr::Init() {
  m_RankLists.insert(std::map<int, MakerRankList>::value_type(0, MakerRankList()));
  m_RankLists.insert(std::map<int, MakerRankList>::value_type(1, MakerRankList()));
  m_RankLists.insert(std::map<int, MakerRankList>::value_type(2, MakerRankList()));
  m_RankLists.insert(std::map<int, MakerRankList>::value_type(3, MakerRankList()));

  for (std::map<int, MakerRankList>::iterator iter = m_RankLists.begin(); iter != m_RankLists.end(); ++iter) {
    if (!GetTopMakerRank(iter->first, &iter->second))
      return false;
  }
  return true;
}

// OFFSET: 0x0043329E
// FUNCTION: fn_01712
bool CRankingMgr::CreateInstance() {
  if (m_cpSelf != NULL)
    return false;

  m_cpSelf = new (std::nothrow) CRankingMgr();
  if (m_cpSelf == NULL)
    return false;
  if (!m_cpSelf->isOK()) {
    delete m_cpSelf;
    m_cpSelf = NULL;
    return false;
  }
  return true;
}

// OFFSET: 0x00433312
// FUNCTION: fn_01713
void CRankingMgr::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}

// OFFSET: 0x00433337
// FUNCTION: fn_01714
bool CRankingMgr::GetTopMakerRank(int in_Type, MakerRankList* out_pRankList) {
  NODBCSessionHandler session(g_characterDSN);
  SQLLEN indicator = 0;
  session.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &in_Type, 0, &indicator);

  SQLRETURN result = session.ExecDirect("{call GetTopMakerRank(?)}");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    if (SQL_NO_DATA != result) {
      session.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\ranking\\crankingmgr.cpp", 176, NULL);
      session.Disconnect();
    }
    return false;
  }

  SQLLEN charNameIndicator = SQL_NTS;
  int charId = 0;
  char charName[24] = {0};
  int type = -1;
  int point = 0;
  session.BindCol(1, SQL_C_SLONG, &charId, 0, &indicator);
  session.BindCol(2, SQL_C_CHAR, charName, sizeof(charName), &charNameIndicator);
  session.BindCol(3, SQL_C_SLONG, &type, 0, &indicator);
  session.BindCol(4, SQL_C_SLONG, &point, 0, &indicator);

  for (int i = 0; i < 10; ++i) {
    switch (session.Fetch()) {
    case SQL_SUCCESS:
    case SQL_SUCCESS_WITH_INFO:
      out_pRankList->Update(MakerRankInfo(charId, charName, point));
      break;
    case SQL_NO_DATA:
      return true;
    default:
      session.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\ranking\\crankingmgr.cpp", 234, NULL);
      session.Disconnect();
      return false;
    }
  }
  return true;
}

// OFFSET: 0x004334EA
// FUNCTION: fn_01715
void CRankingMgr::ResetEffectHighRanker(const MakerRankInfo& in_Info) {
  if (in_Info.charName.empty())
    return;

  unsigned long AID = 0;
  int zsid = g_userMgr.SearchZoneServerID(in_Info.charName.c_str(), &AID);
  if (zsid != -1) {
    PACKET_IZ_RANK_2AB7 packet;
    packet.header = 0x2AB7;
    packet.charId = in_Info.charId;
    CZsvrMgr::GetObj()->Send(zsid, sizeof(packet), reinterpret_cast<const char*>(&packet));
  }
}

// OFFSET: 0x00433541
// FUNCTION: fn_01716
void CRankingMgr::SetEffectHighRanker(const int in_Type, const MakerRankInfo& in_Info) {
  if (in_Info.charName.empty())
    return;

  unsigned long AID = 0;
  int zsid = g_userMgr.SearchZoneServerID(in_Info.charName.c_str(), &AID);
  if (zsid != -1) {
    PACKET_IZ_RANK_2AB6 packet;
    packet.header = 0x2AB6;
    packet.charId = in_Info.charId;
    packet.type = in_Type;
    CZsvrMgr::GetObj()->Send(zsid, sizeof(packet), reinterpret_cast<const char*>(&packet));
  }
}

// OFFSET: 0x004335B3
// FUNCTION: fn_01717
void CRankingMgr::SendRankList(const int in_Type) {
  std::map<int, MakerRankList>::iterator iter = m_RankLists.find(in_Type);
  if (iter != m_RankLists.end()) {
    PACKET_IZ_RANK_LIST packet;
    memset(&packet.data, 0, sizeof(packet.data));
    packet.header = 0x29A1;
    packet.type = in_Type;
    int count = 0;
    for (std::list<MakerRankInfo>::iterator info = iter->second.m_Infos.begin(); info != iter->second.m_Infos.end() && count < 10; ++info, ++count) {
      packet.data.charId[count] = info->charId;
      strncpy_s(packet.data.charName[count], sizeof(packet.data.charName[count]), info->charName.c_str(), _TRUNCATE);
      packet.data.point[count] = info->point;
    }
    CZsvrMgr::GetObj()->SendAll(sizeof(packet), reinterpret_cast<const char*>(&packet));
  }
}

// OFFSET: 0x0043369F
// FUNCTION: fn_01718
void CRankingMgr::SendAllRankLists() {
  for (std::map<int, MakerRankList>::iterator iter = m_RankLists.begin(); iter != m_RankLists.end(); ++iter)
    SendRankList(iter->first);
}

// OFFSET: 0x004336CF
// FUNCTION: fn_01719
void MakerRankList::Update(const MakerRankInfo& in_Info) {
  std::list<MakerRankInfo>::iterator iter = std::find(m_Infos.begin(), m_Infos.end(), in_Info);
  if (iter != m_Infos.end())
    iter->point = in_Info.point;
  else
    m_Infos.push_back(in_Info);
  m_Infos.sort();
}
