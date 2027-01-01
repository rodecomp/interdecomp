#include "RagnarokServer/shared/ThreadSafeBuffer.h"
#include <winsock2.h>
#include <windows.h>
#include <stdarg.h>
#include <stdio.h>

#include <map>
#include <regex>

namespace std {
template <>
void vector<bool>::_Trim(size_type _Size);
template <>
basic_string<char> collate<char>::transform(const char* _First, const char* _Last) const;

typedef _Wrap_alloc<allocator<unsigned int> > RxVbAlloc;

template <>
bool basic_string<char>::_Equal(const basic_string<char>& _Right) const noexcept;
template <>
_Vb_reference<RxVbAlloc>& _Vb_reference<RxVbAlloc>::operator=(const _Vb_reference& _Right) noexcept;
template <>
_Vb_const_iterator<RxVbAlloc>& _Vb_const_iterator<RxVbAlloc>::operator+=(const difference_type _Off);
template <>
_Vb_iterator<RxVbAlloc> _Vb_iterator<RxVbAlloc>::operator+(const difference_type _Off) const;
template <>
vector<bool>& vector<bool>::operator=(const vector& _Right);
template <>
vector<sub_match<const char*> >::~vector() noexcept;
template <>
void _Node_class<char, regex_traits<char> >::_Tidy(_Sequence<char>* _Head);
template <>
bool _Cmp_icase<regex_traits<char> >::operator()(char _E1, char _E2);
template <>
bool _Cmp_collate<regex_traits<char> >::operator()(char _E1, char _E2);
template <>
basic_regex<char>::~basic_regex() noexcept;
template <>
match_results<const char*>::match_results();

// OFFSET: 0x0044150B
// FUNCTION: fn_02358
template <>
_Buf<char>::~_Buf() noexcept {
  free(_Chrs);
}

// OFFSET: 0x00441808
// FUNCTION: fn_02367
template <>
inline _Vb_val<allocator<bool> >::~_Vb_val() noexcept {
  _Free_proxy();
}

// OFFSET: 0x00441A9A
// FUNCTION: fn_02376
template <>
inline vector<bool>::~vector() noexcept {
}

// OFFSET: 0x004415A0
// FUNCTION: fn_02360
template <>
_Node_class<char, regex_traits<char> >::~_Node_class() noexcept {
  _Tidy(_Coll);
  delete _Small;
  delete _Large;
  delete _Ranges;
  _Tidy(_Equiv);
}

// OFFSET: 0x004418DD
// FUNCTION: fn_02370
template <>
collate<char>::~collate() noexcept {
  free(_Coll._LocaleName);
}


// OFFSET: 0x00440986
// FUNCTION: fn_02322
template <>
_Matcher<const char*, char, regex_traits<char>, const char*>::_Matcher(
    const char* _Pfirst, const char* _Plast, const regex_traits<char>& _Tr, _Root_node* _Re, unsigned int _Nx,
    regex_constants::syntax_option_type _Sf, regex_constants::match_flag_type _Mf)
    : _End(_Plast), _First(_Pfirst), _Rep(_Re), _Sflags(_Sf), _Mflags(_Mf), _Matched(false), _Ncap(static_cast<int>(_Nx)),
      _Longest((_Re->_Flags & _Fl_longest) && !(_Mf & regex_constants::match_any)),
      _Traits(_Tr) {
  _Loop_vals.resize(_Re->_Loops);
  _Adl_verify_range(_Pfirst, _Plast);
}

template <>
size_t collate<char>::_Getcat(const locale::facet** _Ppf, const locale* _Ploc);

// OFFSET: 0x004407A3
// FUNCTION: fn_02318
template <>
const collate<char>& use_facet<collate<char> >(const locale& _Loc) {
  _Lockit _Lock(_LOCK_LOCALE);
  const locale::facet* _Psave = _Facetptr<collate<char> >::_Psave;
  const size_t _Id = collate<char>::id;
  const locale::facet* _Pf = _Loc._Getfacet(_Id);
  if (_Pf == nullptr) {
    if (_Psave != nullptr) {
      _Pf = _Psave;
    } else if (collate<char>::_Getcat(&_Psave, &_Loc) == static_cast<size_t>(-1)) {
      throw bad_cast();
    } else {
      auto _Pfmod = const_cast<locale::facet*>(_Psave);
      unique_ptr<_Facet_base> _Psave_guard(static_cast<_Facet_base*>(_Pfmod));
      _Facet_Register(_Pfmod);
      _Pfmod->_Incref();
      _Facetptr<collate<char> >::_Psave = _Psave;
      _Pf = _Psave;
      (void)_Psave_guard.release();
    }
  }
  return (static_cast<const collate<char>&>(*_Pf));
}

// OFFSET: 0x004406F9
// FUNCTION: fn_02317
template <>
template <>
basic_string<char> _Regex_traits<char>::transform_primary<const char*>(const char* _First, const char* _Last) const {
  basic_string<char> _Res;
  if (_First != _Last) {
    vector<char> _Temp(_First, _Last);
    _Getctype()->tolower(_Temp.data(), _Temp.data() + _Temp.size());
    _Res = _Getcoll()->transform(_Temp.data(), _Temp.data() + _Temp.size());
  }
  return (_Res);
}

// OFFSET: 0x00440924
// FUNCTION: fn_02321
template <>
_Builder<const char*, char, regex_traits<char> >::_Builder(const regex_traits<char>& _Tr, regex_constants::syntax_option_type _Fx)
    : _Root(new _Root_node),
      _Current(_Root),
      _Flags(_Fx),
      _Traits(_Tr),
      _Bmax(static_cast<int>(_Fx & regex_constants::collate ? 0U : _Bmp_max)),
      _Tmax(static_cast<int>(_Fx & regex_constants::collate ? 0U : _ARRAY_THRESHOLD)) {
}

// OFFSET: 0x00440DE9
// FUNCTION: fn_02335
template <>
vector<unsigned int>::vector(const vector& _Right)
    : _Mybase(_Alty_traits::select_on_container_copy_construction(_Right._Getal())) {
  if (_Buy(_Right.size())) {
    _TRY_BEGIN
    this->_Mylast() = _Ucopy(_Right._Myfirst(), _Right._Mylast(), this->_Myfirst());
    _CATCH_ALL
    _Tidy();
    _RERAISE;
    _CATCH_END
  }
}

// OFFSET: 0x00440E4E
// FUNCTION: fn_02336
template <>
vector<unsigned int>::vector(size_type _Count, const unsigned int& _Val, const allocator<unsigned int>& _Al)
    : _Mybase(_Al) {
  if (_Buy(_Count)) {
    _TRY_BEGIN
    this->_Mylast() = _Ufill(this->_Myfirst(), _Count, _Val);
    _CATCH_ALL
    _Tidy();
    _RERAISE;
    _CATCH_END
  }
}

// OFFSET: 0x00440C40
// FUNCTION: fn_02329
template <>
_Vb_val<allocator<bool> >::_Vb_val(const _Vb_val& _Right) : _Myvec(_Right._Myvec), _Mysize(_Right._Mysize) {
  _Alloc_proxy();
}

// OFFSET: 0x00440C72
// FUNCTION: fn_02330
template <>
_Vb_val<allocator<bool> >::_Vb_val(size_type _Count, const bool& _Val, const allocator<bool>& _Al)
    : _Myvec(_Nw(_Count), static_cast<_Vbase>(_Val ? -1 : 0), static_cast<_Alvbase>(_Al)) {
  _Alloc_proxy();
  _Mysize = 0;
}

// OFFSET: 0x00440D0F
// FUNCTION: fn_02332
template <>
collate<char>::collate(const _Locinfo& _Lobj, size_t _Refs) : locale::facet(_Refs) {
  _Init(_Lobj);
}

template <>
bool vector<_Tgt_state_t<const char*>::_Grp_t>::_Buy(const size_type _Count);

// OFFSET: 0x00440EAC
// FUNCTION: fn_02337
template <>
vector<_Tgt_state_t<const char*>::_Grp_t>::vector(const vector& _Right)
    : _Mybase(_Alty_traits::select_on_container_copy_construction(_Right._Getal())) {
  if (_Buy(_Right.size())) {
    _TRY_BEGIN
    this->_Mylast() = _Ucopy(_Right._Myfirst(), _Right._Mylast(), this->_Myfirst());
    _CATCH_ALL
    _Tidy();
    _RERAISE;
    _CATCH_END
  }
}

// OFFSET: 0x00440F11
// FUNCTION: fn_02338
template <>
vector<bool>::vector(size_type _Count, const allocator<bool>& _Al) : _Mybase(_Count, false, _Al) {
  _Trim(_Count);
}

}


#include "RagnarokServer/shared/NIPAddr.h"
#include "RagnarokServer/shared/NSyncObject.h"

namespace std {

typedef _Builder<const char*, char, regex_traits<char> > RxBuilder;
typedef _Parser<const char*, char, regex_traits<char> > RxParser;
typedef _Node_class<char, regex_traits<char> > RxNodeClass;

typedef _Matcher<const char*, char, regex_traits<char>, const char*> RxMatcher;
typedef vector<_Tgt_state_t<const char*>::_Grp_t> RxGrpVec;
typedef vector<sub_match<const char*> > RxSubVec;
typedef vector<unsigned int> RxUintVec;
typedef match_results<const char*, allocator<sub_match<const char*> > > RxMatchResults;
typedef back_insert_iterator<basic_string<char> > RxOutIt;
typedef vector<bool>::iterator RxVbIt;
typedef _Tgt_state_t<const char*>::_Grp_t RxGrp;

template <>
void vector<sub_match<const char*> >::_Tidy();
template <>
allocator<sub_match<const char*> >::pointer allocator<sub_match<const char*> >::allocate(const size_type _Count);
template <>
basic_string<char>& basic_string<char>::append(const size_type _Count, const char _Ch);
template <>
basic_string<char> collate<char>::do_transform(const char* _First, const char* _Last) const;
template <>
vector<bool>::iterator vector<bool>::end() noexcept;
template <>
vector<unsigned int>::iterator vector<unsigned int>::erase(const_iterator _First, const_iterator _Last);
template <>
vector<bool>::iterator vector<bool>::erase(const_iterator _First, const_iterator _Last);
template <>
bool regex_traits<char>::isctype(char _Ch, char_class_type _Cl) const;
template <>
void vector<bool>::resize(size_type _Newsize, bool _Val);
template <>
char regex_traits<char>::translate(char _Ch) const;




template <>
void RxParser::_Expect(_Meta_type _St, regex_constants::error_type _Code);
template <>
size_t collate<char>::_Getcat(const locale::facet** _Ppf, const locale* _Ploc);
template <>
void RxParser::_HexDigits(int _Count);
template <>
vector<bool>::iterator vector<bool>::_Insert_n(const_iterator _Where, size_type _Count, const bool& _Val);
template <>
vector<bool>::size_type vector<bool>::_Insert_x(const_iterator _Where, size_type _Count);
template <>
bool RxParser::_IsIdentityEscape() const;
template <>
bool RxParser::_Is_esc() const;
template <>
bool RxMatcher::_Is_wbound() const;
template <>
_Node_base* RxBuilder::_Link_node(_Node_base* _Nx);
template <>
vector<bool>::iterator vector<bool>::_Make_iter(const_iterator _Where);
template <>
const char* RxMatcher::_Skip(const char* _First_arg, const char* _Last, _Node_base* _Node_arg);
template <>
void basic_regex<char>::_Tidy();


template <>
_Node_base* RxBuilder::_Begin_assert_group(bool _Neg);
template <>
_Node_base* RxBuilder::_Begin_capture_group(unsigned int _Idx);
template <>
void RxBuilder::_Add_str_node();
template <>
void RxBuilder::_Add_char_to_bitmap(char _Ch);
template <>
void RxBuilder::_Add_char_to_array(char _Ch);
template <>
bool RxBuilder::_Beg_expr(_Node_base* _Nx) const;
template <>
bool RxBuilder::_Beg_expr() const;
template <>
void RxBuilder::_Add_char(char _Ch);
template <>
void RxBuilder::_Add_class();
template <>
void RxBuilder::_Add_elts(RxNodeClass* _Node, _Regex_traits_base::char_class_type _Cl, bool _Negate);
template <>
void RxBuilder::_Add_rep(int _Min, int _Max, bool _Greedy);
template <>
void RxBuilder::_Add_backreference(unsigned int _Idx);


template <>
bool RxGrpVec::_Buy(const size_type _Count);
template <>
RxSubVec::size_type RxSubVec::_Calculate_growth(const size_type _Newsize) const;
template <>
void RxSubVec::_Change_array(pointer _Newvec, const size_type _Newsize, const size_type _Newcapacity);
template <>
void RxBuilder::_Char_to_elts(const char* _First, const char* _Last, _Difft _Diff, _Sequence<char>** _Cur);
template <>
void RxBuilder::_Discard_pattern();
template <>
bool RxParser::_Do_ffn(char _Ch);
template <>
bool RxParser::_Do_ffnx(char _Ch);
template <>
_Prs_ret RxParser::_ClassEscape(bool _Addit);
template <>
_Prs_ret RxParser::_ClassAtom();
template <>
void RxParser::_ClassRanges();
template <>
int RxParser::_Do_digits(int _Base, int _Count);
template <>
void RxParser::_Do_ex_class(_Meta_type _End_arg);
template <>
void RxBuilder::_Else_if(_Node_base* _Start, _Node_base* _End);
template <>
void RxBuilder::_End_group(_Node_base* _Back);
template <>
void RxParser::_Disjunction();
template <>
void RxParser::_Do_assert_group(bool _Neg);
template <>
void RxParser::_Do_capture_group();
template <>
void RxParser::_Do_noncapture_group();
template <>
bool RxMatcher::_Better_match();
template <>
bool RxMatcher::_Do_class(_Node_base* _Nx);
template <>
bool RxMatcher::_Do_if(_Node_if* _Node);
template <>
bool RxMatcher::_Do_rep0(_Node_rep* _Node, bool _Greedy);
template <>
bool RxMatcher::_Do_rep(_Node_rep* _Node, bool _Greedy, int _Init_idx);
template <>
void RxBuilder::_Add_range(char _E0x, char _E1x);
template <>
void RxBuilder::_Add_equiv(const char* _First, const char* _Last, ptrdiff_t _Diff);
template <>
_Node_base* RxBuilder::_Begin_if(_Node_base* _Start);
template <>
bool RxParser::_Alternative();
template <>
void RxParser::_AtomEscape();



template <>
template <>
void RxUintVec::_Assign_range(unsigned int* _First, unsigned int* _Last, forward_iterator_tag);
template <>
template <>
void RxGrpVec::_Assign_range(RxGrp* _First, RxGrp* _Last, forward_iterator_tag);

struct RxGrpDefault {
  /* 0000 */ RxGrpVec* _Vec;

  RxGrp* operator()(RxGrp* _Dest, const size_t _Count) const;
};

struct RxSubDefault {
  /* 0000 */ RxSubVec* _Vec;

  sub_match<const char*>* operator()(sub_match<const char*>* _Dest, const size_t _Count) const;
};

template <>
template <>
void RxGrpVec::_Resize<RxGrpDefault>(const size_type _Newsize, RxGrpDefault _Udefault_or_fill);
template <>
template <>
void RxSubVec::_Resize<RxSubDefault>(const size_type _Newsize, RxSubDefault _Udefault_or_fill);
// INLINED
template <>
inline void RxGrpVec::resize(const size_type _Newsize) {
  _Resize(_Newsize, RxGrpDefault{this});
}
// INLINED
template <>
inline void RxSubVec::resize(const size_type _Newsize) {
  _Resize(_Newsize, RxSubDefault{this});
}
template <>
template <>
bool RxMatcher::_Match(match_results<const char*, allocator<sub_match<const char*> > >* _Matches, bool _Full_match);
template <>
template <>
RxOutIt RxMatchResults::_Format1(RxOutIt _Out, const char* _Fmt_begin, const char* _Fmt_end,
                                 regex_constants::match_flag_type _Flags) const;
template <>
RxOutIt _Format_default<const char*, allocator<sub_match<const char*> >, const char*, RxOutIt>(
    const RxMatchResults& _Match, RxOutIt _Out, const char* _First, const char* _Last,
    regex_constants::match_flag_type _Flags);
template <>
RxOutIt _Format_sed<const char*, allocator<sub_match<const char*> >, const char*, RxOutIt>(
    const RxMatchResults& _Match, RxOutIt _Out, const char* _First, const char* _Last,
    regex_constants::match_flag_type _Flags);


// OFFSET: 0x00440DA0
// FUNCTION: fn_02334
template <>
match_results<const char*>::match_results() : _Org(), _Ready(false) {
}

// OFFSET: 0x00441887
// FUNCTION: fn_02369
template <>
basic_regex<char>::~basic_regex() noexcept {
  _Tidy();
}

// OFFSET: 0x00441A66
// FUNCTION: fn_02375
template <>
RxSubVec::~vector() noexcept {
  _Tidy();
}

// OFFSET: 0x00441E6C
// FUNCTION: fn_02389
template <>
_Vb_reference<RxVbAlloc>& _Vb_reference<RxVbAlloc>::operator=(const _Vb_reference& _Right) noexcept {
  return (*this = bool(_Right));
}

// OFFSET: 0x00441EA2
// FUNCTION: fn_02390
template <>
vector<bool>& vector<bool>::operator=(const vector& _Right) {
  if (this != _STD addressof(_Right)) {
    this->_Orphan_all();
    const bool _Reload = _Alvbase_traits::propagate_on_container_copy_assignment::value &&
                         this->_Myvec._Getal() != _Right._Myvec._Getal();
    if (_Reload) {
      this->_Free_proxy();
    }
    this->_Myvec = _Right._Myvec;
    if (_Reload) {
      this->_Alloc_proxy();
    }
    this->_Mysize = _Right._Mysize;
  }
  return (*this);
}

// OFFSET: 0x00441FA8
// FUNCTION: fn_02394
template <>
_Vb_iterator<RxVbAlloc> _Vb_iterator<RxVbAlloc>::operator+(const difference_type _Off) const {
  _Vb_iterator _Tmp = *this;
  return (_Tmp += _Off);
}

// OFFSET: 0x00442008
// FUNCTION: fn_02396
template <>
bool _Cmp_collate<regex_traits<char> >::operator()(char _E1, char _E2) {
  return (_Traits.translate(_E1) == _Traits.translate(_E2));
}

// OFFSET: 0x00442030
// FUNCTION: fn_02397
template <>
bool _Cmp_icase<regex_traits<char> >::operator()(char _E1, char _E2) {
  return (_Traits.translate_nocase(_E1) == _Traits.translate_nocase(_E2));
}

// OFFSET: 0x0044205E
// FUNCTION: fn_02398
template <>
_Vb_const_iterator<RxVbAlloc>& _Vb_const_iterator<RxVbAlloc>::operator+=(const difference_type _Off) {
  if (_Off < 0 && this->_Myoff < 0 - static_cast<_Size_type>(_Off)) {
    this->_Myoff += _Off;
    this->_Myptr -= 1 + (static_cast<_Size_type>(-1) - this->_Myoff) / _VBITS;
    this->_Myoff %= _VBITS;
  } else {
    this->_Myoff += _Off;
    this->_Myptr += this->_Myoff / _VBITS;
    this->_Myoff %= _VBITS;
  }
  return (*this);
}

// OFFSET: 0x0044418A
// FUNCTION: fn_02473
template <>
bool basic_string<char>::_Equal(const basic_string<char>& _Right) const noexcept {
  auto& _My_data = this->_Get_data();
  auto& _Right_data = _Right._Get_data();
  return (_Traits_equal<char_traits<char> >(_My_data._Myptr(), _My_data._Mysize, _Right_data._Myptr(),
                                            _Right_data._Mysize));
}

// OFFSET: 0x00444D6D
// FUNCTION: fn_02496
template <>
void RxNodeClass::_Tidy(_Sequence<char>* _Head) {
  while (_Head) {
    _Sequence<char>* _Temp = _Head;
    _Head = _Head->_Next;
    delete _Temp;
  }
}

// OFFSET: 0x0043F48B
// FUNCTION: fn_02275
template <>
RxVbIt _Copy_backward_unchecked<RxVbIt, RxVbIt>(RxVbIt _First, RxVbIt _Last, RxVbIt _Dest, _General_ptr_iterator_tag) {
  while (_First != _Last)
    *--_Dest = *--_Last;
  return (_Dest);
}

// OFFSET: 0x0043F4F7
// FUNCTION: fn_02276
template <>
RxOutIt _Copy_unchecked1<const char*, RxOutIt>(const char* _First, const char* _Last, RxOutIt _Dest,
                                               _General_ptr_iterator_tag) {
  for (; _First != _Last; ++_Dest, (void)++_First) {
    *_Dest = *_First;
  }
  return (_Dest);
}

// OFFSET: 0x0043F532
// FUNCTION: fn_02277
template <>
RxVbIt _Copy_unchecked1<RxVbIt, RxVbIt>(RxVbIt _First, RxVbIt _Last, RxVbIt _Dest, _General_ptr_iterator_tag) {
  for (; _First != _Last; ++_Dest, (void)++_First) {
    *_Dest = *_First;
  }
  return (_Dest);
}

// OFFSET: 0x0043F5A9
// FUNCTION: fn_02278
template <>
RxOutIt _Copy_unchecked<const char*, RxOutIt>(const char* _First, const char* _Last, RxOutIt _Dest) {
  return (_Copy_unchecked1(_First, _Last, _Dest, _Ptr_copy_cat(_First, _Dest)));
}

// OFFSET: 0x0043F5CD
// FUNCTION: fn_02279
template <>
RxVbIt _Copy_unchecked<RxVbIt, RxVbIt>(RxVbIt _First, RxVbIt _Last, RxVbIt _Dest) {
  return (_Copy_unchecked1(_First, _Last, _Dest, _Ptr_copy_cat(_First, _Dest)));
}

// OFFSET: 0x0043F5FA
// FUNCTION: fn_02280
template <>
bool _Equal_unchecked1<const char*, const char*, _Cmp_icase<regex_traits<char> > >(
    const char* _First1, const char* _Last1, const char* _First2, _Cmp_icase<regex_traits<char> > _Pred, false_type) {
  for (; _First1 != _Last1; ++_First1, (void)++_First2) {
    if (!_Pred(*_First1, *_First2)) {
      return (false);
    }
  }
  return (true);
}

// OFFSET: 0x0043F65E
// FUNCTION: fn_02282
template <>
bool _Equal_unchecked<const char*, const char*, _Cmp_icase<regex_traits<char> > >(
    const char* _First1, const char* _Last1, const char* _First2, _Cmp_icase<regex_traits<char> > _Pred) {
  return (_Equal_unchecked1(_First1, _Last1, _First2, _Pred, _Equal_memcmp_is_safe(_First1, _First2, _Pred)));
}

// OFFSET: 0x0043F631
// FUNCTION: fn_02281
template <>
bool _Equal_unchecked<const char*, const char*, _Cmp_icase<regex_traits<char> > >(
    const char* _First1, const char* _Last1, const char* _First2, const char* _Last2,
    _Cmp_icase<regex_traits<char> > _Pred, random_access_iterator_tag, random_access_iterator_tag) {
  if (_Last1 - _First1 != _Last2 - _First2) {
    return (false);
  }
  return (_Equal_unchecked(_First1, _Last1, _First2, _Pred));
}

// OFFSET: 0x004405BA
// FUNCTION: fn_02312
template <>
bool equal<const char*, const char*, _Cmp_icase<regex_traits<char> > >(
    const char* _First1, const char* _Last1, const char* _First2, const char* _Last2,
    _Cmp_icase<regex_traits<char> > _Pred) {
  _Adl_verify_range(_First1, _Last1);
  _Adl_verify_range(_First2, _Last2);
  return (_Equal_unchecked(_Get_unwrapped(_First1), _Get_unwrapped(_Last1), _Get_unwrapped(_First2),
                           _Get_unwrapped(_Last2), _Pass_fn(_Pred), _Iter_cat_t<const char*>(),
                           _Iter_cat_t<const char*>()));
}

// OFFSET: 0x0043F67F
// FUNCTION: fn_02283
template <>
void _Fill_unchecked1<RxVbIt, bool>(RxVbIt _First, RxVbIt _Last, const bool& _Val, false_type) {
  for (; _First != _Last; ++_First)
    *_First = _Val;
}

// OFFSET: 0x0043F6C8
// FUNCTION: fn_02284
template <>
void _Fill_unchecked<RxVbIt, bool>(RxVbIt _First, RxVbIt _Last, const bool& _Val) {
  _Fill_unchecked1(_First, _Last, _Val, _Fill_memset_is_safe(_First, _Val));
}

// OFFSET: 0x004405DC
// FUNCTION: fn_02313
template <>
void fill<RxVbIt, bool>(RxVbIt _First, RxVbIt _Last, const bool& _Val) {
  _Adl_verify_range(_First, _Last);
  _Fill_unchecked(_Get_unwrapped(_First), _Get_unwrapped(_Last), _Val);
}

// OFFSET: 0x0044052A
// FUNCTION: fn_02309
template <>
RxOutIt copy<const char*, RxOutIt>(const char* _First, const char* _Last, RxOutIt _Dest) {
  _Adl_verify_range(_First, _Last);
  const auto _UFirst = _Get_unwrapped(_First);
  const auto _ULast = _Get_unwrapped(_Last);
  const auto _UDest = _Get_unwrapped_n(_Dest, _Idl_distance<const char*>(_UFirst, _ULast));
  _Seek_wrapped(_Dest, _Copy_unchecked(_UFirst, _ULast, _UDest));
  return (_Dest);
}

// OFFSET: 0x0044054B
// FUNCTION: fn_02310
template <>
RxVbIt copy<RxVbIt, RxVbIt>(RxVbIt _First, RxVbIt _Last, RxVbIt _Dest) {
  _Adl_verify_range(_First, _Last);
  const auto _UFirst = _Get_unwrapped(_First);
  const auto _ULast = _Get_unwrapped(_Last);
  const auto _UDest = _Get_unwrapped_n(_Dest, _Idl_distance<RxVbIt>(_UFirst, _ULast));
  _Seek_wrapped(_Dest, _Copy_unchecked(_UFirst, _ULast, _UDest));
  return (_Dest);
}

// OFFSET: 0x0044057F
// FUNCTION: fn_02311
template <>
RxVbIt copy_backward<RxVbIt, RxVbIt>(RxVbIt _First, RxVbIt _Last, RxVbIt _Dest) {
  _Adl_verify_range(_First, _Last);
  const auto _UFirst = _Get_unwrapped(_First);
  const auto _ULast = _Get_unwrapped(_Last);
  const auto _UDest = _Get_unwrapped_n(_Dest, -_Idl_distance<RxVbIt>(_UFirst, _ULast));
  _Seek_wrapped(_Dest, _Copy_backward_unchecked(_UFirst, _ULast, _UDest, _Ptr_copy_cat(_UFirst, _UDest)));
  return (_Dest);
}

typedef sub_match<const char*> RxSubMatch;

// OFFSET: 0x0044047E
// FUNCTION: fn_02304
template <>
RxSubMatch* _Uninitialized_move_al_unchecked<RxSubMatch*, RxSubMatch*, allocator<RxSubMatch> >(
    RxSubMatch* _First, RxSubMatch* const _Last, RxSubMatch* const _Dest, allocator<RxSubMatch>& _Al,
    _General_ptr_iterator_tag, _Any_tag) {
  _Uninitialized_backout_al<RxSubMatch*, allocator<RxSubMatch> > _Backout{_Dest, _Al};
  for (; _First != _Last; ++_First) {
    _Backout._Emplace_back(move(*_First));
  }
  return (_Backout._Release());
}

// OFFSET: 0x0044045B
// FUNCTION: fn_02303
template <>
RxSubMatch* _Uninitialized_move<RxSubMatch*, RxSubMatch*, allocator<RxSubMatch> >(
    RxSubMatch* const _First, RxSubMatch* const _Last, RxSubMatch* _Dest, allocator<RxSubMatch>& _Al) {
  const auto _UFirst = _Get_unwrapped(_First);
  const auto _ULast = _Get_unwrapped(_Last);
  const auto _UDest = _Get_unwrapped_n(_Dest, _Idl_distance<RxSubMatch*>(_UFirst, _ULast));
  _Seek_wrapped(_Dest, _Uninitialized_move_al_unchecked(
      _UFirst, _ULast, _UDest, _Al, _Ptr_move_cat(_UFirst, _UDest),
      _Uses_default_construct_t<allocator<RxSubMatch>, decltype(_Unfancy(_UDest)), decltype(move(*_UFirst))>()));
  return (_Dest);
}

// OFFSET: 0x004404A4
// FUNCTION: fn_02305
template <>
RxGrp* _Uninitialized_value_construct_n1<RxGrp*, size_t, allocator<RxGrp> >(RxGrp* _First, size_t _Count,
                                                                            allocator<RxGrp>& _Al, false_type) {
  _Uninitialized_backout_al<RxGrp*, allocator<RxGrp> > _Backout{_First, _Al};
  for (; 0 < _Count; --_Count) {
    _Backout._Emplace_back();
  }
  return (_Backout._Release());
}

// OFFSET: 0x004404EE
// FUNCTION: fn_02307
template <>
RxGrp* _Uninitialized_value_construct_n<RxGrp*, size_t, allocator<RxGrp> >(RxGrp* _First, size_t _Count,
                                                                           allocator<RxGrp>& _Al) {
  return (_Uninitialized_value_construct_n1(
      _First, _Count, _Al,
      bool_constant<conjunction_v<_Use_memset_value_construct_t<RxGrp*>,
                                  _Uses_default_construct<allocator<RxGrp>, decltype(_Unfancy(_First))> > >{}));
}

// OFFSET: 0x004404CD
// FUNCTION: fn_02306
template <>
sub_match<const char*>* _Uninitialized_value_construct_n1<sub_match<const char*>*, size_t,
                                                          allocator<sub_match<const char*> > >(
    sub_match<const char*>* _First, size_t _Count, allocator<sub_match<const char*> >& _Al, false_type) {
  _Uninitialized_backout_al<sub_match<const char*>*, allocator<sub_match<const char*> > > _Backout{_First, _Al};
  for (; 0 < _Count; --_Count) {
    _Backout._Emplace_back();
  }
  return (_Backout._Release());
}

// OFFSET: 0x0044050C
// FUNCTION: fn_02308
template <>
sub_match<const char*>* _Uninitialized_value_construct_n<sub_match<const char*>*, size_t,
                                                         allocator<sub_match<const char*> > >(
    sub_match<const char*>* _First, size_t _Count, allocator<sub_match<const char*> >& _Al) {
  return (_Uninitialized_value_construct_n1(
      _First, _Count, _Al,
      bool_constant<conjunction_v<_Use_memset_value_construct_t<sub_match<const char*>*>,
                                  _Uses_default_construct<allocator<sub_match<const char*> >,
                                                          decltype(_Unfancy(_First))> > >{}));
}

// INLINED
inline RxGrp* RxGrpDefault::operator()(RxGrp* _Dest, const size_t _Count) const {
  return (_Uninitialized_value_construct_n(_Dest, _Count, _Vec->_Getal()));
}

// INLINED
inline sub_match<const char*>* RxSubDefault::operator()(sub_match<const char*>* _Dest, const size_t _Count) const {
  return (_Uninitialized_value_construct_n(_Dest, _Count, _Vec->_Getal()));
}

// OFFSET: 0x0043F1D8
// FUNCTION: fn_02268
template <>
template <>
void RxUintVec::_Assign_range(unsigned int* _First, unsigned int* _Last, forward_iterator_tag) {
  const size_type _Newsize = _Convert_size<size_type>(static_cast<size_t>(distance(_First, _Last)));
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
    const auto _Mid = next(_First, static_cast<difference_type>(_Oldsize));
    _Copy_unchecked(_First, _Mid, this->_Myfirst());
    this->_Mylast() = _Ucopy(_Mid, _Last, this->_Mylast());
  } else {
    const pointer _Newlast = this->_Myfirst() + _Newsize;
    _Copy_unchecked(_First, _Last, this->_Myfirst());
    _Destroy(_Newlast, this->_Mylast());
    this->_Mylast() = _Newlast;
  }
}

// OFFSET: 0x0043F280
// FUNCTION: fn_02269
template <>
template <>
void RxGrpVec::_Assign_range(RxGrp* _First, RxGrp* _Last, forward_iterator_tag) {
  const size_type _Newsize = _Convert_size<size_type>(static_cast<size_t>(distance(_First, _Last)));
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
    const auto _Mid = next(_First, static_cast<difference_type>(_Oldsize));
    _Copy_unchecked(_First, _Mid, this->_Myfirst());
    this->_Mylast() = _Ucopy(_Mid, _Last, this->_Mylast());
  } else {
    const pointer _Newlast = this->_Myfirst() + _Newsize;
    _Copy_unchecked(_First, _Last, this->_Myfirst());
    _Destroy(_Newlast, this->_Mylast());
    this->_Mylast() = _Newlast;
  }
}

// OFFSET: 0x004401EC
// FUNCTION: fn_02300
template <>
template <>
void RxGrpVec::_Resize<RxGrpDefault>(const size_type _Newsize, RxGrpDefault _Udefault_or_fill) {
  const size_type _Oldsize = size();
  const size_type _Oldcapacity = capacity();
  if (_Newsize > _Oldcapacity) {
    if (_Newsize > max_size()) {
      _Xlength();
    }
    const size_type _Newcapacity = _Calculate_growth(_Newsize);
    const pointer _Newvec = this->_Getal().allocate(_Newcapacity);
    const pointer _Appended_first = _Newvec + _Oldsize;
    pointer _Appended_last = _Appended_first;
    _TRY_BEGIN
    _Appended_last = _Udefault_or_fill(_Appended_first, _Newsize - _Oldsize);
    _Umove_if_noexcept(this->_Myfirst(), this->_Mylast(), _Newvec);
    _CATCH_ALL
    _Destroy(_Appended_first, _Appended_last);
    this->_Getal().deallocate(_Newvec, _Newcapacity);
    _RERAISE;
    _CATCH_END
    _Change_array(_Newvec, _Newsize, _Newcapacity);
  } else if (_Newsize > _Oldsize) {
    const pointer _Oldlast = this->_Mylast();
    this->_Mylast() = _Udefault_or_fill(_Oldlast, _Newsize - _Oldsize);
    _Orphan_range(_Oldlast, _Oldlast);
  } else if (_Newsize == _Oldsize) {
  } else {
    const pointer _Newlast = this->_Myfirst() + _Newsize;
    _Orphan_range(_Newlast, this->_Mylast());
    _Destroy(_Newlast, this->_Mylast());
    this->_Mylast() = _Newlast;
  }
}

// OFFSET: 0x00440388
// FUNCTION: fn_02302
template <>
template <>
void RxSubVec::_Resize<RxSubDefault>(const size_type _Newsize, RxSubDefault _Udefault_or_fill) {
  const size_type _Oldsize = size();
  const size_type _Oldcapacity = capacity();
  if (_Newsize > _Oldcapacity) {
    if (_Newsize > max_size()) {
      _Xlength();
    }
    const size_type _Newcapacity = _Calculate_growth(_Newsize);
    const pointer _Newvec = this->_Getal().allocate(_Newcapacity);
    const pointer _Appended_first = _Newvec + _Oldsize;
    pointer _Appended_last = _Appended_first;
    _TRY_BEGIN
    _Appended_last = _Udefault_or_fill(_Appended_first, _Newsize - _Oldsize);
    _Umove_if_noexcept(this->_Myfirst(), this->_Mylast(), _Newvec);
    _CATCH_ALL
    _Destroy(_Appended_first, _Appended_last);
    this->_Getal().deallocate(_Newvec, _Newcapacity);
    _RERAISE;
    _CATCH_END
    _Change_array(_Newvec, _Newsize, _Newcapacity);
  } else if (_Newsize > _Oldsize) {
    const pointer _Oldlast = this->_Mylast();
    this->_Mylast() = _Udefault_or_fill(_Oldlast, _Newsize - _Oldsize);
    _Orphan_range(_Oldlast, _Oldlast);
  } else if (_Newsize == _Oldsize) {
  } else {
    const pointer _Newlast = this->_Myfirst() + _Newsize;
    _Orphan_range(_Newlast, this->_Mylast());
    _Destroy(_Newlast, this->_Mylast());
    this->_Mylast() = _Newlast;
  }
}

struct RxUintFill {
  /* 0000 */ RxUintVec* _Vec;
  /* 0004 */ const unsigned int* _Val;

  // INLINED
  unsigned int* operator()(unsigned int* _Dest, const size_t _Count) const {
    return (_Uninitialized_fill_n(_Dest, _Count, *_Val, _Vec->_Getal()));
  }
};

// OFFSET: 0x004402B7
// FUNCTION: fn_02301
template <>
template <>
void RxUintVec::_Resize<RxUintFill>(const size_type _Newsize, RxUintFill _Udefault_or_fill) {
  const size_type _Oldsize = size();
  const size_type _Oldcapacity = capacity();
  if (_Newsize > _Oldcapacity) {
    if (_Newsize > max_size()) {
      _Xlength();
    }
    const size_type _Newcapacity = _Calculate_growth(_Newsize);
    const pointer _Newvec = this->_Getal().allocate(_Newcapacity);
    const pointer _Appended_first = _Newvec + _Oldsize;
    pointer _Appended_last = _Appended_first;
    _TRY_BEGIN
    _Appended_last = _Udefault_or_fill(_Appended_first, _Newsize - _Oldsize);
    _Umove_if_noexcept(this->_Myfirst(), this->_Mylast(), _Newvec);
    _CATCH_ALL
    _Destroy(_Appended_first, _Appended_last);
    this->_Getal().deallocate(_Newvec, _Newcapacity);
    _RERAISE;
    _CATCH_END
    _Change_array(_Newvec, _Newsize, _Newcapacity);
  } else if (_Newsize > _Oldsize) {
    const pointer _Oldlast = this->_Mylast();
    this->_Mylast() = _Udefault_or_fill(_Oldlast, _Newsize - _Oldsize);
    _Orphan_range(_Oldlast, _Oldlast);
  } else if (_Newsize == _Oldsize) {
  } else {
    const pointer _Newlast = this->_Myfirst() + _Newsize;
    _Orphan_range(_Newlast, this->_Mylast());
    _Destroy(_Newlast, this->_Mylast());
    this->_Mylast() = _Newlast;
  }
}

// OFFSET: 0x0043FD8D
// FUNCTION: fn_02295
template <>
template <>
bool RxMatcher::_Match(match_results<const char*, allocator<sub_match<const char*> > >* _Matches, bool _Full_match) {
  if (_Matches) {
    _Matches->_Ready = true;
    _Matches->_Resize(0);
  }
  _Begin = _First;
  _Tgt_state._Cur = _First;
  _Tgt_state._Grp_valid.resize(_Get_ncap());
  _Tgt_state._Grps.resize(_Get_ncap());
  _Cap = _Matches != nullptr;
  _Full = _Full_match;
  _Max_complexity_count = _REGEX_MAX_COMPLEXITY_COUNT;
  _Max_stack_count = _REGEX_MAX_STACK_COUNT;
  _Matched = false;
  if (!_Match_pat(_Rep))
    return (false);
  if (_Matches) {
    _Matches->_Resize(_Get_ncap());
    for (unsigned int _Idx = 0; _Idx < _Get_ncap(); ++_Idx) {
      if (_Res._Grp_valid[_Idx]) {
        _Matches->_At(_Idx).matched = true;
        _Matches->_At(_Idx).first = _Res._Grps[_Idx]._Begin;
        _Matches->_At(_Idx).second = _Res._Grps[_Idx]._End;
      } else {
        _Matches->_At(_Idx).matched = false;
        _Matches->_At(_Idx).first = _End;
        _Matches->_At(_Idx).second = _End;
      }
    }
    _Matches->_Org = _Begin;
    _Matches->_Pfx().first = _Begin;
    _Matches->_Pfx().second = _Matches->_At(0).first;
    _Matches->_Pfx().matched = _Matches->_Pfx().first != _Matches->_Pfx().second;
    _Matches->_Sfx().first = _Matches->_At(0).second;
    _Matches->_Sfx().second = _End;
    _Matches->_Sfx().matched = _Matches->_Sfx().first != _Matches->_Sfx().second;
    _Matches->_Null().first = _End;
    _Matches->_Null().second = _End;
  }
  return (true);
}

// OFFSET: 0x0043F70D
// FUNCTION: fn_02286
template <>
template <>
RxOutIt RxMatchResults::_Format1(RxOutIt _Out, const char* _Fmt_begin, const char* _Fmt_end,
                                 regex_constants::match_flag_type _Flags) const {
  return (_Flags & regex_constants::format_sed ? _Format_sed(*this, _Out, _Fmt_begin, _Fmt_end, _Flags)
                                                : _Format_default(*this, _Out, _Fmt_begin, _Fmt_end, _Flags));
}

// OFFSET: 0x0043F748
// FUNCTION: fn_02287
template <>
RxOutIt _Format_default<const char*, allocator<sub_match<const char*> >, const char*, RxOutIt>(
    const RxMatchResults& _Match, RxOutIt _Out, const char* _First, const char* _Last,
    regex_constants::match_flag_type) {
  while (_First != _Last) {
    if (*_First != '$')
      *_Out++ = *_First++;
    else if (++_First == _Last)
      *_Out++ = '$';
    else if (*_First == '$') {
      *_Out++ = '$';
      ++_First;
    } else if (*_First == '`') {
      _Out = copy(_Match.prefix().first, _Match.prefix().second, _Out);
      ++_First;
    } else if (*_First == '\'') {
      _Out = copy(_Match.suffix().first, _Match.suffix().second, _Out);
      ++_First;
    } else if (*_First == '&') {
      ++_First;
      if (_Match.size() != 0)
        _Out = copy(_Match._At(0).first, _Match._At(0).second, _Out);
    } else if ('0' <= *_First && *_First <= '9') {
      auto _Num = static_cast<unsigned int>(*_First++ - '0');
      const bool _Two_digits = _First != _Last && '0' <= *_First && *_First <= '9';
      if (_Two_digits) {
        _Num *= 10;
        _Num += static_cast<unsigned int>(*_First++ - '0');
      }
      if (_Num == 0) {
        *_Out++ = '$';
        *_Out++ = '0';
        if (_Two_digits)
          *_Out++ = '0';
      } else if (_Num < _Match.size())
        _Out = copy(_Match._At(_Num).first, _Match._At(_Num).second, _Out);
    } else {
      *_Out++ = '$';
      *_Out++ = *_First++;
    }
  }
  return (_Out);
}

// OFFSET: 0x0043F8DD
// FUNCTION: fn_02288
template <>
RxOutIt _Format_sed<const char*, allocator<sub_match<const char*> >, const char*, RxOutIt>(
    const RxMatchResults& _Match, RxOutIt _Out, const char* _First, const char* _Last,
    regex_constants::match_flag_type) {
  while (_First != _Last) {
    if (*_First == '&') {
      ++_First;
      if (_Match.size() != 0) {
        _Out = copy(_Match._At(0).first, _Match._At(0).second, _Out);
      }
    } else if (*_First != '\\') {
      *_Out++ = *_First++;
    } else if (++_First != _Last) {
      if ('0' <= *_First && *_First <= '9') {
        const auto _Num = static_cast<unsigned int>(*_First++ - '0');
        if (_Num < _Match.size()) {
          _Out = copy(_Match._At(_Num).first, _Match._At(_Num).second, _Out);
        }
      } else {
        *_Out++ = *_First++;
      }
    }
  }
  return (_Out);
}


template <>
const char* _Cmp_chrange<const char*, const char*, _Cmp_collate<regex_traits<char> > >(
    const char* _Begin1, const char* _End1, const char* _Begin2, const char* _End2,
    _Cmp_collate<regex_traits<char> > _Pred);
template <>
const char* _Cmp_chrange<const char*, const char*, _Cmp_cs<regex_traits<char> > >(
    const char* _Begin1, const char* _End1, const char* _Begin2, const char* _End2, _Cmp_cs<regex_traits<char> > _Pred);
template <>
const char* _Cmp_chrange<const char*, const char*, _Cmp_icase<regex_traits<char> > >(
    const char* _Begin1, const char* _End1, const char* _Begin2, const char* _End2,
    _Cmp_icase<regex_traits<char> > _Pred);
template <>
const char* _Compare<const char*, const char*, regex_traits<char> >(
    const char* _Begin1, const char* _End1, const char* _Begin2, const char* _End2, const regex_traits<char>& _Traits,
    regex_constants::syntax_option_type _Sflags);
template <>
const char* find<const char*, unsigned int>(const char* _First, const char* _Last, const unsigned int& _Val);
template <>
template <>
void _Buf<char>::_Insert(const char* _First, const char* _Last);
template <>
const char* _Lookup_coll<const char*, char>(const char* _First, const char* _Last, const _Sequence<char>* _Eq);
template <>
bool _Lookup_range<char>(unsigned int _Ch, const _Buf<char>* _Bufptr);


// OFFSET: 0x0043F38C
// FUNCTION: fn_02271
template <>
const char* _Cmp_chrange<const char*, const char*, _Cmp_collate<regex_traits<char> > >(
    const char* _Begin1, const char* _End1, const char* _Begin2, const char* _End2,
    _Cmp_collate<regex_traits<char> > _Pred) {
  const char* _Res = _Begin1;
  while (_Begin1 != _End1 && _Begin2 != _End2)
    if (!_Pred(*_Begin1++, *_Begin2++))
      return (_Res);
  return (_Begin2 == _End2 ? _Begin1 : _Res);
}

// OFFSET: 0x0043F3C7
// FUNCTION: fn_02272
template <>
const char* _Cmp_chrange<const char*, const char*, _Cmp_cs<regex_traits<char> > >(
    const char* _Begin1, const char* _End1, const char* _Begin2, const char* _End2,
    _Cmp_cs<regex_traits<char> > _Pred) {
  const char* _Res = _Begin1;
  while (_Begin1 != _End1 && _Begin2 != _End2)
    if (!_Pred(*_Begin1++, *_Begin2++))
      return (_Res);
  return (_Begin2 == _End2 ? _Begin1 : _Res);
}

// OFFSET: 0x0043F3F6
// FUNCTION: fn_02273
template <>
const char* _Cmp_chrange<const char*, const char*, _Cmp_icase<regex_traits<char> > >(
    const char* _Begin1, const char* _End1, const char* _Begin2, const char* _End2,
    _Cmp_icase<regex_traits<char> > _Pred) {
  const char* _Res = _Begin1;
  while (_Begin1 != _End1 && _Begin2 != _End2)
    if (!_Pred(*_Begin1++, *_Begin2++))
      return (_Res);
  return (_Begin2 == _End2 ? _Begin1 : _Res);
}

// OFFSET: 0x0043F431
// FUNCTION: fn_02274
template <>
const char* _Compare<const char*, const char*, regex_traits<char> >(
    const char* _Begin1, const char* _End1, const char* _Begin2, const char* _End2, const regex_traits<char>& _Traits,
    regex_constants::syntax_option_type _Sflags) {
  const char* _Res = _End1;
  if (_Sflags & regex_constants::icase)
    _Res = _Cmp_chrange(_Begin1, _End1, _Begin2, _End2, _Cmp_icase<regex_traits<char> >(_Traits));
  else if (_Sflags & regex_constants::collate)
    _Res = _Cmp_chrange(_Begin1, _End1, _Begin2, _End2, _Cmp_collate<regex_traits<char> >(_Traits));
  else
    _Res = _Cmp_chrange(_Begin1, _End1, _Begin2, _End2, _Cmp_cs<regex_traits<char> >());
  return (_Res);
}

// OFFSET: 0x0043F6EC
// FUNCTION: fn_02285
template <>
const char* find<const char*, unsigned int>(const char* _First, const char* _Last, const unsigned int& _Val) {
  for (; _First != _Last; ++_First) {
    if (*_First == _Val) {
      break;
    }
  }
  return (_First);
}

// OFFSET: 0x0043F9B6
// FUNCTION: fn_02289
template <>
template <>
void _Buf<char>::_Insert(const char* _First, const char* _Last) {
  while (_First != _Last)
    _Insert(*_First++);
}

// OFFSET: 0x0043FD0A
// FUNCTION: fn_02293
template <>
const char* _Lookup_coll<const char*, char>(const char* _First, const char* _Last, const _Sequence<char>* _Eq) {
  while (_Eq) {
    for (unsigned int _Ix = 0; _Ix < _Eq->_Data._Size(); _Ix += _Eq->_Sz) {
      const char* _Res = _First;
      for (size_t _Jx = 0; _Jx < _Eq->_Sz; ++_Jx) {
        if (*_Res++ != *(_Eq->_Data._Str() + _Ix + _Jx))
          break;
      }
      if (_Res == _Last)
        return (_Last);
    }
    _Eq = _Eq->_Next;
  }
  return (_First);
}

// OFFSET: 0x0043FD57
// FUNCTION: fn_02294
template <>
bool _Lookup_range<char>(unsigned int _Ch, const _Buf<char>* _Bufptr) {
  typedef make_unsigned_t<char> _Uelem;
  for (unsigned int _Ix = 0; _Ix < _Bufptr->_Size(); _Ix += 2) {
    if ((_Uelem)_Bufptr->_At(_Ix) <= _Ch && _Ch <= (_Uelem)_Bufptr->_At(_Ix + 1))
      return (true);
  }
  return (false);
}


// OFFSET: 0x00443219
// FUNCTION: fn_02439
template <>
bool RxGrpVec::_Buy(const size_type _Count) {
  _Myfirst() = nullptr;
  _Mylast() = nullptr;
  _Myend() = nullptr;
  if (_Count == 0)
    return (false);
  else if (max_size() < _Count)
    _Xlength();
  _Myfirst() = _Getal().allocate(_Count);
  _Mylast() = _Myfirst();
  _Myend() = _Myfirst() + _Count;
  return (true);
}

// OFFSET: 0x0044331F
// FUNCTION: fn_02443
template <>
RxSubVec::size_type RxSubVec::_Calculate_growth(const size_type _Newsize) const {
  const size_type _Oldcapacity = capacity();
  if (_Oldcapacity > max_size() - _Oldcapacity / 2) {
    return (_Newsize);
  }
  const size_type _Geometric = _Oldcapacity + _Oldcapacity / 2;
  if (_Geometric < _Newsize) {
    return (_Newsize);
  }
  return (_Geometric);
}

// OFFSET: 0x004433F0
// FUNCTION: fn_02445
template <>
void RxSubVec::_Change_array(pointer _Newvec, const size_type _Newsize, const size_type _Newcapacity) {
  if (_Myfirst()) {
    _Getal().deallocate(_Myfirst(), capacity());
  }
  _Myfirst() = _Newvec;
  _Mylast() = _Newvec + _Newsize;
  _Myend() = _Newvec + _Newcapacity;
}

// OFFSET: 0x0044342F
// FUNCTION: fn_02446
template <>
void RxBuilder::_Char_to_elts(const char* _First, const char* _Last, _Difft _Diff, _Sequence<char>** _Cur) {
  while (*_Cur && (unsigned int)_Diff < (*_Cur)->_Sz)
    _Cur = &(*_Cur)->_Next;
  if (!(*_Cur) || (unsigned int)_Diff != (*_Cur)->_Sz) {
    _Sequence<char>* _Node = *_Cur;
    *_Cur = new _Sequence<char>((unsigned int)_Diff);
    (*_Cur)->_Next = _Node;
  }
  (*_Cur)->_Data._Insert(_First, _Last);
}

// OFFSET: 0x00443974
// FUNCTION: fn_02458
template <>
void RxBuilder::_Discard_pattern() {
  _Destroy_node(_Root);
  _Root = nullptr;
}

// OFFSET: 0x00443C9D
// FUNCTION: fn_02465
template <>
bool RxParser::_Do_ffn(char _Ch) {
  if (_Ch == _Esc_ctrl_f)
    _Val = '\f';
  else if (_Ch == _Esc_ctrl_n)
    _Val = '\n';
  else if (_Ch == _Esc_ctrl_r)
    _Val = '\r';
  else if (_Ch == _Esc_ctrl_t)
    _Val = '\t';
  else if (_Ch == _Esc_ctrl_v)
    _Val = '\v';
  else
    return (false);
  return (true);
}

// OFFSET: 0x00443CEC
// FUNCTION: fn_02466
template <>
bool RxParser::_Do_ffnx(char _Ch) {
  if (_Ch == _Esc_ctrl_a)
    _Val = '\a';
  else if (_Ch == _Esc_ctrl_b)
    _Val = '\b';
  else
    return (false);
  return (true);
}

// OFFSET: 0x00443732
// FUNCTION: fn_02451
template <>
_Prs_ret RxParser::_ClassEscape(bool _Addit) {
  if ((_L_flags & _L_esc_bsl) && _Char == _Esc_bsl) {
    _Val = _Esc_bsl;
    _Next();
    return (_Prs_chr);
  } else if ((_L_flags & _L_esc_wsd) && _CharacterClassEscape(_Addit))
    return (_Prs_set);
  else if (_DecimalDigits()) {
    if (_Val != 0)
      _Error(regex_constants::error_escape);
    return (_Prs_chr);
  }
  return (_CharacterEscape() ? _Prs_chr : _Prs_none);
}

// OFFSET: 0x00443674
// FUNCTION: fn_02450
template <>
_Prs_ret RxParser::_ClassAtom() {
  if (_Mchar == _Meta_esc) {
    _Next();
    if (_L_flags & _L_grp_esc)
      return (_ClassEscape(false));
    else if ((_L_flags & _L_esc_ffn && _Do_ffn(_Char)) || (_L_flags & _L_esc_ffnx && _Do_ffnx(_Char))) {
      _Next();
      return (_Prs_chr);
    }
    _Val = _Meta_esc;
    return (_Prs_chr);
  } else if (_Mchar == _Meta_lsq) {
    _Next();
    if (_Mchar == _Meta_colon || _Mchar == _Meta_equal || _Mchar == _Meta_dot) {
      _Meta_type _St = _Mchar;
      _Next();
      _Do_ex_class(_St);
      return (_Prs_set);
    } else {
      _Val = _Meta_lsq;
      return (_Prs_chr);
    }
  } else if (_Mchar == _Meta_rsq || _Mchar == _Meta_eos)
    return (_Prs_none);
  else {
    _Val = _Char;
    _Next();
    return (_Prs_chr);
  }
}

// OFFSET: 0x004437A4
// FUNCTION: fn_02452
template <>
void RxParser::_ClassRanges() {
  _Prs_ret _Ret;
  for (;;) {
    if ((_Ret = _ClassAtom()) == _Prs_none) {
      return;
    }
    if (_Ret != _Prs_set) {
      if (_Val == 0 && !(_L_flags & _L_bzr_chr)) {
        _Error(regex_constants::error_escape);
      }
      if (_Mchar == _Meta_dash) {
        _Next();
        char _Chr1 = (char)_Val;
        if ((_Ret = _ClassAtom()) == _Prs_none) {
          _Nfa._Add_char_to_class((char)_Val);
          _Nfa._Add_char_to_class(_Meta_dash);
          return;
        }
        if (_Ret == _Prs_set) {
          _Error(regex_constants::error_range);
        }
        if (_Flags & regex_constants::collate) {
          _Val = _Traits.translate((char)_Val);
          _Chr1 = _Traits.translate(_Chr1);
        }
        if ((regex_traits<char>::_Uelem)_Val < (regex_traits<char>::_Uelem)_Chr1) {
          _Error(regex_constants::error_range);
        }
        _Nfa._Add_range(_Chr1, (char)_Val);
      } else {
        _Nfa._Add_char_to_class((char)_Val);
      }
    }
  }
}

// OFFSET: 0x00443B58
// FUNCTION: fn_02463
template <>
int RxParser::_Do_digits(int _Base, int _Count) {
  int _Chv;
  _Val = 0;
  while (_Count != 0 && (_Chv = _Traits.value(_Char, _Base)) != -1) {
    --_Count;
    _Val *= _Base;
    _Val += _Chv;
    _Next();
  }
  return (_Count);
}

// OFFSET: 0x00443B9F
// FUNCTION: fn_02464
template <>
void RxParser::_Do_ex_class(_Meta_type _End_arg) {
  regex_constants::error_type _Errtype = (_End_arg == _Meta_colon ? regex_constants::error_ctype
                                          : _End_arg == _Meta_equal ? regex_constants::error_collate
                                          : _End_arg == _Meta_dot ? regex_constants::error_collate
                                                                  : regex_constants::error_syntax);
  const char* _Beg = _Pat;
  _Iter_diff_t<const char*> _Diff = 0;
  while (_Mchar != _Meta_colon && _Mchar != _Meta_equal && _Mchar != _Meta_dot && _Mchar != _Meta_eos) {
    _Next();
    ++_Diff;
  }
  if (_Mchar != _End_arg)
    _Error(_Errtype);
  else if (_End_arg == _Meta_colon) {
    regex_traits<char>::char_class_type _Cls = _Traits.lookup_classname(_Beg, _Pat, (_Flags & regex_constants::icase) != 0);
    if (!_Cls)
      _Error(regex_constants::error_ctype);
    _Nfa._Add_named_class(_Cls);
  } else if (_End_arg == _Meta_equal) {
    if (_Beg == _Pat)
      _Error(regex_constants::error_collate);
    else
      _Nfa._Add_equiv(_Beg, _Pat, _Diff);
  } else if (_End_arg == _Meta_dot) {
    if (_Beg == _Pat)
      _Error(regex_constants::error_collate);
    else
      _Nfa._Add_coll(_Beg, _Pat, _Diff);
  }
  _Next();
  _Expect(_Meta_rsq, _Errtype);
}

// OFFSET: 0x004440B7
// FUNCTION: fn_02471
template <>
void RxBuilder::_Else_if(_Node_base* _Start, _Node_base* _End) {
  _Node_if* _Parent = (_Node_if*)_Start->_Next;
  _Node_base* _First = _End->_Next;
  _End->_Next = nullptr;
  _Node_base* _Last = _Current;
  _Current = _End;
  _End->_Next = nullptr;
  _Last->_Next = _End;
  while (_Parent->_Child)
    _Parent = _Parent->_Child;
  _Parent->_Child = new _Node_if(_End);
  _Parent->_Child->_Next = _First;
  _First->_Prev = _Parent->_Child;
}

// OFFSET: 0x00444125
// FUNCTION: fn_02472
template <>
void RxBuilder::_End_group(_Node_base* _Back) {
  _Node_type _Elt = _Back->_Kind == _N_group ? _N_end_group
                    : _Back->_Kind == _N_assert ? _N_end_assert
                    : _Back->_Kind == _N_neg_assert ? _N_end_assert
                                                    : _N_end_capture;
  _Link_node(new _Node_end_group(_Elt, _Fl_none, _Back));
}

// OFFSET: 0x00443987
// FUNCTION: fn_02459
template <>
void RxParser::_Disjunction() {
  _Node_base* _Pos1 = _Nfa._Getmark();
  if (!_Alternative()) {
    if (_Mchar != _Meta_bar) {
      return;
    }
    _Node_base* _Pos3 = _Nfa._Begin_group();
    _Nfa._End_group(_Pos3);
  }
  _Node_base* _Pos2 = _Nfa._Begin_if(_Pos1);
  while (_Mchar == _Meta_bar) {
    _Next();
    if (!_Alternative()) {
      _Node_base* _Pos3 = _Nfa._Begin_group();
      _Nfa._End_group(_Pos3);
    }
    _Nfa._Else_if(_Pos1, _Pos2);
  }
}

// OFFSET: 0x00443A01
// FUNCTION: fn_02460
template <>
void RxParser::_Do_assert_group(bool _Neg) {
  _Node_base* _Pos1 = _Nfa._Begin_assert_group(_Neg);
  _Disjunction();
  _Nfa._End_assert_group(_Pos1);
}

// OFFSET: 0x00443A30
// FUNCTION: fn_02461
template <>
void RxParser::_Do_capture_group() {
  _Node_base* _Pos1 = _Nfa._Begin_capture_group(++_Grp_idx);
  _Disjunction();
  _Nfa._End_group(_Pos1);
  _Finished_grps.resize(_Grp_idx + 1);
  _Finished_grps[((_Node_capture*)_Pos1)->_Idx] = true;
}

// OFFSET: 0x00443DE6
// FUNCTION: fn_02468
template <>
void RxParser::_Do_noncapture_group() {
  _Node_base* _Pos1 = _Nfa._Begin_group();
  _Disjunction();
  _Nfa._End_group(_Pos1);
}

// OFFSET: 0x00443193
// FUNCTION: fn_02438
template <>
bool RxMatcher::_Better_match() {
  for (unsigned int _Ix = 0; _Ix < _Get_ncap(); ++_Ix) {
    if (_Res._Grp_valid[_Ix] && _Tgt_state._Grp_valid[_Ix]) {
      if (_Res._Grps[_Ix]._Begin != _Tgt_state._Grps[_Ix]._Begin) {
        return (distance(_Begin, _Res._Grps[_Ix]._Begin) < distance(_Begin, _Tgt_state._Grps[_Ix]._Begin));
      }
      if (_Res._Grps[_Ix]._End != _Tgt_state._Grps[_Ix]._End) {
        return (distance(_Begin, _Res._Grps[_Ix]._End) < distance(_Begin, _Tgt_state._Grps[_Ix]._End));
      }
    }
  }
  return (false);
}

// OFFSET: 0x00443A86
// FUNCTION: fn_02462
template <>
bool RxMatcher::_Do_class(_Node_base* _Nx) {
  bool _Found;
  auto _Ch = static_cast<regex_traits<char>::_Uelem>(*_Tgt_state._Cur);
  if (_Sflags & regex_constants::icase)
    _Ch = static_cast<regex_traits<char>::_Uelem>(_Traits.translate_nocase(static_cast<char>(_Ch)));
  const char* _Res0 = _Tgt_state._Cur;
  ++_Res0;
  const char* _Resx;
  RxNodeClass* _Node = (RxNodeClass*)_Nx;
  if (_Node->_Coll && (_Resx = _Lookup_coll(_Tgt_state._Cur, _End, _Node->_Coll)) != _Tgt_state._Cur) {
    _Res0 = _Resx;
    _Found = true;
  } else if (_Node->_Ranges &&
             (_Lookup_range((regex_traits<char>::_Uelem)(_Sflags & regex_constants::collate ? _Traits.translate(static_cast<char>(_Ch))
                                                                                            : static_cast<char>(_Ch)),
                            _Node->_Ranges)))
    _Found = true;
  else if (_Ch < _Bmp_max)
    _Found = _Node->_Small && _Node->_Small->_Find(_Ch);
  else if (_Node->_Large && find(_Node->_Large->_Str(), _Node->_Large->_Str() + _Node->_Large->_Size(), _Ch) !=
                                 _Node->_Large->_Str() + _Node->_Large->_Size())
    _Found = true;
  else if (_Node->_Classes != 0 && _Traits.isctype(static_cast<char>(_Ch), _Node->_Classes))
    _Found = true;
  else if (_Node->_Equiv && _Lookup_equiv(_Ch, _Node->_Equiv, _Traits))
    _Found = true;
  else
    _Found = false;
  if (_Found == (_Node->_Flags & _Fl_negate))
    return (false);
  else {
    _Tgt_state._Cur = _Res0;
    return (true);
  }
}

// OFFSET: 0x00443D0E
// FUNCTION: fn_02467
template <>
bool RxMatcher::_Do_if(_Node_if* _Node) {
  _Tgt_state_t<const char*> _St = _Tgt_state;
  for (; _Node; _Node = _Node->_Child) {
    _Tgt_state = _St;
    if (_Match_pat(_Node->_Next))
      break;
  }
  if (!_Node)
    return (false);
  if (!_Longest)
    return (true);
  _Tgt_state_t<const char*> _Final = _Tgt_state;
  auto _Final_len = distance(_St._Cur, _Tgt_state._Cur);
  for (;;) {
    _Node = _Node->_Child;
    if (!_Node)
      break;
    _Tgt_state = _St;
    if (_Match_pat(_Node->_Next)) {
      const auto _Len = distance(_St._Cur, _Tgt_state._Cur);
      if (_Final_len < _Len) {
        _Final = _Tgt_state;
        _Final_len = _Len;
      }
    }
  }
  _Tgt_state = _Final;
  return (true);
}

// OFFSET: 0x00443E0B
// FUNCTION: fn_02469
template <>
bool RxMatcher::_Do_rep0(_Node_rep* _Node, bool _Greedy) {
  int _Ix = 0;
  _Tgt_state_t<const char*> _St = _Tgt_state;
  for (; _Ix < _Node->_Min; ++_Ix) {
    const char* _Cur = _Tgt_state._Cur;
    if (!_Match_pat(_Node->_Next)) {
      _Tgt_state = _St;
      return (false);
    } else if (_Cur == _Tgt_state._Cur)
      _Ix = _Node->_Min - 1;
  }
  _Tgt_state_t<const char*> _Final = _Tgt_state;
  bool _Matched0 = false;
  const char* _Saved_pos = _Tgt_state._Cur;
  if (_Match_pat(_Node->_End_rep->_Next)) {
    if (!_Greedy) {
      return (true);
    }
    _Final = _Tgt_state;
    _Matched0 = true;
  }
  while (_Node->_Max == -1 || _Ix++ < _Node->_Max) {
    _Tgt_state._Cur = _Saved_pos;
    _Tgt_state._Grp_valid = _St._Grp_valid;
    if (!_Match_pat(_Node->_Next))
      break;
    const char* _Mid = _Tgt_state._Cur;
    if (_Match_pat(_Node->_End_rep->_Next)) {
      if (!_Greedy) {
        return (true);
      }
      _Final = _Tgt_state;
      _Matched0 = true;
    }
    if (_Saved_pos == _Mid) {
      break;
    }
    _Saved_pos = _Mid;
  }
  _Tgt_state = _Matched0 ? _Final : _St;
  return (_Matched0);
}

// OFFSET: 0x00443F52
// FUNCTION: fn_02470
template <>
bool RxMatcher::_Do_rep(_Node_rep* _Node, bool _Greedy, int _Init_idx) {
  if (_Node->_Simple_loop == 1)
    return (_Do_rep0(_Node, _Greedy));
  bool _Matched0 = false;
  _Tgt_state_t<const char*> _St = _Tgt_state;
  _Loop_vals_t* _Psav = &_Loop_vals[_Node->_Loop_number];
  int _Loop_idx_sav = _Psav->_Loop_idx;
  const char** _Loop_iter_sav = (const char**)_Psav->_Loop_iter;
  const char* _Cur_iter = _Tgt_state._Cur;
  bool _Progress = _Init_idx == 0 || *_Loop_iter_sav != _Cur_iter;
  if (0 <= _Node->_Max && _Node->_Max <= _Init_idx)
    _Matched0 = _Match_pat(_Node->_End_rep->_Next);
  else if (_Init_idx < _Node->_Min) {
    if (!_Progress)
      _Matched0 = _Match_pat(_Node->_End_rep->_Next);
    else {
      _Psav->_Loop_idx = _Init_idx + 1;
      _Psav->_Loop_iter = &_Cur_iter;
      _Matched0 = _Match_pat(_Node->_Next);
    }
  } else if (!_Greedy) {
    _Matched0 = _Match_pat(_Node->_End_rep->_Next);
    if (!_Matched0 && _Progress) {
      _Tgt_state = _St;
      _Psav->_Loop_idx = _Init_idx + 1;
      _Psav->_Loop_iter = &_Cur_iter;
      _Matched0 = _Match_pat(_Node->_Next);
    }
  } else {
    if (_Progress) {
      _Psav->_Loop_idx = _Init_idx + 1;
      _Psav->_Loop_iter = &_Cur_iter;
      _Matched0 = _Match_pat(_Node->_Next);
    }
    if ((_Progress || 1 >= _Init_idx) && !_Matched0) {
      _Psav->_Loop_idx = _Loop_idx_sav;
      _Psav->_Loop_iter = _Loop_iter_sav;
      _Tgt_state = _St;
      _Matched0 = _Match_pat(_Node->_End_rep->_Next);
    }
  }
  if (!_Matched0)
    _Tgt_state = _St;
  _Psav->_Loop_idx = _Loop_idx_sav;
  _Psav->_Loop_iter = _Loop_iter_sav;
  return (_Matched0);
}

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

// OFFSET: 0x0044422B
// FUNCTION: fn_02477
template <>
inline void RxParser::_Expect(_Meta_type _St, regex_constants::error_type _Code) {
  if (_Mchar != _St)
    _Error(_Code);
  _Next();
}

// OFFSET: 0x00444248
// FUNCTION: fn_02478
template <>
size_t collate<char>::_Getcat(const locale::facet** _Ppf, const locale* _Ploc) {
  if (_Ppf != nullptr && *_Ppf == nullptr)
    *_Ppf = new collate<char>(_Locinfo(_Ploc->name().c_str()));
  return (_X_COLLATE);
}

// OFFSET: 0x004443C4
// FUNCTION: fn_02481
template <>
inline void RxParser::_HexDigits(int _Count) {
  if (_Do_digits(16, _Count) != 0)
    _Error(regex_constants::error_escape);
}

// OFFSET: 0x0044448E
// FUNCTION: fn_02485
template <>
vector<bool>::size_type vector<bool>::_Insert_x(const_iterator _Where, size_type _Count) {
  difference_type _Off = _Where - begin();
  if (_Count != 0) {
    if (max_size() - size() < _Count) {
      _Xlen();
    }
    this->_Myvec.resize(this->_Nw(size() + _Count), 0);
    if (empty()) {
      this->_Mysize += _Count;
    } else {
      iterator _Oldend = end();
      this->_Mysize += _Count;
      copy_backward(begin() + _Off, _Oldend, end());
    }
  }
  return (static_cast<size_type>(_Off));
}

// OFFSET: 0x00444438
// FUNCTION: fn_02484
template <>
vector<bool>::iterator vector<bool>::_Insert_n(const_iterator _Where, size_type _Count, const bool& _Val) {
  size_type _Off = _Insert_x(_Where, _Count);
  const auto _Result = begin() + static_cast<difference_type>(_Off);
  fill(_Result, _Result + static_cast<difference_type>(_Count), _Val);
  return (_Result);
}

// OFFSET: 0x0044453E
// FUNCTION: fn_02486
template <>
inline bool RxParser::_IsIdentityEscape() const {
  if (_L_flags & _L_ident_ECMA)
    switch (_Char) {
      case 'c':
      case 'd':
      case 'D':
      case 's':
      case 'S':
      case 'w':
      case 'W':
        return (false);
      default:
        return (true);
    }
  switch (_Char) {
    case _Meta_dot:
    case _Meta_lsq:
    case _Meta_esc:
    case _Meta_star:
    case _Meta_bar:
    case _Meta_caret:
    case _Meta_dlr:
      return (true);
    case _Meta_lpar:
    case _Meta_rpar:
    case _Meta_plus:
    case _Meta_query:
    case _Meta_lbr:
    case _Meta_rbr:
      return ((_L_flags & _L_ident_ERE) != 0);
    case '"':
    case '/':
      return ((_L_flags & _L_ident_awk) != 0);
    default:
      return (false);
  }
}

// OFFSET: 0x004445BA
// FUNCTION: fn_02487
template <>
inline bool RxParser::_Is_esc() const {
  const char* _Ch0 = _Pat;
  return (++_Ch0 != _End && ((!(_L_flags & _L_nex_grp) && (*_Ch0 == _Meta_lpar || *_Ch0 == _Meta_rpar)) ||
                             (!(_L_flags & _L_nex_rep) && (*_Ch0 == _Meta_lbr || *_Ch0 == _Meta_rbr))));
}

// OFFSET: 0x004445EA
// FUNCTION: fn_02488
template <>
inline bool RxMatcher::_Is_wbound() const {
  if ((_Mflags & regex_constants::match_prev_avail) || _Tgt_state._Cur != _Begin) {
    if (_Tgt_state._Cur == _End)
      return ((_Mflags & regex_constants::match_not_eow) == 0 && _Is_word(*_Prev_iter(_Tgt_state._Cur)));
    else
      return (_Is_word(*_Prev_iter(_Tgt_state._Cur)) != _Is_word(*_Tgt_state._Cur));
  } else {
    if (_Tgt_state._Cur == _End)
      return ((_Mflags & (regex_constants::match_not_bow | regex_constants::match_not_eow)) == 0);
    else
      return ((_Mflags & regex_constants::match_not_bow) == 0 && _Is_word(*_Tgt_state._Cur));
  }
}

// OFFSET: 0x00444647
// FUNCTION: fn_02489
template <>
inline _Node_base* RxBuilder::_Link_node(_Node_base* _Nx) {
  _Nx->_Prev = _Current;
  if (_Current->_Next) {
    _Nx->_Next = _Current->_Next;
    _Current->_Next->_Prev = _Nx;
  }
  _Current->_Next = _Nx;
  _Current = _Nx;
  return (_Nx);
}

// OFFSET: 0x0044467C
// FUNCTION: fn_02490
template <>
vector<bool>::iterator vector<bool>::_Make_iter(const_iterator _Where) {
  iterator _Tmp = begin();
  if (0 < this->_Mysize)
    _Tmp += _Where - begin();
  return (_Tmp);
}

// OFFSET: 0x00444D8B
// FUNCTION: fn_02497
template <>
void basic_regex<char>::_Tidy() {
  if (_Rep != nullptr && _MT_DECR(reinterpret_cast<_Atomic_counter_t&>(_Rep->_Refs)) == 0)
    _Destroy_node(_Rep);
  _Rep = nullptr;
}

// OFFSET: 0x00444B8C
// FUNCTION: fn_02495
template <>
const char* RxMatcher::_Skip(const char* _First_arg, const char* _Last, _Node_base* _Node_arg) {
  _Node_base* _Nx = _Node_arg != nullptr ? _Node_arg : _Rep;
  while (_First_arg != _Last && _Nx != nullptr) {
    switch (_Nx->_Kind) {
      case _N_nop:
        break;
      case _N_bol: {
        if (*_Prev_iter(_First_arg) != _Meta_nl) {
          _First_arg = find(_First_arg, _Last, _Meta_nl);
          if (_First_arg != _Last)
            ++_First_arg;
        }
        return (_First_arg);
      }
      case _N_eol:
        return (find(_First_arg, _Last, _Meta_nl));
      case _N_str: {
        _Node_str<char>* _Node = (_Node_str<char>*)_Nx;
        for (; _First_arg != _Last; ++_First_arg) {
          const char* _Next = _First_arg;
          if (_Compare(_First_arg, ++_Next, _Node->_Data._Str(), _Node->_Data._Str() + 1, _Traits, _Sflags) != _First_arg)
            break;
        }
        return (_First_arg);
      }
      case _N_class: {
        for (; _First_arg != _Last; ++_First_arg) {
          bool _Found;
          auto _Ch = static_cast<regex_traits<char>::_Uelem>(*_First_arg);
          RxNodeClass* _Node = (RxNodeClass*)_Nx;
          const char* _Next = _First_arg;
          ++_Next;
          if (_Node->_Coll && _Lookup_coll(_First_arg, _Next, _Node->_Coll) != _First_arg)
            _Found = true;
          else if (_Node->_Ranges &&
                   (_Lookup_range((regex_traits<char>::_Uelem)(_Sflags & regex_constants::collate
                                                                   ? _Traits.translate(static_cast<char>(_Ch))
                                                                   : static_cast<char>(_Ch)),
                                  _Node->_Ranges)))
            _Found = true;
          else if (_Ch < _Bmp_max)
            _Found = _Node->_Small && _Node->_Small->_Find(_Ch);
          else if (_Node->_Large && find(_Node->_Large->_Str(), _Node->_Large->_Str() + _Node->_Large->_Size(), _Ch) !=
                                         _Node->_Large->_Str() + _Node->_Large->_Size())
            _Found = true;
          else if (_Node->_Classes && _Traits.isctype(static_cast<char>(_Ch), _Node->_Classes))
            _Found = true;
          else if (_Node->_Equiv && _Lookup_equiv(_Ch, _Node->_Equiv, _Traits))
            _Found = true;
          else
            _Found = false;
          if (_Found != (_Node->_Flags & _Fl_negate))
            return (_First_arg);
        }
        return (_First_arg);
      }
      case _N_group:
        break;
      case _N_end_group:
        break;
      case _N_end_assert:
        _Nx = nullptr;
        break;
      case _N_capture:
        break;
      case _N_end_capture:
        break;
      case _N_if: {
        _Node_if* _Node = (_Node_if*)_Nx;
        for (; _First_arg != _Last && _Node != nullptr; _Node = _Node->_Child)
          _Last = _Skip(_First_arg, _Last, _Node->_Next);
        return (_Last);
      }
      case _N_begin:
        break;
      case _N_end:
        _Nx = nullptr;
        break;
      case _N_none:
      case _N_wbound:
      case _N_dot:
      case _N_assert:
      case _N_neg_assert:
      case _N_back:
      case _N_endif:
      case _N_rep:
      case _N_end_rep:
      default:
        return (_First_arg);
    }
    if (_Nx)
      _Nx = _Nx->_Next;
  }
  return (_First_arg);
}

// OFFSET: 0x00444DD8
// FUNCTION: fn_02499
template <>
void RxSubVec::_Tidy() {
  if (_Myfirst()) {
    _Getal().deallocate(_Myfirst(), capacity());
    _Myfirst() = nullptr;
    _Mylast() = nullptr;
    _Myend() = nullptr;
  }
}

// OFFSET: 0x00444F1F
// FUNCTION: fn_02501
template <>
void vector<bool>::_Trim(size_type _Size) {
  if (max_size() < _Size)
    _Xlen();
  const size_type _Words = this->_Nw(_Size);
  if (_Words < this->_Myvec.size())
    this->_Myvec.erase(this->_Myvec.begin() + static_cast<difference_type>(_Words), this->_Myvec.end());
  this->_Mysize = _Size;
  _Size %= _VBITS;
  if (0 < _Size)
    this->_Myvec[_Words - 1] &= (static_cast<_Vbase>(1) << _Size) - 1;
}

// OFFSET: 0x00445005
// FUNCTION: fn_02504
template <>
allocator<sub_match<const char*> >::pointer allocator<sub_match<const char*> >::allocate(const size_type _Count) {
  return (static_cast<pointer>(_Allocate<_New_alignof<value_type> >(_Get_size_of_n<sizeof(value_type)>(_Count))));
}

// OFFSET: 0x00445024
// FUNCTION: fn_02505
template <>
inline basic_string<char>& basic_string<char>::append(const size_type _Count, const char _Ch) {
  auto& _My_data = this->_Get_data();
  const size_type _Old_size = _My_data._Mysize;
  if (_Count <= _My_data._Myres - _Old_size) {
    _My_data._Mysize = _Old_size + _Count;
    char* const _Old_ptr = _My_data._Myptr();
    char_traits<char>::assign(_Old_ptr + _Old_size, _Count, _Ch);
    char_traits<char>::assign(_Old_ptr[_Old_size + _Count], char());
    return (*this);
  }
  return (_Reallocate_grow_by(_Count,
                              [](char* const _New_ptr, const char* const _Old_ptr, const size_type _Old_size,
                                 const size_type _Count, const char _Ch) {
                                char_traits<char>::copy(_New_ptr, _Old_ptr, _Old_size);
                                char_traits<char>::assign(_New_ptr + _Old_size, _Count, _Ch);
                                char_traits<char>::assign(_New_ptr[_Old_size + _Count], char());
                              },
                              _Count, _Ch));
}

// OFFSET: 0x004451D9
// FUNCTION: fn_02516
template <>
basic_string<char> collate<char>::do_transform(const char* _First, const char* _Last) const {
  size_t _Count;
  basic_string<char> _Str;
  for (_Count = static_cast<size_t>(_Last - _First); 0 < _Count;) {
    _Str.resize(_Count);
    if ((_Count = _LStrxfrm(&*_Str.begin(), &*_Str.begin() + _Str.size(), _First, _Last, &_Coll)) <= _Str.size())
      break;
  }
  _Str.resize(_Count);
  return (_Str);
}

// OFFSET: 0x00445285
// FUNCTION: fn_02519
template <>
vector<bool>::iterator vector<bool>::end() noexcept {
  return (begin() + static_cast<difference_type>(this->_Mysize));
}

// OFFSET: 0x004452A8
// FUNCTION: fn_02520
template <>
vector<unsigned int>::iterator vector<unsigned int>::erase(const_iterator _First, const_iterator _Last) {
  if (_First._Ptr != _Last._Ptr) {
    const pointer _Newlast = _Move_unchecked(_Last._Ptr, this->_Mylast(), const_cast<pointer>(_First._Ptr));
    _Destroy(_Newlast, this->_Mylast());
    this->_Mylast() = _Newlast;
  }
  return (iterator(const_cast<pointer>(_First._Ptr), addressof(this->_Get_data())));
}

// OFFSET: 0x004452D7
// FUNCTION: fn_02521
template <>
vector<bool>::iterator vector<bool>::erase(const_iterator _First_arg, const_iterator _Last_arg) {
  iterator _First = _Make_iter(_First_arg);
  iterator _Last = _Make_iter(_Last_arg);
  difference_type _Off = _First - begin();
  if (_First != _Last) {
    iterator _Next = copy(_Last, end(), _First);
    _Trim(static_cast<size_type>(_Next - begin()));
  }
  return (begin() + _Off);
}

// OFFSET: 0x0044537D
// FUNCTION: fn_02522
template <>
inline bool regex_traits<char>::isctype(char _Ch, char_class_type _Fx) const {
  if (_Fx != (char_class_type)(-1))
    return (_Getctype()->is(_Fx, _Ch));
  else
    return (_Ch == '_' || _Getctype()->is(_Ch_alnum, _Ch));
}

// OFFSET: 0x004454C3
// FUNCTION: fn_02526
template <>
void vector<bool>::resize(size_type _Newsize, bool _Val) {
  if (size() < _Newsize)
    _Insert_n(end(), _Newsize - size(), _Val);
  else if (_Newsize < size())
    erase(begin() + static_cast<difference_type>(_Newsize), end());
}

// OFFSET: 0x0044553F
// FUNCTION: fn_02527
template <>
basic_string<char> collate<char>::transform(const char* _First, const char* _Last) const {
  return (do_transform(_First, _Last));
}

// OFFSET: 0x00445573
// FUNCTION: fn_02528
template <>
inline char regex_traits<char>::translate(char _Ch) const {
  basic_string<char> _Res = _Getcoll()->transform(&_Ch, &_Ch + 1);
  return (_Res.length() == 1 ? _Res[0] : _Ch);
}

}

namespace {

struct lCBuffer {
  /* 0000 */ char m_Text[2048];
};

static_assert(sizeof(lCBuffer) == 0x800, "");

}

namespace std {
typedef _Tree_node<pair<const int, lCBuffer>, void*> RxBufNode;
typedef _Tmap_traits<int, lCBuffer, less<int>, allocator<pair<const int, lCBuffer> >, 0> RxBufTraits;
typedef pair<const int, lCBuffer> RxBufPair;
typedef _Tree_val<_Tree_simple_types<RxBufPair> > RxBufTreeVal;

template <>
template <>
RxBufNode* _Tree_comp_alloc<RxBufTraits>::_Buynode(piecewise_construct_t&&, tuple<const int&>&&, tuple<>&&);
template <>
template <>
_Tree_iterator<RxBufTreeVal> _Tree<RxBufTraits>::_Insert_at(bool _Addleft, RxBufNode* _Wherenode, RxBufPair& _Val,
                                                            RxBufNode* _Newnode);
template <>
template <>
_Tree_iterator<RxBufTreeVal> _Tree<RxBufTraits>::_Insert_hint(_Tree_const_iterator<RxBufTreeVal> _Where, RxBufPair& _Val,
                                                              RxBufNode* _Newnode);
template <>
template <>
pair<_Tree_iterator<RxBufTreeVal>, bool> _Tree<RxBufTraits>::_Insert_nohint(bool _Leftish, RxBufPair& _Val,
                                                                            RxBufNode* _Newnode);

template <>
void _Tree<RxBufTraits>::_Erase(RxBufNode* _Rootnode);
template <>
_Tree<RxBufTraits>::~_Tree() noexcept;
template <>
_Tree<RxBufTraits>::iterator _Tree<RxBufTraits>::lower_bound(const int& _Keyval);
template <>
lCBuffer& map<int, lCBuffer>::operator[](const int& _Keyval);

// OFFSET: 0x00441760
// FUNCTION: fn_02365
template <>
_Tree<RxBufTraits>::~_Tree() noexcept {
  _Tidy();
}

// OFFSET: 0x004453C8
// FUNCTION: fn_02523
template <>
_Tree<RxBufTraits>::iterator _Tree<RxBufTraits>::lower_bound(const int& _Keyval) {
  return (iterator(_Lbound(_Keyval), _STD addressof(this->_Get_data())));
}

// OFFSET: 0x00441ECB
// FUNCTION: fn_02391
template <>
lCBuffer& map<int, lCBuffer>::operator[](const int& _Keyval) {
  return (try_emplace(_Keyval).first->second);
}


template <>
void allocator<RxBufNode>::deallocate(RxBufNode* _Ptr, size_t _Count);

// OFFSET: 0x00445097
// FUNCTION: fn_02507
template <>
void allocator<RxBufNode>::deallocate(RxBufNode* _Ptr, size_t _Count) {
  _Deallocate<8, 0>(_Ptr, _Count * sizeof(RxBufNode));
}

// OFFSET: 0x004441BA
// FUNCTION: fn_02474
template <>
void _Tree<RxBufTraits>::_Erase(RxBufNode* _Rootnode) {
  for (RxBufNode* _Pnode = _Rootnode; !_Pnode->_Isnil; _Rootnode = _Pnode) {
    _Erase(_Pnode->_Right);
    _Pnode = _Pnode->_Left;
    _Alnode& _Al = this->_Getal();
    _Alnode_traits::destroy(_Al, addressof(_Rootnode->_Myval));
    RxBufNode::_Freenode0(_Al, _Rootnode);
  }
}

// OFFSET: 0x00443939
// FUNCTION: fn_02456
template <>
void _Tree_comp_alloc<RxBufTraits>::_Freenode0(RxBufNode* _Pnode) {
  RxBufNode::_Freenode0(_Getal(), _Pnode);
}

// OFFSET: 0x0044325C
// FUNCTION: fn_02440
template <>
RxBufNode* _Tree_comp_alloc<RxBufTraits>::_Buyheadnode() {
  _Alnode& _Al = _Getal();
  RxBufNode* _Pnode = _Al.allocate(1);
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

// OFFSET: 0x004432AC
// FUNCTION: fn_02441
template <>
RxBufNode* _Tree_comp_alloc<RxBufTraits>::_Buynode0() {
  _Alnode& _Al = _Getal();
  RxBufNode* _Pnode = _Al.allocate(1);
  auto& _My_data = _Get_data();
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


// OFFSET: 0x0043F328
// FUNCTION: fn_02270
template <>
template <>
RxBufNode* _Tree_comp_alloc<RxBufTraits>::_Buynode(piecewise_construct_t&& _Piecewise, tuple<const int&>&& _KeyTuple,
                                                   tuple<>&& _ValueTuple) {
  RxBufNode* _Pnode = _Buynode0();
  _Pnode->_Color = _Red;
  _Pnode->_Isnil = false;
  _TRY_BEGIN
  _Alnode_traits::construct(_Getal(), addressof(_Pnode->_Myval), _STD forward<piecewise_construct_t>(_Piecewise),
                            _STD forward<tuple<const int&> >(_KeyTuple), _STD forward<tuple<> >(_ValueTuple));
  _CATCH_ALL
  _Freenode0(_Pnode);
  _RERAISE;
  _CATCH_END
  return (_Pnode);
}

// OFFSET: 0x0043F9EF
// FUNCTION: fn_02290
template <>
template <>
_Tree_iterator<RxBufTreeVal> _Tree<RxBufTraits>::_Insert_at(bool _Addleft, RxBufNode* _Wherenode, RxBufPair& _Val,
                                                            RxBufNode* _Newnode) {
  RxBufTreeVal& _My_data = this->_Get_data();
  if (max_size() - 1 <= _My_data._Mysize) {
    _Destroy_if_node(_Newnode);
    _Xlength_error("map/set<T> too long");
  }
  RxBufNode* _Newnode2 = _Buy_if_not_node(_Newnode, _STD forward<RxBufPair&>(_Val));
  ++_My_data._Mysize;
  _Newnode2->_Parent = _Wherenode;
  if (_Wherenode == _My_data._Myhead) {
    _My_data._Root() = _Newnode2;
    _My_data._Lmost() = _Newnode2;
    _My_data._Rmost() = _Newnode2;
  } else if (_Addleft) {
    _Wherenode->_Left = _Newnode2;
    if (_Wherenode == _My_data._Lmost()) {
      _My_data._Lmost() = _Newnode2;
    }
  } else {
    _Wherenode->_Right = _Newnode2;
    if (_Wherenode == _My_data._Rmost()) {
      _My_data._Rmost() = _Newnode2;
    }
  }
  for (RxBufNode* _Pnode = _Newnode2; _Pnode->_Parent->_Color == this->_Red;) {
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
  return (_Tree_iterator<RxBufTreeVal>(_Newnode2, _STD addressof(_My_data)));
}

// OFFSET: 0x0043FB0F
// FUNCTION: fn_02291
template <>
template <>
_Tree_iterator<RxBufTreeVal> _Tree<RxBufTraits>::_Insert_hint(_Tree_const_iterator<RxBufTreeVal> _Where, RxBufPair& _Val,
                                                              RxBufNode* _Newnode) {
  _Tree_const_iterator<RxBufTreeVal> _Next;
  bool _Leftish = false;
  RxBufTreeVal& _My_data = this->_Get_data();
  _TRY_BEGIN
  if (size() == 0) {
    return (_Insert_at(true, _My_data._Myhead, _STD forward<RxBufPair&>(_Val), _Newnode));
  } else {
    if (_Where == begin()) {
      if (_DEBUG_LT_PRED(this->_Getcomp(), this->_Kfn(_Val), this->_Key(_Where._Ptr))) {
        return (_Insert_at(true, _Where._Ptr, _STD forward<RxBufPair&>(_Val), _Newnode));
      }
    } else if (_Where == end()) {
      if (_DEBUG_LT_PRED(this->_Getcomp(), this->_Key(_My_data._Rmost()), this->_Kfn(_Val))) {
        return (_Insert_at(false, _My_data._Rmost(), _STD forward<RxBufPair&>(_Val), _Newnode));
      }
    } else if (_DEBUG_LT_PRED(this->_Getcomp(), this->_Kfn(_Val), this->_Key(_Where._Ptr)) &&
               _DEBUG_LT_PRED(this->_Getcomp(), this->_Key((--(_Next = _Where))._Ptr), this->_Kfn(_Val))) {
      if (_Next._Ptr->_Right->_Isnil) {
        return (_Insert_at(false, _Next._Ptr, _STD forward<RxBufPair&>(_Val), _Newnode));
      } else {
        return (_Insert_at(true, _Where._Ptr, _STD forward<RxBufPair&>(_Val), _Newnode));
      }
    } else if (_DEBUG_LT_PRED(this->_Getcomp(), this->_Key(_Where._Ptr), this->_Kfn(_Val)) &&
               (++(_Next = _Where) == end() ||
                _DEBUG_LT_PRED(this->_Getcomp(), this->_Kfn(_Val), this->_Key(_Next._Ptr)))) {
      if (_Where._Ptr->_Right->_Isnil) {
        return (_Insert_at(false, _Where._Ptr, _STD forward<RxBufPair&>(_Val), _Newnode));
      } else {
        return (_Insert_at(true, _Next._Ptr, _STD forward<RxBufPair&>(_Val), _Newnode));
      }
    }
  }
  _CATCH_ALL
  _Destroy_if_node(_Newnode);
  _RERAISE;
  _CATCH_END
  return (_Insert_nohint(_Leftish, _STD forward<RxBufPair&>(_Val), _Newnode).first);
}

// OFFSET: 0x0043FC34
// FUNCTION: fn_02292
template <>
template <>
pair<_Tree_iterator<RxBufTreeVal>, bool> _Tree<RxBufTraits>::_Insert_nohint(bool _Leftish, RxBufPair& _Val,
                                                                            RxBufNode* _Newnode) {
  RxBufTreeVal& _My_data = this->_Get_data();
  _TRY_BEGIN
  RxBufNode* _Wherenode = _My_data._Myhead;
  RxBufNode* _Trynode = _Wherenode->_Parent;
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
  _Tree_iterator<RxBufTreeVal> _Where = _Tree_iterator<RxBufTreeVal>(_Wherenode, addressof(_My_data));
  if (!_Addleft) {
  } else if (_Where == begin()) {
    return (pair<_Tree_iterator<RxBufTreeVal>, bool>(
        _Insert_at(true, _Wherenode, _STD forward<RxBufPair&>(_Val), _Newnode), true));
  } else {
    --_Where;
  }
  if (_DEBUG_LT_PRED(this->_Getcomp(), this->_Key(_Where._Ptr), this->_Kfn(_Val))) {
    return (pair<_Tree_iterator<RxBufTreeVal>, bool>(
        _Insert_at(_Addleft, _Wherenode, _STD forward<RxBufPair&>(_Val), _Newnode), true));
  } else {
    _Destroy_if_node(_Newnode);
    return (pair<_Tree_iterator<RxBufTreeVal>, bool>(_Where, false));
  }
  _CATCH_ALL
  _Destroy_if_node(_Newnode);
  _RERAISE;
  _CATCH_END
}

}

namespace {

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
const char* GetFormatString(const char* in_pFmt, ...) {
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
std::string MaskODBCConnectionPassword(std::string in_ConnectStr) {
  std::regex pattern("PWD=.*?;");
  return std::regex_replace(in_ConnectStr, pattern, std::string("PWD=XXX;"));
}

// OFFSET: 0x0044266A
// FUNCTION: fn_02420
const char* NIPAddapter(const NIPAddr& in_IPAddr) {
  // GLOBAL: gl_00162
  static ThreadSafeBuffer buffer;

  in_addr addr;
  addr.s_addr = in_IPAddr.m_IPAddr;
  _snprintf_s(buffer.GetBuffer(), sizeof(lCBuffer), _TRUNCATE, "%s", inet_ntoa(addr));
  return buffer.GetBuffer();
}
