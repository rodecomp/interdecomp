#include <winsock2.h>
#include <windows.h>
#include <sql.h>
#include <sqlext.h>
#include <new>
#include <string>

#include <utility>
#include <map>
#include <tuple>
#include <cstring>

#include "RagnarokServer/shared/N2Thread.h"
#include "RagnarokServer/shared/NCriticalErrorLog.h"
#include "RagnarokServer/shared/NOutputTextMgr.h"
#include "RagnarokServer/InterServer/CFullDumpAnalysisHelper.h"
#include "RagnarokServer/InterServer/PartyDB.h"
#include "RagnarokServer/InterServer/ProcessThread.h"
#include "RagnarokServer/NetLib/MemoryMgr.h"

class CIGuildInfo;

#include "RagnarokServer/InterServer/AsyncDBWork_CharacterDB/CCharacterDBManager.h"
#include "RagnarokServer/InterServer/AsyncWork/CAsyncWorkMgr.h"
#include "RagnarokServer/InterServer/CNpcProvideExpInfoMgr.h"
#include "RagnarokServer/InterServer/GuildStorageMgr.h"
#include "RagnarokServer/InterServer/IGuildMgr.h"
#include "RagnarokServer/InterServer/Instant_Map/InstantMapMgr.h"
#include "RagnarokServer/InterServer/Memorial_Dungeon/MemorialDungeonMgr.h"
#include "RagnarokServer/InterServer/PartyMgr.h"
#include "RagnarokServer/InterServer/ServerManager/CMsvrMgr.h"
#include "RagnarokServer/InterServer/Statistics/StatisticsMgr.h"
#include "RagnarokServer/InterServer/UserMgr.h"
#include "RagnarokServer/InterServer/ZSvr/CZsvrMgr.h"
#include "RagnarokServer/shared/NMessageMgr.h"
#include "RagnarokServer/shared/NODBCSessionHandler.h"

// INLINED
inline CAsyncWorkMgr* InstanceCAsyncWorkMgr() {
  return CAsyncWorkMgr::GetObj();
}

typedef std::tuple<bool, std::string, std::string, int> ProcessResult;

ProcessResult InitializeProcess();

class CProcessThread : public N2Thread {
private:
  static CProcessThread* m_cpSelf;
  /* 002C */ bool m_bOK;
  /* 002D */ bool m_bQuit;

public:
  static bool CreateInstance();
  static void DestroyInstance();
  // INLINED
  static CProcessThread* GetObj() {
    return m_cpSelf;
  }
  // INLINED
  bool isOK() const {
    return m_bOK;
  }

private:
  CProcessThread();
  virtual ~CProcessThread();
  virtual unsigned int ThreadFunction();

public:
  virtual void PostThreadQuitMessage();

  bool Begin();
  void End();
};

static_assert(sizeof(CProcessThread) == 0x30, "");

#pragma pack(push, 1)
struct PACKET_IZ_TIME {
  /* 0000 */ short PacketType;
  /* 0002 */ __time32_t time;
};
#pragma pack(pop)

// GLOBAL: gl_00225
CProcessThread* CProcessThread::m_cpSelf = NULL;

// OFFSET: 0x004279FC
// FUNCTION: fn_01297
CProcessThread::CProcessThread() : N2Thread("ProcessThread") {
  m_bOK = true;
  m_bQuit = false;
}

// OFFSET: 0x00427B25
// FUNCTION: fn_01301
CProcessThread::~CProcessThread() {
}

// OFFSET: 0x00427B9A
// FUNCTION: fn_01304
void DestroyProcess() {
  InstanceCAsyncWorkMgr()->Stop();
  CAsyncWorkMgr::DestroyInstance();
  NMessageMgr::DestroyInstance();
}

// OFFSET: 0x00427BAF
// FUNCTION: fn_01305
bool CProcessThread::CreateInstance() {
  if (m_cpSelf != NULL)
    return false;

  m_cpSelf = new (std::nothrow) CProcessThread();
  if (m_cpSelf == NULL)
    return false;

  if (!m_cpSelf->isOK()) {
    delete m_cpSelf;
    m_cpSelf = NULL;
    return false;
  }
  return true;
}

// OFFSET: 0x00427C19
// FUNCTION: fn_01306
void CProcessThread::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}

// OFFSET: 0x00427C84
// FUNCTION: fn_01308
CProcessThread* InstanceCProcessThread() {
  return CProcessThread::GetObj();
}
// OFFSET: 0x00427C8A
// FUNCTION: fn_01309
std::pair<bool, std::string> CheckDBBoot() {
  NODBCSessionHandler characterSession(g_characterDSN);
  SQLRETURN result = characterSession.ExecDirect("{ call usp_isvr_boot }");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    if (SQL_NO_DATA != result) {
      NCriticalErrorLog::GetObj()->WriteFmtAlways(
          "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\processthread.cpp", 391, "%s",
          characterSession.GetErrorString().c_str());
      characterSession.Disconnect();
    }
    return std::pair<bool, std::string>(std::pair<bool, const char*>(false, "CharcterDB - usp_isvr_boot call"));
  }

  {
    NODBCSessionHandler globalSession(g_globalDSN);
    result = globalSession.ExecDirect("{ call usp_isvr_boot_gl }");
    if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
      if (SQL_NO_DATA != result) {
        NCriticalErrorLog::GetObj()->WriteFmtAlways(
            "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\processthread.cpp", 410, "%s",
            globalSession.GetErrorString().c_str());
        globalSession.Disconnect();
      }
      return std::pair<bool, std::string>(std::pair<bool, const char*>(false, "GlobalDB - usp_isvr_boot call"));
    }
  }
  return std::pair<bool, std::string>(std::pair<bool, const char*>(true, "good"));
}

// OFFSET: 0x00427E73
// FUNCTION: fn_01310
void CProcessThread::PostThreadQuitMessage() {
  m_bQuit = true;
}

// OFFSET: 0x00427E78
// FUNCTION: fn_01311
bool CProcessThread::Begin() {
  NOutputTextMgr::GetObj()->InsertFmt("service start...");
  if (N2Thread::Begin() == true) {
    CFullDumpAnalysisHelper::GetObj()->SetProcessThreadID(GetThreadID());
    return true;
  }
  return false;
}

// OFFSET: 0x0042802F
// FUNCTION: fn_01313
void CProcessThread::End() {
  NOutputTextMgr::GetObj()->InsertFmt("service stop...");
  N2Thread::End();
}

// GLOBAL: gl_00215
unsigned long g_sleepTime;

// GLOBAL: gl_00237
int g_userCount;
// GLOBAL: gl_00238
int g_freeUserCount;
// GLOBAL: gl_00239
unsigned int g_partyExpOption;
// GLOBAL: gl_00240
int g_userPoolAllocSize;
// GLOBAL: gl_00241
int g_guildCount;
// GLOBAL: gl_00242
int g_guildPoolAllocSize;
// GLOBAL: gl_00243
DWORD g_maxProcessTime;

void DestroyProcess();

// OFFSET: 0x00427C31
// FUNCTION: fn_01307
template <>
int CMemoryMgr<CParty>::GetFreeSize() {
  N3SyncObject sync(m_cs);
  int count = 0;
  for (int i = 0; i < m_MemoryCnt; ++i) {
    if (!m_MemoryPool[i].m_bUsed)
      ++count;
  }
  return count;
}

// OFFSET: 0x0042804C
// FUNCTION: fn_01314
unsigned int CProcessThread::ThreadFunction() {
  const ProcessResult result = InitializeProcess();
  if (!std::get<0>(result)) {
    const std::string message = std::get<1>(result);
    std::string file = std::get<2>(result);
    const int line = std::get<3>(result);
    std::string::size_type pos = file.find_last_of("\\", std::string::npos);
    if (pos != std::string::npos)
      file = std::string(file.begin() + pos, file.end());
    char buffer[1024];
    memset(buffer, 0, sizeof(buffer));
    _snprintf_s(buffer, sizeof(buffer), _TRUNCATE, "%s(%d)\n %s", file.data(), line, message.data());
    MessageBoxA(NULL, buffer, "StartupError", 0);
    DestroyProcess();
    ExitProcess(0);
    return 0;
  }

  int count = 0;
  while (!m_bQuit) {
    DWORD startTime = timeGetTime();
    CFullDumpAnalysisHelper::GetObj()->Process();
    CMemorialDungeonMgr::GetObj()->Update();
    CInstantMapMgr::GetObj()->Process();
    CStatisticsMgr::GetObj()->Process();
    CGlobalDBManager::GetObj()->Process();
    CCharacterDBManager::GetObj()->Process();
    CZsvrMgr::GetObj()->Process();
    CIGuildMgr::GetObj()->Update();
    CMsvrMgr::GetObj()->Process();
    CNpcProvideExpInfoMgr::GetObj()->Process();
    CGuildStorageMgr::GetObj()->Process();
    CAsyncWorkMgr::GetObj()->Process(1000);

    if (count % 3 == 0) {
      g_userCount = g_userMgr.GetUserCount();
      g_freeUserCount = g_userMgr.GetFreeUserCount();
      g_partyExpOption = g_partyMgr.GetPartyCount();
      g_userPoolAllocSize = g_partyMgr.m_partyPool.GetFreeSize();
      g_guildCount = CIGuildMgr::GetObj()->GetGuildCount();
      g_guildPoolAllocSize = CIGuildMgr::GetObj()->m_guildMPool.GetFreeSize();
    }

    DWORD elapsed = timeGetTime() - startTime;
    if (g_maxProcessTime < elapsed)
      g_maxProcessTime = elapsed;

    if (g_broadcastTimeRequested == 1) {
      __time32_t timer;
      const __time32_t currentTime = _time32(&timer);
      PACKET_IZ_TIME packet;
      packet.PacketType = 0x29af;
      packet.time = currentTime;
      CZsvrMgr::GetObj()->SendAll(sizeof(packet), reinterpret_cast<const char*>(&packet));
      g_broadcastTimeRequested = 0;
    }

    if (count++ > 100) {
      Sleep(g_sleepTime);
      count = 0;
    }
  }

  DestroyProcess();
  return 0;
}

// OFFSET: 0x00427EAB
// FUNCTION: fn_01312
ProcessResult InitializeProcess() {
  const std::pair<bool, std::string> bootResult = CheckDBBoot();
  if (!bootResult.first)
    return ProcessResult(false, bootResult.second, "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\processthread.cpp", 141);
  if (!NMessageMgr::CreateInstance())
    return ProcessResult(false, "NMessageMgr::CreateInstance()", "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\processthread.cpp", 145);
  if (!CAsyncWorkMgr::CreateInstance(20))
    return ProcessResult(false, "CAsyncWorkMgr::CreateInstance()", "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\processthread.cpp", 149);
  if (!InstanceCAsyncWorkMgr()->Start())
    return ProcessResult(false, "InstanceCAsyncWorkMgr()->Start()", "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\processthread.cpp", 150);
  InstanceCAsyncWorkMgr()->RequestSample();
  return ProcessResult(true, "", "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\processthread.cpp", 166);
}
