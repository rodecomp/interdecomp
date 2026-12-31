#define _NO_CRT_STDIO_INLINE
#include <cstdio>
#include <cstring>
#include <new>
#include <map>
#include <string>
#include <windows.h>
#include <sql.h>
#include <sqlext.h>

#include <cstdarg>

#include "RagnarokServer/InterServer/PartyDB.h"

// OFFSET: 0x0040646D
// FUNCTION: fn_00310
inline int _vsnprintf_s_l(char* buffer, size_t bufferCount, size_t maxCount, const char* format, _locale_t locale, va_list argList) {
  int result = __stdio_common_vsnprintf_s(_CRT_INTERNAL_LOCAL_PRINTF_OPTIONS, buffer, bufferCount, maxCount, format, locale, argList);
  return result < 0 ? -1 : result;
}

// OFFSET: 0x0040644E
// FUNCTION: fn_00309
inline int _snprintf_s(char* buffer, size_t bufferCount, size_t maxCount, const char* format, ...) {
  va_list argList;
  va_start(argList, format);
  int result = _vsnprintf_s_l(buffer, bufferCount, maxCount, format, NULL, argList);
  va_end(argList);
  return result;
}

class NODBCSessionHandler {
public:
  /* 0004 */ bool m_isReady;
  /* 0008 */ void* m_session;
  /* 000C */ SQLHSTMT m_statement;

  virtual ~NODBCSessionHandler();

  NODBCSessionHandler(std::string dsn);
  void fn_02260();
  void fn_02263(const char* file, int line, const char* message);
  SQLRETURN fn_01920(SQLUSMALLINT column, SQLSMALLINT targetType, SQLPOINTER value, SQLLEN bufferLength, SQLLEN* indicator);
  SQLRETURN fn_01921(SQLUSMALLINT parameter, SQLSMALLINT inputOutputType, SQLSMALLINT valueType, SQLSMALLINT parameterType, SQLULEN columnSize,
                     SQLSMALLINT decimalDigits, SQLPOINTER value, SQLLEN bufferLength, SQLLEN* indicator);
  SQLRETURN fn_01922(std::string query);
  SQLRETURN fn_01923();
};

struct PartyOption {
  /* 0000 */ unsigned int itemPickupRule : 1;
  /* 0000 */ unsigned int itemDivideRule : 1;
  /* 0000 */ unsigned int expOption : 2;
};

// GLOBAL: gl_00010
const char* g_characterDSN = "character";
// GLOBAL: gl_00244
CPartyDB* CPartyDB::m_cpSelf = NULL;

// OFFSET: 0x00409F54
// FUNCTION: fn_00464
CPartyDB::CPartyDB() {
}

// OFFSET: 0x00409F5D
// FUNCTION: fn_00465
CPartyDB::~CPartyDB() {
}

// OFFSET: 0x00409F86
// FUNCTION: fn_00467
bool CPartyDB::CreateInstance() {
  if (m_cpSelf != NULL)
    return false;

  m_cpSelf = new (std::nothrow) CPartyDB();
  return m_cpSelf != NULL;
}

// OFFSET: 0x00409FD4
// FUNCTION: fn_00468
void CPartyDB::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}

// OFFSET: 0x00409FEC
// FUNCTION: fn_00469
int CPartyDB::GetGroupID(const char* groupName) {
  NODBCSessionHandler handler(g_characterDSN);
  SQLLEN nameIndicator = SQL_NTS;
  char name[24];
  memcpy(name, groupName, sizeof(name));
  handler.fn_01921(1, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, sizeof(name), 0, name, 0, &nameIndicator);

  SQLRETURN result = handler.fn_01922("{call GetGroupID(?)}");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    if (SQL_NO_DATA != result) {
      handler.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\partydb.cpp", 357, nullptr);
      handler.fn_02260();
    }
    return 0;
  }

  int groupId = 0;
  SQLLEN indicator = 0;
  handler.fn_01920(1, SQL_C_SLONG, &groupId, 0, &indicator);

  result = handler.fn_01923();
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    if (SQL_NO_DATA != result) {
      handler.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\partydb.cpp", 371, nullptr);
      handler.fn_02260();
    }
    return 0;
  }

  return groupId;
}

// OFFSET: 0x0040A103
// FUNCTION: fn_00470
void CPartyDB::GetGroupInfo(unsigned long groupId, char* groupName, unsigned char* itemPickupRule, unsigned char* itemDivideRule, unsigned int* expOption) {
  groupName[0] = '\0';

  NODBCSessionHandler handler(g_characterDSN);
  SQLLEN indicator = 0;
  handler.fn_01921(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &groupId, 0, &indicator);

  SQLRETURN result = handler.fn_01922("{call GetGroupInfo(?)}");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    if (SQL_NO_DATA != result) {
      handler.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\partydb.cpp", 587, nullptr);
      handler.fn_02260();
    }
    return;
  }

  PartyOption option = {0};
  SQLLEN nameIndicator = SQL_NTS;
  handler.fn_01920(1, SQL_C_CHAR, groupName, 24, &nameIndicator);
  handler.fn_01920(2, SQL_C_SLONG, &option, 0, &indicator);

  result = handler.fn_01923();
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    if (SQL_NO_DATA != result) {
      handler.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\partydb.cpp", 604, nullptr);
      handler.fn_02260();
    }
    return;
  }

  *itemPickupRule = option.itemPickupRule;
  *itemDivideRule = option.itemDivideRule;
  *expOption = option.expOption;
}

// OFFSET: 0x0040A24A
// FUNCTION: fn_00471
int CPartyDB::GetGroupMembers(unsigned long groupId, PartyMemberRecord* members, int maxCount) {
  NODBCSessionHandler handler(g_characterDSN);
  SQLLEN indicator = 0;
  handler.fn_01921(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &groupId, 0, &indicator);

  SQLRETURN result = handler.fn_01922("{call GetGroupMembers2(?)}");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    if (SQL_NO_DATA != result) {
      handler.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\partydb.cpp", 801, nullptr);
      handler.fn_02260();
    }
    return 0;
  }

  PartyMemberRecord record;
  SQLLEN nameIndicator = SQL_NTS;
  handler.fn_01920(1, SQL_C_SLONG, &record.GID, 0, &indicator);
  handler.fn_01920(2, SQL_C_SLONG, &record.AID, 0, &indicator);
  handler.fn_01920(3, SQL_C_CHAR, record.name, sizeof(record.name), &nameIndicator);
  handler.fn_01920(4, SQL_C_SLONG, &record.field_0008, 0, &indicator);
  handler.fn_01920(5, SQL_C_SLONG, &record.role, 0, &indicator);
  handler.fn_01920(6, SQL_C_SSHORT, &record.job, 0, &indicator);
  handler.fn_01920(7, SQL_C_SSHORT, &record.level, 0, &indicator);

  int count = 0;
  while (true) {
    SQLRETURN fetchResult = handler.fn_01923();
    if (SQL_NO_DATA == fetchResult) {
      break;
    }

    if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
      handler.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\partydb.cpp", 827, nullptr);
      handler.fn_02260();
      return 0;
    }

    if (count >= maxCount) {
      break;
    }

    ++count;
    members[count - 1] = record;
  }

  return count;
}

// OFFSET: 0x0040A421
// FUNCTION: fn_00472
void CPartyDB::GetGroupName(unsigned long groupId, char* groupName) {
  groupName[0] = '\0';

  NODBCSessionHandler handler(g_characterDSN);
  SQLLEN indicator = 0;
  handler.fn_01921(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &groupId, 0, &indicator);

  SQLRETURN result = handler.fn_01922("{call GetGroupName(?)}");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    if (SQL_NO_DATA != result) {
      handler.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\partydb.cpp", 511, nullptr);
      handler.fn_02260();
    }
    return;
  }

  SQLLEN nameIndicator = SQL_NTS;
  handler.fn_01920(1, SQL_C_CHAR, groupName, 24, &nameIndicator);

  result = handler.fn_01923();
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    if (SQL_NO_DATA != result) {
      handler.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\partydb.cpp", 524, nullptr);
      handler.fn_02260();
    }
    return;
  }
}

// OFFSET: 0x0040A522
// FUNCTION: fn_00473
int CPartyDB::InsertGroup(unsigned long accountId, unsigned long characterId, const char* groupName, unsigned char itemPickupRule,
                          unsigned char itemDivideRule) {
  if (GetMember(characterId) != 0) {
    return 2;
  }

  NODBCSessionHandler handler(g_characterDSN);
  SQLLEN indicator = 0;
  SQLLEN returnIndicator = 0;
  SQLLEN nameIndicator = SQL_NTS;
  int option = (itemPickupRule & 1) | ((itemDivideRule & 1) << 1);
  char name[25] = {0};
  _snprintf_s(name, sizeof(name), _TRUNCATE, "%s", groupName);
  int returnValue = 0;
  handler.fn_01921(1, SQL_PARAM_OUTPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, &returnValue, 0, &returnIndicator);
  handler.fn_01921(2, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, sizeof(name), 0, name, 0, &nameIndicator);
  handler.fn_01921(3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &option, 0, &indicator);

  SQLRETURN result = handler.fn_01922("{ ? = call usp_party_insert2( ?, ? ) }");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    if (SQL_NO_DATA != result) {
      handler.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\partydb.cpp", 161, nullptr);
      handler.fn_02260();
    }
    return 1;
  }

  return returnValue != 1;
}

// OFFSET: 0x0040A677
// FUNCTION: fn_00474
int CPartyDB::GetMember(unsigned long characterId) {
  NODBCSessionHandler handler(g_characterDSN);
  SQLLEN indicator = 0;
  handler.fn_01921(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &characterId, 0, &indicator);

  SQLRETURN result = handler.fn_01922("{call GetMember(?)}");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    if (SQL_NO_DATA != result) {
      handler.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\partydb.cpp", 433, nullptr);
      handler.fn_02260();
    }
    return 0;
  }

  int groupId = 0;
  handler.fn_01920(1, SQL_C_SLONG, &groupId, 0, &indicator);

  result = handler.fn_01923();
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    if (SQL_NO_DATA != result) {
      handler.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\partydb.cpp", 446, nullptr);
      handler.fn_02260();
    }
    return 0;
  }

  return groupId;
}

namespace std {
struct _Mutex_count_pair {
  /* 0000 */ int _Count;

  _Mutex_count_pair() : _Count(0) {
  }
};
typedef pair<void* const, _Mutex_count_pair> MutexPair;
typedef _Tree_node<MutexPair, void*> MutexNode;
typedef _Tmap_traits<void*, _Mutex_count_pair, less<void*>, allocator<MutexPair>, 0> MutexTraits;
typedef _Tree_val<_Tree_simple_types<MutexPair> > MutexTreeVal;

template <>
template <>
MutexNode* _Tree_comp_alloc<MutexTraits>::_Buynode(const piecewise_construct_t&, tuple<void* const&>&&, tuple<>&&);
template <>
template <>
_Tree_iterator<MutexTreeVal> _Tree<MutexTraits>::_Insert_at(bool _Addleft, MutexNode* _Wherenode, MutexPair& _Val,
                                                            MutexNode* _Newnode);
template <>
template <>
_Tree_iterator<MutexTreeVal> _Tree<MutexTraits>::_Insert_hint(_Tree_const_iterator<MutexTreeVal> _Where,
                                                              MutexPair& _Val, MutexNode* _Newnode);

// OFFSET: 0x0040A775
// FUNCTION: fn_00475
template <>
template <>
MutexNode* _Tree_comp_alloc<MutexTraits>::_Buynode(const piecewise_construct_t& _Piecewise,
                                                  tuple<void* const&>&& _KeyTuple, tuple<>&& _ValueTuple) {
  MutexNode* _Pnode = _Buynode0();
  _Pnode->_Color = _Red;
  _Pnode->_Isnil = false;
  _TRY_BEGIN
  _Alnode_traits::construct(_Getal(), addressof(_Pnode->_Myval), _STD forward<const piecewise_construct_t&>(_Piecewise),
                            _STD forward<tuple<void* const&> >(_KeyTuple), _STD forward<tuple<> >(_ValueTuple));
  _CATCH_ALL
  _Freenode0(_Pnode);
  _RERAISE;
  _CATCH_END
  return (_Pnode);
}

// OFFSET: 0x0040A7CA
// FUNCTION: fn_00476
template <>
template <>
_Tree_iterator<MutexTreeVal> _Tree<MutexTraits>::_Insert_at(bool _Addleft, MutexNode* _Wherenode, MutexPair& _Val,
                                                            MutexNode* _Newnode) {
  MutexTreeVal& _My_data = this->_Get_data();
  if (max_size() - 1 <= _My_data._Mysize) {
    _Destroy_if_node(_Newnode);
    _Xlength_error("map/set<T> too long");
  }
  _Newnode = _Buy_if_not_node(_Newnode, _STD forward<MutexPair&>(_Val));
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
  for (MutexNode* _Pnode = _Newnode; _Pnode->_Parent->_Color == this->_Red;) {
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
  return (_Tree_iterator<MutexTreeVal>(_Newnode, addressof(_My_data)));
}

// OFFSET: 0x0040A8EF
// FUNCTION: fn_00477
template <>
template <>
_Tree_iterator<MutexTreeVal> _Tree<MutexTraits>::_Insert_hint(_Tree_const_iterator<MutexTreeVal> _Where,
                                                              MutexPair& _Val, MutexNode* _Newnode) {
  _Tree_const_iterator<MutexTreeVal> _Next;
  bool _Leftish = false;
  MutexTreeVal& _My_data = this->_Get_data();
  _TRY_BEGIN
  if (size() == 0) {
    return (_Insert_at(true, _My_data._Myhead, _STD forward<MutexPair&>(_Val), _Newnode));
  } else if (_Where == begin()) {
    if (_DEBUG_LT_PRED(this->_Getcomp(), this->_Kfn(_Val), this->_Key(_Where._Ptr))) {
      return (_Insert_at(true, _Where._Ptr, _STD forward<MutexPair&>(_Val), _Newnode));
    }
  } else if (_Where == end()) {
    if (_DEBUG_LT_PRED(this->_Getcomp(), this->_Key(_My_data._Rmost()), this->_Kfn(_Val))) {
      return (_Insert_at(false, _My_data._Rmost(), _STD forward<MutexPair&>(_Val), _Newnode));
    }
  } else if (_DEBUG_LT_PRED(this->_Getcomp(), this->_Kfn(_Val), this->_Key(_Where._Ptr)) &&
             _DEBUG_LT_PRED(this->_Getcomp(), this->_Key((--(_Next = _Where))._Ptr), this->_Kfn(_Val))) {
    if (_Next._Ptr->_Right->_Isnil) {
      return (_Insert_at(false, _Next._Ptr, _STD forward<MutexPair&>(_Val), _Newnode));
    } else {
      return (_Insert_at(true, _Where._Ptr, _STD forward<MutexPair&>(_Val), _Newnode));
    }
  } else if (_DEBUG_LT_PRED(this->_Getcomp(), this->_Key(_Where._Ptr), this->_Kfn(_Val)) &&
             (++(_Next = _Where) == end() || _DEBUG_LT_PRED(this->_Getcomp(), this->_Kfn(_Val), this->_Key(_Next._Ptr)))) {
    if (_Where._Ptr->_Right->_Isnil) {
      return (_Insert_at(false, _Where._Ptr, _STD forward<MutexPair&>(_Val), _Newnode));
    } else {
      return (_Insert_at(true, _Next._Ptr, _STD forward<MutexPair&>(_Val), _Newnode));
    }
  }
  _CATCH_ALL
  _Destroy_if_node(_Newnode);
  _RERAISE;
  _CATCH_END
  return (_Insert_nohint(_Leftish, _STD forward<MutexPair&>(_Val), _Newnode).first);
}

// OFFSET: 0x0040AAD2
// FUNCTION: fn_00479
template <>
template <>
pair<_Tree_iterator<MutexTreeVal>, bool> map<void*, _Mutex_count_pair>::_Try_emplace(void* const& _Keyval) {
  _Tree_iterator<MutexTreeVal> _Where = _Mybase::lower_bound(_Keyval);
  if (_Where == _Mybase::end() || _DEBUG_LT_PRED(_Mybase::_Getcomp(), _Keyval, _Mybase::_Key(_Where._Ptr)))
    return (pair<_Tree_iterator<MutexTreeVal>, bool>(
        _Mybase::emplace_hint(_Where, piecewise_construct, _STD forward_as_tuple(_Keyval), _STD forward_as_tuple()),
        true));
  else
    return (pair<_Tree_iterator<MutexTreeVal>, bool>(_Where, false));
}

}
