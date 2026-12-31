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

// OFFSET: 0x0040137B
// FUNCTION: fn_00030
CUpdateClanMemberADBWork::CUpdateClanMemberADBWork() : m_AID(0), m_GID(0), m_clanID(0), m_type(0) {
  this->SetName("CUpdateClanMemberADBWork");
  this->Reset();
}

// OFFSET: 0x004015AB
// FUNCTION: fn_00039
void CUpdateClanMemberADBWork::OnComplete() {
  CClanMgr::GetObj()->UpdateClanMember(m_clanID, m_AID, m_GID, m_type);
}

// OFFSET: 0x004015C3
// FUNCTION: fn_00040
void CUpdateClanMemberADBWork::Set(int AID, int GID, int clanID, int type) {
  m_nUnknown001C = AID;
  m_GID = GID;
  m_clanID = clanID;
  m_type = type;
}

// OFFSET: 0x004015E2
// FUNCTION: fn_00041
void CUpdateClanMemberADBWork::Reset() {
  m_AID = 0;
  m_GID = 0;
  m_clanID = 0;
  m_type = 0;
}

// OFFSET: 0x004015F6
// FUNCTION: fn_00043
int CUpdateClanMemberADBWork::ExecQuery(N3ODBCCtrl& ctrl) {
  N3ODBCHandler handler(ctrl);
  handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_GID, 0, nullptr);
  int result = 1;
  SQLRETURN sqlResult = handler.ExecDirect("{call usp_updateClanMember(?)}");
  if (SQL_SUCCESS == sqlResult || SQL_SUCCESS_WITH_INFO == sqlResult) {
    result = 0;
  } else {
    handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\asyncdbwork(characterdb)\\cupdateclanmemberadbwork.cpp", 43, nullptr);
  }
  return result;
}
