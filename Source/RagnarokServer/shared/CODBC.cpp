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
