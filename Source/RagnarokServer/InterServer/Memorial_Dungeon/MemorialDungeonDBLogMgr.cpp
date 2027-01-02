#include "RagnarokServer/InterServer/Memorial_Dungeon/MemorialDungeonDBLogMgr.h"

#include <new>

#include "RagnarokServer/InterServer/Memorial_Dungeon/MemorialDungeonConfig.h"
#include "RagnarokServer/InterServer/Memorial_Dungeon/MemorialDungeonDBLog.h"
#include "RagnarokServer/shared/N2System/DBLog/N2DBLogMgr.h"
#include "RagnarokServer/shared/NCriticalErrorLog.h"

// GLOBAL: gl_00210
CMemorialDungeonDBLogMgr* CMemorialDungeonDBLogMgr::m_cpSelf = NULL;

// OFFSET: 0x0042E14D
// FUNCTION: fn_01540
CMemorialDungeonDBLogMgr::CMemorialDungeonDBLogMgr() {
  m_bOK = false;
  if (this->Create())
    m_bOK = true;
}

// OFFSET: 0x0042E18F
// FUNCTION: fn_01541
CMemorialDungeonDBLogMgr::~CMemorialDungeonDBLogMgr() {
}

// OFFSET: 0x0042E1F6
// FUNCTION: fn_01543
void CMemorialDungeonDBLogMgr::Add(const int in_Type, const std::string in_MemorialDungeonName, const std::string in_Name,
                                        const unsigned long in_hPartyID, const int in_Value) {
  if (CMemorialDungeonConfig::GetObj()->m_DatabaseLogOutput == 0)
    return;

  CMemorialDungeonDBLog* log = new (std::nothrow) CMemorialDungeonDBLog(in_Type, in_MemorialDungeonName, in_Name, in_hPartyID, in_Value);
  if (log == NULL) {
    NCriticalErrorLog::GetObj()->WriteFmt(
        "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\memorial dungeon\\memorialdungeondblogmgr.cpp", 108, "check");
    return;
  }
  if (!N2DBLogMgr::GetObj()->Push(log)) {
    NCriticalErrorLog::GetObj()->WriteFmt(
        "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\memorial dungeon\\memorialdungeondblogmgr.cpp", 113, "check");
    delete log;
  }
}

// OFFSET: 0x0042E307
// FUNCTION: fn_01544
bool CMemorialDungeonDBLogMgr::CreateInstance() {
  if (m_cpSelf != NULL)
    return false;

  m_cpSelf = new (std::nothrow) CMemorialDungeonDBLogMgr();
  if (m_cpSelf == NULL)
    return false;
  if (!m_cpSelf->isOK()) {
    delete m_cpSelf;
    m_cpSelf = NULL;
    return false;
  }
  return true;
}

// OFFSET: 0x0042E371
// FUNCTION: fn_01545
void CMemorialDungeonDBLogMgr::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}
