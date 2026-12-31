#include <winsock2.h>
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <string>

#include "RagnarokServer/InterServer/InterServer.h"
#include "RagnarokServer/InterServer/CFullDumpAnalysisHelper.h"
#include "RagnarokServer/InterServer/CInterServerConfigMgr.h"
#include "RagnarokServer/InterServer/CIsvrSchedulerIdentity.h"
#include "RagnarokServer/InterServer/GVar.h"
#include "RagnarokServer/InterServer/ProcessThread.h"
#include "RagnarokServer/shared/N3DataTransferMgr.h"
#include "RagnarokServer/shared/N3MessageMgr.h"
#include "RagnarokServer/shared/NIPAddr.h"
#include "RagnarokServer/InterServer/IGuildInfoDB.h"
#include "RagnarokServer/InterServer/IGuildMgr.h"
#include "RagnarokServer/InterServer/PartyMgr.h"
#include "RagnarokServer/InterServer/ServerManager/CMsvrMgr.h"
#include "RagnarokServer/InterServer/UserMgr.h"
#include "RagnarokServer/InterServer/ZSvr/CZsvrMgr.h"
#include "RagnarokServer/shared/NCriticalErrorLog.h"
#include "RagnarokServer/shared/NOutputTextMgr.h"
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
  void fn_01321(HWND hParent, HINSTANCE hInstance, int x, int y, int width, int height, const char* text);
};

static_assert(sizeof(CButton) == 0x18, "");

void fn_02644(void (*in_pOutput)(const char*));

void WriteServerIdentity(const char* in_pText);

// OFFSET: 0x0042841F
// FUNCTION: fn_01320
CButton::CButton(int id) : m_hWnd(NULL), m_id(id), m_x(0), m_y(0), m_width(0), m_height(0) {
}

// OFFSET: 0x0042843E
// FUNCTION: fn_01321
void CButton::fn_01321(HWND hParent, HINSTANCE hInstance, int x, int y, int width, int height, const char* text) {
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
  fn_02644(WriteServerIdentity);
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
    g_criticalLogButton.fn_01321(hWnd, reinterpret_cast<LPCREATESTRUCTA>(lParam)->hInstance, x + 400, y, 160, 21, "critical log");
    g_traceLogButton.fn_01321(hWnd, reinterpret_cast<LPCREATESTRUCTA>(lParam)->hInstance, x + 400, y + 22, 160, 21, "trace log");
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
      CIGuildMgr::GetObj()->fn_01073(GDID);
    }
    break;
  }
  return DefWindowProcA(hWnd, message, wParam, lParam);
}


struct PairBoolString {
  /* 0000 */ bool first;
  /* 0004 */ std::string second;

  PairBoolString(const bool& in_First, const std::string& in_Second);
};

// OFFSET: 0x004254F5
// FUNCTION: fn_01267
PairBoolString::PairBoolString(const bool& in_First, const std::string& in_Second) : first(in_First), second(in_Second) {
}


// OFFSET: 0x00425570
// FUNCTION: fn_01269
PairBoolString fn_01269(const bool& in_First, const std::string& in_Second) {
  return PairBoolString(in_First, in_Second);
}


void fn_00855();
void fn_01713();
void fn_00381();
void fn_00337();
void fn_01054();
void fn_02744();
void fn_01221();
void fn_02575();
void fn_01176();
void fn_02539();
void fn_02720();
void fn_00365();
void fn_02685();
void fn_02614();
void fn_02683();
void fn_00405();

class NODBCSessionMgr {
public:
  void End();
  static NODBCSessionMgr* m_cpSelf;
};


// OFFSET: 0x00425617
// FUNCTION: fn_01272
void DestroyManagers() {
  fn_00855();
  fn_01713();
  fn_00381();
  fn_00337();
  fn_01054();
  fn_02744();
  fn_01221();
  WSACleanup();
  fn_02575();
  fn_01176();
  fn_02539();
  NODBCSessionMgr::m_cpSelf->End();
  fn_02720();
  NOutputTextMgr::DestroyInstance();
  CMsvrMgr::DestroyInstance();
  fn_00365();
  CZsvrMgr::DestroyInstance();
  fn_02685();
  N3DataTransferMgr::DestroyInstance();
  N3MessageMgr::DestroyInstance();
  CIsvrSchedulerIdentity::DestroyInstance();
  fn_02614();
  fn_02683();
  CGVar::DestroyInstance();
  fn_00405();
  CFullDumpAnalysisHelper::DestroyInstance();
}

bool fn_01218();
bool fn_02742();
bool fn_01053();
bool fn_01712();
void fn_01057(CIGuildMgr* in_pGuildMgr);

struct CUnknown4e3088 {
  void fn_00919();
};

// GLOBAL: gl_00217
int g_unknown4e2ee0;

// GLOBAL: gl_00218
int g_unknown4e2ee4;

// GLOBAL: gl_00228
CUnknown4e3088 g_unknown4e3088;

struct CIGuildMgrInit {
  virtual ~CIGuildMgrInit();
  // INLINED
  virtual void fn_Unknown() {
  }
  virtual void Init(int in_Value);
};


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

class CServerAddress {
public:
  /* 0000 */ char unknown_0000[0x178];
  /* 0178 */ NIPAddr m_IPAddr;
  /* 0180 */ short m_Port;

  NIPAddr fn_01276();
  int fn_01279();
};

// OFFSET: 0x004257B6
// FUNCTION: fn_01276
NIPAddr CServerAddress::fn_01276() {
  return NIPAddr(m_IPAddr.m_IPAddr);
}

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

// OFFSET: 0x0042585C
// FUNCTION: fn_01279
int CServerAddress::fn_01279() {
  return m_Port;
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
  memset(title + 6, 0, 254);
  sprintf_s(title, sizeof(title), "INTER - INTERNATIONAL SC%d.%d.X (%s)", 14, 2, "Mar 23 2020 16:25:42");

  HWND hWnd = CreateWindowExA(0, "Ragnarok", title, WS_OVERLAPPEDWINDOW, 100, 100, 700, 400, GetDesktopWindow(), NULL, windowClass.hInstance, NULL);
  if (hWnd == NULL)
    return FALSE;
  ShowWindow(hWnd, in_nCmdShow);
  UpdateWindow(hWnd);
  SetTimer(hWnd, 0, 1000, NULL);
  g_mainWindow = hWnd;
  return TRUE;
}
