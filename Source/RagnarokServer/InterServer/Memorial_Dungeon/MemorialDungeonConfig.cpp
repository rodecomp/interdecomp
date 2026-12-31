#include "RagnarokServer/InterServer/Memorial_Dungeon/MemorialDungeonConfig.h"
#include <windows.h>
#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <new>

#include "RagnarokServer/shared/NLuaState.h"

namespace std {
typedef pair<const string, CMemorialDungeonConfig::CInfo> InfoPair;
typedef pair<bool, CMemorialDungeonConfig::CInfo> BoolInfoPair;
typedef stdext::_Hmap_traits<string, CMemorialDungeonConfig::CInfo, stdext::hash_compare<string, less<string> >,
                             allocator<InfoPair>, 0>
    InfoTraits;
typedef _Hash<InfoTraits> InfoHash;
typedef _List_base_types<InfoPair, allocator<InfoPair> > InfoListTypes;
typedef _List_base_types<CMemorialDungeonConfig::CMap, allocator<CMemorialDungeonConfig::CMap> > MapListTypes;
typedef _List_node<InfoPair, void*> InfoNode;
typedef _List_buy<InfoPair, allocator<InfoPair> > InfoListBuy;
typedef list<InfoPair> InfoList;

template <>
void allocator<InfoNode>::deallocate(InfoNode* _Ptr, size_t _Count);
template <>
InfoNode* InfoListBuy::_Buynode0(InfoNode* _Next, InfoNode* _Prev);
template <>
void InfoList::_Incsize(size_type _Count);
template <>
void InfoHash::_Destroy_if_node(InfoHash::_Unchecked_iterator _Plist);
template <>
InfoHash::iterator InfoHash::erase(InfoHash::const_iterator _Plist);
}

namespace std {
// OFFSET: 0x00420642
// FUNCTION: fn_01101
template <>
list<CMemorialDungeonConfig::CMap>::list(const list<CMemorialDungeonConfig::CMap>& _Right)
    : _Mybase(_Alnode_traits::select_on_container_copy_construction(_Right._Getal())) {
  _TRY_BEGIN
  insert(begin(), _Right.begin(), _Right.end());
  _CATCH_ALL
  _Tidy();
  _RERAISE;
  _CATCH_END
}

}

// OFFSET: 0x00420711
// FUNCTION: fn_01104
CMemorialDungeonConfig::CEnterMap::CEnterMap(const CEnterMap& _Right)
    : m_MapName(_Right.m_MapName), m_X(_Right.m_X), m_Y(_Right.m_Y) {
}

// OFFSET: 0x004207CB
// FUNCTION: fn_01107
CMemorialDungeonConfig::CInfo::CInfo(const CInfo& _Right)
    : m_Name(_Right.m_Name),
      m_MapList(_Right.m_MapList),
      m_EnterMap(_Right.m_EnterMap),
      m_LiveTimeMinute(_Right.m_LiveTimeMinute),
      m_PlaceMapName(_Right.m_PlaceMapName),
      m_LimitNumber(_Right.m_LimitNumber) {
}

namespace std {
// OFFSET: 0x004201A8
// FUNCTION: fn_01088
template <>
template <>
InfoPair::pair(const string& _Val1, const CMemorialDungeonConfig::CInfo& _Val2) : first(_Val1), second(_Val2) {
}

// OFFSET: 0x004201E6
// FUNCTION: fn_01089
template <>
template <>
BoolInfoPair::pair(const bool& _Val1, const CMemorialDungeonConfig::CInfo& _Val2) : first(_Val1), second(_Val2) {
}

// OFFSET: 0x004205EB
// FUNCTION: fn_01099
template <>
_List_buy<CMemorialDungeonConfig::CMap, allocator<CMemorialDungeonConfig::CMap> >::_List_buy() : _Mybase() {
}

// OFFSET: 0x00420995
// FUNCTION: fn_01112
template <>
_List_alloc<InfoListTypes>::~_List_alloc() noexcept {
  _Freeheadnode(_Myhead());
}

// OFFSET: 0x00420A16
// FUNCTION: fn_01114
template <>
list<InfoPair>::~list() noexcept {
  _Tidy();
}

// OFFSET: 0x0042055B
// FUNCTION: fn_01097
template <>
BoolInfoPair make_pair(bool&& _Val1, CMemorialDungeonConfig::CInfo&& _Val2) {
  return (BoolInfoPair(forward<bool>(_Val1), forward<CMemorialDungeonConfig::CInfo>(_Val2)));
}

// OFFSET: 0x00420179
// FUNCTION: fn_01087
template <>
template <>
InfoListBuy::_List_buy(const allocator<InfoPair>& _Al) : _Mybase(_Al) {
}

// OFFSET: 0x00420217
// FUNCTION: fn_01090
template <>
template <>
InfoNode* _List_buy<InfoPair, allocator<InfoPair> >::_Buynode(InfoNode* _Next, InfoNode* _Prev, InfoPair&& _Val) {
  InfoNode* _Pnode = this->_Buynode0(_Next, _Prev);
  _Alnode& _Al = this->_Getal();
  _TRY_BEGIN
  _Alnode_traits::construct(_Al, addressof(_Pnode->_Myval), forward<InfoPair>(_Val));
  _CATCH_ALL
  _Al.deallocate(_Pnode, 1);
  _RERAISE;
  _CATCH_END
  return (_Pnode);
}

// OFFSET: 0x0042036C
// FUNCTION: fn_01092
template <>
template <>
void list<InfoPair>::_Insert(_Unchecked_const_iterator _Where, InfoPair&& _Val) {
  const _Nodeptr _Rightnode = _Where._Ptr;
  const _Nodeptr _Leftnode = _Rightnode->_Prev;
  const _Nodeptr _Newnode = this->_Buynode(_Rightnode, _Leftnode, forward<InfoPair>(_Val));
  _Incsize(1);
  _Rightnode->_Prev = _Newnode;
  _Leftnode->_Next = _Newnode;
}

// OFFSET: 0x00421483
// FUNCTION: fn_01138
template <>
void list<CMemorialDungeonConfig::CMap>::_Unchecked_erase(_Unchecked_const_iterator _Where) {
  _Nodeptr _Pnode = _Where._Ptr;

  _Pnode->_Prev->_Next = _Pnode->_Next;
  _Pnode->_Next->_Prev = _Pnode->_Prev;

  this->_Freenode(_Pnode);
  --this->_Mysize();
}

// OFFSET: 0x00420498
// FUNCTION: fn_01094
template <>
template <>
void list<CMemorialDungeonConfig::CMap>::_Insert_range(_Unchecked_const_iterator _Where,
                                                      _Unchecked_const_iterator _First,
                                                      _Unchecked_const_iterator _Last, forward_iterator_tag) {
  auto _UFirst = _Get_unwrapped(_First);
  const auto _ULast = _Get_unwrapped(_Last);
  auto _UNext = _UFirst;
  _TRY_BEGIN
  for (; _UFirst != _ULast; ++_UFirst) {
    _Insert(_Where, *_UFirst);
  }
  _CATCH_ALL
  for (; _UNext != _UFirst; ++_UNext) {
    _Unchecked_const_iterator _Before = _Where;
    _Unchecked_erase(--_Before);
  }
  _RERAISE;
  _CATCH_END
}

// OFFSET: 0x00420517
// FUNCTION: fn_01096
template <>
template <>
list<CMemorialDungeonConfig::CMap>::iterator list<CMemorialDungeonConfig::CMap>::insert(
    const_iterator _Where, _Unchecked_const_iterator _First, _Unchecked_const_iterator _Last) {
  iterator _Prev = _Make_iter(_Where);
  if (_Prev == begin()) {
    _Insert_range(_Where._Unwrapped(), _First, _Last, _Iter_cat_t<_Unchecked_const_iterator>());
    return (begin());
  } else {
    --_Prev;
    _Insert_range(_Where._Unwrapped(), _First, _Last, _Iter_cat_t<_Unchecked_const_iterator>());
    return (++_Prev);
  }
}

// OFFSET: 0x00420502
// FUNCTION: fn_01095
template <>
template <>
InfoHash::iterator InfoHash::erase(InfoHash::iterator _Plist) {
  return (erase(const_iterator{_Plist}));
}

// OFFSET: 0x0042026A
// FUNCTION: fn_01091
template <>
template <>
InfoHash::_Pairib InfoHash::_Insert(InfoPair&& _Val, _Unchecked_iterator _Pnode) {
  size_type _Bucket;
  _Unchecked_iterator _Where;
  _TRY_BEGIN
  _Bucket = _Hashval(InfoTraits::_Kfn(_Val));
  _Where = _End(_Bucket);
  while (_Where != _Begin(_Bucket)) {
    if (!_Traitsobj(InfoTraits::_Kfn(_Val), InfoTraits::_Kfn(*--_Where))) {
      if (_Multi || (!InfoTraits::_Standard && _Traitsobj(InfoTraits::_Kfn(*_Where), InfoTraits::_Kfn(_Val)))) {
        ++_Where;
        break;
      }
      _Destroy_if_node(_Pnode);
      return (_Pairib(_Make_iter(_Where), false));
    }
  }
  _CATCH_ALL
  _Destroy_if_node(_Pnode);
  _RERAISE;
  _CATCH_END
  _Unchecked_iterator _Plist = _Buy_if_not_node(forward<InfoPair>(_Val), _Pnode);
  _Unchecked_iterator _Next = _Plist;
  if (_Where != ++_Next)
    _List._Unchecked_splice(_Where, _Plist, _Next);
  _Insert_bucket(_Plist, _Where, _Bucket);
  _TRY_BEGIN
  _Check_size();
  _CATCH_ALL
  erase(_Make_iter(_Plist));
  _RERAISE;
  _CATCH_END
  return (_Pairib(_Make_iter(_Plist), true));
}

// OFFSET: 0x004203A0
// FUNCTION: fn_01093
template <>
template <>
InfoHash::_Pairib InfoHash::_Insert(const InfoPair& _Val, _Not_a_node_tag _Pnode) {
  size_type _Bucket;
  _Unchecked_iterator _Where;
  _TRY_BEGIN
  _Bucket = _Hashval(InfoTraits::_Kfn(_Val));
  _Where = _End(_Bucket);
  while (_Where != _Begin(_Bucket)) {
    if (!_Traitsobj(InfoTraits::_Kfn(_Val), InfoTraits::_Kfn(*--_Where))) {
      if (_Multi || (!InfoTraits::_Standard && _Traitsobj(InfoTraits::_Kfn(*_Where), InfoTraits::_Kfn(_Val)))) {
        ++_Where;
        break;
      }
      _Destroy_if_node(_Pnode);
      return (_Pairib(_Make_iter(_Where), false));
    }
  }
  _CATCH_ALL
  _Destroy_if_node(_Pnode);
  _RERAISE;
  _CATCH_END
  _Unchecked_iterator _Plist = _Buy_if_not_node(_Val, _Pnode);
  _Unchecked_iterator _Next = _Plist;
  if (_Where != ++_Next)
    _List._Unchecked_splice(_Where, _Plist, _Next);
  _Insert_bucket(_Plist, _Where, _Bucket);
  _TRY_BEGIN
  _Check_size();
  _CATCH_ALL
  erase(_Make_iter(_Plist));
  _RERAISE;
  _CATCH_END
  return (_Pairib(_Make_iter(_Plist), true));
}

// OFFSET: 0x0042058D
// FUNCTION: fn_01098
template <>
InfoHash::_Hash(const key_compare& _Parg, const allocator_type& _Al)
    : _Traitsobj(_Parg), _List(_Al), _Vec(static_cast<_Aliter>(_Al)) {
  _Max_bucket_size() = _Bucket_size;
  _Init();
}

// OFFSET: 0x00421503
// FUNCTION: fn_01140
template <>
void allocator<InfoNode>::deallocate(InfoNode* _Ptr, size_t _Count) {
  _Deallocate<_New_alignof<InfoNode> >(_Ptr, sizeof(InfoNode) * _Count);
}

// OFFSET: 0x0042134C
// FUNCTION: fn_01132
template <>
InfoNode* InfoListBuy::_Buynode0(InfoNode* _Next, InfoNode* _Prev) {
  InfoNode* _Pnode = _Getal().allocate(1);
  if (_Next == nullptr) {
    _Next = _Pnode;
    _Prev = _Pnode;
  }
  _Alnode& _Al = _Getal();
  _TRY_BEGIN
  _Alnode_traits::construct(_Al, _STD addressof(_Pnode->_Next), _Next);
  _Alnode_traits::construct(_Al, _STD addressof(_Pnode->_Prev), _Prev);
  _CATCH_ALL
  _Al.deallocate(_Pnode, 1);
  _RERAISE;
  _CATCH_END
  return (_Pnode);
}

// OFFSET: 0x00421400
// FUNCTION: fn_01135
template <>
void InfoListBuy::_Freenode(InfoNode* _Pnode) {
  _Alnode& _Al = this->_Getal();
  _Alnode_traits::destroy(_Al, _STD addressof(_Pnode->_Myval));
  InfoNode::_Freenode0(_Al, _Pnode);
}

// OFFSET: 0x00421421
// FUNCTION: fn_01136
template <>
void InfoList::_Incsize(size_type _Count) {
  if (max_size() - this->_Mysize() - 1 < _Count)
    _Xlength_error("list<T> too long");
  this->_Mysize() += _Count;
}

// OFFSET: 0x00421551
// FUNCTION: fn_01142
template <>
InfoList::iterator InfoList::erase(const_iterator _Where) {
  InfoNode* _Pnode = _Unlinknode(_Where++);
  this->_Freenode(_Pnode);
  return (_Make_iter(_Where));
}

// OFFSET: 0x004214AB
// FUNCTION: fn_01139
template <>
void InfoList::clear() noexcept {
  InfoNode* _Pnode = this->_Myhead()->_Next;
  this->_Myhead()->_Next = this->_Myhead();
  this->_Myhead()->_Prev = this->_Myhead();
  this->_Mysize() = 0;
  for (InfoNode* _Pnext; _Pnode != this->_Myhead(); _Pnode = _Pnext) {
    _Pnext = _Pnode->_Next;
    this->_Freenode(_Pnode);
  }
}

// OFFSET: 0x0042144C
// FUNCTION: fn_01137
template <>
void InfoHash::_Reinsert() {
  _Unchecked_iterator _Last = _Unchecked_end();
  if (_Unchecked_begin() != _Last)
    for (--_Last;;) {
      _Unchecked_iterator _First = _Unchecked_begin();
      bool _Done = _First == _Last;
      _Insert(*_First, _First);
      if (_Done)
        break;
    }
}

// OFFSET: 0x0042151B
// FUNCTION: fn_01141
template <>
InfoHash::iterator InfoHash::erase(const_iterator _Plist) {
  size_type _Bucket = _Hashval(_Plist->first);
  _Erase_bucket(_Make_iter(_Plist), _Bucket);
  return (_List.erase(_Plist));
}

// OFFSET: 0x004213E9
// FUNCTION: fn_01134
template <>
void InfoHash::_Destroy_if_node(_Unchecked_iterator _Plist) {
  _List.erase(_Make_iter(_Plist));
}
}

namespace stdext {
// OFFSET: 0x00420618
// FUNCTION: fn_01100
template <>
hash_map<std::string, CMemorialDungeonConfig::CInfo>::hash_map() : _Mybase(key_compare(), allocator_type()) {
}
}


extern "C" {
typedef int (*lua_CFunction)(lua_State* L);

int luaL_loadfile(lua_State* L, const char* filename);
void luaL_openlibs(lua_State* L);
void lua_getfield(lua_State* L, int index, const char* name);
int lua_isnumber(lua_State* L, int index);
int lua_isstring(lua_State* L, int index);
int lua_pcall(lua_State* L, int argumentCount, int resultCount, int errorFunction);
void lua_pushboolean(lua_State* L, int value);
void lua_pushcclosure(lua_State* L, lua_CFunction function, int upvalueCount);
void lua_pushstring(lua_State* L, const char* string);
void lua_setfield(lua_State* L, int index, const char* name);
int lua_toboolean(lua_State* L, int index);
const char* lua_tolstring(lua_State* L, int index, size_t* length);
double lua_tonumber(lua_State* L, int index);
}

enum { LUA_GLOBALSINDEX = -10002 };

// GLOBAL: gl_00064
CMemorialDungeonConfig* CMemorialDungeonConfig::m_cpSelf = NULL;

// GLOBAL: gl_00227
const char* g_memorialDungeonConfigFile = "MemorialDungeonConfig.lua";

// OFFSET: 0x004206E5
// FUNCTION: fn_01103
CMemorialDungeonConfig::CMemorialDungeonConfig() {
  m_bOK = true;
}

// OFFSET: 0x00420751
// FUNCTION: fn_01105
CMemorialDungeonConfig::CEnterMap::CEnterMap() : m_MapName(""), m_X(0), m_Y(0) {
}

// OFFSET: 0x00420783
// FUNCTION: fn_01106
CMemorialDungeonConfig::CMap::CMap(std::string in_MapName, int in_Count) : m_MapName(in_MapName), m_Count(in_Count) {
}

// OFFSET: 0x00420840
// FUNCTION: fn_01108
CMemorialDungeonConfig::CInfo::CInfo(std::string in_Name) : m_Name(in_Name), m_LiveTimeMinute(0), m_LimitNumber(1000) {
}

// OFFSET: 0x004208B8
// FUNCTION: fn_01109
CMemorialDungeonConfig::CInfo::CInfo() {
}

// OFFSET: 0x00420AF5
// FUNCTION: fn_01117
CMemorialDungeonConfig::~CMemorialDungeonConfig() {
}

// OFFSET: 0x00420B3B
// FUNCTION: fn_01118
CMemorialDungeonConfig::CInfo::~CInfo() {
}

// OFFSET: 0x00420BAC
// FUNCTION: fn_01119
bool CMemorialDungeonConfig::CreateInstance() {
  if (m_cpSelf != NULL)
    return false;

  m_cpSelf = new (std::nothrow) CMemorialDungeonConfig();
  if (m_cpSelf == NULL)
    return false;

  if (!m_cpSelf->isOK()) {
    delete m_cpSelf;
    m_cpSelf = NULL;
    return false;
  }
  return true;
}

// OFFSET: 0x00420C20
// FUNCTION: fn_01120
void CMemorialDungeonConfig::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}

// OFFSET: 0x00420C45
// FUNCTION: fn_01121
std::pair<bool, CMemorialDungeonConfig::CInfo> CMemorialDungeonConfig::GetInfo(const std::string in_Name) {
  if (in_Name == "")
    return std::make_pair(false, CInfo());

  INFOMAP::iterator itor = m_InfoMap.find(in_Name);
  if (itor == m_InfoMap.end())
    return std::make_pair(false, CInfo());
  return std::make_pair(true, itor->second);
}

// OFFSET: 0x00420D07
// FUNCTION: fn_01122
bool CMemorialDungeonConfig::Init() {
  if (!this->LoadScript())
    return false;
  return true;
}

// OFFSET: 0x00420D12
// FUNCTION: fn_01123
bool CMemorialDungeonConfig::InsertEnterMap(std::string in_Name, std::string in_MapName, int in_X, int in_Y) {
  if (in_Name == "")
    return false;
  if (in_MapName == "")
    return false;
  if (in_X <= 0 || in_Y <= 0)
    return false;

  INFOMAP::iterator itor = m_InfoMap.find(in_Name);
  if (itor == m_InfoMap.end())
    return false;

  itor->second.m_EnterMap.m_MapName = in_MapName;
  itor->second.m_EnterMap.m_X = in_X;
  itor->second.m_EnterMap.m_Y = in_Y;
  return true;
}

// OFFSET: 0x00420DAB
// FUNCTION: fn_01124
bool CMemorialDungeonConfig::InsertLimitNumber(std::string in_Name, int in_LimitNumber) {
  if (in_LimitNumber <= 0)
    return false;
  if (in_Name == "")
    return false;

  INFOMAP::iterator itor = m_InfoMap.find(in_Name);
  if (itor == m_InfoMap.end())
    return false;

  itor->second.m_LimitNumber = in_LimitNumber;
  return true;
}

// OFFSET: 0x00420E09
// FUNCTION: fn_01125
bool CMemorialDungeonConfig::InsertLiveTimeMinute(std::string in_Name, int in_LiveTimeMinute) {
  if (in_Name == "")
    return false;
  if (in_LiveTimeMinute <= 0)
    return false;

  INFOMAP::iterator itor = m_InfoMap.find(in_Name);
  if (itor == m_InfoMap.end())
    return false;

  itor->second.m_LiveTimeMinute = in_LiveTimeMinute;
  return true;
}

// OFFSET: 0x00420E67
// FUNCTION: fn_01126
bool CMemorialDungeonConfig::InsertMap(std::string in_Name, std::string in_MapName, int in_Count) {
  if (in_Name == "")
    return false;
  if (in_MapName == "")
    return false;
  if (in_Count <= 0)
    return false;

  INFOMAP::iterator itor = m_InfoMap.find(in_Name);
  if (itor == m_InfoMap.end())
    return false;

  itor->second.m_MapList.push_back(CMap(in_MapName, in_Count));
  return true;
}

// OFFSET: 0x00420F2A
// FUNCTION: fn_01127
bool CMemorialDungeonConfig::InsertPlaceWithMap(std::string in_Name, std::string in_MapName) {
  if (in_Name == "")
    return false;
  if (in_MapName == "")
    return false;

  INFOMAP::iterator itor = m_InfoMap.find(in_Name);
  if (itor == m_InfoMap.end())
    return false;

  itor->second.m_PlaceMapName = in_MapName;
  return true;
}

// OFFSET: 0x00420FA7
// FUNCTION: fn_01128
bool CMemorialDungeonConfig::LoadScript() {
  NLuaState lua;
  if (!lua.m_bOK)
    return false;

  luaL_openlibs(lua.m_pLuaState);
  lua_pushcclosure(lua.m_pLuaState, LuaSetBaseConfig, 0);
  lua_setfield(lua.m_pLuaState, LUA_GLOBALSINDEX, "SetBaseConfig");
  lua_pushcclosure(lua.m_pLuaState, LuaRegisterMemorialDungeon, 0);
  lua_setfield(lua.m_pLuaState, LUA_GLOBALSINDEX, "RegisterMemorialDungeon");
  lua_pushcclosure(lua.m_pLuaState, LuaInsertMDMap, 0);
  lua_setfield(lua.m_pLuaState, LUA_GLOBALSINDEX, "InsertMDMap");
  lua_pushcclosure(lua.m_pLuaState, LuaInsertMDLiveTimeMinute, 0);
  lua_setfield(lua.m_pLuaState, LUA_GLOBALSINDEX, "InsertMDLiveTimeMinute");
  lua_pushcclosure(lua.m_pLuaState, LuaInsertMDEnterMap, 0);
  lua_setfield(lua.m_pLuaState, LUA_GLOBALSINDEX, "InsertMDEnterMap");
  lua_pushcclosure(lua.m_pLuaState, LuaInsertMDPlaceWithMap, 0);
  lua_setfield(lua.m_pLuaState, LUA_GLOBALSINDEX, "InsertMDPlaceWithMap");
  lua_pushcclosure(lua.m_pLuaState, LuaInsertMDLimitNumber, 0);
  lua_setfield(lua.m_pLuaState, LUA_GLOBALSINDEX, "InsertMDLimitNumber");

  if (luaL_loadfile(lua.m_pLuaState, g_memorialDungeonConfigFile)) {
    MessageBoxA(NULL, lua_tolstring(lua.m_pLuaState, -1, NULL), "CMemorialDungeonConfig", MB_OK);
    return false;
  }

  if (lua_pcall(lua.m_pLuaState, 0, 0, 0)) {
    MessageBoxA(NULL, lua_tolstring(lua.m_pLuaState, -1, NULL), "CMemorialDungeonConfig", MB_OK);
    return false;
  }

  lua_getfield(lua.m_pLuaState, LUA_GLOBALSINDEX, "main");
  if (lua_pcall(lua.m_pLuaState, 0, 2, 0)) {
    MessageBoxA(NULL, lua_tolstring(lua.m_pLuaState, -1, NULL), "CMemorialDungeonConfig", MB_OK);
    return false;
  }

  if (!lua_isstring(lua.m_pLuaState, -1)) {
    MessageBoxA(NULL, "second return value is not string...", "CMemorialDungeonConfig", MB_OK);
    return false;
  }

  if (!lua_toboolean(lua.m_pLuaState, -2)) {
    std::string message = std::string("error found :") + std::string(lua_tolstring(lua.m_pLuaState, -1, NULL));
    MessageBoxA(NULL, message.c_str(), "CMemorialDungeonConfig", MB_OK);
    return false;
  }

  return true;
}

// OFFSET: 0x004211C5
// FUNCTION: fn_01129
std::string CMemorialDungeonConfig::FormatString(const char* in_pFmt, ...) {
  char buffer[2048 + 1];
  memset(buffer, 0, sizeof(buffer));
  va_list ap;
  va_start(ap, in_pFmt);
  _vsnprintf_s(buffer, sizeof(buffer), _TRUNCATE, in_pFmt, ap);
  va_end(ap);
  return std::string(buffer);
}

// OFFSET: 0x00421235
// FUNCTION: fn_01130
bool CMemorialDungeonConfig::Register(std::string in_Name) {
  if (in_Name == "")
    return false;

  INFOMAP::iterator itor = m_InfoMap.find(in_Name);
  if (itor != m_InfoMap.end())
    return false;

  m_InfoMap.insert(INFOMAP::value_type(in_Name, CInfo(in_Name)));
  return true;
}

// OFFSET: 0x00421307
// FUNCTION: fn_01131
bool CMemorialDungeonConfig::SetBaseConfig(int in_unknown_0028, int in_unknown_002C, int in_Timeout, int in_unknown_0034, int in_unknown_0038) {
  if (in_unknown_0028 <= 0 || in_unknown_002C <= 0 || in_Timeout <= 0 || in_unknown_0034 <= 0 || in_unknown_0038 <= 0)
    return false;

  unknown_0028 = in_unknown_0028;
  unknown_002C = in_unknown_002C;
  m_Timeout = in_Timeout;
  unknown_0034 = in_unknown_0034;
  unknown_0038 = 0 < in_unknown_0038;
  return true;
}

// OFFSET: 0x00421588
// FUNCTION: fn_01143
int CMemorialDungeonConfig::LuaInsertMDEnterMap(lua_State* L) {
  if (!lua_isstring(L, -4)) {
    lua_pushboolean(L, false);
    lua_pushstring(L, FormatString("argument 1st is must string").c_str());
    return 2;
  }
  if (!lua_isstring(L, -3)) {
    lua_pushboolean(L, false);
    lua_pushstring(L, FormatString("argument 2nd is must string").c_str());
    return 2;
  }
  if (!lua_isnumber(L, -2)) {
    lua_pushboolean(L, false);
    lua_pushstring(L, FormatString("argument 3rd is must number").c_str());
    return 2;
  }
  if (!lua_isnumber(L, -1)) {
    lua_pushboolean(L, false);
    lua_pushstring(L, FormatString("argument 4th is must number").c_str());
    return 2;
  }

  std::string name = lua_tolstring(L, -4, NULL);
  std::string mapName = lua_tolstring(L, -3, NULL);
  int x = static_cast<int>(lua_tonumber(L, -2));
  int y = static_cast<int>(lua_tonumber(L, -1));
  if (GetObj()->InsertEnterMap(name, mapName, x, y) == true) {
    lua_pushboolean(L, true);
    lua_pushstring(L, FormatString("good").c_str());
  } else {
    lua_pushboolean(L, false);
    lua_pushstring(L, FormatString("insert failed").c_str());
  }
  return 2;
}

// OFFSET: 0x004217AE
// FUNCTION: fn_01144
int CMemorialDungeonConfig::LuaInsertMDLimitNumber(lua_State* L) {
  if (!lua_isstring(L, -2)) {
    lua_pushboolean(L, false);
    lua_pushstring(L, FormatString("argument 1st is must string").c_str());
    return 2;
  }
  if (!lua_isnumber(L, -1)) {
    lua_pushboolean(L, false);
    lua_pushstring(L, FormatString("argument 2nd is must number").c_str());
    return 2;
  }

  std::string name = lua_tolstring(L, -2, NULL);
  int limitNumber = static_cast<int>(lua_tonumber(L, -1));
  if (GetObj()->InsertLimitNumber(name, limitNumber) == true) {
    lua_pushboolean(L, true);
    lua_pushstring(L, FormatString("good").c_str());
  } else {
    lua_pushboolean(L, false);
    lua_pushstring(L, FormatString("InsertMDLimitNumber failed").c_str());
  }
  return 2;
}

// OFFSET: 0x00421900
// FUNCTION: fn_01145
int CMemorialDungeonConfig::LuaInsertMDLiveTimeMinute(lua_State* L) {
  if (!lua_isstring(L, -2)) {
    lua_pushboolean(L, false);
    lua_pushstring(L, FormatString("argument 1st is must string").c_str());
    return 2;
  }
  if (!lua_isnumber(L, -1)) {
    lua_pushboolean(L, false);
    lua_pushstring(L, FormatString("argument 2nd is must number").c_str());
    return 2;
  }

  std::string name = lua_tolstring(L, -2, NULL);
  int liveTimeMinute = static_cast<int>(lua_tonumber(L, -1));
  if (GetObj()->InsertLiveTimeMinute(name, liveTimeMinute) == true) {
    lua_pushboolean(L, true);
    lua_pushstring(L, FormatString("good").c_str());
  } else {
    lua_pushboolean(L, false);
    lua_pushstring(L, FormatString("insert failed").c_str());
  }
  return 2;
}

// OFFSET: 0x00421A52
// FUNCTION: fn_01146
int CMemorialDungeonConfig::LuaInsertMDMap(lua_State* L) {
  if (!lua_isstring(L, -3)) {
    lua_pushboolean(L, false);
    lua_pushstring(L, FormatString("argument 1st is must string").c_str());
    return 2;
  }
  if (!lua_isstring(L, -2)) {
    lua_pushboolean(L, false);
    lua_pushstring(L, FormatString("argument 2nd is must string").c_str());
    return 2;
  }
  if (!lua_isnumber(L, -1)) {
    lua_pushboolean(L, false);
    lua_pushstring(L, FormatString("argument 3rd is must number").c_str());
    return 2;
  }

  std::string name = lua_tolstring(L, -3, NULL);
  std::string mapName = lua_tolstring(L, -2, NULL);
  int count = static_cast<int>(lua_tonumber(L, -1));
  if (GetObj()->InsertMap(name, mapName, count) == true) {
    lua_pushboolean(L, true);
    lua_pushstring(L, FormatString("good").c_str());
  } else {
    lua_pushboolean(L, false);
    lua_pushstring(L, FormatString("insert failed").c_str());
  }
  return 2;
}

// OFFSET: 0x00421C34
// FUNCTION: fn_01147
int CMemorialDungeonConfig::LuaInsertMDPlaceWithMap(lua_State* L) {
  if (!lua_isstring(L, -2)) {
    lua_pushboolean(L, false);
    lua_pushstring(L, FormatString("argument 1st is must string").c_str());
    return 2;
  }
  if (!lua_isstring(L, -1)) {
    lua_pushboolean(L, false);
    lua_pushstring(L, FormatString("argument 2nd is must string").c_str());
    return 2;
  }

  std::string name = lua_tolstring(L, -2, NULL);
  std::string mapName = lua_tolstring(L, -1, NULL);
  if (GetObj()->InsertPlaceWithMap(name, mapName) == true) {
    lua_pushboolean(L, true);
    lua_pushstring(L, FormatString("good").c_str());
  } else {
    lua_pushboolean(L, false);
    lua_pushstring(L, FormatString("insert failed").c_str());
  }
  return 2;
}

// OFFSET: 0x00421DB3
// FUNCTION: fn_01148
int CMemorialDungeonConfig::LuaRegisterMemorialDungeon(lua_State* L) {
  if (!lua_isstring(L, -1)) {
    lua_pushboolean(L, false);
    lua_pushstring(L, FormatString("argument 1st is must string").c_str());
    return 2;
  }

  std::string name = lua_tolstring(L, -1, NULL);
  if (GetObj()->Register(name) == true) {
    lua_pushboolean(L, true);
    lua_pushstring(L, FormatString("good").c_str());
  } else {
    lua_pushboolean(L, false);
    lua_pushstring(L, FormatString("insert failed").c_str());
  }
  return 2;
}

// OFFSET: 0x00421EC0
// FUNCTION: fn_01149
int CMemorialDungeonConfig::LuaSetBaseConfig(lua_State* L) {
  if (!lua_isnumber(L, -5)) {
    lua_pushboolean(L, false);
    lua_pushstring(L, FormatString("argument 1st is must number").c_str());
    return 2;
  }
  if (!lua_isnumber(L, -4)) {
    lua_pushboolean(L, false);
    lua_pushstring(L, FormatString("argument 2nd is must number").c_str());
    return 2;
  }
  if (!lua_isnumber(L, -3)) {
    lua_pushboolean(L, false);
    lua_pushstring(L, FormatString("argument 3rd is must number").c_str());
    return 2;
  }
  if (!lua_isnumber(L, -2)) {
    lua_pushboolean(L, false);
    lua_pushstring(L, FormatString("argument 4th is must number").c_str());
    return 2;
  }
  if (!lua_isnumber(L, -1)) {
    lua_pushboolean(L, false);
    lua_pushstring(L, FormatString("argument 5th is must number").c_str());
    return 2;
  }

  int unknown_0028 = static_cast<int>(lua_tonumber(L, -5));
  int unknown_002C = static_cast<int>(lua_tonumber(L, -4));
  int timeout = static_cast<int>(lua_tonumber(L, -3));
  int unknown_0034 = static_cast<int>(lua_tonumber(L, -2));
  int unknown_0038 = static_cast<int>(lua_tonumber(L, -1));
  if (GetObj()->SetBaseConfig(unknown_0028, unknown_002C, timeout, unknown_0034, unknown_0038) == true) {
    lua_pushboolean(L, true);
    lua_pushstring(L, FormatString("good").c_str());
  } else {
    lua_pushboolean(L, false);
    lua_pushstring(L, FormatString("insert failed").c_str());
  }
  return 2;
}
