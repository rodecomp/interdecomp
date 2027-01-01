#pragma once

#include <winsock2.h>
#include <windows.h>
#include <sql.h>
#include <sqlext.h>
#include <new>
#include <string>
#include <utility>
#include <map>
#include <tuple>
#include <cstring>
#include "RagnarokServer/shared/N2Thread.h"
#include "RagnarokServer/shared/NCriticalErrorLog.h"
#include "RagnarokServer/shared/NOutputTextMgr.h"
#include "RagnarokServer/InterServer/CFullDumpAnalysisHelper.h"
#include "RagnarokServer/InterServer/PartyDB.h"
#include "RagnarokServer/InterServer/ProcessThread.h"
#include "RagnarokServer/NetLib/MemoryMgr.h"
#include "RagnarokServer/InterServer/AsyncDBWork_CharacterDB/CCharacterDBManager.h"
#include "RagnarokServer/InterServer/AsyncWork/CAsyncWorkMgr.h"
#include "RagnarokServer/InterServer/CNpcProvideExpInfoMgr.h"
#include "RagnarokServer/InterServer/GuildStorageMgr.h"
#include "RagnarokServer/InterServer/IGuildMgr.h"
#include "RagnarokServer/InterServer/Instant_Map/InstantMapMgr.h"
#include "RagnarokServer/InterServer/Memorial_Dungeon/MemorialDungeonMgr.h"
#include "RagnarokServer/InterServer/PartyMgr.h"
#include "RagnarokServer/InterServer/ServerManager/CMsvrMgr.h"
#include "RagnarokServer/InterServer/Statistics/StatisticsMgr.h"
#include "RagnarokServer/InterServer/UserMgr.h"
#include "RagnarokServer/InterServer/ZSvr/CZsvrMgr.h"
#include "RagnarokServer/shared/NMessageMgr.h"
#include "RagnarokServer/shared/NODBCSessionHandler.h"

namespace std {

// OFFSET: 0x0042798A
// FUNCTION: fn_01296
template <>
size_t _Traits_find_last_of<char_traits<char> >(const char* in_Haystack, size_t in_HaySize, size_t in_StartAt, const char* in_Needle,
                                               size_t in_NeedleSize, false_type) noexcept {
  if (in_NeedleSize != 0 && in_HaySize != 0) {
    for (const char* matchTry = in_Haystack + _Min_value(in_StartAt, in_HaySize - 1);; --matchTry) {
      if (char_traits<char>::find(in_Needle, in_NeedleSize, *matchTry))
        return static_cast<size_t>(matchTry - in_Haystack);
      if (matchTry == in_Haystack)
        break;
    }
  }
  return static_cast<size_t>(-1);
}

// OFFSET: 0x00428355
// FUNCTION: fn_01315
template <>
constexpr bool _String_bitmap<char>::_Mark(const char* in_First, const char* in_Last) {
  for (const char* p = in_First; p != in_Last; ++p)
    _Matches[static_cast<unsigned char>(*p)] = true;
  return true;
}

// OFFSET: 0x004278BC
// FUNCTION: fn_01295
template <>
size_t _Traits_find_last_of<char_traits<char> >(const char* in_Haystack, size_t in_HaySize, size_t in_StartAt, const char* in_Needle,
                                               size_t in_NeedleSize, true_type) noexcept {
  if (in_NeedleSize != 0 && in_HaySize != 0) {
    _String_bitmap<char> matches;
    if (!matches._Mark(in_Needle, in_Needle + in_NeedleSize))
      return _Traits_find_last_of<char_traits<char> >(in_Haystack, in_HaySize, in_StartAt, in_Needle, in_NeedleSize, false_type{});
    for (const char* matchTry = in_Haystack + _Min_value(in_StartAt, in_HaySize - 1);; --matchTry) {
      if (matches._Match(*matchTry))
        return static_cast<size_t>(matchTry - in_Haystack);
      if (matchTry == in_Haystack)
        break;
    }
  }
  return static_cast<size_t>(-1);
}

// OFFSET: 0x004283C1
// FUNCTION: fn_01319
template <>
__declspec(noinline) basic_string<char>::size_type basic_string<char>::find_last_of(const char* in_Ptr, size_type in_Off) const noexcept {
  return _Traits_find_last_of<char_traits<char> >(_Get_data()._Myptr(), _Get_data()._Mysize, in_Off, in_Ptr,
                                                  char_traits<char>::length(in_Ptr), true_type());
}

template basic_string<char>::size_type basic_string<char>::find_last_of(const char*, basic_string<char>::size_type) const noexcept;
}

namespace std {
// OFFSET: 0x004277D6
// FUNCTION: fn_01291
template <>
template <>
_Tuple_val<string>::_Tuple_val(const string& _Arg) : _Val(_STD forward<const string&>(_Arg)) {
}

typedef pair<const string, int> StringIntPair;
typedef _Tree_node<StringIntPair, void*> StringIntNode;
typedef _Tmap_traits<string, int, less<string>, allocator<StringIntPair>, 0> StringIntTraits;
typedef _Tree_val<_Tree_simple_types<StringIntPair> > StringIntTreeVal;

// OFFSET: 0x00428714
// FUNCTION: fn_01326
template <>
template <>
void allocator_traits<allocator<StringIntNode> >::construct(allocator<StringIntNode>&, StringIntPair* const _Ptr, const piecewise_construct_t& _Piecewise,
                                                            tuple<string&&>&& _KeyTuple, tuple<>&& _ValueTuple) {
  ::new (const_cast<void*>(static_cast<const volatile void*>(_Ptr)))
      StringIntPair(_Piecewise, _STD forward<tuple<string&&> >(_KeyTuple), _STD forward<tuple<> >(_ValueTuple));
}

// OFFSET: 0x0042848B
// FUNCTION: fn_01322
template <>
template <>
StringIntNode* _Tree_comp_alloc<StringIntTraits>::_Buynode(const piecewise_construct_t& in_Piecewise, tuple<string&&>&& in_Key,
                                                           tuple<>&& in_Value) {
  StringIntNode* _Pnode = _Buynode0();
  _Pnode->_Color = _Red;
  _Pnode->_Isnil = false;
  _TRY_BEGIN
  _Alnode_traits::construct(_Getal(), addressof(_Pnode->_Myval), in_Piecewise,
                            forward<tuple<string&&> >(in_Key), forward<tuple<> >(in_Value));
  _CATCH_ALL
  _Freenode0(_Pnode);
  _RERAISE;
  _CATCH_END
  return (_Pnode);
}

// OFFSET: 0x004284E8
// FUNCTION: fn_01323
template <>
template <>
_Tree_iterator<StringIntTreeVal> _Tree<StringIntTraits>::_Insert_hint(_Tree_const_iterator<StringIntTreeVal> _Where, StringIntPair& _Val,
                                                                      StringIntNode* _Newnode) {
  _Tree_const_iterator<StringIntTreeVal> _Next;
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
}

namespace std {

}

namespace std {
// OFFSET: 0x00427888
// FUNCTION: fn_01294
template <>
template <>
constexpr tuple<string, int>::tuple(_Exact_args_t, const char (&_This_arg)[76], int&& _Rest_arg)
    : _Mybase(_Exact_args_t{}, _STD forward<int>(_Rest_arg)), _Myfirst(_STD forward<const char (&)[76]>(_This_arg)) {
}

// OFFSET: 0x00427845
// FUNCTION: fn_01293
template <>
template <>
constexpr tuple<string, string, int>::tuple(_Exact_args_t, const char (&_This_arg)[30], const char (&_File)[76], int&& _Line)
    : _Mybase(_Exact_args_t{}, _STD forward<const char (&)[76]>(_File), _STD forward<int>(_Line)), _Myfirst(_STD forward<const char (&)[30]>(_This_arg)) {
}

// OFFSET: 0x00427805
// FUNCTION: fn_01292
template <>
template <>
constexpr tuple<string, string, int>::tuple(_Exact_args_t, const string& _This_arg, const char (&_File)[76], int&& _Line)
    : _Mybase(_Exact_args_t{}, _STD forward<const char (&)[76]>(_File), _STD forward<int>(_Line)), _Myfirst(_STD forward<const string&>(_This_arg)) {
}

// OFFSET: 0x00427A4D
// FUNCTION: fn_01298
template tuple<string, int>::~tuple();

// OFFSET: 0x00427A93
// FUNCTION: fn_01299
template tuple<string, string, int>::~tuple();

// OFFSET: 0x00427AE9
// FUNCTION: fn_01300
template tuple<bool, string, string, int>::~tuple();

// OFFSET: 0x00428642
// FUNCTION: fn_01324
template <>
template <>
map<unsigned int, int>::_Pairib map<unsigned int, int>::_Try_emplace(const key_type& in_Key) {
  iterator where = lower_bound(in_Key);
  if (where == end() || key_comp()(in_Key, where->first))
    return _Pairib(emplace_hint(where, piecewise_construct, forward_as_tuple(in_Key), forward_as_tuple()), true);
  return _Pairib(where, false);
}

}

namespace std {
// OFFSET: 0x004286A7
// FUNCTION: fn_01325
template <>
template <>
map<string, int>::_Pairib map<string, int>::_Try_emplace(key_type&& in_Key) {
  iterator where = lower_bound(in_Key);
  if (where == end() || key_comp()(in_Key, where->first))
    return _Pairib(emplace_hint(where, piecewise_construct, forward_as_tuple(_STD move(in_Key)), forward_as_tuple()), true);
  return _Pairib(where, false);
}
}

template class std::map<std::string, int>;
template class std::map<unsigned int, int>;
