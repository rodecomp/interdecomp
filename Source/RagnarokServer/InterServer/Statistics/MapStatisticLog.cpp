#include "RagnarokServer/InterServer/Statistics/MapStatisticLog.h"
#include <cstring>

#include "RagnarokServer/shared/N2System/ODBC/N2ODBCHandler.h"
#include "RagnarokServer/shared/TimeValue.h"

namespace std {
typedef _Tmap_traits<string, int, less<string>, allocator<pair<const string, int> >, false> MapStatisticTraits;
typedef _Tree_node<pair<const string, int>, void*> MapStatisticNode;
typedef _Tree_val<_Tree_simple_types<pair<const string, int> > > MapStatisticTreeVal;

// OFFSET: 0x00435116
// FUNCTION: fn_01781
template <>
void _Tree<MapStatisticTraits>::_Tidy() {
  erase(begin(), end());
}

// OFFSET: 0x00434DA3
// FUNCTION: fn_01774
template <>
template <>
inline MapStatisticNode* _Tree_comp_alloc<MapStatisticTraits>::_Buynode(pair<const string, int>& _Val) {
  MapStatisticNode* _Pnode = _Buynode0();
  _Pnode->_Color = _Red;
  _Pnode->_Isnil = false;
  _TRY_BEGIN
  _Alnode_traits::construct(_Getal(), addressof(_Pnode->_Myval), _STD forward<pair<const string, int>&>(_Val));
  _CATCH_ALL
  _Freenode0(_Pnode);
  _RERAISE;
  _CATCH_END
  return (_Pnode);
}

// OFFSET: 0x00434E50
// FUNCTION: fn_01776
template <>
template <>
inline MapStatisticNode* _Tree<MapStatisticTraits>::_Copy_nodes(MapStatisticNode* _Rootnode, MapStatisticNode* _Wherenode, _Copy_tag _Movefl) {
  MapStatisticNode* _Newroot = this->_Get_data()._Myhead;
  if (!_Rootnode->_Isnil) {
    MapStatisticNode* _Pnode = _Copy_or_move(_Rootnode->_Myval, _Movefl, false_type());
    _Pnode->_Parent = _Wherenode;
    _Pnode->_Color = _Rootnode->_Color;
    if (_Newroot->_Isnil)
      _Newroot = _Pnode;
    _TRY_BEGIN
    _Pnode->_Left = _Copy_nodes(_Rootnode->_Left, _Pnode, _Movefl);
    _Pnode->_Right = _Copy_nodes(_Rootnode->_Right, _Pnode, _Movefl);
    _CATCH_ALL
    _Erase(_Newroot);
    _RERAISE;
    _CATCH_END
  }
  return (_Newroot);
}

// OFFSET: 0x00434DF3
// FUNCTION: fn_01775
template <>
template <>
inline void _Tree<MapStatisticTraits>::_Copy(const _Tree<MapStatisticTraits>& _Right, _Copy_tag _Movefl) {
  MapStatisticTreeVal& _My_data = this->_Get_data();
  _My_data._Root() = _Copy_nodes(_Right._Get_data()._Root(), _My_data._Myhead, _Movefl);
  _My_data._Mysize = _Right.size();
  if (!_My_data._Root()->_Isnil) {
    _My_data._Lmost() = MapStatisticTreeVal::_Min(_My_data._Root());
    _My_data._Rmost() = MapStatisticTreeVal::_Max(_My_data._Root());
  } else {
    _My_data._Lmost() = _My_data._Myhead;
    _My_data._Rmost() = _My_data._Myhead;
  }
}

// OFFSET: 0x00434D4F
// FUNCTION: fn_01773
template <>
template <>
inline _Tree<MapStatisticTraits>::_Tree(const _Tree<MapStatisticTraits>& _Right, _Alnode&& _Al) : _Mybase(_Right.key_comp(), _STD forward<_Alnode>(_Al)) {
  _TRY_BEGIN
  _Copy(_Right, _Copy_tag());
  _CATCH_ALL
  _Tidy();
  _RERAISE;
  _CATCH_END
}
}

// OFFSET: 0x00434EDD
// FUNCTION: fn_01777
CMAPStatisticLog::CMAPStatisticLog(long time, int value000C, const std::map<std::string, int>& value0010)
    : m_time(time), unknown_000C(value000C), unknown_0010(value0010) {
}

// OFFSET: 0x00434F29
// FUNCTION: fn_01778
CMAPStatisticLog::~CMAPStatisticLog() {
}

// OFFSET: 0x00434FA7
// FUNCTION: fn_01780
bool CMAPStatisticLog::Process(N2ODBCCtrl& in_ODBCCtrl) {
  N2ODBCHandler handler(in_ODBCCtrl);
  char mapName[16] = {0};
  int count = 0;
  SQLLEN indicator = 0;
  SQLLEN mapNameIndicator = SQL_NTS;
  SQL_TIMESTAMP_STRUCT timestamp = TimeValue(m_time).fn_02625();
  SQLLEN timeIndicator = sizeof(timestamp);
  handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_TYPE_TIMESTAMP, SQL_TYPE_TIMESTAMP, 22, 0, &timestamp, sizeof(timestamp), &timeIndicator);
  handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, sizeof(mapName), 0, mapName, 0, &mapNameIndicator);
  handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &unknown_000C, 0, &indicator);
  handler.BindParameter(4, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &count, 0, &indicator);

  for (std::map<std::string, int>::iterator iter = unknown_0010.begin(); iter != unknown_0010.end(); ++iter) {
    memcpy(mapName, iter->first.c_str(), sizeof(mapName) - 1);
    count = iter->second;
    SQLRETURN result = handler.ExecDirect("{call usp_mapstatistic_add_r2( ?,?, ?, ?)}");
    if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
      handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\statistics\\mapstatisticlog.cpp", 56, NULL);
      return false;
    }
  }
  return true;
}
