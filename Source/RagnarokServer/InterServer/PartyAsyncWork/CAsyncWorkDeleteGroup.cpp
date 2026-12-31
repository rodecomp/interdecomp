#include "RagnarokServer/InterServer/PartyAsyncWork/CAsyncWorkDeleteGroup.h"

#include <string>
#include <windows.h>
#include <sql.h>
#include <sqlext.h>
#include "RagnarokServer/InterServer/PartyDB.h"
#include "RagnarokServer/shared/NODBCSessionHandler.h"

// GLOBAL: gl_00230
const char* CAsyncWorkDeleteGroup::m_cpWorkName = "DeleteGroup";

// OFFSET: 0x004295CB
// FUNCTION: fn_01361
CAsyncWorkDeleteGroup::CAsyncWorkDeleteGroup() : NAsyncWork(m_cpWorkName) {
  m_groupId = 0;
  SecureZeroMemory(m_targetName, sizeof(m_targetName));
}

// OFFSET: 0x004296D5
// FUNCTION: fn_01364
CAsyncWorkDeleteGroup::~CAsyncWorkDeleteGroup() {
}

// OFFSET: 0x00429849
// FUNCTION: fn_01370
void CAsyncWorkDeleteGroup::Set(unsigned long groupId, const char* targetName) {
  this->m_Key = groupId;
  this->m_groupId = groupId;
  if (targetName != NULL) {
    lstrcpynA(this->m_targetName, targetName, sizeof(this->m_targetName));
  }
}

// OFFSET: 0x00429872
// FUNCTION: fn_01371
void CAsyncWorkDeleteGroup::Reset() {
  this->m_groupId = 0;
  SecureZeroMemory(this->m_targetName, sizeof(this->m_targetName));
}

// OFFSET: 0x00429886
// FUNCTION: fn_01372
bool CAsyncWorkDeleteGroup::Process() {
  NODBCSessionHandler session(g_characterDSN);
  if (lstrlenA(this->m_targetName) != 0) {
    SQLLEN indicator = SQL_NTS;
    session.BindParameter(1, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, sizeof(this->m_targetName), 0, this->m_targetName, 0, &indicator);
    SQLRETURN result = session.ExecDirect("{call DeleteGroupByName(?)}");
    if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result && SQL_NO_DATA != result) {
      session.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\partyasyncwork\\casyncworkdeletegroup.cpp", 53, NULL);
      session.Disconnect();
    }
  } else {
    SQLLEN indicator = 0;
    session.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &this->m_groupId, 0, &indicator);
    SQLRETURN result = session.ExecDirect("{call usp_DeleteGroup(?)}");
    if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result && SQL_NO_DATA != result) {
      session.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\partyasyncwork\\casyncworkdeletegroup.cpp", 71, NULL);
      session.Disconnect();
    }
  }

  return false;
}
