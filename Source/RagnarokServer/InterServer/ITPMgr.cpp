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
  std::map<int, ITPInfo*>::iterator it = unknown_0004.begin();
  while (it != unknown_0004.end()) {
    delete it->second;
    it = unknown_0004.erase(it);
  }

  unknown_0014.erase(unknown_0014.begin(), unknown_0014.end());
  unknown_000C.erase(unknown_000C.begin(), unknown_000C.end());
}

