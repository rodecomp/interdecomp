#include <windows.h>
#include <sql.h>
#include <sqlext.h>
#include <string>

#include "RagnarokServer/InterServer/ExpParameter.h"

class NODBCSessionHandler {
public:
  /* 0004 */ bool m_ready;
  /* 0008 */ void* m_session;
  /* 000C */ SQLHSTMT m_statement;

  NODBCSessionHandler(std::string databaseName);
  virtual ~NODBCSessionHandler();

  SQLRETURN fn_01920(SQLUSMALLINT column, SQLSMALLINT targetType, SQLPOINTER value, SQLLEN bufferLength, SQLLEN* indicator);
  SQLRETURN fn_01922(std::string query);
  SQLRETURN fn_01923();
  void fn_02263(const char* file, int line, const char* message);
  void fn_02260();
};

// GLOBAL: gl_00054
const char* g_scriptDSN = "script";

namespace std {
typedef pair<const short, int> GuildExpPair;
typedef _Tree_node<GuildExpPair, void*> GuildExpNode;
typedef _Tmap_traits<short, int, less<short>, allocator<GuildExpPair>, 0> GuildExpTraits;
typedef _Tree_val<_Tree_simple_types<GuildExpPair> > GuildExpTreeVal;

template <>
template <>
GuildExpNode* _Tree_comp_alloc<GuildExpTraits>::_Buynode(piecewise_construct_t&&, tuple<const short&>&&, tuple<>&&);
template <>
template <>
GuildExpNode* _Tree<GuildExpTraits>::_Lbound(const short& _Keyval) const;
template <>
template <>
_Tree_iterator<GuildExpTreeVal> _Tree<GuildExpTraits>::_Insert_hint(
    _Tree_const_iterator<GuildExpTreeVal> _Where, GuildExpPair& _Val, GuildExpNode* _Newnode);
template <>
template <>
pair<_Tree_iterator<GuildExpTreeVal>, bool> _Tree<GuildExpTraits>::_Insert_nohint(
    bool _Leftish, GuildExpPair& _Val, GuildExpNode* _Newnode);

// OFFSET: 0x00418AA5
// FUNCTION: fn_00911
template <>
template <>
GuildExpNode* _Tree_comp_alloc<GuildExpTraits>::_Buynode(piecewise_construct_t&& _Piecewise,
                                                        tuple<const short&>&& _KeyTuple, tuple<>&& _ValueTuple) {
  GuildExpNode* _Pnode = _Buynode0();
  _Pnode->_Color = _Red;
  _Pnode->_Isnil = false;
  _TRY_BEGIN
  _Alnode_traits::construct(_Getal(), addressof(_Pnode->_Myval), _STD forward<piecewise_construct_t>(_Piecewise),
                            _STD forward<tuple<const short&> >(_KeyTuple), _STD forward<tuple<> >(_ValueTuple));
  _CATCH_ALL
  _Freenode0(_Pnode);
  _RERAISE;
  _CATCH_END
  return (_Pnode);
}

// OFFSET: 0x00418D00
// FUNCTION: fn_00914
template <>
template <>
GuildExpNode* _Tree<GuildExpTraits>::_Lbound(const short& _Keyval) const {
  GuildExpNode* _Wherenode = this->_Get_data()._Myhead;
  GuildExpNode* _Pnode = _Wherenode->_Parent;
  while (!_Pnode->_Isnil) {
    if (_Compare(this->_Key(_Pnode), _Keyval)) {
      _Pnode = _Pnode->_Right;
    } else {
      _Wherenode = _Pnode;
      _Pnode = _Pnode->_Left;
    }
  }
  return (_Wherenode);
}

// OFFSET: 0x00418C27
// FUNCTION: fn_00913
template <>
template <>
pair<_Tree_iterator<GuildExpTreeVal>, bool> _Tree<GuildExpTraits>::_Insert_nohint(bool _Leftish, GuildExpPair& _Val,
                                                                                  GuildExpNode* _Newnode) {
  GuildExpTreeVal& _My_data = this->_Get_data();
  _TRY_BEGIN
  GuildExpNode* _Wherenode = _My_data._Myhead;
  GuildExpNode* _Trynode = _Wherenode->_Parent;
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
  _Tree_iterator<GuildExpTreeVal> _Where = _Tree_iterator<GuildExpTreeVal>(_Wherenode, addressof(_My_data));
  if (!_Addleft) {
  } else if (_Where == begin()) {
    return (pair<_Tree_iterator<GuildExpTreeVal>, bool>(
        _Insert_at(true, _Wherenode, _STD forward<GuildExpPair&>(_Val), _Newnode), true));
  } else {
    --_Where;
  }
  if (_DEBUG_LT_PRED(this->_Getcomp(), this->_Key(_Where._Ptr), this->_Kfn(_Val))) {
    return (pair<_Tree_iterator<GuildExpTreeVal>, bool>(
        _Insert_at(_Addleft, _Wherenode, _STD forward<GuildExpPair&>(_Val), _Newnode), true));
  } else {
    _Destroy_if_node(_Newnode);
    return (pair<_Tree_iterator<GuildExpTreeVal>, bool>(_Where, false));
  }
  _CATCH_ALL
  _Destroy_if_node(_Newnode);
  _RERAISE;
  _CATCH_END
}

// OFFSET: 0x00418AFC
// FUNCTION: fn_00912
template <>
template <>
_Tree_iterator<GuildExpTreeVal> _Tree<GuildExpTraits>::_Insert_hint(
    _Tree_const_iterator<GuildExpTreeVal> _Where, GuildExpPair& _Val, GuildExpNode* _Newnode) {
  _Tree_const_iterator<GuildExpTreeVal> _Next;
  bool _Leftish = false;
  GuildExpTreeVal& _My_data = this->_Get_data();
  _TRY_BEGIN
  if (size() == 0) {
    return (_Insert_at(true, _My_data._Myhead, _STD forward<GuildExpPair&>(_Val), _Newnode));
  } else {
    if (_Where == begin()) {
      if (_DEBUG_LT_PRED(this->_Getcomp(), this->_Kfn(_Val), this->_Key(_Where._Ptr))) {
        return (_Insert_at(true, _Where._Ptr, _STD forward<GuildExpPair&>(_Val), _Newnode));
      }
    } else if (_Where == end()) {
      if (_DEBUG_LT_PRED(this->_Getcomp(), this->_Key(_My_data._Rmost()), this->_Kfn(_Val))) {
        return (_Insert_at(false, _My_data._Rmost(), _STD forward<GuildExpPair&>(_Val), _Newnode));
      }
    } else if (_DEBUG_LT_PRED(this->_Getcomp(), this->_Kfn(_Val), this->_Key(_Where._Ptr)) &&
               _DEBUG_LT_PRED(this->_Getcomp(), this->_Key((--(_Next = _Where))._Ptr), this->_Kfn(_Val))) {
      if (_Next._Ptr->_Right->_Isnil) {
        return (_Insert_at(false, _Next._Ptr, _STD forward<GuildExpPair&>(_Val), _Newnode));
      } else {
        return (_Insert_at(true, _Where._Ptr, _STD forward<GuildExpPair&>(_Val), _Newnode));
      }
    } else if (_DEBUG_LT_PRED(this->_Getcomp(), this->_Key(_Where._Ptr), this->_Kfn(_Val)) &&
               (++(_Next = _Where) == end() ||
                _DEBUG_LT_PRED(this->_Getcomp(), this->_Kfn(_Val), this->_Key(_Next._Ptr)))) {
      if (_Where._Ptr->_Right->_Isnil) {
        return (_Insert_at(false, _Where._Ptr, _STD forward<GuildExpPair&>(_Val), _Newnode));
      } else {
        return (_Insert_at(true, _Next._Ptr, _STD forward<GuildExpPair&>(_Val), _Newnode));
      }
    }
  }
  _CATCH_ALL
  _Destroy_if_node(_Newnode);
  _RERAISE;
  _CATCH_END
  return (_Insert_nohint(_Leftish, _STD forward<GuildExpPair&>(_Val), _Newnode).first);
}

// OFFSET: 0x00418F96
// FUNCTION: fn_00921
template <>
_Tree_iterator<GuildExpTreeVal> _Tree<GuildExpTraits>::find(const short& _Keyval) {
  _Tree_iterator<GuildExpTreeVal> _Where = lower_bound(_Keyval);
  return (_Where == end() || _DEBUG_LT_PRED(this->_Getcomp(), _Keyval, this->_Key(_Where._Ptr)) ? end() : _Where);
}

// OFFSET: 0x00418D2F
// FUNCTION: fn_00915
template <>
template <>
pair<_Tree_iterator<GuildExpTreeVal>, bool> map<short, int>::_Try_emplace(const short& _Keyval) {
  _Tree_iterator<GuildExpTreeVal> _Where = _Mybase::lower_bound(_Keyval);
  if (_Where == _Mybase::end() || _DEBUG_LT_PRED(_Mybase::_Getcomp(), _Keyval, _Mybase::_Key(_Where._Ptr)))
    return (pair<_Tree_iterator<GuildExpTreeVal>, bool>(
        _Mybase::emplace_hint(_Where, piecewise_construct, _STD forward_as_tuple(_Keyval), _STD forward_as_tuple()),
        true));
  else
    return (pair<_Tree_iterator<GuildExpTreeVal>, bool>(_Where, false));
}

}

// OFFSET: 0x00418D96
// FUNCTION: fn_00916
CExpParameter::CExpParameter() {
}

// OFFSET: 0x00418DC1
// FUNCTION: fn_00917
CExpParameter::~CExpParameter() {
}

// OFFSET: 0x00418E2F
// FUNCTION: fn_00919
void CExpParameter::LoadGuildExp() {
  NODBCSessionHandler session(g_scriptDSN);

  SQLRETURN result = session.fn_01922("{call GetGuildexp}");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    if (SQL_NO_DATA != result) {
      session.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\expparameter.cpp", 51, NULL);
      session.fn_02260();
    }
    return;
  }

  short level;
  int exp;
  SQLLEN indicator = 0;
  session.fn_01920(1, SQL_C_SSHORT, &level, 0, &indicator);
  session.fn_01920(2, SQL_C_SLONG, &exp, 0, &indicator);

  int count = 0;
  SQLRETURN ret;
  while (SQL_NO_DATA != (ret = session.fn_01923())) {
    if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
      session.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\expparameter.cpp", 70, NULL);
      session.fn_02260();
      return;
    }
    m_guildExpTable[level] = exp;
    if (++count > 100) {
      break;
    }
  }
}

// OFFSET: 0x00418F51
// FUNCTION: fn_00920
int CExpParameter::GetGuildNextExp(short level) {
  if (level >= 99) {
    return 99999999;
  }

  std::map<short, int>::const_iterator iter = this->m_guildExpTable.find(level + 1);
  if (iter != this->m_guildExpTable.end()) {
    return iter->second;
  }
  return 0;
}

// OFFSET: 0x00418F91
// FUNCTION: fn_04779
void CExpParameter::Init() {
  LoadGuildExp();
}
