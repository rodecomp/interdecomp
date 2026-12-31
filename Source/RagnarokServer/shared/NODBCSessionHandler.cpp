#include "RagnarokServer/shared/NODBCSessionHandler.h"
#include <cstring>

// OFFSET: 0x0043EE23
// FUNCTION: fn_02261
std::string NODBCSessionHandler::GetErrorString() {
  if (this->m_statement == NULL) {
    return "odbc statement handler null";
  }

  char state[64];
  char message[1024];
  memset(state, 0, sizeof(state));
  memset(message, 0, sizeof(message));
  SQLINTEGER nativeError = 0;
  std::string errorString;

  for (int i = 1; i < 10; ++i) {
    SQLRETURN result = SQLGetDiagRecA(SQL_HANDLE_STMT, this->m_statement, i, reinterpret_cast<SQLCHAR*>(state), &nativeError,
                                      reinterpret_cast<SQLCHAR*>(message), sizeof(message), NULL);
    if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
      break;
    }

    errorString += std::string(message);
  }

  return errorString.empty() ? "unknown" : errorString;
}

// OFFSET: 0x0043F009
// FUNCTION: fn_02262
SQLRETURN NODBCSessionHandler::MoreResults() {
  return SQLMoreResults(this->m_statement);
}
