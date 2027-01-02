#include "RagnarokServer/InterServer/ITPMgr.h"

// GLOBAL: gl_00209
CITPMgr g_itpMgr;

// OFFSET: 0x0042B7C1
// FUNCTION: fn_01456
CITPMgr::CITPMgr() {
}

// OFFSET: 0x0042B98C
// FUNCTION: fn_01462
CITPMgr::~CITPMgr() {
  std::map<int, ITPInfo*>::iterator it = m_itp.begin();
  while (it != m_itp.end()) {
    delete it->second;
    it = m_itp.erase(it);
  }

  m_effect.erase(m_effect.begin(), m_effect.end());
  m_itemName.erase(m_itemName.begin(), m_itemName.end());
}

