#include "RagnarokServer/shared/N2System/N2IDAllocator.h"

#include <new>

#include "RagnarokServer/shared/N2SyncObject.h"
#include "RagnarokServer/shared/N2System/N2IDGenerator.h"

namespace std {
using _IDTree = _Tree<_Tmap_traits<unsigned short, N2IDGenerator*, less<unsigned short>, allocator<pair<const unsigned short, N2IDGenerator*>>, false>>;

// OFFSET: 0x0045639C
// FUNCTION: fn_02804
template <>
template <>
_IDTree::_Nodeptr _IDTree::_Buynode<pair<unsigned short, N2IDGenerator*>>(pair<unsigned short, N2IDGenerator*>&& _Val) {
  _Nodeptr _Pnode = _Buynode0();
  _Pnode->_Color = _Red;
  _Pnode->_Isnil = false;
  _TRY_BEGIN
  _Alnode_traits::construct(_Getal(), _STD addressof(_Pnode->_Myval), _STD move(_Val));
  _CATCH_ALL
  _Freenode0(_Pnode);
  _RERAISE;
  _CATCH_END
  return (_Pnode);
}

// OFFSET: 0x004563F1
// FUNCTION: fn_02805
template <>
template <>
_IDTree::_Pairib _IDTree::_Insert_nohint<const pair<const unsigned short, N2IDGenerator*>&, _IDTree::_Nodeptr>(
    bool _Leftish, const pair<const unsigned short, N2IDGenerator*>& _Val, _Nodeptr _Newnode) {
  auto& _My_data = this->_Get_data();
  _TRY_BEGIN
  _Nodeptr _Wherenode = _My_data._Myhead;
  _Nodeptr _Trynode = _Wherenode->_Parent;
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
  {
    iterator _Where = iterator(_Wherenode, _STD addressof(_My_data));
    if (!_Addleft) {
    } else if (_Where == begin()) {
      return (_Pairib(_Insert_at(true, _Wherenode, _Val, _Newnode), true));
    } else {
      --_Where;
    }
    if (_DEBUG_LT_PRED(this->_Getcomp(), this->_Key(_Where._Ptr), this->_Kfn(_Val))) {
      return (_Pairib(_Insert_at(_Addleft, _Wherenode, _Val, _Newnode), true));
    } else {
      _Destroy_if_node(_Newnode);
      return (_Pairib(_Where, false));
    }
  }
  _CATCH_ALL
  _Destroy_if_node(_Newnode);
  _RERAISE;
  _CATCH_END
}

// OFFSET: 0x004564CB
// FUNCTION: fn_02806
template <>
template <>
_IDTree::_Nodeptr _IDTree::_Lbound<unsigned short>(const unsigned short& _Keyval) const {
  _Nodeptr _Wherenode = this->_Get_data()._Myhead;
  _Nodeptr _Pnode = _Wherenode->_Parent;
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

// OFFSET: 0x00456740
// FUNCTION: fn_02813
template <>
_IDTree::iterator _IDTree::find(const unsigned short& _Keyval) {
  iterator _Where = lower_bound(_Keyval);
  return (_Where == end() || _DEBUG_LT_PRED(this->_Getcomp(), _Keyval, this->_Key(_Where._Ptr)) ? end() : _Where);
}
}


// GLOBAL: gl_00150
N2IDAllocator* N2IDAllocator::m_cpSelf = NULL;

// OFFSET: 0x004564FA
// FUNCTION: fn_02807
N2IDAllocator::N2IDAllocator() {
  m_bOK = false;
  ::InitializeCriticalSection(&m_CS);
  if (this->fn_01052())
    m_bOK = true;
}

// OFFSET: 0x00456546
// FUNCTION: fn_02808
N2IDAllocator::~N2IDAllocator() {
  this->Destroy();
  ::DeleteCriticalSection(&m_CS);
}

// OFFSET: 0x004565CB
// FUNCTION: fn_02810
bool N2IDAllocator::CreateInstance() {
  if (m_cpSelf != NULL)
    return false;

  m_cpSelf = new N2IDAllocator();
  if (m_cpSelf == NULL)
    return false;
  if (!m_cpSelf->isOK()) {
    delete m_cpSelf;
    m_cpSelf = NULL;
    return false;
  }
  return true;
}

// OFFSET: 0x0045662F
// FUNCTION: fn_04772
void N2IDAllocator::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}

// OFFSET: 0x00456647
// FUNCTION: fn_02811
void N2IDAllocator::Destroy() {
  for (std::map<unsigned short, N2IDGenerator*>::iterator iter = m_GeneratorContainer.begin(); iter != m_GeneratorContainer.end(); ++iter) {
    delete iter->second;
    iter->second = NULL;
  }
}

// OFFSET: 0x00456680
// FUNCTION: fn_02812
bool N2IDAllocator::Insert(const unsigned short in_Type, const unsigned short in_MinID, const unsigned short in_MaxID) {
  N2SyncObject sync(m_CS);

  std::map<unsigned short, N2IDGenerator*>::iterator iter = m_GeneratorContainer.find(in_Type);
  if (iter != m_GeneratorContainer.end())
    return false;

  N2IDGenerator* generator = new (std::nothrow) N2IDGenerator(in_Type, in_MinID, in_MaxID);
  if (generator == NULL)
    return false;
  if (!generator->isOK()) {
    delete generator;
    return false;
  }
  if (!m_GeneratorContainer.insert(std::make_pair(in_Type, generator)).second)
    return false;
  return true;
}
