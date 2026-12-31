#include "RagnarokServer/shared/CODBC.h"

// OFFSET: 0x00450FE7
// FUNCTION: fn_02628
CODBC::CODBC() : m_hEnv(NULL), m_hDbc(NULL), m_hStmt(NULL) {
}

// OFFSET: 0x00450FFB
// FUNCTION: fn_02629
CODBC::~CODBC() {
  this->fn_02631();
}

// OFFSET: 0x00451057
// FUNCTION: fn_02631
void CODBC::fn_02631() {
  if (m_hDbc != NULL) {
    SQLDisconnect(m_hDbc);
    SQLFreeHandle(SQL_HANDLE_DBC, m_hDbc);
    m_hDbc = NULL;
  }
  if (m_hEnv != NULL) {
    SQLFreeHandle(SQL_HANDLE_ENV, m_hEnv);
    m_hEnv = NULL;
  }
}
