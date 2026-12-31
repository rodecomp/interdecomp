#pragma once

#include <string>
#include <utility>

class CInterServerConfigMgr {
private:
  static CInterServerConfigMgr* m_cpSelf;

public:
  static bool CreateInstance();
  static void DestroyInstance();
  // INLINED
  static CInterServerConfigMgr* GetObj() {
    return m_cpSelf;
  }

private:
  /* 0004 */ bool m_bOK;
  /* 0008 */ std::string m_GlobalInfoPwd;
  /* 0020 */ std::string m_CharacterPwd;
  /* 0038 */ std::string m_LogPwd;
  /* 0050 */ std::string m_ScriptPwd;
  /* 0068 */ std::string m_IPInfoPwd;
  /* 0080 */ int unknown_0080;

  CInterServerConfigMgr();
  virtual ~CInterServerConfigMgr();

public:
  std::string GetCharacterPwd();
  std::string GetGlobalInfoPwd();
  std::string GetIPInfoPwd();
  std::string GetLogPwd();
  std::string GetScriptPwd();
  // INLINED
  bool isOK() const {
    return m_bOK;
  }

private:
  std::pair<bool, std::string> Init();
};

static_assert(sizeof(CInterServerConfigMgr) == 0x84, "");
