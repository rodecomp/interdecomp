#include "RagnarokServer/shared/N3DataTransferMgr.h"

#include <time.h>
#include <new>

#include "RagnarokServer/shared/N3SyncObject.h"

namespace std {
typedef pair<const unsigned int, N3DataTransferMgr::lcData> NDTDataPair;
typedef _Tree_node<NDTDataPair, void*> NDTDataNode;
typedef _Tmap_traits<unsigned int, N3DataTransferMgr::lcData, less<unsigned int>, allocator<NDTDataPair>, 0> NDTDataTraits;
typedef _Tree_val<_Tree_simple_types<NDTDataPair> > NDTDataTreeVal;

template <>
template <>
NDTDataNode* _Tree_comp_alloc<NDTDataTraits>::_Buynode<piecewise_construct_t, tuple<const unsigned int&>, tuple<> >(piecewise_construct_t&&, tuple<const unsigned int&>&&, tuple<>&&);
template <>
template <>
_Tree_iterator<NDTDataTreeVal> _Tree<NDTDataTraits>::_Insert_at(bool, NDTDataNode*, NDTDataPair&, NDTDataNode*);
template <>
template <>
pair<_Tree_iterator<NDTDataTreeVal>, bool> _Tree<NDTDataTraits>::_Insert_nohint(bool, NDTDataPair&, NDTDataNode*);


// OFFSET: 0x0043C233
// FUNCTION: fn_02124
template <>
template <>
inline void vector<char>::_Assign_range<char*>(char* _First, char* _Last, forward_iterator_tag) {
  const size_type _Newsize = _Convert_size<size_type>(static_cast<size_t>(_STD distance(_First, _Last)));
  this->_Orphan_all();
  const size_type _Oldsize = size();
  const size_type _Oldcapacity = capacity();
  if (_Newsize > _Oldcapacity) {
    if (_Newsize > max_size()) {
      _Xlength();
    }
    const size_type _Newcapacity = _Calculate_growth(_Newsize);
    if (this->_Myfirst() != pointer()) {
      _Destroy(this->_Myfirst(), this->_Mylast());
      this->_Getal().deallocate(this->_Myfirst(), _Oldcapacity);
    }
    _Buy(_Newcapacity);
    this->_Mylast() = _Ucopy(_First, _Last, this->_Myfirst());
  } else if (_Newsize > _Oldsize) {
    char* _Mid = _STD next(_First, static_cast<difference_type>(_Oldsize));
    _Copy_unchecked(_First, _Mid, this->_Myfirst());
    this->_Mylast() = _Ucopy(_Mid, _Last, this->_Mylast());
  } else {
    const pointer _Newlast = this->_Myfirst() + _Newsize;
    _Copy_unchecked(_First, _Last, this->_Myfirst());
    _Destroy(_Newlast, this->_Mylast());
    this->_Mylast() = _Newlast;
  }
}

// OFFSET: 0x0043CDD8
// FUNCTION: fn_02154
template <>
void basic_string<char>::push_back(const char _Ch) {
  auto& _My_data = this->_Get_data();
  const size_type _Old_size = _My_data._Mysize;
  if (_Old_size < _My_data._Myres) {
    _My_data._Mysize = _Old_size + 1;
    char* const _Ptr = _My_data._Myptr();
    char_traits<char>::assign(_Ptr[_Old_size], _Ch);
    char_traits<char>::assign(_Ptr[_Old_size + 1], char());
    return;
  }
  _Reallocate_grow_by(1,
                      [](char* const _New_ptr, const char* const _Old_ptr, const size_type _Old_size, const char _Ch) {
                        char_traits<char>::copy(_New_ptr, _Old_ptr, _Old_size);
                        char_traits<char>::assign(_New_ptr[_Old_size], _Ch);
                        char_traits<char>::assign(_New_ptr[_Old_size + 1], char());
                      },
                      _Ch);
}

template class vector<char>;
template class basic_string<char>;

// OFFSET: 0x0043C732
// FUNCTION: fn_02131
template <>
template <>
void allocator_traits<allocator<NDTDataPair> >::construct(allocator<NDTDataPair>&, NDTDataPair* _Ptr,
                                                          piecewise_construct_t&& _Piecewise,
                                                          tuple<const unsigned int&>&& _KeyTuple,
                                                          tuple<>&& _ValueTuple) {
  _Construct_in_place(*_Ptr, forward<piecewise_construct_t>(_Piecewise), forward<tuple<const unsigned int&> >(_KeyTuple),
                      forward<tuple<> >(_ValueTuple));
}

// OFFSET: 0x0043CC9C
// FUNCTION: fn_02149
template <>
void _Tree<NDTDataTraits>::_Destroy_if_node(NDTDataNode* _Newnode) {
  _Alnode& _Al = this->_Getal();
  _Alnode_traits::destroy(_Al, addressof(_Newnode->_Myval));
  NDTDataNode::_Freenode0(_Al, _Newnode);
}

// OFFSET: 0x0043CCBA
// FUNCTION: fn_02150
template <>
void _Tree<NDTDataTraits>::_Erase(NDTDataNode* _Rootnode) {
  for (NDTDataNode* _Pnode = _Rootnode; !_Pnode->_Isnil; _Rootnode = _Pnode) {
    _Erase(_Pnode->_Right);
    _Pnode = _Pnode->_Left;
    _Alnode& _Al = this->_Getal();
    _Alnode_traits::destroy(_Al, addressof(_Rootnode->_Myval));
    NDTDataNode::_Freenode0(_Al, _Rootnode);
  }
}

// OFFSET: 0x0043CCFA
// FUNCTION: fn_02151
template <>
void _Tree<NDTDataTraits>::clear() noexcept {
  NDTDataTreeVal& _My_data = this->_Get_data();
  NDTDataNode* _Head = _My_data._Myhead;
  _Erase(_My_data._Root());
  _My_data._Root() = _Head;
  _My_data._Lmost() = _Head;
  _My_data._Rmost() = _Head;
  _My_data._Mysize = 0;
}

// OFFSET: 0x0043CD4B
// FUNCTION: fn_02152
template <>
_Tree<NDTDataTraits>::iterator _Tree<NDTDataTraits>::erase(const_iterator _First, const_iterator _Last) {
  if (_First == begin() && _Last == end()) {
    clear();
    return begin();
  }
  while (_First != _Last) {
    erase(_First++);
  }
  return iterator(_First._Ptr, addressof(this->_Get_data()));
}


// OFFSET: 0x0043C2CE
// FUNCTION: fn_02125
template <>
template <>
NDTDataNode* _Tree_comp_alloc<NDTDataTraits>::_Buynode<piecewise_construct_t, tuple<const unsigned int&>, tuple<> >(
    piecewise_construct_t&& _Piecewise, tuple<const unsigned int&>&& _KeyTuple, tuple<>&& _ValueTuple) {
  NDTDataNode* _Pnode = _Buynode0();
  _Pnode->_Color = _Red;
  _Pnode->_Isnil = false;
  _TRY_BEGIN
  _Alnode_traits::construct(_Getal(), addressof(_Pnode->_Myval), _STD forward<piecewise_construct_t>(_Piecewise),
                            _STD forward<tuple<const unsigned int&> >(_KeyTuple), _STD forward<tuple<> >(_ValueTuple));
  _CATCH_ALL
  _Freenode0(_Pnode);
  _RERAISE;
  _CATCH_END
  return (_Pnode);
}


// OFFSET: 0x0043C32B
// FUNCTION: fn_02126
template <>
template <>
_Tree_iterator<NDTDataTreeVal> _Tree<NDTDataTraits>::_Insert_at(
    bool _Addleft, NDTDataNode* _Wherenode, NDTDataPair& _Val, NDTDataNode* _Node) {
  NDTDataTreeVal& _My_data = this->_Get_data();
  if (max_size() - 1 <= _My_data._Mysize) {
    _Destroy_if_node(_Node);
    _Xlength_error("map/set<T> too long");
  }
  NDTDataNode* _Newnode = _Buy_if_not_node(_Node, _STD forward<NDTDataPair&>(_Val));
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
  for (NDTDataNode* _Pnode = _Newnode; _Pnode->_Parent->_Color == this->_Red;) {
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
  return (_Tree_iterator<NDTDataTreeVal>(_Newnode, _STD addressof(_My_data)));
}

// OFFSET: 0x0043C55F
// FUNCTION: fn_02128
template <>
template <>
pair<_Tree_iterator<NDTDataTreeVal>, bool> _Tree<NDTDataTraits>::_Insert_nohint(
    bool _Leftish, NDTDataPair& _Val, NDTDataNode* _Newnode) {
  NDTDataTreeVal& _My_data = this->_Get_data();
  _TRY_BEGIN
  NDTDataNode* _Wherenode = _My_data._Myhead;
  NDTDataNode* _Trynode = _Wherenode->_Parent;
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
  if (this->_Multi) {
    return (pair<_Tree_iterator<NDTDataTreeVal>, bool>(
        _Insert_at(_Addleft, _Wherenode, _STD forward<NDTDataPair&>(_Val), _Newnode), true));
  } else {
    _Tree_iterator<NDTDataTreeVal> _Where = _Tree_iterator<NDTDataTreeVal>(_Wherenode, _STD addressof(_My_data));
    if (!_Addleft) {
    } else if (_Where == begin()) {
      return (pair<_Tree_iterator<NDTDataTreeVal>, bool>(
          _Insert_at(true, _Wherenode, _STD forward<NDTDataPair&>(_Val), _Newnode), true));
    } else {
      --_Where;
    }
    if (_DEBUG_LT_PRED(this->_Getcomp(), this->_Key(_Where._Ptr), this->_Kfn(_Val))) {
      return (pair<_Tree_iterator<NDTDataTreeVal>, bool>(
          _Insert_at(_Addleft, _Wherenode, _STD forward<NDTDataPair&>(_Val), _Newnode), true));
    } else {
      _Destroy_if_node(_Newnode);
      return (pair<_Tree_iterator<NDTDataTreeVal>, bool>(_Where, false));
    }
  }
  _CATCH_ALL
  _Destroy_if_node(_Newnode);
  _RERAISE;
  _CATCH_END
}
}

namespace {
  class lcDataTransferKeyGenerator {
  public:
    /* 0004 */ unsigned int m_Cnt;

    // INLINED
    lcDataTransferKeyGenerator() : m_Cnt(0) {
    }

    // INLINED
    virtual ~lcDataTransferKeyGenerator() {
    }

    // INLINED
    unsigned int operator()() {
      return m_Cnt++;
    }
  };

  // GLOBAL: gl_00043
  lcDataTransferKeyGenerator InstancelcDataTransferKeyGenerator;
}

// GLOBAL: gl_00044
N3DataTransferMgr* N3DataTransferMgr::m_cpSelf = NULL;

// OFFSET: 0x0043C787
// FUNCTION: fn_02133
N3DataTransferMgr::N3DataTransferMgr() {
  m_bOK = false;
  ::InitializeCriticalSection(&m_CS);
  m_bOK = true;
}

// OFFSET: 0x0043C918
// FUNCTION: fn_02139
N3DataTransferMgr::~N3DataTransferMgr() {
  ::DeleteCriticalSection(&m_CS);
}

// OFFSET: 0x0043CA66
// FUNCTION: fn_02144
bool N3DataTransferMgr::CreateInstance() {
  if (m_cpSelf != NULL)
    return false;

  m_cpSelf = new (std::nothrow) N3DataTransferMgr();
  if (m_cpSelf == NULL)
    return false;
  if (!m_cpSelf->isOK()) {
    delete m_cpSelf;
    m_cpSelf = NULL;
    return false;
  }
  return true;
}

// OFFSET: 0x0043CAD0
// FUNCTION: fn_02145
void N3DataTransferMgr::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}

// OFFSET: 0x0043CAE8
// FUNCTION: fn_02146
std::vector<unsigned char> N3DataTransferMgr::Get(const unsigned int in_Key) {
  N3SyncObject sync(m_CS);

  DATAMAP::const_iterator iter = m_DataMap.find(in_Key);
  if (iter != m_DataMap.end())
    return iter->second.m_data;

  return std::vector<unsigned char>();
}

// OFFSET: 0x0043CB70
// FUNCTION: fn_02147
unsigned int N3DataTransferMgr::Put(std::vector<unsigned char>& in_data) {
  N3SyncObject sync(m_CS);

  const unsigned long now = _time32(NULL);
  const unsigned int key = InstancelcDataTransferKeyGenerator();
  m_DataMap[key] = lcData(in_data, now);

  DATAMAP::iterator iter = m_DataMap.begin();
  if (iter != m_DataMap.end() && iter->second.m_Time + 30 < now)
    m_DataMap.erase(iter);

  return key;
}

// OFFSET: 0x0043CC26
// FUNCTION: fn_02148
unsigned int N3DataTransferMgr::Put(std::string in_str) {
  return this->Put(std::vector<unsigned char>(in_str.begin(), in_str.end()));
}
