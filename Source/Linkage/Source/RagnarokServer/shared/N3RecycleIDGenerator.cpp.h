#pragma once

#include "RagnarokServer/InterServer/Instant_Map/InstantMapIDGenerator.h"
#include <algorithm>

namespace std {
// OFFSET: 0x00455D38
// FUNCTION: fn_02778
template <>
_Deque_unchecked_iterator<_Deque_val<_Deque_simple_types<unsigned int>>> _Find_unchecked1<_Deque_unchecked_iterator<_Deque_val<_Deque_simple_types<unsigned int>>>, unsigned int>(
    _Deque_unchecked_iterator<_Deque_val<_Deque_simple_types<unsigned int>>> _First,
    const _Deque_unchecked_iterator<_Deque_val<_Deque_simple_types<unsigned int>>> _Last, const unsigned int& _Val, false_type) {
  for (; _First != _Last; ++_First)
    if (*_First == _Val)
      break;
  return (_First);
}

// OFFSET: 0x00455D7F
// FUNCTION: fn_02779
template <>
_Deque_unchecked_iterator<_Deque_val<_Deque_simple_types<unsigned int>>> _Find_unchecked<_Deque_unchecked_iterator<_Deque_val<_Deque_simple_types<unsigned int>>>, unsigned int>(
    const _Deque_unchecked_iterator<_Deque_val<_Deque_simple_types<unsigned int>>> _First,
    const _Deque_unchecked_iterator<_Deque_val<_Deque_simple_types<unsigned int>>> _Last, const unsigned int& _Val) {
  return (_Find_unchecked1(_First, _Last, _Val, false_type{}));
}

// OFFSET: 0x00455DA9
// FUNCTION: fn_02780
template <>
deque<unsigned int>::iterator find<deque<unsigned int>::iterator, unsigned int>(
    deque<unsigned int>::iterator _First, const deque<unsigned int>::iterator _Last, const unsigned int& _Val) {
  _Adl_verify_range(_First, _Last);
  _Seek_wrapped(_First, _Find_unchecked(_Get_unwrapped(_First), _Get_unwrapped(_Last), _Val));
  return (_First);
}
}
