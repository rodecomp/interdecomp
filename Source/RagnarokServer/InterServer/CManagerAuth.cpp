#include <xstring>
#include <list>
#include <utility>

namespace std {
typedef pair<const basic_string<char>, basic_string<char> > AuthPair;

template <>
template <>
AuthPair::pair(const basic_string<char>& _Val1, const basic_string<char>& _Val2);
template <>
template <>
_List_buy<AuthPair, allocator<AuthPair> >::_List_buy(const allocator<AuthPair>& _Al);
template <>
_List_alloc<_List_base_types<AuthPair, allocator<AuthPair> > >::~_List_alloc() noexcept;
template <>
list<AuthPair>::~list() noexcept;

// OFFSET: 0x0040649E
// FUNCTION: fn_00311
template <>
template <>
AuthPair::pair(const basic_string<char>& _Val1, const basic_string<char>& _Val2) : first(_Val1), second(_Val2) {
}

// OFFSET: 0x004064E1
// FUNCTION: fn_00312
template <>
template <>
_List_buy<AuthPair, allocator<AuthPair> >::_List_buy(const allocator<AuthPair>& _Al)
    : _Mybase(_Al) {
}

template _List_buy<AuthPair, allocator<AuthPair> >::_List_buy(const allocator<AuthPair>& _Al);

// OFFSET: 0x004072F8
// FUNCTION: fn_00350
template <>
inline basic_string<char>& basic_string<char>::append(const basic_string<char>& _Right) {
  auto& _Right_data = _Right._Get_data();
  return (append(_Right_data._Myptr(), _Right_data._Mysize));
}
}

#include "RagnarokServer/InterServer/CManagerAuth.h"
#include <windows.h>
#include <cstddef>
#include <new>
#include <utility>

#include "RagnarokServer/shared/NLuaState.h"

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

namespace std {
typedef pair<const string, string> CMAAccountPair;
typedef stdext::_Hmap_traits<string, string, stdext::hash_compare<string, less<string> >, allocator<CMAAccountPair>, 0>
    CMAAccountTraits;

typedef _List_node<CMAAccountPair, void*> CMAAccountNode;
typedef _List_buy<CMAAccountPair, allocator<CMAAccountPair> > CMAAccountListBuy;
typedef list<CMAAccountPair> CMAAccountList;
typedef _Hash<CMAAccountTraits> CMAAccountHash;

// OFFSET: 0x0040736D
// FUNCTION: fn_00352
template <>
void allocator<CMAAccountNode>::deallocate(CMAAccountNode* _Ptr, size_t _Count) {
  _Deallocate<_New_alignof<CMAAccountNode> >(_Ptr, sizeof(CMAAccountNode) * _Count);
}

// OFFSET: 0x004071C1
// FUNCTION: fn_00343
template <>
CMAAccountNode* CMAAccountListBuy::_Buynode0(CMAAccountNode* _Next, CMAAccountNode* _Prev) {
  CMAAccountNode* _Pnode = _Getal().allocate(1);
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

// OFFSET: 0x00407272
// FUNCTION: fn_00346
template <>
void CMAAccountListBuy::_Freenode(CMAAccountNode* _Pnode) {
  _Alnode& _Al = this->_Getal();
  _Alnode_traits::destroy(_Al, _STD addressof(_Pnode->_Myval));
  CMAAccountNode::_Freenode0(_Al, _Pnode);
}

// OFFSET: 0x00407290
// FUNCTION: fn_00347
template <>
void CMAAccountList::_Incsize(size_type _Count) {
  if (max_size() - this->_Mysize() - 1 < _Count)
    _Xlength_error("list<T> too long");
  this->_Mysize() += _Count;
}

// OFFSET: 0x004073B9
// FUNCTION: fn_00354
template <>
CMAAccountList::iterator CMAAccountList::erase(const_iterator _Where) {
  CMAAccountNode* _Pnode = _Unlinknode(_Where++);
  this->_Freenode(_Pnode);
  return (_Make_iter(_Where));
}

// OFFSET: 0x00407315
// FUNCTION: fn_00351
template <>
void CMAAccountList::clear() noexcept {
  CMAAccountNode* _Pnode = this->_Myhead()->_Next;
  this->_Myhead()->_Next = this->_Myhead();
  this->_Myhead()->_Prev = this->_Myhead();
  this->_Mysize() = 0;
  for (CMAAccountNode* _Pnext; _Pnode != this->_Myhead(); _Pnode = _Pnext) {
    _Pnext = _Pnode->_Next;
    this->_Freenode(_Pnode);
  }
}

template <>
void CMAAccountHash::_Check_size();
template <>
void CMAAccountHash::_Destroy_if_node(_Unchecked_iterator _Plist);
template <>
CMAAccountHash::iterator CMAAccountHash::erase(const_iterator _Plist);

// OFFSET: 0x00406A0A
// FUNCTION: fn_00322
template <>
template <>
CMAAccountHash::iterator CMAAccountHash::erase(CMAAccountHash::iterator _Plist) {
  return erase(const_iterator{_Plist});
}

// OFFSET: 0x00406623
// FUNCTION: fn_00316
template <>
template <>
CMAAccountHash::_Pairib CMAAccountHash::_Insert(CMAAccountPair& _Val, _Unchecked_iterator _Pnode) {
  size_type _Bucket;
  _Unchecked_iterator _Where;
  _TRY_BEGIN
  _Bucket = _Hashval(CMAAccountTraits::_Kfn(_Val));
  _Where = _End(_Bucket);
  while (_Where != _Begin(_Bucket)) {
    if (!_Traitsobj(CMAAccountTraits::_Kfn(_Val), CMAAccountTraits::_Kfn(*--_Where))) {
      if (_Multi || (!CMAAccountTraits::_Standard && _Traitsobj(CMAAccountTraits::_Kfn(*_Where), CMAAccountTraits::_Kfn(_Val)))) {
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

// OFFSET: 0x004072BB
// FUNCTION: fn_00348
template <>
void CMAAccountHash::_Reinsert() {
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

// OFFSET: 0x00407217
// FUNCTION: fn_00344
template <>
void CMAAccountHash::_Check_size() {
  if (max_load_factor() < load_factor()) {
    size_type _Newsize = bucket_count();
    if (_Newsize < 512)
      _Newsize *= 8;
    else if (_Newsize < _Vec.max_size() / 2)
      _Newsize *= 2;
    _Init(_Newsize);
    _Reinsert();
  }
}

// OFFSET: 0x00407383
// FUNCTION: fn_00353
template <>
CMAAccountHash::iterator CMAAccountHash::erase(const_iterator _Plist) {
  size_type _Bucket = _Hashval(_Plist->first);
  _Erase_bucket(_Make_iter(_Plist), _Bucket);
  return (_List.erase(_Plist));
}


// OFFSET: 0x0040725B
// FUNCTION: fn_00345
template <>
void CMAAccountHash::_Destroy_if_node(_Unchecked_iterator _Plist) {
  _List.erase(_Make_iter(_Plist));
}

// OFFSET: 0x00406BA8
// FUNCTION: fn_00329
template <>
_List_alloc<_List_base_types<CMAAccountPair, allocator<CMAAccountPair> > >::~_List_alloc() noexcept {
  _Freeheadnode(_Get_data()._Myhead);
}

// OFFSET: 0x00406C60
// FUNCTION: fn_00332
template <>
list<CMAAccountPair>::~list() noexcept {
  _Tidy();
}

typedef _Hash<CMAAccountTraits> CMAAccountHash;

// OFFSET: 0x004065D0
// FUNCTION: fn_00315
template <>
template <>
CMAAccountNode* CMAAccountListBuy::_Buynode(CMAAccountNode* _Next, CMAAccountNode* _Prev, CMAAccountPair&& _Val) {
  CMAAccountNode* _Pnode = this->_Buynode0(_Next, _Prev);
  _Alnode& _Al = this->_Getal();
  _TRY_BEGIN
  _Alnode_traits::construct(_Al, addressof(_Pnode->_Myval), forward<CMAAccountPair>(_Val));
  _CATCH_ALL
  _Al.deallocate(_Pnode, 1);
  _RERAISE;
  _CATCH_END
  return (_Pnode);
}

// OFFSET: 0x00406851
// FUNCTION: fn_00319
template <>
template <>
void list<CMAAccountPair>::_Insert(_Unchecked_const_iterator _Where, CMAAccountPair&& _Val) {
  const _Nodeptr _Rightnode = _Where._Ptr;
  const _Nodeptr _Leftnode = _Rightnode->_Prev;
  const _Nodeptr _Newnode = this->_Buynode(_Rightnode, _Leftnode, forward<CMAAccountPair>(_Val));
  _Incsize(1);
  _Rightnode->_Prev = _Newnode;
  _Leftnode->_Next = _Newnode;
}

// OFFSET: 0x00406A1F
// FUNCTION: fn_00323
template <>
CMAAccountHash::_Hash(const key_compare& _Parg, const allocator_type& _Al)
    : _Traitsobj(_Parg), _List(_Al), _Vec(static_cast<_Aliter>(_Al)) {
  _Max_bucket_size() = _Bucket_size;
  _Init();
}
}

namespace stdext {
// OFFSET: 0x00406A7D
// FUNCTION: fn_00324
template <>
hash_map<std::string, std::string>::hash_map() : _Mybase(key_compare(), allocator_type()) {
}

}

// OFFSET: 0x00406B21
// FUNCTION: fn_00327
CManagerAuth::CManagerAuth() {
  m_bOK = true;
}

// OFFSET: 0x00406CFD
// FUNCTION: fn_00334
CManagerAuth::~CManagerAuth() {
}

// OFFSET: 0x00406DA2
// FUNCTION: fn_00336
bool CManagerAuth::CreateInstance() {
  if (m_cpSelf != NULL)
    return false;

  m_cpSelf = new (std::nothrow) CManagerAuth();
  if (m_cpSelf == NULL)
    return false;

  if (!m_cpSelf->isOK()) {
    delete m_cpSelf;
    m_cpSelf = NULL;
    return false;
  }

  if (!m_cpSelf->LoadScript()) {
    delete m_cpSelf;
    m_cpSelf = NULL;
    return false;
  }
  return true;
}

// OFFSET: 0x00406E2D
// FUNCTION: fn_00337
void CManagerAuth::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}

// OFFSET: 0x00406E52
// FUNCTION: fn_00338
int CManagerAuth::GetRight(std::string id) {
  if (m_AccountMap.empty() || m_RightMap.empty())
    return -1;

  if (m_AccountMap.end() == m_AccountMap.find(id))
    return -1;

  RIGHTMAP::iterator itor = m_RightMap.find(id);
  if (m_RightMap.end() == itor)
    return -1;
  return itor->second;
}

// OFFSET: 0x00406EBD
// FUNCTION: fn_00339
bool CManagerAuth::InsertAdministratorInfo(std::string id, std::string password) {
  std::pair<ACCOUNTMAP::iterator, bool> result = m_AccountMap.insert(ACCOUNTMAP::value_type(id, password));
  if (!result.second)
    return false;
  return true;
}

// OFFSET: 0x00406F2B
// FUNCTION: fn_00340
bool CManagerAuth::IsAdministrator(std::string id, std::string password) {
  if (m_AccountMap.empty())
    return false;

  ACCOUNTMAP::iterator itor = m_AccountMap.find(id);
  if (m_AccountMap.end() == itor)
    return false;
  if (itor->second.compare(password) != 0)
    return false;
  return true;
}

// OFFSET: 0x00406F91
// FUNCTION: fn_00341
bool CManagerAuth::LoadScript() {
  NLuaState lua;
  if (!lua.m_bOK)
    return false;

  luaL_openlibs(lua.m_pLuaState);
  lua_pushcclosure(lua.m_pLuaState, LuaInsertAdministratorInfo, 0);
  lua_setfield(lua.m_pLuaState, LUA_GLOBALSINDEX, "InsertAdministratorInfo");
  lua_pushcclosure(lua.m_pLuaState, LuaSetFunctionalAccount, 0);
  lua_setfield(lua.m_pLuaState, LUA_GLOBALSINDEX, "SetFunctionalAccount");

  if (luaL_loadfile(lua.m_pLuaState, "AdministratorRightConfig.lua")) {
    MessageBoxA(NULL, lua_tolstring(lua.m_pLuaState, -1, NULL), "CAdministratorRightMgr", MB_OK);
    return false;
  }

  if (lua_pcall(lua.m_pLuaState, 0, 0, 0)) {
    MessageBoxA(NULL, lua_tolstring(lua.m_pLuaState, -1, NULL), "CAdministratorRightMgr", MB_OK);
    return false;
  }

  lua_getfield(lua.m_pLuaState, LUA_GLOBALSINDEX, "main");
  if (lua_pcall(lua.m_pLuaState, 0, 2, 0)) {
    MessageBoxA(NULL, lua_tolstring(lua.m_pLuaState, -1, NULL), "CAdministratorRightMgr", MB_OK);
    return false;
  }

  if (!lua_isstring(lua.m_pLuaState, -1)) {
    MessageBoxA(NULL, "second return value is not string...", "CAdministratorRightMgr", MB_OK);
    return false;
  }

  if (!lua_toboolean(lua.m_pLuaState, -2)) {
    std::string message = std::string("error found unknown item :") + std::string(lua_tolstring(lua.m_pLuaState, -1, NULL));
    MessageBoxA(NULL, message.c_str(), "CAdministratorRightMgr", MB_OK);
    return false;
  }

  return true;
}

// OFFSET: 0x0040711C
// FUNCTION: fn_00342
bool CManagerAuth::SetFunctionalAccount(unsigned int right, std::string id) {
  if (m_AccountMap.end() == m_AccountMap.find(id))
    return false;

  RIGHTMAP::iterator itor = m_RightMap.find(id);
  if (m_RightMap.end() == itor) {
    m_RightMap.insert(RIGHTMAP::value_type(id, right));
  } else {
    switch (right) {
    case RIGHT_1:
    case RIGHT_2:
    case RIGHT_4:
    case RIGHT_8:
      itor->second |= right;
      break;
    }
  }
  return true;
}

// OFFSET: 0x004074B7
// FUNCTION: fn_00356
int CManagerAuth::LuaInsertAdministratorInfo(lua_State* L) {
  if (!lua_isstring(L, -2)) {
    lua_pushboolean(L, false);
    lua_pushstring(L, "1st argument is must string");
    return 2;
  }
  if (!lua_isstring(L, -1)) {
    lua_pushboolean(L, false);
    lua_pushstring(L, "2nd argument is must string");
    return 2;
  }

  std::string id = lua_tolstring(L, -2, NULL);
  std::string password = lua_tolstring(L, -1, NULL);
  if (!GetObj()->InsertAdministratorInfo(id, password)) {
    lua_pushboolean(L, false);
    lua_pushstring(L, std::string("[CAdministratorRightMgr] wrong insert administrator info error.").c_str());
    return 2;
  }

  lua_pushboolean(L, true);
  lua_pushstring(L, std::string("good").c_str());
  return 2;
}

// OFFSET: 0x004075FA
// FUNCTION: fn_00357
int CManagerAuth::LuaSetFunctionalAccount(lua_State* L) {
  if (!lua_isnumber(L, -2)) {
    lua_pushboolean(L, false);
    lua_pushstring(L, "1st argument is must number");
    return 2;
  }
  if (!lua_isstring(L, -1)) {
    lua_pushboolean(L, false);
    lua_pushstring(L, "2nd argument is must string");
    return 2;
  }

  int right = static_cast<int>(lua_tonumber(L, -2));
  std::string id = lua_tolstring(L, -1, NULL);
  if (!GetObj()->SetFunctionalAccount(right, id)) {
    lua_pushboolean(L, false);
    lua_pushstring(L, std::string("[CAdministratorRightMgr] Enter the account was not registered.").c_str());
    return 2;
  }

  lua_pushboolean(L, true);
  lua_pushstring(L, std::string("good").c_str());
  return 2;
}
