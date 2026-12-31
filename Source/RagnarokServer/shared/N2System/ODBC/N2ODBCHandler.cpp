#include "RagnarokServer/shared/N2System/ODBC/N2ODBCHandler.h"

// OFFSET: 0x00455FDF
// FUNCTION: fn_02790
N2ODBCHandler::N2ODBCHandler(N2ODBCCtrl& in_ODBCCtrl) : m_vcODBCCtrl(&in_ODBCCtrl), m_hStmt(SQL_NULL_HSTMT) {
  m_bOK = false;
  if (this->fn_01924())
    m_bOK = true;
}

// OFFSET: 0x0045600D
// FUNCTION: fn_02791
N2ODBCHandler::~N2ODBCHandler() {
  if (m_hStmt != SQL_NULL_HSTMT) {
    SQLCloseCursor(m_hStmt);
    SQLFreeHandle(SQL_HANDLE_STMT, m_hStmt);
    m_hStmt = SQL_NULL_HSTMT;
  }
}
