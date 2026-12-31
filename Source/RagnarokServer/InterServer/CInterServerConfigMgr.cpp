#include "RagnarokServer/InterServer/CInterServerConfigMgr.h"

#include <windows.h>
#include <new>

#include "RagnarokServer/InterServer/CStringCrypt.h"
#include "RagnarokServer/InterServer/InterServer.h"

struct lcBoolStringResult {
  /* 0000 */ bool first;
  /* 0004 */ std::string second;

  lcBoolStringResult(std::pair<bool, const char*>&& right);
};

// OFFSET: 0x00408464
// FUNCTION: fn_00395
lcBoolStringResult::lcBoolStringResult(std::pair<bool, const char*>&& right) : first(right.first), second(right.second) {
}

namespace std {
// OFFSET: 0x00408495
// FUNCTION: fn_00396
template <>
template <>
inline pair<bool, string>::pair(bool&& _Val1, string&& _Val2) noexcept : first(_STD forward<bool>(_Val1)), second(_STD forward<string>(_Val2)) {
}

// OFFSET: 0x0040852E
// FUNCTION: fn_00398
template <>
inline pair<bool, string> make_pair(bool&& _Val1, string&& _Val2) {
  return (pair<bool, string>(_STD forward<bool>(_Val1), _STD forward<string>(_Val2)));
}
}

// GLOBAL: gl_00193
CInterServerConfigMgr* CInterServerConfigMgr::m_cpSelf = NULL;

// OFFSET: 0x00408560
// FUNCTION: fn_00399
CInterServerConfigMgr::CInterServerConfigMgr() : unknown_0080(-1) {
  m_bOK = false;
  std::pair<bool, std::string> result = this->Init();
  if (!result.first) {
    ::MessageBoxA(NULL, result.second.c_str(), "InterServerConfig fail", MB_OK);
    return;
  }
  m_bOK = true;
}

// OFFSET: 0x00408651
// FUNCTION: fn_00401
CInterServerConfigMgr::~CInterServerConfigMgr() {
}

// OFFSET: 0x004086F2
// FUNCTION: fn_00403
std::pair<bool, std::string> CInterServerConfigMgr::Init() {
  {
    CStringCrypt crypt(0x0A5C0A01, 0x40B00502, 0x030ED253, "G1F2AEBJKNHLCD3IM");

    char dbPwd[128];
    memset(dbPwd, 0, sizeof(dbPwd));
    ::GetPrivateProfileStringA("ETC", "DB", "", dbPwd, sizeof(dbPwd), g_interServerConfigFile);
    std::pair<bool, std::string> db = crypt.Decrypt(dbPwd);
    if (!db.first)
      return std::make_pair(false, db.second + std::string("\n") + std::string("db password fail INTER.inf->ETC->DB"));
    m_CharacterPwd = db.second;
    m_LogPwd = db.second;
    m_IPInfoPwd = db.second;

    char globalPwd[128];
    memset(globalPwd, 0, sizeof(globalPwd));
    ::GetPrivateProfileStringA("ETC", "GLOBAL_DB", dbPwd, globalPwd, sizeof(globalPwd), g_interServerConfigFile);
    std::pair<bool, std::string> global = crypt.Decrypt(globalPwd);
    if (!global.first)
      return std::make_pair(false, global.second + std::string("\n") + std::string("db password fail INTER.inf->ETC->GLOBAL_DB"));
    m_GlobalInfoPwd = global.second;
    m_ScriptPwd = global.second;
  }
  return std::make_pair(true, "good");
}

// OFFSET: 0x00408A9B
// FUNCTION: fn_00404
bool CInterServerConfigMgr::CreateInstance() {
  if (m_cpSelf != NULL)
    return false;
  m_cpSelf = new (std::nothrow) CInterServerConfigMgr();
  if (m_cpSelf == NULL)
    return false;
  if (!m_cpSelf->isOK()) {
    delete m_cpSelf;
    m_cpSelf = NULL;
    return false;
  }
  return true;
}

// OFFSET: 0x00408B08
// FUNCTION: fn_00405
void CInterServerConfigMgr::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}
