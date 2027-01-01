#include "RagnarokServer/InterServer/Instant_Map/InstantMapMgr.h"

#include <new>

#include "RagnarokServer/InterServer/Instant_Map/InstantMap.h"
#include "RagnarokServer/InterServer/Instant_Map/InstantMapConfiguration.h"
#include "RagnarokServer/InterServer/Instant_Map/InstantMapIDGenerator.h"
#include "RagnarokServer/InterServer/Instant_Map/InstantMapPacket.h"
#include "RagnarokServer/shared/N3MessageMgr.h"

namespace std {
typedef pair<const string, unsigned int> IndexPair;
typedef _Tree_node<IndexPair, void*> IndexNode;
typedef _Tmap_traits<string, unsigned int, less<string>, allocator<IndexPair>, false> IndexTraits;
typedef _Tree_val<_Tree_simple_types<IndexPair> > IndexTreeVal;
typedef pair<const unsigned int, CInstantMap*> ContainerPair;
typedef _Tree_node<ContainerPair, void*> ContainerNode;
typedef _Tmap_traits<unsigned int, CInstantMap*, less<unsigned int>, allocator<ContainerPair>, false> ContainerTraits;
typedef _Tree_val<_Tree_simple_types<ContainerPair> > ContainerTreeVal;

// OFFSET: 0x004345EB
// FUNCTION: fn_01756
template <>
template <>
inline pair<_Tree_const_iterator<IndexTreeVal>, _Tree_const_iterator<IndexTreeVal> > _Tree<IndexTraits>::_Eqrange(const string& _Keyval) const {
  const IndexTreeVal& _My_data = this->_Get_data();
  IndexNode* _Pnode = _My_data._Root();
  IndexNode* _Lonode = _My_data._Myhead;
  IndexNode* _Hinode = _My_data._Myhead;
  while (!_Pnode->_Isnil) {
    if (_DEBUG_LT_PRED(this->_Getcomp(), this->_Key(_Pnode), _Keyval)) {
      _Pnode = _Pnode->_Right;
    } else {
      if (_Hinode->_Isnil && _DEBUG_LT_PRED(this->_Getcomp(), _Keyval, this->_Key(_Pnode))) {
        _Hinode = _Pnode;
      }
      _Lonode = _Pnode;
      _Pnode = _Pnode->_Left;
    }
  }
  _Pnode = _Hinode->_Isnil ? _My_data._Root() : _Hinode->_Left;
  while (!_Pnode->_Isnil) {
    if (_DEBUG_LT_PRED(this->_Getcomp(), _Keyval, this->_Key(_Pnode))) {
      _Hinode = _Pnode;
      _Pnode = _Pnode->_Left;
    } else {
      _Pnode = _Pnode->_Right;
    }
  }
  _Tree_const_iterator<IndexTreeVal> _First = _Tree_const_iterator<IndexTreeVal>(_Lonode, addressof(_My_data));
  _Tree_const_iterator<IndexTreeVal> _Last = _Tree_const_iterator<IndexTreeVal>(_Hinode, addressof(_My_data));
  return (pair<_Tree_const_iterator<IndexTreeVal>, _Tree_const_iterator<IndexTreeVal> >(_First, _Last));
}

// OFFSET: 0x004345C8
// FUNCTION: fn_01755
template <>
inline pair<_Tree_iterator<IndexTreeVal>, _Tree_iterator<IndexTreeVal> > _Tree<IndexTraits>::equal_range(const string& _Keyval) {
  pair<_Tree_const_iterator<IndexTreeVal>, _Tree_const_iterator<IndexTreeVal> > _Ans =
      static_cast<const _Tree<IndexTraits>*>(this)->_Eqrange(_Keyval);
  const IndexTreeVal* _My_addr = addressof(this->_Get_data());
  _Tree_iterator<IndexTreeVal> _First = _Tree_iterator<IndexTreeVal>(_Ans.first._Ptr, _My_addr);
  _Tree_iterator<IndexTreeVal> _Last = _Tree_iterator<IndexTreeVal>(_Ans.second._Ptr, _My_addr);
  return (pair<_Tree_iterator<IndexTreeVal>, _Tree_iterator<IndexTreeVal> >(_First, _Last));
}

// OFFSET: 0x0043467B
// FUNCTION: fn_01757
template <>
template <>
inline pair<_Tree_iterator<ContainerTreeVal>, bool> _Tree<ContainerTraits>::_Insert_nohint(bool _Leftish, ContainerPair&& _Val,
                                                                                     _Not_a_node_tag _Newnode) {
  ContainerTreeVal& _My_data = this->_Get_data();
  _TRY_BEGIN
  ContainerNode* _Wherenode = _My_data._Myhead;
  ContainerNode* _Trynode = _Wherenode->_Parent;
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
  _Tree_iterator<ContainerTreeVal> _Where = _Tree_iterator<ContainerTreeVal>(_Wherenode, addressof(_My_data));
  if (!_Addleft) {
  } else if (_Where == begin()) {
    return (pair<_Tree_iterator<ContainerTreeVal>, bool>(
        _Insert_at(true, _Wherenode, _STD forward<ContainerPair>(_Val), _Newnode), true));
  } else {
    --_Where;
  }
  if (_DEBUG_LT_PRED(this->_Getcomp(), this->_Key(_Where._Ptr), this->_Kfn(_Val))) {
    return (pair<_Tree_iterator<ContainerTreeVal>, bool>(
        _Insert_at(_Addleft, _Wherenode, _STD forward<ContainerPair>(_Val), _Newnode), true));
  } else {
    _Destroy_if_node(_Newnode);
    return (pair<_Tree_iterator<ContainerTreeVal>, bool>(_Where, false));
  }
  _CATCH_ALL
  _Destroy_if_node(_Newnode);
  _RERAISE;
  _CATCH_END
}

// OFFSET: 0x00434733
// FUNCTION: fn_01758
template <>
inline iterator_traits<map<string, unsigned int>::iterator>::difference_type distance<map<string, unsigned int>::iterator>(
    map<string, unsigned int>::iterator _First, map<string, unsigned int>::iterator _Last) {
  return (_Distance1(_First, _Last, bidirectional_iterator_tag()));
}

// OFFSET: 0x00434D12
// FUNCTION: fn_01772
template <>
inline map<string, unsigned int>::size_type map<string, unsigned int>::erase(const string& _Keyval) {
  pair<iterator, iterator> _Where = equal_range(_Keyval);
  const size_type _Num = static_cast<size_type>(distance(_Where.first, _Where.second));
  erase(_Where.first, _Where.second);
  return (_Num);
}

// OFFSET: 0x00403317
// FUNCTION: fn_00142
template <>
template <>
pair<string, unsigned int>::pair(string&& _Val1, unsigned int&& _Val2) : first(_Val1), second(_Val2) {
}
}

// GLOBAL: gl_00062
CInstantMapMgr* CInstantMapMgr::m_cpSelf = NULL;

// OFFSET: 0x0043475C
// FUNCTION: fn_01759
CInstantMapMgr::CInstantMapMgr() {
  m_bOK = false;
  if (Create())
    m_bOK = true;
}

// OFFSET: 0x004347AA
// FUNCTION: fn_01760
CInstantMapMgr::~CInstantMapMgr() {
  Destroy();
}

// OFFSET: 0x0043483C
// FUNCTION: fn_01762
bool CInstantMapMgr::Create() {
  if (!CInstantMapConfiguration::CreateInstance())
    return false;
  if (!CInstantMapIDGenerator::CreateInstance())
    return false;
  return true;
}

// OFFSET: 0x00434854
// FUNCTION: fn_01763
bool CInstantMapMgr::CreateInstance() {
  if (m_cpSelf != NULL)
    return false;

  m_cpSelf = new (std::nothrow) CInstantMapMgr();
  if (m_cpSelf == NULL)
    return false;
  if (!m_cpSelf->isOK()) {
    delete m_cpSelf;
    m_cpSelf = NULL;
    return false;
  }
  return true;
}

// OFFSET: 0x004348BE
// FUNCTION: fn_01764
void CInstantMapMgr::Destroy() {
  for (CONTAINERITOR itor = m_Container.begin(); itor != m_Container.end(); ++itor)
    delete itor->second;
  m_Container.clear();
  m_IndexMap.clear();
  CInstantMapIDGenerator::DestroyInstance();
  CInstantMapConfiguration::DestroyInstance();
}

// OFFSET: 0x0043490D
// FUNCTION: fn_01765
void CInstantMapMgr::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}

// OFFSET: 0x00434925
// FUNCTION: fn_01766
std::string CInstantMapMgr::GetMapName(const unsigned int in_ID) {
  CONTAINERITOR itor = m_Container.find(in_ID);
  if (itor == m_Container.end())
    return "";
  return itor->second->GetMapName();
}

// OFFSET: 0x004349C0
// FUNCTION: fn_01768
std::pair<bool, std::string> CInstantMapMgr::RequestCreate(const unsigned int in_ParentID, const int in_ZSID, const std::string in_MapName, const int in_MapType,
                                                           const unsigned int in_Param) {
  CInstantMap* cpInstantMap = new (std::nothrow) CInstantMap(in_ParentID, in_ZSID, in_MapName, in_MapType, in_Param);
  if (cpInstantMap == NULL)
    return std::make_pair(false, "(NULL == cpInstantMap)");
  if (!cpInstantMap->isOK()) {
    delete cpInstantMap;
    return std::make_pair(false, "cpInstantMap->isOK()");
  }

  std::pair<CONTAINERITOR, bool> result = m_Container.insert(CONTAINER::value_type(cpInstantMap->GetMyID(), cpInstantMap));
  if (!result.second) {
    delete cpInstantMap;
    return std::make_pair(false, "m_Container.insert()");
  }
  if (!m_IndexMap.insert(std::make_pair(cpInstantMap->GetMapName(), cpInstantMap->GetMyID())).second) {
    m_Container.erase(result.first);
    delete cpInstantMap;
    return std::make_pair(false, "m_IndexMap.insert()");
  }
  return std::make_pair(true, "good");
}

// OFFSET: 0x00434B8D
// FUNCTION: fn_01769
bool CInstantMapMgr::RequestDestroy(const unsigned int in_ParentID, const std::string in_MapName) {
  bool bResult = false;
  INDEXMAPITOR indexItor = m_IndexMap.find(in_MapName);
  if (indexItor != m_IndexMap.end()) {
    const unsigned int id = indexItor->second;
    CONTAINERITOR itor = m_Container.find(id);
    if (itor != m_Container.end()) {
      N3MessageMgr::GetObj()->Post(itor->second->GetMyID(), N3MSGID(N3Object::CInstantMap, 7), 0, 0);
      bResult = true;
    }
  }
  return bResult;
}

// OFFSET: 0x00434C13
// FUNCTION: fn_01770
void CInstantMapMgr::SendInstantMapList(const int in_ZSID, const unsigned int& in_CreateIndex) {
  for (CONTAINERITOR itor = m_Container.begin(); itor != m_Container.end(); ++itor) {
    CInstantMap* cpInstantMap = itor->second;
    if (cpInstantMap->isRun() && cpInstantMap->GetCreateIndex() != 0 && in_CreateIndex > cpInstantMap->GetCreateIndex())
      SendPacket_IZ_INSTANTMAP_ADD3(in_ZSID, cpInstantMap->GetZSID(), cpInstantMap->GetMapID(), cpInstantMap->GetMapType(), cpInstantMap->GetMapName(), true);
  }
}

// OFFSET: 0x00434C8D
// FUNCTION: fn_01771
void CInstantMapMgr::Process() {
  CONTAINERITOR itor = m_Container.begin();
  while (itor != m_Container.end()) {
    CInstantMap* cpInstantMap = itor->second;
    if (cpInstantMap->isDestroy()) {
      m_IndexMap.erase(cpInstantMap->GetMapName());
      delete cpInstantMap;
      itor = m_Container.erase(itor);
    } else {
      cpInstantMap->Process();
      ++itor;
    }
  }
}
