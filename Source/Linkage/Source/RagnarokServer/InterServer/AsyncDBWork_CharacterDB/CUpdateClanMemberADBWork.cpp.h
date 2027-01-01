#pragma once

#include <xstring>

namespace std {

// OFFSET: 0x004013E6
// FUNCTION: fn_00031
template <>
inline basic_string<char>::~basic_string() noexcept {
  _Tidy_deallocate();
}

// OFFSET: 0x004014AE
// FUNCTION: fn_00034
template <>
inline basic_string<char>& basic_string<char>::operator=(const basic_string<char>& _Right) {
  if (this != addressof(_Right)) {
    auto& _Right_data = _Right._Get_data();
    assign(_Right_data._Myptr(), _Right_data._Mysize);
  }
  return (*this);
}

// OFFSET: 0x004016AB
// FUNCTION: fn_00045
template <>
inline basic_string<char>::size_type basic_string<char>::_Calculate_growth(const size_type _Requested) const {
  const size_type _Max = max_size();
  auto& _My_data = this->_Get_data();
  const size_type _Masked = _Requested | this->_ALLOC_MASK;
  if (_Masked > _Max) {
    return (_Max);
  }
  const size_type _Old = _My_data._Myres;
  if (_Old > _Max - _Old / 2) {
    return (_Max);
  }
  return (_Max_value(_Masked, _Old + _Old / 2));
}

}

#include <windows.h>
#include <sql.h>
#include <sqlext.h>
#include "RagnarokServer/InterServer/AsyncDBWork_CharacterDB/CUpdateClanMemberADBWork.h"
#include "RagnarokServer/InterServer/CClanMgr.h"
#include "RagnarokServer/shared/N3ODBCHandler.h"
