#include <winsock2.h>
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <string>
#include <utility>

namespace std {
// OFFSET: 0x004255A2
// FUNCTION: fn_01270
template <>
inline basic_string<char>& basic_string<char>::operator=(basic_string<char>&& _Right) noexcept {
  if (this != _STD addressof(_Right)) {
    _Tidy_deallocate();
    this->_Move_alloc(_Right._Getal());
    _Assign_rv_contents(_STD move(_Right), bool_constant<_Always_equal_after_move<allocator<char> > >{});
  }
  return (*this);
}
// OFFSET: 0x0042552E
// FUNCTION: fn_01268
template <>
inline basic_string<char> operator+(basic_string<char>&& _Left, const char* const _Right) {
  return (_STD move(_Left.append(_Right)));
}
}

#include "RagnarokServer/InterServer/InterServer.h"
#include "RagnarokServer/InterServer/CClanMgr.h"
#include "RagnarokServer/InterServer/CCommandBroadcaster.h"
#include "RagnarokServer/InterServer/CEntryQueueMgr.h"
#include "RagnarokServer/InterServer/CFullDumpAnalysisHelper.h"
#include "RagnarokServer/InterServer/CInterServerConfigMgr.h"
#include "RagnarokServer/InterServer/CIsvrSchedulerIdentity.h"
#include "RagnarokServer/InterServer/CManagerAuth.h"
#include "RagnarokServer/InterServer/ExpParameter.h"
#include "RagnarokServer/InterServer/FriendDB.h"
#include "RagnarokServer/InterServer/GVar.h"
#include "RagnarokServer/InterServer/GuildStorageMgr.h"
#include "RagnarokServer/InterServer/MServerLog.h"
#include "RagnarokServer/InterServer/PartyDB.h"
#include "RagnarokServer/InterServer/ProcessThread.h"
#include "RagnarokServer/InterServer/Ranking/CRankingMgr.h"
#include "RagnarokServer/shared/CMapInfoMgr.h"
#include "RagnarokServer/shared/CMemorialDungeonFileLog.h"
#include "RagnarokServer/shared/CProgrammerSupportLog.h"
#include "RagnarokServer/shared/CServerInfoMgr.h"
#include "RagnarokServer/shared/N2IDGenerator36.h"
#include "RagnarokServer/shared/N2System/N2SystemMgr.h"
#include "RagnarokServer/shared/N3DataTransferMgr.h"
#include "RagnarokServer/shared/N3Inter.h"
#include "RagnarokServer/shared/N3MessageMgr.h"
#include "RagnarokServer/shared/N3MessageQueue.h"
#include "RagnarokServer/shared/N3Object.h"
#include "RagnarokServer/shared/N3Thread.h"
#include "RagnarokServer/shared/NIPAddr.h"
#include "RagnarokServer/InterServer/IGuildInfoDB.h"
#include "RagnarokServer/InterServer/IGuildMgr.h"
#include "RagnarokServer/InterServer/PartyMgr.h"
#include "RagnarokServer/InterServer/ServerManager/CMsvrMgr.h"
#include "RagnarokServer/InterServer/UserMgr.h"
#include "RagnarokServer/InterServer/ZSvr/CZsvrMgr.h"
#include "RagnarokServer/shared/NCriticalErrorLog.h"
#include "RagnarokServer/shared/NOutputTextMgr.h"
#include "RagnarokServer/shared/NSF_nexus_server_framework/ODBC_open_database_connectivity/NODBCSessionMgr.h"
#include "RagnarokServer/shared/shared.h"

class CButton {
public:
  /* 0000 */ HWND m_hWnd;
  /* 0004 */ int m_id;
  /* 0008 */ int m_x;
  /* 000C */ int m_y;
  /* 0010 */ int m_width;
  /* 0014 */ int m_height;

  CButton(int id);
  ~CButton();

  // INLINED
  int GetX() const {
    return m_x;
  }
  // INLINED
  int GetY() const {
    return m_y;
  }
  // INLINED
  int GetWidth() const {
    return m_width;
  }
  void OnCreate(HWND hParent, HINSTANCE hInstance, int x, int y, int width, int height, const char* text);
};

static_assert(sizeof(CButton) == 0x18, "");

void ServerIdentity(void (*in_pOutput)(const char*));

void WriteServerIdentity(const char* in_pText);

// OFFSET: 0x0042841F
// FUNCTION: fn_01320
CButton::CButton(int id) : m_hWnd(NULL), m_id(id), m_x(0), m_y(0), m_width(0), m_height(0) {
}

// OFFSET: 0x0042843E
// FUNCTION: fn_01321
void CButton::OnCreate(HWND hParent, HINSTANCE hInstance, int x, int y, int width, int height, const char* text) {
  m_x = x;
  m_y = y;
  m_width = width;
  m_height = height;
  m_hWnd = CreateWindowExA(0, "button", text, 0x50000001, x, y, width, height, hParent, (HMENU)m_id, hInstance, NULL);
}

// GLOBAL: gl_00191
CButton g_criticalLogButton(20);

// GLOBAL: gl_00190
CButton g_traceLogButton(21);

// GLOBAL: gl_00187
int g_lastLineCnt = -1;

// GLOBAL: gl_00188
int g_unknown4e2f20;

// GLOBAL: gl_00189
int g_unknown4e2f3c;

// GLOBAL: gl_00052
int g_guildWarEnabled = 1;

// GLOBAL: gl_00029
const char* g_interServerConfigFile = ".\\Inter.inf";

// GLOBAL: gl_00126
int g_maxUserCount;

// GLOBAL: gl_00127
CFriendDB g_friendDB;

// GLOBAL: gl_00125
CIGuildInfoDB g_guildInfoDB;

// GLOBAL: gl_00262
CIGuildSkillDB g_guildSkillDB;

// GLOBAL: gl_00123
CPartyMgr g_partyMgr;

// GLOBAL: gl_00124
CUserMgr g_userMgr;

// OFFSET: 0x004259CC
// FUNCTION: fn_01282
void CheckServerIdentity() {
  bool bOutput = NCriticalErrorLog::GetObj()->GetOutput();
  NCriticalErrorLog::GetObj()->SetOutput(true);

  NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\interserver.cpp", 1090,
                                        "========== server identity check start ...");
  NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\interserver.cpp", 1091,
                                        "build version : %s", "Mar 23 2020 16:25:42");
  ServerIdentity(WriteServerIdentity);
  NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\interserver.cpp", 1095,
                                        "========== server identity check end ...");

  NCriticalErrorLog::GetObj()->SetOutput(bOutput);
}

// OFFSET: 0x00425A56
// FUNCTION: fn_01283
int GetGuildWarEnabled(int in_Type) {
  return in_Type != 0 ? 0 : g_guildWarEnabled;
}

// OFFSET: 0x00425A68
// FUNCTION: fn_01284
void OnPaint(HWND hWnd) {
  PAINTSTRUCT ps;
  BeginPaint(hWnd, &ps);
  RECT rect;
  GetClientRect(hWnd, &rect);
  FillRect(ps.hdc, &rect, static_cast<HBRUSH>(GetStockObject(WHITE_BRUSH)));

  if (NOutputTextMgr::GetObj() != NULL) {
    g_lastLineCnt = NOutputTextMgr::GetObj()->GetMaxLineCnt();
    int line = 0;
    for (int y = 300; y > 60; y -= 16, line++) {
      std::string text = NOutputTextMgr::GetObj()->GetText(g_lastLineCnt - line);
      if (text.empty())
        break;
      TextOutA(ps.hdc, 10, y, text.c_str(), text.length());
    }
  }

  char buffer[1024];
  memset(buffer, 0, sizeof(buffer));
  sprintf_s(buffer, sizeof(buffer), "ZSVR : %d", CZsvrMgr::GetObj()->GetCount());
  TextOutA(ps.hdc, 10, 316, buffer, strlen(buffer));
  sprintf_s(buffer, sizeof(buffer), "SVRMGR : %d", CMsvrMgr::GetObj()->GetClientCount());
  TextOutA(ps.hdc, 10, 332, buffer, strlen(buffer));

  sprintf_s(buffer, sizeof(buffer), "no");
  if (NCriticalErrorLog::GetObj()->GetOutput())
    sprintf_s(buffer, sizeof(buffer), "yes");
  TextOutA(ps.hdc, g_criticalLogButton.GetX() + g_criticalLogButton.GetWidth() + 5, g_criticalLogButton.GetY(), buffer, strlen(buffer));

  sprintf_s(buffer, sizeof(buffer), "no");
  if (Trace == TraceF)
    sprintf_s(buffer, sizeof(buffer), "yes");
  TextOutA(ps.hdc, g_traceLogButton.GetX() + g_traceLogButton.GetWidth() + 5, g_traceLogButton.GetY(), buffer, strlen(buffer));

  EndPaint(hWnd, &ps);
}

// OFFSET: 0x00425CF3
// FUNCTION: fn_01285
void WriteServerIdentity(const char* in_pText) {
  NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\interserver.cpp", 1082, "%s", in_pText);
}

// OFFSET: 0x004268E8
// FUNCTION: fn_01287
LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam) {
  switch (message) {
  case WM_CREATE: {
    int x = LOWORD(GetDialogBaseUnits());
    int y = HIWORD(GetDialogBaseUnits());
    g_criticalLogButton.OnCreate(hWnd, reinterpret_cast<LPCREATESTRUCTA>(lParam)->hInstance, x + 400, y, 160, 21, "critical log");
    g_traceLogButton.OnCreate(hWnd, reinterpret_cast<LPCREATESTRUCTA>(lParam)->hInstance, x + 400, y + 22, 160, 21, "trace log");
    break;
  }
  case WM_COMMAND:
    switch (LOWORD(wParam)) {
    case 20:
      NCriticalErrorLog::GetObj()->SetOutput(!NCriticalErrorLog::GetObj()->GetOutput());
      InvalidateRect(hWnd, NULL, FALSE);
      break;
    case 21:
      Trace = Trace != TraceF ? TraceF : fn_00038;
      InvalidateRect(hWnd, NULL, FALSE);
      break;
    }
    break;
  case WM_CHAR:
    g_unknown4e2f3c++;
    if (g_unknown4e2f3c > 1)
      g_unknown4e2f3c = 0;
    break;
  case WM_CLOSE:
    NCriticalErrorLog::GetObj()->WriteFmtAlways("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\interserver.cpp", 447, "WM_CLOSE found");
    break;
  case WM_PAINT:
    OnPaint(hWnd);
    break;
  case WM_DESTROY:
    NCriticalErrorLog::GetObj()->WriteFmtAlways("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\interserver.cpp", 518, "WM_DESTROY found");
    PostQuitMessage(0);
    break;
  case WM_TIMER:
    if (g_lastLineCnt != NOutputTextMgr::GetObj()->GetMaxLineCnt())
      InvalidateRect(hWnd, NULL, TRUE);
    break;
  case WM_RBUTTONDOWN:
    InvalidateRect(hWnd, NULL, TRUE);
    break;
  case WM_RBUTTONDBLCLK:
    g_unknown4e2f20 = 1;
    break;
  case WM_MBUTTONDOWN:
    if (CIGuildMgr::GetObj() != NULL) {
      int GDID = GetPrivateProfileIntA("DEBUG", "OUTGUILDINFO", 0, g_interServerConfigFile);
      if (GDID == 0)
        return 0;
      CIGuildMgr::GetObj()->OutGuildInfo(GDID);
    }
    break;
  }
  return DefWindowProcA(hWnd, message, wParam, lParam);
}


struct PairBoolString {
  /* 0000 */ bool first;
  /* 0004 */ std::string second;

  PairBoolString(const bool& in_First, const std::string& in_Second);
  PairBoolString(std::pair<bool, const char*>&& in_Right);
};

// OFFSET: 0x004254F5
// FUNCTION: fn_01267
PairBoolString::PairBoolString(const bool& in_First, const std::string& in_Second) : first(in_First), second(in_Second) {
}

// FOLDED: fn_00395
PairBoolString::PairBoolString(std::pair<bool, const char*>&& in_Right) : first(in_Right.first), second(in_Right.second) {
}

// OFFSET: 0x00425570
// FUNCTION: fn_01269
PairBoolString MakePairBoolString(const bool& in_First, const std::string& in_Second) {
  return PairBoolString(in_First, in_Second);
}



// OFFSET: 0x00425617
// FUNCTION: fn_01272
void DestroyManagers() {
  CMServerLog::DestroyInstance();
  CRankingMgr::DestroyInstance();
  CGuildStorageMgr::DestroyInstance();
  CManagerAuth::DestroyInstance();
  CIGuildMgr::DestroyInstance();
  N2SystemMgr::DestroyInstance();
  CClanMgr::DestroyInstance();
  WSACleanup();
  CMapInfoMgr::DestroyInstance();
  CEntryQueueMgr::DestroyInstance();
  CServerInfoMgr::DestroyInstance();
  NODBCSessionMgr::GetObj()->End();
  NODBCSessionMgr::DestroyInstance();
  NOutputTextMgr::DestroyInstance();
  CMsvrMgr::DestroyInstance();
  CCommandBroadcaster::DestroyInstance();
  CZsvrMgr::DestroyInstance();
  N2IDGenerator36::DestroyInstance();
  N3DataTransferMgr::DestroyInstance();
  N3MessageMgr::DestroyInstance();
  CIsvrSchedulerIdentity::DestroyInstance();
  CMemorialDungeonFileLog::DestroyInstance();
  CProgrammerSupportLog::DestroyInstance();
  CGVar::DestroyInstance();
  CInterServerConfigMgr::DestroyInstance();
  CFullDumpAnalysisHelper::DestroyInstance();
}

// GLOBAL: gl_00217
int g_unknown4e2ee0;

// GLOBAL: gl_00218
int g_unknown4e2ee4;

// GLOBAL: gl_00228
CExpParameter g_unknown4e3088;

// OFFSET: 0x004256A0
// FUNCTION: fn_01273
BOOL DB_Init_FileDsn() {
  if (!CClanMgr::CreateInstance()) {
    MessageBoxA(NULL, "CClanMgr error", "CClanMgr::CreateInstance()", MB_OK);
    return FALSE;
  }
  g_unknown4e3088.Init();
  if (!N2SystemMgr::CreateInstance()) {
    MessageBoxA(NULL, "Create Instance Error", "Nsystem", MB_OK);
    return FALSE;
  }
  if (!CIGuildMgr::CreateInstance()) {
    MessageBoxA(NULL, "Create Instance Error", "CIGuildMgr", MB_OK);
    return FALSE;
  }
  CIGuildMgr::GetObj()->Init(g_unknown4e2ee4);
  if (!CRankingMgr::CreateInstance()) {
    MessageBoxA(NULL, "CreateInstance()", "CRankingMgr", MB_OK);
    return FALSE;
  }
  if (GetGuildWarEnabled(0))
    CIGuildMgr::GetObj()->LoadAgitGuild();
  g_partyMgr.Init(g_unknown4e2ee0);
  return TRUE;
}

// OFFSET: 0x00425744
// FUNCTION: fn_01274
std::string CInterServerConfigMgr::GetCharacterPwd() {
  return m_CharacterPwd;
}

// OFFSET: 0x0042577D
// FUNCTION: fn_01275
std::string CInterServerConfigMgr::GetGlobalInfoPwd() {
  return m_GlobalInfoPwd;
}

class CZsvrAcceptThread : public N3Thread, public N3Inter, public N3Object {
public:
  static CZsvrAcceptThread* m_cpSelf;

private:
  /* 0038 */ bool m_bOK;
  /* 003C */ N3MessageQueue m_MessageQueue;
  /* 0074 */ SOCKET m_ListenSocket;
  /* 0078 */ fd_set m_ReadSet;
  /* 017C */ unsigned long m_IPAddr;
  /* 0180 */ short m_Port;

public:
  static bool CreateInstance(const unsigned long in_IPAddr, const short in_Port);
  static void DestroyInstance();
  // INLINED
  static __forceinline CZsvrAcceptThread* GetObj() {
    return m_cpSelf;
  }
  bool Begin();
  // OFFSET: 0x004257B6
  // FUNCTION: fn_01276
  NIPAddr GetIPAddr() {
    return NIPAddr(m_IPAddr);
  }
  // OFFSET: 0x0042585C
  // FUNCTION: fn_01279
  int GetPort() {
    return m_Port;
  }
};

// OFFSET: 0x004257EA
// FUNCTION: fn_01277
std::string CInterServerConfigMgr::GetIPInfoPwd() {
  return m_IPInfoPwd;
}

// OFFSET: 0x00425823
// FUNCTION: fn_01278
std::string CInterServerConfigMgr::GetLogPwd() {
  return m_LogPwd;
}

// OFFSET: 0x00425864
// FUNCTION: fn_01280
std::string CInterServerConfigMgr::GetScriptPwd() {
  return m_ScriptPwd;
}

// GLOBAL: gl_00224
HWND g_mainWindow;

// OFFSET: 0x0042589D
// FUNCTION: fn_01281
BOOL InitWindow(HINSTANCE in_hInstance, int in_nCmdShow) {
  WNDCLASSEXA windowClass;
  windowClass.cbSize = sizeof(WNDCLASSEXA);
  windowClass.style = CS_DBLCLKS | CS_CLASSDC;
  windowClass.lpfnWndProc = WndProc;
  windowClass.cbClsExtra = 0;
  windowClass.cbWndExtra = 0;
  windowClass.hInstance = GetModuleHandleA(NULL);
  windowClass.hIcon = NULL;
  windowClass.hCursor = NULL;
  windowClass.hbrBackground = NULL;
  windowClass.lpszMenuName = NULL;
  windowClass.lpszClassName = "Ragnarok";
  windowClass.hIconSm = NULL;
  RegisterClassExA(&windowClass);

  char title[260] = "INTER";
  _snprintf(title, sizeof(title), "INTER - INTERNATIONAL SC%d.%d.X (%s)", 14, 2, "Mar 23 2020 16:25:42");

  HWND hWnd = CreateWindowExA(0, "Ragnarok", title, WS_OVERLAPPEDWINDOW, 100, 100, 700, 400, GetDesktopWindow(), NULL, windowClass.hInstance, NULL);
  if (hWnd == NULL)
    return FALSE;
  ShowWindow(hWnd, in_nCmdShow);
  UpdateWindow(hWnd);
  SetTimer(hWnd, 0, 1000, NULL);
  g_mainWindow = hWnd;
  return TRUE;
}

#include "RagnarokServer/InterServer/CNpcProvideExpInfoMgr.h"
#include "RagnarokServer/InterServer/Instant_Map/InstantMapMgr.h"
#include "RagnarokServer/InterServer/Memorial_Dungeon/MemorialDungeonMgr.h"
#include "RagnarokServer/InterServer/ServerExpInfoMgr.h"
#include "RagnarokServer/InterServer/ServerManager/CMsvrAcceptHandler.h"
#include "RagnarokServer/InterServer/ServerManager/CMsvrAcceptThread.h"
#include "RagnarokServer/InterServer/Statistics/StatisticsMgr.h"
#include "RagnarokServer/InterServer/ZSvr/CZsvrAcceptHandler.h"
#include "RagnarokServer/shared/CServerInfoMgr.h"
#include "RagnarokServer/shared/MyMiniDumpUnhandledExceptionHandler.h"
#include "RagnarokServer/shared/N2System/DBLog/N2DBLogMgr.h"
#include "RagnarokServer/shared/ThreadSafeBuffer.h"

class CCharacterDBManager {
private:
  static CCharacterDBManager* m_cpSelf;

public:
  static bool CreateInstance(const std::string& in_ConnectStr);
  static void DestroyInstance();
  // INLINED
  static __forceinline CCharacterDBManager* GetObj() {
    return m_cpSelf;
  }
  bool Begin();
  void Connect();
  void End();
};

class CProcessThread {
public:
  static bool CreateInstance();
  static void DestroyInstance();
  bool Begin();
  void End();
};

// GLOBAL: gl_00214
int g_usePrivateIP;

// GLOBAL: gl_00245
bool g_unknown4e2f4c;

// GLOBAL: gl_00246
int g_unknown4e2f18;

// GLOBAL: gl_00267
int g_maxUserLimit;

// GLOBAL: gl_00219
int g_unknown4e2ef0;

// GLOBAL: gl_00220
int g_packetLog;

// OFFSET: 0x00425D18
// FUNCTION: fn_01286
PairBoolString Startup() {
  if (!CFullDumpAnalysisHelper::CreateInstance())
    return std::make_pair(false, "CFullDumpAnalysisHelper::CreateInstance()");
  if (!CInterServerConfigMgr::CreateInstance())
    return std::make_pair(false, "CInterServerConfigMgr::CreateInstance()");
  if (!CGVar::CreateInstance())
    return std::make_pair(false, "CGVar::CreateInstance()");

  CheckServerIdentity();

  if (!CMemorialDungeonFileLog::CreateInstance())
    return std::make_pair(false, "CMemorialDungeonFileLog::CreateInstance()");
  if (!CProgrammerSupportLog::CreateInstance())
    return std::make_pair(false, "CProgrammerSupportLog::CreateInstance()");
  if (!CIsvrSchedulerIdentity::CreateInstance())
    return std::make_pair(false, "CIsvrSchedulerIdentity::CreateInstance()");
  if (!N3MessageMgr::CreateInstance())
    return std::make_pair(false, "N3MessageMgr::CreateInstance()");
  if (!N3DataTransferMgr::CreateInstance())
    return std::make_pair(false, "N3DataTransferMgr::CreateInstance()");
  if (!CServerExpInfoMgr::CreateInstance())
    return std::make_pair(false, "Create Instance Error");
  if (!CServerExpInfoMgr::GetObj()->Init())
    return std::make_pair(false, "Init InstanceCServerExpInfoMgr");
  if (!NOutputTextMgr::CreateInstance())
    return std::make_pair(false, "NOutputTextMgr::CreateInstance()");
  if (!NODBCSessionMgr::CreateInstance())
    return std::make_pair(false, "NODBCSessionMgr::CreateInstance()");
  if (!NODBCSessionMgr::GetObj()->Begin())
    return std::make_pair(false, "InstanceNODBCSessionMgr()->Start()");

  {
    std::string globalDSN = std::string("FILEDSN=.\\") + std::string("globalinfo.dsn") + std::string(";PWD=") +
        CInterServerConfigMgr::GetObj()->GetGlobalInfoPwd() + std::string(";");
    std::pair<bool, std::string> globalResult = NODBCSessionMgr::GetObj()->InsertSession(g_globalDSN, globalDSN, 10);
    if (!globalResult.first)
      return MakePairBoolString(false, globalResult.second);

    std::string characterDSN = std::string("FILEDSN=.\\") + std::string("character.dsn") + std::string(";PWD=") +
        CInterServerConfigMgr::GetObj()->GetCharacterPwd() + std::string(";");
    std::pair<bool, std::string> characterResult = NODBCSessionMgr::GetObj()->InsertSession(g_characterDSN, characterDSN, 10);
    if (!characterResult.first)
      return MakePairBoolString(false, characterResult.second);

    std::string scriptDSN = std::string("FILEDSN=.\\") + std::string("script.dsn") + std::string(";PWD=") +
        CInterServerConfigMgr::GetObj()->GetScriptPwd() + std::string(";");
    std::pair<bool, std::string> scriptResult = NODBCSessionMgr::GetObj()->InsertSession(g_scriptDSN, scriptDSN, 2);
    if (!scriptResult.first)
      return MakePairBoolString(false, scriptResult.second);

    if (!CServerInfoMgr::CreateInstance())
      return std::make_pair(false, "CServerInfoMgr::CreateInstance()");
    g_usePrivateIP = CServerInfoMgr::GetObj()->Init(4, -1);
  }

  if (!CManagerAuth::CreateInstance())
    return std::make_pair(false, "CAdministratorRightMgr::CreateInstance()");
  if (!CEntryQueueMgr::CreateInstance())
    return std::make_pair(false, "CEntryQueueMgr::CreateInstance()");
  if (!N2IDGenerator36::CreateInstance())
    return std::make_pair(false, "N2IDGenerator36::CreateInstance()");

  WSADATA wsaData;
  if (WSAStartup(MAKEWORD(2, 2), &wsaData) == SOCKET_ERROR)
    return std::make_pair(false, "WSAStartup()");
  InitializeSharedLib(1, GetPrivateProfileIntA("ETC", "LOG", 0, g_interServerConfigFile));
  StartCompletionThreads();

  if (GetPrivateProfileIntA("SETTING", "GUILDWAR", 1, g_interServerConfigFile) == 0)
    g_guildWarEnabled = 0;

  g_sleepTime = GetPrivateProfileIntA("SETTING", "SLEEP", 0, g_interServerConfigFile) + 1;
  if (g_sleepTime > 1)
    g_sleepTime = 1;

  g_maxUserLimit = GetPrivateProfileIntA("MAXVALUE", "MAXUSER", 20000, g_interServerConfigFile);
  if (g_maxUserLimit == 0 || g_maxUserLimit < 20000)
    g_maxUserLimit = 20000;

  g_unknown4e2ee0 = GetPrivateProfileIntA("MAXVALUE", "MAXPARTY", 10000, g_interServerConfigFile);
  if (g_unknown4e2ee0 == 0)
    g_unknown4e2ee0 = 10000;

  g_unknown4e2ee4 = GetPrivateProfileIntA("MAXVALUE", "MAXGUILD", 0, g_interServerConfigFile);
  if (g_unknown4e2ee4 == 0)
    g_unknown4e2ee4 = 25000;
  else if (g_unknown4e2ee4 < 25000)
    g_unknown4e2ee4 = 25000;
  g_unknown4e2ee4 += 5000;

  GetPrivateProfileIntA("ETC", "ALLGUILDSEND", 0, g_interServerConfigFile);
  g_unknown4e2ef0 = 0;
  g_unknown4e2ef4 = GetPrivateProfileIntA("ETC", "USERCOUNTER", 0, g_interServerConfigFile);
  int criticalLog = GetPrivateProfileIntA("ETC", "CRITICAL_LOG", 0, g_interServerConfigFile);
  NCriticalErrorLog::GetObj()->SetOutput(criticalLog != 0);
  g_packetLog = GetPrivateProfileIntA("ETC", "PACKET_LOG", 0, g_interServerConfigFile);
  g_broadcastLog = GetPrivateProfileIntA("ETC", "BROADCAST_LOG", 0, g_interServerConfigFile);

  if (!CMapInfoMgr::CreateInstance(std::string("FILEDSN=.\\ipinfo.dsn;PWD=") + CInterServerConfigMgr::GetObj()->GetIPInfoPwd()))
    return std::make_pair(false, "CMapInfoMgr::CreateInstance()");
  if (!DB_Init_FileDsn())
    return std::make_pair(false, "DB_Init_FileDsn()");
  g_userMgr.Init(g_maxUserLimit);

  if (!CMsvrMgr::CreateInstance())
    return std::make_pair(false, "CMsvrMgr::CreateInstance()");
  CMsvrMgr::GetObj()->Init(40);
  if (!CZsvrMgr::CreateInstance())
    return std::make_pair(false, "CZsvrMgr::CreateInstance()");
  if (!CCommandBroadcaster::CreateInstance())
    return std::make_pair(false, "CCommonRelayMgr::CreateInstance()");
  CZsvrMgr::GetObj()->InitPool(40);

  if (!CNpcProvideExpInfoMgr::CreateInstance())
    return std::make_pair(false, "CNpcProvideExpInfoMgr::CreateInstance()");
  if (!CNpcProvideExpInfoMgr::GetObj()->LoadFromDB())
    return std::make_pair(false, "InstanceCNpcProvideExpInfoMgr()->Init()");
  if (!CGuildStorageMgr::CreateInstance())
    return std::make_pair(false, "CGuildStorageMgr::CreateInstance()");
  if (!CMServerLog::CreateInstance())
    return std::make_pair(false, "CMServerLog::CreateInstance()");
  return std::make_pair(true, "good");
}

// OFFSET: 0x00426AE2
// FUNCTION: fn_01288
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
  if (!CMyMiniDumpUnhandledExceptionHandler::CreateInstance(NULL))
    return 0;
  if (!NCriticalErrorLog::CreateInstance())
    return 0;
  if (!NTraceLog::CreateInstance())
    return 0;
  NTraceLog::GetObj()->SetOutput(true);

  HANDLE mutex = CreateMutexA(NULL, FALSE, "Global\\Ragnarok Inter Server");
  if (WaitForSingleObject(mutex, 0) != WAIT_OBJECT_0) {
    MessageBoxA(NULL, "Another Inter Server is Still Executing", NULL, MB_OK);
    return 0;
  }
  if (!InitWindow(hInstance, nCmdShow))
    return 0;

  PairBoolString startup = Startup();
  if (!startup.first) {
    MessageBoxA(NULL, startup.second.c_str(), "Startup()", MB_OK);
    return 0;
  }

  unsigned long ipAddr = CServerInfoMgr::GetObj()->GetServerPrivateIPAddr(CServerInfoMgr::GetObj()->m_LocalServerInfo.m_SID);
  if (ipAddr == 0)
    g_usePrivateIP = 0;
  unsigned short port;
  if (g_usePrivateIP != 0) {
    port = CServerInfoMgr::GetObj()->GetServerPrivatePort(CServerInfoMgr::GetObj()->m_LocalServerInfo.m_SID);
  } else {
    ipAddr = CServerInfoMgr::GetObj()->GetLocalIPAddr(0);
    port = CServerInfoMgr::GetObj()->GetLocalPort();
  }

  MSG msg;
  memset(&msg, 0, sizeof(msg));
  int idleCount = 0;

  std::string globalDSN = std::string("FILEDSN=.\\") + std::string("globalinfo.dsn") + std::string(";PWD=") + CInterServerConfigMgr::GetObj()->GetGlobalInfoPwd();
  if (!CGlobalDBManager::CreateInstance(globalDSN))
    MessageBoxA(NULL, "CGlobalDBManager::CreateInstance()", "CGlobalDBManager", MB_OK);
  if (!CGlobalDBManager::GetObj()->Begin())
    MessageBoxA(NULL, "InstanceCGlobalDBManager()->Start()", "CGlobalDBManager", MB_OK);
  CGlobalDBManager::GetObj()->Connect();

  std::string characterDSN = std::string("FILEDSN=.\\") + std::string("character.dsn") + std::string(";PWD=") + CInterServerConfigMgr::GetObj()->GetCharacterPwd();
  if (!CCharacterDBManager::CreateInstance(characterDSN))
    MessageBoxA(NULL, "CCharacterDBManager::CreateInstance()", "CCharacterDBManager", MB_OK);
  if (!CCharacterDBManager::GetObj()->Begin())
    MessageBoxA(NULL, "InstanceCCharacterDBManager()->Start()", "CCharacterDBManager", MB_OK);
  CCharacterDBManager::GetObj()->Connect();

  std::string logDSN = "";
  logDSN = std::string("FILEDSN=.\\") + std::string("log.dsn") + ";PWD=" + CInterServerConfigMgr::GetObj()->GetLogPwd();
  if (!N2DBLogMgr::CreateInstance(GetPrivateProfileIntA("SETTING", "database log work thread number", 2, g_interServerConfigFile), logDSN)) {
    MessageBoxA(NULL, "DB Log Manager Error", "N2DBLogMgr", MB_OK);
    return 0;
  }
  if (!CInstantMapMgr::CreateInstance()) {
    MessageBoxA(NULL, "Create Instance Error", "InstantMapMgr", MB_OK);
    return 0;
  }
  if (!CMemorialDungeonMgr::CreateInstance()) {
    MessageBoxA(NULL, "Create Instance Error", "MemorialDungeonMgr", MB_OK);
    return 0;
  }
  if (!CProcessThread::CreateInstance()) {
    MessageBoxA(NULL, "Create Instance Error", "ProcessThread", MB_OK);
    return 0;
  }
  if (!CStatisticsMgr::CreateInstance()) {
    MessageBoxA(NULL, "Create Instance Error", "StatisticsMgr", MB_OK);
    return 0;
  }
  if (!CZsvrAcceptHandler::CreateInstance()) {
    MessageBoxA(NULL, "Create Instance Error", "CZsvrAcceptHandler", MB_OK);
    return 0;
  }
  CZsvrAcceptHandler::GetObj()->Init(g_usePrivateIP != 0, 40);
  if (!CZsvrAcceptThread::CreateInstance(ipAddr, port)) {
    MessageBoxA(NULL, "Create Instance Error", "CZsvrAcceptThread", MB_OK);
    return 0;
  }
  if (!CMsvrAcceptHandler::CreateInstance()) {
    MessageBoxA(NULL, "Create Instance Error", "CMsvrAcceptHandler", MB_OK);
    return 0;
  }
  CMsvrAcceptHandler::GetObj()->Init(40);

  {
    char mgrIPBuffer[260] = "127.0.0.1";
    GetPrivateProfileStringA("Server Manager", "ip", "127.0.0.1", mgrIPBuffer, sizeof(mgrIPBuffer), g_interServerConfigFile);
    NIPAddr mgrIPAddr = NIPAddr(std::string(mgrIPBuffer));
    int mgrPort = GetPrivateProfileIntA("Server Manager", "port", 4000, g_interServerConfigFile);
    if (mgrIPAddr.GetIPAddr() == NIPAddr(std::string("127.0.0.1")).GetIPAddr()) {
      mgrIPAddr = NIPAddr(CServerInfoMgr::GetObj()->GetServerIPAddr(CServerInfoMgr::GetObj()->m_LocalServerInfo.m_SID));
      mgrPort = CServerInfoMgr::GetObj()->GetServerPort(CServerInfoMgr::GetObj()->m_LocalServerInfo.m_SID);
    }

    if (mgrIPAddr.GetIPAddr() == CZsvrAcceptThread::GetObj()->GetIPAddr().GetIPAddr() && mgrPort == CZsvrAcceptThread::GetObj()->GetPort()) {
      char buffer[1024];
      memset(buffer, 0, sizeof(buffer));
      _snprintf_s(buffer, sizeof(buffer), _TRUNCATE, "duplicate accept ip/port found\nZSVR %s(%d)\nMGR %s(%d)",
                  NIPAddapter(CZsvrAcceptThread::GetObj()->GetIPAddr()), CZsvrAcceptThread::GetObj()->GetPort(), NIPAddapter(mgrIPAddr), mgrPort);
      MessageBoxA(NULL, buffer, "MGR Accept Thread", MB_OK);
      ExitProcess(0);
      return 0;
    }
    if (!CMsvrAcceptThread::CreateInstance(mgrIPAddr, mgrPort)) {
      MessageBoxA(NULL, "Create Instance Error", "CMsvrAcceptThread", MB_OK);
      ExitProcess(0);
      return 0;
    }
  }
  if (!N2DBLogMgr::GetObj()->Start()) {
    MessageBoxA(NULL, "Start() Error", "N2DBLogMgr", MB_OK);
    return 0;
  }
  if (!InstanceCProcessThread()->Begin()) {
    MessageBoxA(NULL, "Start() Error", "ProcessThread", MB_OK);
    return 0;
  }
  if (!CZsvrAcceptThread::GetObj()->Begin()) {
    MessageBoxA(NULL, "Start() Error", "InstanceCZsvrAcceptThread", MB_OK);
    return 0;
  }
  if (!CMsvrAcceptThread::GetObj()->Begin()) {
    MessageBoxA(NULL, "Start() Error", "CMsvrAcceptThread", MB_OK);
    return 0;
  }

  g_unknown4e2f4c = true;
  while (msg.message != WM_QUIT) {
    if (PeekMessageA(&msg, NULL, 0, 0, PM_REMOVE)) {
      TranslateMessage(&msg);
      DispatchMessageA(&msg);
    } else {
      if (idleCount++ > 100) {
        Sleep(1);
        idleCount = 0;
      }
      if (g_unknown4e2f18 == 1 && g_userMgr.GetUserCount() == 0)
        DestroyWindow(g_mainWindow);
    }
  }

  CNpcProvideExpInfoMgr::GetObj()->SaveToDB();
  CZsvrAcceptThread::GetObj()->End();
  CZsvrAcceptThread::DestroyInstance();
  CZsvrAcceptHandler::DestroyInstance();
  CMsvrAcceptThread::GetObj()->End();
  CMsvrAcceptThread::DestroyInstance();
  CMsvrAcceptHandler::DestroyInstance();
  InstanceCProcessThread()->End();
  N2DBLogMgr::GetObj()->Stop();
  CIGuildMgr::GetObj()->GuildInfoAllUpdate();
  CStatisticsMgr::DestroyInstance();
  CProcessThread::DestroyInstance();
  CMemorialDungeonMgr::DestroyInstance();
  CInstantMapMgr::DestroyInstance();
  N2DBLogMgr::DestroyInstance();
  CNpcProvideExpInfoMgr::DestroyInstance();
  CServerExpInfoMgr::DestroyInstance();
  CCharacterDBManager::GetObj()->End();
  CCharacterDBManager::DestroyInstance();
  CGlobalDBManager::GetObj()->End();
  CGlobalDBManager::DestroyInstance();
  DestroyManagers();
  NTraceLog::DestroyInstance();
  NCriticalErrorLog::DestroyInstance();
  CMyMiniDumpUnhandledExceptionHandler::DestroyInstance();
  ExitProcess(0);
  return 0;
}
