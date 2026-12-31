#include "RagnarokServer/shared/CMapInfoMgr.h"

#include <stdio.h>
#include <string.h>
#include <windows.h>
#include <new>

#include "RagnarokServer/shared/N3ODBCCtrl.h"
#include "RagnarokServer/shared/N3ODBCHandler.h"

namespace std {
typedef pair<const unsigned int, CMapInfo> CMapInfoPair;
typedef _Tmap_traits<unsigned int, CMapInfo, less<unsigned int>, allocator<CMapInfoPair>, 0> CMapInfoTraits;

// OFFSET: 0x004460D1
// FUNCTION: fn_02556
template <>
inline string operator+<char, char_traits<char>, allocator<char> >(string&& _Left, const string& _Right) {
  return (_STD move(_Left.append(_Right)));
}

// OFFSET: 0x0044604D
// FUNCTION: fn_02554
template <>
template <>
inline pair<const string, unsigned int>::pair(const char (&_Val1)[24], const int& _Val2)
    : first(_STD forward<const char (&)[24]>(_Val1)), second(_STD forward<const int&>(_Val2)) {
}

// OFFSET: 0x00446080
// FUNCTION: fn_02555
template <>
template <>
inline pair<bool, CMapInfo>::pair(bool&& _Val1, const CMapInfo& _Val2) noexcept
    : first(_STD forward<bool>(_Val1)), second(_STD forward<const CMapInfo&>(_Val2)) {
}

// OFFSET: 0x004466E6
// FUNCTION: fn_02568
template <>
_Tree_comp_alloc<CMapInfoTraits>::~_Tree_comp_alloc() noexcept {
  _Freeheadnode(_Get_data()._Myhead);
}
}

// GLOBAL: gl_00080
CMapInfoMgr* CMapInfoMgr::m_cpSelf = NULL;

// OFFSET: 0x0044660F
// FUNCTION: fn_02566
CMapInfoMgr::CMapInfoMgr(std::string in_ConnectStr) {
  m_bOK = false;
  if (Create(in_ConnectStr))
    m_bOK = true;
}

// OFFSET: 0x0044675C
// FUNCTION: fn_02570
CMapInfoMgr::~CMapInfoMgr() {}

// OFFSET: 0x00446835
// FUNCTION: fn_02573
bool CMapInfoMgr::Create(std::string in_ConnectStr) {
  std::pair<bool, std::string> ret = LoadMapInfo(in_ConnectStr);
  if (!ret.first) {
    ::MessageBoxA(NULL, ret.second.c_str(), "CMapInfoMgr", MB_OK);
    return false;
  }
  return true;
}

// OFFSET: 0x004468BD
// FUNCTION: fn_02574
bool CMapInfoMgr::CreateInstance(std::string in_ConnectStr) {
  if (m_cpSelf != NULL)
    return false;

  m_cpSelf = new (std::nothrow) CMapInfoMgr(in_ConnectStr);
  if (m_cpSelf == NULL)
    return false;
  if (!m_cpSelf->isOK()) {
    delete m_cpSelf;
    m_cpSelf = NULL;
    return false;
  }
  return true;
}

// OFFSET: 0x00446956
// FUNCTION: fn_02575
void CMapInfoMgr::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}

// OFFSET: 0x0044696E
// FUNCTION: fn_02576
std::vector<int> CMapInfoMgr::GetMapIDList() const {
  std::vector<int> list;
  for (std::map<unsigned int, CMapInfo>::const_iterator iter = m_MapInfoTbl.begin(); iter != m_MapInfoTbl.end(); ++iter)
    list.push_back(iter->second.MapID);
  return list;
}

// OFFSET: 0x004469CA
// FUNCTION: fn_02577
std::pair<bool, CMapInfo> CMapInfoMgr::GetMapInfo(int in_MapID) const {
  std::map<unsigned int, CMapInfo>::const_iterator infoIter = m_MapInfoTbl.find(in_MapID);
  if (infoIter == m_MapInfoTbl.end())
    return std::make_pair(false, CMapInfo());

  return std::make_pair(true, infoIter->second);
}

// OFFSET: 0x00446A64
// FUNCTION: fn_02578
int CMapInfoMgr::GetServerID(std::string in_MapName) const {
  std::map<std::string, unsigned int>::const_iterator mapIter = m_MappingTbl.find(in_MapName);
  if (mapIter == m_MappingTbl.end())
    return -1;

  const unsigned int MapID = mapIter->second;
  std::map<unsigned int, CMapInfo>::const_iterator infoIter = m_MapInfoTbl.find(MapID);
  if (infoIter == m_MapInfoTbl.end())
    return -1;

  return infoIter->second.ZSID;
}

// OFFSET: 0x00446ACF
// FUNCTION: fn_02579
bool CMapInfoMgr::InstantMapAdd(const CMapInfo& in_MapInfo) {
  std::pair<std::map<unsigned int, CMapInfo>::iterator, bool> ret =
    m_MapInfoTbl.insert(std::pair<const unsigned int, CMapInfo>(in_MapInfo.MapID, in_MapInfo));
  if (!ret.second)
    return false;

  m_MappingTbl.insert(std::pair<const std::string, unsigned int>(in_MapInfo.Name, in_MapInfo.MapID));
  return true;
}

// OFFSET: 0x00446B5E
// FUNCTION: fn_02580
void CMapInfoMgr::InstantMapRemove(std::string in_MapName) {
  std::map<std::string, unsigned int>::iterator mapIter;
  if ((mapIter = m_MappingTbl.find(in_MapName)) == m_MappingTbl.end())
    return;

  std::map<unsigned int, CMapInfo>::iterator infoIter;
  if ((infoIter = m_MapInfoTbl.find((int)mapIter->second)) == m_MapInfoTbl.end())
    return;

  m_MappingTbl.erase(mapIter);
  m_MapInfoTbl.erase(infoIter);
}

// OFFSET: 0x00446BE2
// FUNCTION: fn_02581
std::pair<bool, std::string> CMapInfoMgr::LoadMapInfo(std::string in_ConnectStr) {
  N3ODBCCtrl odbcCtrl;
  if (!odbcCtrl.Connect(in_ConnectStr))
    return std::make_pair(false, "ODBC connect fail");

  N3ODBCHandler odbcHandler(odbcCtrl);
  std::string query("select ZSID, MapName, MapID, type from MapInfo");
  SQLRETURN ret = odbcHandler.ExecDirect(query);
  if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret) {
    odbcHandler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\shared\\cmapinfomgr.cpp", 217, NULL);
    return std::make_pair(false, std::string("ExecDirect:") + query);
  }

  int MapID = 0;
  char MapName[24] = {0};
  int ZSID = 0;
  int type = 0;
  SQLLEN lenInt = 0;
  SQLLEN lenStr = SQL_NTS;
  odbcHandler.BindCol(1, SQL_C_SLONG, &ZSID, 0, &lenInt);
  odbcHandler.BindCol(2, SQL_C_CHAR, MapName, sizeof(MapName), &lenStr);
  odbcHandler.BindCol(3, SQL_C_SLONG, &MapID, 0, &lenInt);
  odbcHandler.BindCol(4, SQL_C_SLONG, &type, 0, &lenInt);

  while (SQL_NO_DATA != (ret = odbcHandler.Fetch())) {
    if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret) {
      odbcHandler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\shared\\cmapinfomgr.cpp", 241, NULL);
      return std::make_pair(false, std::string("Fetch"));
    }

    CMapInfo info;
    info.MapID = MapID;
    info.ZSID = ZSID;
    info.type = type;
    strncpy_s(info.Name, sizeof(info.Name), MapName, _TRUNCATE);
    info.bPlayerEnter = true;

    std::pair<std::map<unsigned int, CMapInfo>::iterator, bool> infoRet =
      m_MapInfoTbl.insert(std::pair<const unsigned int, CMapInfo>(MapID, info));
    if (!infoRet.second) {
      char buffer[260] = {0};
      _snprintf_s(buffer, sizeof(buffer), _TRUNCATE, "m_MapInfoTbl insert fail\n %s(%d)", info.Name, info.MapID);
      return std::make_pair(false, buffer);
    }

    std::pair<std::map<std::string, unsigned int>::iterator, bool> mappingRet =
      m_MappingTbl.insert(std::pair<const std::string, unsigned int>(info.Name, info.MapID));
    if (!mappingRet.second) {
      char buffer[260] = {0};
      _snprintf_s(buffer, sizeof(buffer), _TRUNCATE, "m_MappingTbl insert fail\n %s(%d)", info.Name, info.MapID);
      return std::make_pair(false, buffer);
    }
  }

  return std::make_pair(true, "good");
}

namespace std {
typedef _Tree_node<pair<const unsigned int, CMapInfo>, void*> CMapInfoNode;
typedef _Tmap_traits<unsigned int, CMapInfo, less<unsigned int>,
                     allocator<pair<const unsigned int, CMapInfo> >, 0>
    CMapInfoTraits;
typedef _Tree_val<_Tree_simple_types<pair<const unsigned int, CMapInfo> > > CMapInfoTreeVal;
typedef _Tree_node<pair<const string, unsigned int>, void*> CMapNameNode;
typedef _Tmap_traits<string, unsigned int, less<string>, allocator<pair<const string, unsigned int> >, 0> CMapNameTraits;
typedef _Tree_val<_Tree_simple_types<pair<const string, unsigned int> > > CMapNameTreeVal;
template <>
template <>
CMapInfoNode* _Tree_comp_alloc<CMapInfoTraits>::_Buynode(const pair<const unsigned int, CMapInfo>&);
template <>
template <>
_Tree_iterator<CMapInfoTreeVal> _Tree<CMapInfoTraits>::_Insert_at(bool, CMapInfoNode*,
                                                                   pair<const unsigned int, CMapInfo>&&, _Not_a_node_tag);
template <>
template <>
_Tree_iterator<CMapNameTreeVal> _Tree<CMapNameTraits>::_Insert_at(bool, CMapNameNode*,
                                                                   pair<const string, unsigned int>&&, _Not_a_node_tag);

// OFFSET: 0x00447261
// FUNCTION: fn_02587
template <>
void allocator<CMapInfoNode>::deallocate(CMapInfoNode* _Ptr, size_t _Count) {
  _Deallocate<8, 0>(_Ptr, _Count * sizeof(CMapInfoNode));
}

// OFFSET: 0x0044711B
// FUNCTION: fn_02582
template <>
CMapInfoNode* _Tree_comp_alloc<CMapInfoTraits>::_Buyheadnode() {
  _Alnode& _Al = _Getal();
  CMapInfoNode* _Pnode = _Al.allocate(1);
  _TRY_BEGIN
  _Alnode_traits::construct(_Al, addressof(_Pnode->_Left), _Pnode);
  _Alnode_traits::construct(_Al, addressof(_Pnode->_Parent), _Pnode);
  _Alnode_traits::construct(_Al, addressof(_Pnode->_Right), _Pnode);
  _CATCH_ALL
  _Al.deallocate(_Pnode, 1);
  _RERAISE;
  _CATCH_END
  _Pnode->_Color = _Black;
  _Pnode->_Isnil = true;
  return _Pnode;
}

// OFFSET: 0x00447168
// FUNCTION: fn_02583
template <>
CMapInfoNode* _Tree_comp_alloc<CMapInfoTraits>::_Buynode0() {
  _Alnode& _Al = _Getal();
  CMapInfoNode* _Pnode = _Al.allocate(1);
  CMapInfoTreeVal& _My_data = _Get_data();
  _TRY_BEGIN
  _Alnode_traits::construct(_Al, addressof(_Pnode->_Left), _My_data._Myhead);
  _Alnode_traits::construct(_Al, addressof(_Pnode->_Parent), _My_data._Myhead);
  _Alnode_traits::construct(_Al, addressof(_Pnode->_Right), _My_data._Myhead);
  _CATCH_ALL
  _Al.deallocate(_Pnode, 1);
  _RERAISE;
  _CATCH_END
  return _Pnode;
}

// OFFSET: 0x004471BB
// FUNCTION: fn_02584
template <>
void _Tree<CMapInfoTraits>::_Erase(CMapInfoNode* _Rootnode) {
  for (CMapInfoNode* _Pnode = _Rootnode; !_Pnode->_Isnil; _Rootnode = _Pnode) {
    _Erase(_Pnode->_Right);
    _Pnode = _Pnode->_Left;
    _Alnode& _Al = this->_Getal();
    _Alnode_traits::destroy(_Al, addressof(_Rootnode->_Myval));
    CMapInfoNode::_Freenode0(_Al, _Rootnode);
  }
}

// OFFSET: 0x004471FD
// FUNCTION: fn_02585
template <>
void _Tree_comp_alloc<CMapInfoTraits>::_Freenode0(CMapInfoNode* _Pnode) {
  CMapInfoNode::_Freenode0(_Getal(), _Pnode);
}

// OFFSET: 0x00447210
// FUNCTION: fn_02586
template <>
void _Tree<CMapInfoTraits>::clear() noexcept {
  CMapInfoTreeVal& _My_data = this->_Get_data();
  CMapInfoNode* _Head = _My_data._Myhead;
  _Erase(_My_data._Root());
  _My_data._Root() = _Head;
  _My_data._Lmost() = _Head;
  _My_data._Rmost() = _Head;
  _My_data._Mysize = 0;
}

// OFFSET: 0x00447279
// FUNCTION: fn_02588
template <>
_Tree_iterator<CMapInfoTreeVal> _Tree<CMapInfoTraits>::erase(
    _Tree_const_iterator<CMapInfoTreeVal> _First, _Tree_const_iterator<CMapInfoTreeVal> _Last) {
  if (_First == begin() && _Last == end()) {
    clear();
    return begin();
  }
  while (_First != _Last) {
    erase(_First++);
  }
  return _Tree_iterator<CMapInfoTreeVal>(_First._Ptr, addressof(this->_Get_data()));
}


// OFFSET: 0x00446109
// FUNCTION: fn_02557
template <>
template <>
CMapInfoNode* _Tree_comp_alloc<CMapInfoTraits>::_Buynode(const pair<const unsigned int, CMapInfo>& _Val) {
  CMapInfoNode* _Pnode = _Buynode0();
  _Pnode->_Color = _Red;
  _Pnode->_Isnil = false;
  _TRY_BEGIN
  _Alnode_traits::construct(_Getal(), addressof(_Pnode->_Myval), _STD forward<const pair<const unsigned int, CMapInfo>&>(_Val));
  _CATCH_ALL
  _Freenode0(_Pnode);
  _RERAISE;
  _CATCH_END
  return (_Pnode);
}

// OFFSET: 0x00446159
// FUNCTION: fn_02558
template <>
template <>
_Tree_iterator<CMapInfoTreeVal> _Tree<CMapInfoTraits>::_Insert_at(bool _Addleft, CMapInfoNode* _Wherenode,
                                                                    pair<const unsigned int, CMapInfo>&& _Val, _Not_a_node_tag _Node) {
  CMapInfoTreeVal& _My_data = this->_Get_data();
  if (max_size() - 1 <= _My_data._Mysize) {
    _Destroy_if_node(_Node);
    _Xlength_error("map/set<T> too long");
  }
  CMapInfoNode* _Newnode = _Buy_if_not_node(_Node, _STD forward<pair<const unsigned int, CMapInfo>>(_Val));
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
  for (CMapInfoNode* _Pnode = _Newnode; _Pnode->_Parent->_Color == this->_Red;) {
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
  return (_Tree_iterator<CMapInfoTreeVal>(_Newnode, addressof(_My_data)));
}


// OFFSET: 0x0044627B
// FUNCTION: fn_02559
template <>
template <>
_Tree_iterator<CMapNameTreeVal> _Tree<CMapNameTraits>::_Insert_at(bool _Addleft, CMapNameNode* _Wherenode,
                                                                    pair<const string, unsigned int>&& _Val, _Not_a_node_tag _Node) {
  CMapNameTreeVal& _My_data = this->_Get_data();
  if (max_size() - 1 <= _My_data._Mysize) {
    _Destroy_if_node(_Node);
    _Xlength_error("map/set<T> too long");
  }
  CMapNameNode* _Newnode = _Buy_if_not_node(_Node, _STD forward<pair<const string, unsigned int>>(_Val));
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
  for (CMapNameNode* _Pnode = _Newnode; _Pnode->_Parent->_Color == this->_Red;) {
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
  return (_Tree_iterator<CMapNameTreeVal>(_Newnode, addressof(_My_data)));
}

}
