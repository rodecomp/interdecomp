#include "RagnarokServer/shared/NOutputTextMgr.h"

#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <new>

#include "RagnarokServer/shared/NSyncObject.h"

namespace std {
typedef pair<const unsigned int, vector<char> > NOutputNotePair;
typedef _Tree_node<NOutputNotePair, void*> NOutputNoteNode;
typedef _Tmap_traits<unsigned int, vector<char>, less<unsigned int>, allocator<NOutputNotePair>, 0> NOutputNoteTraits;
typedef _Tree_val<_Tree_simple_types<NOutputNotePair> > NOutputNoteTreeVal;

template <>
vector<char>::vector(vector<char>&& _Right) noexcept;

// OFFSET: 0x0043926C
// FUNCTION: fn_01959
template <>
template <>
NOutputNotePair::pair(unsigned int& _Val1, vector<char>&& _Val2) noexcept
    : first(_STD forward<unsigned int&>(_Val1)), second(_STD forward<vector<char>&&>(_Val2)) {
}

// OFFSET: 0x004395D0
// FUNCTION: fn_01966
template <>
inline pair<unsigned int, vector<char> > make_pair(unsigned int& _Val1, vector<char>&& _Val2) {
  return (pair<unsigned int, vector<char> >(_STD forward<unsigned int&>(_Val1), _STD forward<vector<char> >(_Val2)));
}

// OFFSET: 0x004392BD
// FUNCTION: fn_01960
template <>
template <>
NOutputNotePair::pair(pair<unsigned int, vector<char> >&& _Right) noexcept
    : first(_STD forward<unsigned int>(_Right.first)), second(_STD forward<vector<char> >(_Right.second)) {
}


// OFFSET: 0x0043962D
// FUNCTION: fn_01968
template <>
vector<char>::vector(vector<char>&& _Right) noexcept {
  _Move_from(_STD move(_Right), true_type());
}

// OFFSET: 0x0043930F
// FUNCTION: fn_01961
template <>
template <>
NOutputNoteNode* _Tree_comp_alloc<NOutputNoteTraits>::_Buynode(pair<unsigned int, vector<char> >&& _Val) {
  NOutputNoteNode* _Pnode = _Buynode0();
  _Pnode->_Color = _Red;
  _Pnode->_Isnil = false;
  _TRY_BEGIN
  _Alnode_traits::construct(_Getal(), _STD addressof(_Pnode->_Myval),
                            _STD forward<pair<unsigned int, vector<char> > >(_Val));
  _CATCH_ALL
  _Freenode0(_Pnode);
  _RERAISE;
  _CATCH_END
  return (_Pnode);
}

// OFFSET: 0x00439B90
// FUNCTION: fn_01982
template <>
void _Tree<NOutputNoteTraits>::_Destroy_if_node(NOutputNoteNode* _Newnode) {
  _Alnode& _Al = this->_Getal();
  _Alnode_traits::destroy(_Al, _STD addressof(_Newnode->_Myval));
  NOutputNoteNode::_Freenode0(_Al, _Newnode);
}

// OFFSET: 0x00439BB0
// FUNCTION: fn_01983
template <>
void _Tree<NOutputNoteTraits>::_Erase(NOutputNoteNode* _Rootnode) {
  for (NOutputNoteNode* _Pnode = _Rootnode; !_Pnode->_Isnil; _Rootnode = _Pnode) {
    _Erase(_Pnode->_Right);
    _Pnode = _Pnode->_Left;
    _Alnode& _Al = this->_Getal();
    _Alnode_traits::destroy(_Al, _STD addressof(_Rootnode->_Myval));
    NOutputNoteNode::_Freenode0(_Al, _Rootnode);
  }
}

// OFFSET: 0x00439BF2
// FUNCTION: fn_01984
template <>
void _Tree<NOutputNoteTraits>::clear() noexcept {
  NOutputNoteTreeVal& _My_data = this->_Get_data();
  NOutputNoteNode* _Head = _My_data._Myhead;
  _Erase(_My_data._Root());
  _My_data._Root() = _Head;
  _My_data._Lmost() = _Head;
  _My_data._Rmost() = _Head;
  _My_data._Mysize = 0;
}

// OFFSET: 0x00439C90
// FUNCTION: fn_01986
template <>
_Tree<NOutputNoteTraits>::iterator _Tree<NOutputNoteTraits>::erase(const_iterator _Where) {
  NOutputNoteTreeVal& _My_data = this->_Get_data();
  const_iterator _Successor = _Where;
  ++_Successor;
  NOutputNoteNode* _Erasednode = _My_data._Extract(_Where);
  _Alnode& _Al = this->_Getal();
  _Alnode_traits::destroy(_Al, _STD addressof(_Erasednode->_Myval));
  NOutputNoteNode::_Freenode0(_Al, _Erasednode);
  return iterator(_Successor._Ptr, _STD addressof(_My_data));
}

// OFFSET: 0x00439C43
// FUNCTION: fn_01985
template <>
_Tree<NOutputNoteTraits>::iterator _Tree<NOutputNoteTraits>::erase(const_iterator _First, const_iterator _Last) {
  if (_First == begin() && _Last == end()) {
    clear();
    return begin();
  }
  while (_First != _Last) {
    erase(_First++);
  }
  return iterator(_First._Ptr, _STD addressof(this->_Get_data()));
}

// OFFSET: 0x0043935F
// FUNCTION: fn_01962
template <>
template <>
_Tree_iterator<NOutputNoteTreeVal> _Tree<NOutputNoteTraits>::_Insert_at(
    bool _Addleft, NOutputNoteNode* _Wherenode, NOutputNotePair& _Val, NOutputNoteNode* _Node) {
  NOutputNoteTreeVal& _My_data = this->_Get_data();
  if (max_size() - 1 <= _My_data._Mysize) {
    _Destroy_if_node(_Node);
    _Xlength_error("map/set<T> too long");
  }
  NOutputNoteNode* _Newnode = _Buy_if_not_node(_Node, _STD forward<NOutputNotePair&>(_Val));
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
  for (NOutputNoteNode* _Pnode = _Newnode; _Pnode->_Parent->_Color == this->_Red;) {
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
  return (_Tree_iterator<NOutputNoteTreeVal>(_Newnode, _STD addressof(_My_data)));
}

// OFFSET: 0x00439484
// FUNCTION: fn_01963
template <>
template <>
pair<_Tree_iterator<NOutputNoteTreeVal>, bool> _Tree<NOutputNoteTraits>::_Insert_nohint(
    bool _Leftish, NOutputNotePair& _Val, NOutputNoteNode* _Newnode) {
  NOutputNoteTreeVal& _My_data = this->_Get_data();
  _TRY_BEGIN
  NOutputNoteNode* _Wherenode = _My_data._Myhead;
  NOutputNoteNode* _Trynode = _Wherenode->_Parent;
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
    return (pair<_Tree_iterator<NOutputNoteTreeVal>, bool>(
        _Insert_at(_Addleft, _Wherenode, _STD forward<NOutputNotePair&>(_Val), _Newnode), true));
  } else {
    _Tree_iterator<NOutputNoteTreeVal> _Where = _Tree_iterator<NOutputNoteTreeVal>(_Wherenode, _STD addressof(_My_data));
    if (!_Addleft) {
    } else if (_Where == begin()) {
      return (pair<_Tree_iterator<NOutputNoteTreeVal>, bool>(
          _Insert_at(true, _Wherenode, _STD forward<NOutputNotePair&>(_Val), _Newnode), true));
    } else {
      --_Where;
    }
    if (_DEBUG_LT_PRED(this->_Getcomp(), this->_Key(_Where._Ptr), this->_Kfn(_Val))) {
      return (pair<_Tree_iterator<NOutputNoteTreeVal>, bool>(
          _Insert_at(_Addleft, _Wherenode, _STD forward<NOutputNotePair&>(_Val), _Newnode), true));
    } else {
      _Destroy_if_node(_Newnode);
      return (pair<_Tree_iterator<NOutputNoteTreeVal>, bool>(_Where, false));
    }
  }
  _CATCH_ALL
  _Destroy_if_node(_Newnode);
  _RERAISE;
  _CATCH_END
}

// OFFSET: 0x004396A2
// FUNCTION: fn_01970
template <>
_Tree<NOutputNoteTraits>::~_Tree() noexcept {
  _Tidy();
}

}

// GLOBAL: gl_00025
NOutputTextMgr* NOutputTextMgr::m_cpSelf = NULL;

// OFFSET: 0x0043965D
// FUNCTION: fn_01969
NOutputTextMgr::NOutputTextMgr() : m_LineCnt(0) {
  m_bOK = false;
  ::InitializeCriticalSection(&m_CS);
  m_bOK = true;
}

// OFFSET: 0x00439776
// FUNCTION: fn_01973
NOutputTextMgr::~NOutputTextMgr() {
  for (std::map<unsigned int, std::vector<char>>::iterator iter = m_Note.begin(); iter != m_Note.end(); ++iter)
    iter->second.clear();
  m_Note.clear();
  ::DeleteCriticalSection(&m_CS);
}

// OFFSET: 0x00439876
// FUNCTION: fn_01976
bool NOutputTextMgr::CreateInstance() {
  if (m_cpSelf != NULL)
    return false;

  m_cpSelf = new (std::nothrow) NOutputTextMgr();
  if (m_cpSelf == NULL)
    return false;
  if (!m_cpSelf->isOK()) {
    delete m_cpSelf;
    m_cpSelf = NULL;
    return false;
  }
  return true;
}

// OFFSET: 0x004398E0
// FUNCTION: fn_01977
void NOutputTextMgr::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}

// OFFSET: 0x004398F8
// FUNCTION: fn_01978
unsigned int NOutputTextMgr::GetMaxLineCnt() {
  NSyncObject sync(m_CS);
  return m_LineCnt;
}

// OFFSET: 0x0043992D
// FUNCTION: fn_01979
std::string NOutputTextMgr::GetText(const unsigned int in_LineNum) {
  NSyncObject sync(m_CS);
  std::map<unsigned int, std::vector<char>>::iterator iter = m_Note.find(in_LineNum);
  if (iter == m_Note.end())
    return std::string("");

  const std::vector<char>& text = iter->second;
  return std::string(text.begin(), text.end());
}

// OFFSET: 0x004399AD
// FUNCTION: fn_01980
void NOutputTextMgr::Insert(std::string in_Text) {
  if (this == NULL)
    return;

  NSyncObject sync(m_CS);
  SYSTEMTIME st;
  GetLocalTime(&st);
  char buffer[2048] = "00:00:00:0000";
  sprintf_s(buffer, sizeof(buffer), "[%02d:%02d:%02d:%04d] %s", st.wHour, st.wMinute, st.wSecond, st.wMilliseconds, in_Text.c_str());

  ++m_LineCnt;
  m_Note.insert(std::make_pair(m_LineCnt, std::vector<char>(buffer, buffer + strlen(buffer))));
  if (m_Note.size() > 50)
    m_Note.erase(m_Note.begin());
}

// OFFSET: 0x00439B22
// FUNCTION: fn_01981
void NOutputTextMgr::InsertFmt(const char* in_pFmt, ...) {
  if (this == NULL)
    return;

  char buffer[2048 + 1] = {0};
  va_list ap;
  va_start(ap, in_pFmt);
  _vsnprintf(buffer, 2048, in_pFmt, ap);
  va_end(ap);
  this->Insert(buffer);
}

