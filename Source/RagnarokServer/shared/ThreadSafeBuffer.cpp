#include "RagnarokServer/shared/ThreadSafeBuffer.h"
#include <winsock2.h>
#include <windows.h>
#include <stdarg.h>
#include <stdio.h>

#include <map>
#include <regex>

#include "RagnarokServer/shared/NIPAddr.h"
#include "RagnarokServer/shared/NSyncObject.h"

namespace std {

typedef _Builder<const char*, char, regex_traits<char> > RxBuilder;
typedef _Parser<const char*, char, regex_traits<char> > RxParser;
typedef _Node_class<char, regex_traits<char> > RxNodeClass;

// OFFSET: 0x00442D77
// FUNCTION: fn_02430
template <>
void RxBuilder::_Add_str_node() {
  _Link_node(new _Node_str<char>);
}

// OFFSET: 0x0044280D
// FUNCTION: fn_02424
template <>
void RxBuilder::_Add_char_to_bitmap(char _Ch) {
  if (_Flags & regex_constants::icase)
    _Ch = _Traits.translate_nocase(_Ch);
  RxNodeClass* _Node = (RxNodeClass*)_Current;
  if (!_Node->_Small)
    _Node->_Small = new _Bitmap;
  _Node->_Small->_Mark(static_cast<regex_traits<char>::_Uelem>(_Ch));
}

// OFFSET: 0x004427A2
// FUNCTION: fn_02423
template <>
void RxBuilder::_Add_char_to_array(char _Ch) {
  if (_Flags & regex_constants::icase)
    _Ch = _Traits.translate_nocase(_Ch);
  RxNodeClass* _Node = (RxNodeClass*)_Current;
  if (!_Node->_Large)
    _Node->_Large = new _Buf<char>;
  _Node->_Large->_Insert(_Ch);
}

// OFFSET: 0x00442FC7
// FUNCTION: fn_02433
template <>
bool RxBuilder::_Beg_expr(_Node_base* _Nx) const {
  return (_Nx->_Kind == _N_begin || _Nx->_Kind == _N_group || _Nx->_Kind == _N_capture);
}

// OFFSET: 0x00442FE9
// FUNCTION: fn_02434
template <>
bool RxBuilder::_Beg_expr() const {
  return (_Beg_expr(_Current) || (_Current->_Kind == _N_bol && _Beg_expr(_Current->_Prev)));
}

// OFFSET: 0x00442745
// FUNCTION: fn_02422
template <>
void RxBuilder::_Add_char(char _Ch) {
  if (_Current->_Kind != _N_str || (_Current->_Flags & _Fl_final)) {
    _Add_str_node();
  }
  if (_Flags & regex_constants::icase) {
    _Ch = _Traits.translate_nocase(_Ch);
  } else if (_Flags & regex_constants::collate) {
    _Ch = _Traits.translate(_Ch);
  }
  _Node_str<char>* _Node = (_Node_str<char>*)_Current;
  _Node->_Data._Insert(_Ch);
}

// OFFSET: 0x0044288D
// FUNCTION: fn_02425
template <>
void RxBuilder::_Add_class() {
  _Link_node(new RxNodeClass);
}

// OFFSET: 0x004428CB
// FUNCTION: fn_02426
template <>
void RxBuilder::_Add_elts(RxNodeClass* _Node, _Regex_traits_base::char_class_type _Cl, bool _Negate) {
  for (unsigned int _Ch = 0; _Ch < _Bmp_max; ++_Ch) {
    bool _Matches = _Traits.isctype(static_cast<char>(_Ch), _Cl);
    if (_Matches != _Negate) {
      if (!_Node->_Small)
        _Node->_Small = new _Bitmap;
      _Node->_Small->_Mark(_Ch);
    }
  }
}

// OFFSET: 0x0044294E
// FUNCTION: fn_02427
template <>
void RxBuilder::_Add_equiv(const char* _First, const char* _Last, ptrdiff_t _Diff) {
  RxNodeClass* _Node = (RxNodeClass*)_Current;
  regex_traits<char>::string_type _Str = _Traits.transform_primary(_First, _Last);
  for (unsigned int _Ch = 0; _Ch < _Bmp_max; ++_Ch) {
    char _Ex = (char)_Ch;
    if (_Traits.transform_primary(&_Ex, &_Ex + 1) == _Str) {
      if (!_Node->_Small)
        _Node->_Small = new _Bitmap;
      _Node->_Small->_Mark(_Ch);
    }
  }
  if (_Bmp_max < static_cast<unsigned int>((numeric_limits<char>::max)())) {
    _Sequence<char>** _Cur = &_Node->_Equiv;
    _Char_to_elts(_First, _Last, _Diff, _Cur);
  }
}

// OFFSET: 0x00442A2E
// FUNCTION: fn_02428
template <>
void RxBuilder::_Add_range(char _E0x, char _E1x) {
  unsigned int _E0;
  unsigned int _E1;
  if (_Flags & regex_constants::icase) {
    _E0 = static_cast<unsigned int>(_Traits.translate_nocase(_E0x));
    _E1 = static_cast<unsigned int>(_Traits.translate_nocase(_E1x));
  } else {
    _E0 = static_cast<regex_traits<char>::_Uelem>(_E0x);
    _E1 = static_cast<regex_traits<char>::_Uelem>(_E1x);
  }
  RxNodeClass* _Node = (RxNodeClass*)_Current;
  for (; _E0 <= _E1 && _E1 < _Get_bmax(); ++_E0) {
    if (!_Node->_Small)
      _Node->_Small = new _Bitmap;
    _Node->_Small->_Mark(_E0);
  }
  if (_E1 >= _E0) {
    if (_E1 - _E0 < _Get_tmax()) {
      for (; _E0 <= _E1; ++_E0) {
        _Add_char_to_array((char)_E0);
      }
    } else {
      if (!_Node->_Ranges) {
        _Node->_Ranges = new _Buf<char>;
      }
      _Node->_Ranges->_Insert((char)_E0);
      _Node->_Ranges->_Insert((char)_E1);
    }
  }
}

// OFFSET: 0x00442B4B
// FUNCTION: fn_02429
template <>
void RxBuilder::_Add_rep(int _Min, int _Max, bool _Greedy) {
  if (_Current->_Kind == _N_str && ((_Node_str<char>*)_Current)->_Data._Size() != 1) {
    _Node_str<char>* _Node = (_Node_str<char>*)_Current;
    _Add_char(_Node->_Data._Del());
  }
  _Node_base* _Pos = _Current;
  if (_Pos->_Kind == _N_end_group || _Pos->_Kind == _N_end_capture)
    _Pos = ((_Node_end_group*)_Pos)->_Back;
  if (_Min == 0 && _Max == 1) {
    _Node_endif* _End = new _Node_endif;
    _Node_if* _If_expr = new _Node_if(_End);
    _Node_if* _If_empty_str = new _Node_if(_End);
    _Node_base* _Gbegin = new _Node_base(_N_group);
    _Node_end_group* _Gend = new _Node_end_group(_N_end_group, _Fl_none, _Gbegin);
    _If_empty_str->_Next = _Gbegin;
    _Gbegin->_Prev = _If_empty_str;
    _Gbegin->_Next = _Gend;
    _Gend->_Prev = _Gbegin;
    _Gend->_Next = _End;
    _If_expr->_Child = _If_empty_str;
    _Link_node(_End);
    _Insert_node(_Pos, _If_expr);
    if (!_Greedy) {
      _Swap_adl(_If_expr->_Next->_Prev, _If_empty_str->_Next->_Prev);
      _Swap_adl(_If_expr->_Next, _If_empty_str->_Next);
    }
  } else {
    _Node_end_rep* _Node0 = new _Node_end_rep();
    _Node_rep* _Nx = new _Node_rep(_Greedy, _Min, _Max, _Node0, _Root->_Loops++);
    _Node0->_Begin_rep = _Nx;
    _Link_node(_Node0);
    _Insert_node(_Pos, _Nx);
  }
}

// OFFSET: 0x00442705
// FUNCTION: fn_02421
template <>
void RxBuilder::_Add_backreference(unsigned int _Idx) {
  _Link_node(new _Node_back(_Idx));
}

// OFFSET: 0x00443017
// FUNCTION: fn_02435
template <>
_Node_base* RxBuilder::_Begin_assert_group(bool _Neg) {
  _Node_assert* _Node1 = new _Node_assert(_Neg ? _N_neg_assert : _N_assert);
  _Node_base* _Node2;
  _TRY_BEGIN
  _Node2 = new _Node_base(_N_nop);
  _CATCH_ALL
  delete _Node1;
  _RERAISE;
  _CATCH_END
  _Link_node(_Node1);
  _Node1->_Child = _Node2;
  _Node2->_Prev = _Node1;
  _Current = _Node2;
  return (_Node1);
}

// OFFSET: 0x004430D0
// FUNCTION: fn_02436
template <>
_Node_base* RxBuilder::_Begin_capture_group(unsigned int _Idx) {
  return (_Link_node(new _Node_capture(_Idx)));
}

// OFFSET: 0x00443112
// FUNCTION: fn_02437
template <>
_Node_base* RxBuilder::_Begin_if(_Node_base* _Start) {
  _Node_base* _Res = new _Node_endif;
  _Link_node(_Res);
  _Node_if* _Node1 = new _Node_if(_Res);
  _Node_base* _Pos = _Start->_Next;
  _Insert_node(_Pos, _Node1);
  return (_Res);
}

// OFFSET: 0x00442F21
// FUNCTION: fn_02432
template <>
void RxParser::_AtomEscape() {
  if ((_L_flags & _L_bckr) && _DecimalDigits()) {
    if (_Val == 0) {
      if (!(_L_flags & _L_bzr_chr))
        _Error(regex_constants::error_escape);
      else
        _Nfa._Add_char((char)_Val);
    } else if (((_L_flags & _L_lim_bckr) && _BRE_MAX_GRP < _Val) || _Grp_idx < static_cast<size_t>(_Val) ||
               _Finished_grps.size() <= static_cast<size_t>(_Val) || !_Finished_grps[static_cast<size_t>(_Val)])
      _Error(regex_constants::error_backref);
    else
      _Nfa._Add_backreference(static_cast<size_t>(_Val));
  } else if (_CharacterEscape())
    _Nfa._Add_char((char)_Val);
  else if (!(_L_flags & _L_esc_wsd) || !_CharacterClassEscape(true))
    _Error(regex_constants::error_escape);
}

// OFFSET: 0x00442DB3
// FUNCTION: fn_02431
template <>
bool RxParser::_Alternative() {
  bool _Found = false;
  for (;;) {
    bool _Quant = true;
    if (_Mchar == _Meta_eos || _Mchar == _Meta_bar || (_Mchar == _Meta_rpar && _Disj_count != 0))
      return (_Found);
    else if (_Mchar == _Meta_rpar && !(_L_flags & _L_paren_bal))
      _Error(regex_constants::error_paren);
    else if (_Mchar == _Meta_dot) {
      _Nfa._Add_dot();
      _Next();
    } else if (_Mchar == _Meta_esc) {
      _Next();
      if ((_L_flags & _L_asrt_wrd) && _Char == _Esc_word) {
        _Nfa._Add_wbound();
        _Next();
        _Quant = false;
      } else if ((_L_flags & _L_asrt_wrd) && _Char == _Esc_not_word) {
        _Nfa._Add_wbound();
        _Nfa._Negate();
        _Next();
        _Quant = false;
      } else
        _AtomEscape();
    } else if (_Mchar == _Meta_lsq) {
      _Next();
      _CharacterClass();
      _Expect(_Meta_rsq, regex_constants::error_brack);
    } else if (_Mchar == _Meta_lpar) {
      _Next();
      _Quant = _Wrapped_disjunction();
      _Expect(_Meta_rpar, regex_constants::error_paren);
    } else if (_Mchar == _Meta_caret) {
      _Nfa._Add_bol();
      _Next();
      _Quant = false;
    } else if (_Mchar == _Meta_dlr) {
      _Nfa._Add_eol();
      _Next();
      _Quant = false;
    } else if (_Mchar == _Meta_star || _Mchar == _Meta_plus || _Mchar == _Meta_query || _Mchar == _Meta_lbr)
      _Error(regex_constants::error_badrepeat);
    else if (_Mchar == _Meta_rbr && !(_L_flags & _L_paren_bal))
      _Error(regex_constants::error_brace);
    else if (_Mchar == _Meta_rsq && !(_L_flags & _L_paren_bal))
      _Error(regex_constants::error_brack);
    else {
      _Nfa._Add_char(_Char);
      _Next();
    }
    if (_Quant)
      _Quantifier();
    _Found = true;
  }
}

}

namespace {

struct lCBuffer {
  /* 0000 */ char m_Text[2048];
};

static_assert(sizeof(lCBuffer) == 0x800, "");

class ThreadSafeBuffer {
private:
  /* 0004 */ CRITICAL_SECTION m_CS;
  /* 001C */ std::map<int, lCBuffer> m_Buffers;

public:
  ThreadSafeBuffer();
  virtual ~ThreadSafeBuffer();

  char* GetBuffer();
};

static_assert(sizeof(ThreadSafeBuffer) == 0x24, "");

// OFFSET: 0x00440F51
// FUNCTION: fn_02339
ThreadSafeBuffer::ThreadSafeBuffer() {
  InitializeCriticalSection(&this->m_CS);
}

// OFFSET: 0x00441AD6
// FUNCTION: fn_02377
ThreadSafeBuffer::~ThreadSafeBuffer() {
  DeleteCriticalSection(&this->m_CS);
}

// OFFSET: 0x004424AC
// FUNCTION: fn_02417
char* ThreadSafeBuffer::GetBuffer() {
  NSyncObject sync(this->m_CS);
  int threadHandle = reinterpret_cast<int>(GetCurrentThread());

  if (this->m_Buffers.find(threadHandle) == this->m_Buffers.end())
    this->m_Buffers[threadHandle] = lCBuffer();

  return this->m_Buffers[threadHandle].m_Text;
}

}


// OFFSET: 0x00442558
// FUNCTION: fn_02418
const char* fn_02418(const char* in_pFmt, ...) {
  // GLOBAL: gl_00161
  static ThreadSafeBuffer formatBuffer;

  va_list ap;
  va_start(ap, in_pFmt);
  _vsnprintf(formatBuffer.GetBuffer(), sizeof(lCBuffer), in_pFmt, ap);
  va_end(ap);
  return formatBuffer.GetBuffer();
}

// OFFSET: 0x004425E9
// FUNCTION: fn_02419
std::string fn_02419(std::string in_ConnectStr) {
  std::regex pattern("PWD=.*?;");
  return std::regex_replace(in_ConnectStr, pattern, std::string("PWD=XXX;"));
}

// OFFSET: 0x0044266A
// FUNCTION: fn_02420
const char* fn_02420(const NIPAddr& in_IPAddr) {
  // GLOBAL: gl_00162
  static ThreadSafeBuffer buffer;

  in_addr addr;
  addr.s_addr = in_IPAddr.m_IPAddr;
  _snprintf_s(buffer.GetBuffer(), sizeof(lCBuffer), _TRUNCATE, "%s", inet_ntoa(addr));
  return buffer.GetBuffer();
}
