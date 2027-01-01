#include <winsock2.h>
#include <windows.h>
#include <mmsyscom.h>
#include <timeapi.h>
#include <sql.h>
#include <sqlext.h>
#include <new>
#include <set>
#include <string>
#include <tuple>
#include <vector>

#include "RagnarokServer/InterServer/AsyncDBWork_GlobalDB/CInsertNpcProvideExpInfo.h"
#include "RagnarokServer/InterServer/AsyncDBWork_GlobalDB/CRecycleGlobalDBMgr.h"
#include "RagnarokServer/InterServer/AsyncDBWork_GlobalDB/CRequestDBWorkMessage.h"
#include "RagnarokServer/InterServer/AsyncDBWork_GlobalDB/CUpdateNpcProvideExpInfo.h"
#include "RagnarokServer/InterServer/CNpcProvideExpInfoMgr.h"
#include "RagnarokServer/InterServer/ZSvr/CZsvrMgr.h"
#include "RagnarokServer/shared/CServerInfoMgr.h"
#include "RagnarokServer/shared/N3DataTransferMgr.h"
#include "RagnarokServer/shared/N3MessageMgr.h"
#include "RagnarokServer/shared/NCriticalErrorLog.h"
#include "RagnarokServer/shared/NODBCSessionHandler.h"

class CGlobalDBManager {
private:
  static CGlobalDBManager* m_cpSelf;

  /* 0000 */ char unknown_0000[0x70];
  /* 0070 */ CRequestDBWorkMessage m_Request;
  /* 00A8 */ char unknown_00A8[0x3C];
  /* 00E4 */ CRecycleGlobalDBMgr m_RecycleMgr;

public:
  // INLINED
  static CGlobalDBManager* GetObj() {
    return m_cpSelf;
  }

  CGlobalDBWorkPtr AllocWork(const std::string& in_Name);
  void RequestWork(CGlobalDBWorkPtr in_Work);
};

static_assert(sizeof(CGlobalDBManager) == 0x124, "");

// GLOBAL: gl_00192
CGlobalDBManager* CGlobalDBManager::m_cpSelf = NULL;

// OFFSET: 0x00402CF6
// FUNCTION: fn_00121
CGlobalDBWorkPtr CGlobalDBManager::AllocWork(const std::string& in_Name) {
  return CGlobalDBWorkPtr(m_RecycleMgr.Alloc(in_Name), &m_RecycleMgr);
}

// GLOBAL: gl_00207
CNpcProvideExpInfoMgr* CNpcProvideExpInfoMgr::m_cpSelf = NULL;

// OFFSET: 0x00415C26
// FUNCTION: fn_00811
CNpcProvideExpInfoMgr::CNpcProvideExpInfoMgr() : m_lastIndex(0), field_0050(false), m_isInitialized(false) {
  N3MessageMgr::GetObj()->Insert(this->GetMyID(), this);
  this->m_isInitialized = true;
}

// OFFSET: 0x00415D56
// FUNCTION: fn_00815
CNpcProvideExpInfoMgr::~CNpcProvideExpInfoMgr() {
}

// OFFSET: 0x00415DFF
// FUNCTION: fn_00817
void CNpcProvideExpInfoMgr::AddToDB(int value1, int value2, int value3, int time) {
  CGlobalDBWorkPtr work = CGlobalDBManager::GetObj()->AllocWork("CInsertNpcProvideExpInfo");
  if (work.Get() != NULL) {
    ++m_lastIndex;
    static_cast<CInsertNpcProvideExpInfo*>(work.Get())->Set(m_lastIndex, value1, value2, value3, time);
    CGlobalDBManager::GetObj()->RequestWork(work);
  }
}

// OFFSET: 0x00415EA8
// FUNCTION: fn_00818
void CGlobalDBManager::RequestWork(CGlobalDBWorkPtr in_Work) {
  m_Request.Push(in_Work);
}

// OFFSET: 0x00415EED
// FUNCTION: fn_00819
void CNpcProvideExpInfoMgr::Insert(int index, int value1, int value2, int value3, int time) {
  this->m_infos.insert(lcInfo(index, value1, value2, value3, timeGetTime() + time));
  this->SendTotalToZone();
}

// OFFSET: 0x00415F3B
// FUNCTION: fn_00820
bool CNpcProvideExpInfoMgr::CreateInstance() {
  if (m_cpSelf != NULL) {
    return false;
  }

  m_cpSelf = new (std::nothrow) CNpcProvideExpInfoMgr();
  if (m_cpSelf == NULL) {
    return false;
  }

  if (!m_cpSelf->isOK()) {
    delete m_cpSelf;
    m_cpSelf = NULL;
    return false;
  }

  return true;
}

// OFFSET: 0x00415FA6
// FUNCTION: fn_00821
void CNpcProvideExpInfoMgr::DeleteFromDB(int index) {
  CGlobalDBWorkPtr work = CGlobalDBManager::GetObj()->AllocWork("CDeleteNpcProvideExpInfo");
  if (work.Get() != NULL) {
    static_cast<CDeleteNpcProvideExpInfo*>(work.Get())->Set(index);
    CGlobalDBManager::GetObj()->RequestWork(work);
  }
}

// OFFSET: 0x0041603C
// FUNCTION: fn_00822
void CNpcProvideExpInfoMgr::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}

// OFFSET: 0x00416055
// FUNCTION: fn_00823
std::tuple<int, int, int> CNpcProvideExpInfoMgr::GetTotal() {
  int value1 = 0;
  int value2 = 0;
  int value3 = 0;
  for (std::multiset<lcInfo>::iterator it = this->m_infos.begin(); it != this->m_infos.end(); ++it) {
    value1 += it->field_0004;
    value2 += it->field_0008;
    value3 += it->field_000C;
  }
  return std::tuple<int, int, int>(value1, value2, value3);
}

// OFFSET: 0x004160A2
// FUNCTION: fn_00824
bool CNpcProvideExpInfoMgr::LoadFromDB() {
  NODBCSessionHandler handler(g_globalDSN);
  SQLLEN indicator = 0;
  int serverId = CServerInfoMgr::GetObj()->m_LocalServerInfo.m_SID;
  handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &serverId, 0, &indicator);

  std::string query("{call Usp_GetNpcProvideExp(?)}");
  SQLRETURN result = handler.ExecDirect(query);
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    if (SQL_NO_DATA != result) {
      handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\cnpcprovideexpinfomgr.cpp", 86, NULL);
      handler.Disconnect();
    }
    return false;
  }

  int index = 0;
  int value1 = 0;
  int value2 = 0;
  int value3 = 0;
  int time = 0;
  handler.BindCol(1, SQL_C_SLONG, &index, 0, &indicator);
  handler.BindCol(2, SQL_C_SLONG, &value1, 0, &indicator);
  handler.BindCol(3, SQL_C_SLONG, &value2, 0, &indicator);
  handler.BindCol(4, SQL_C_SLONG, &value3, 0, &indicator);
  handler.BindCol(5, SQL_C_SLONG, &time, 0, &indicator);

  while (SQL_NO_DATA != (result = handler.Fetch())) {
    if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
      handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\cnpcprovideexpinfomgr.cpp", 113, NULL);
      handler.Disconnect();
      return false;
    }

    this->m_infos.insert(lcInfo(index, value1, value2, value3, timeGetTime() + time));
  }

  this->m_lastIndex = index;
  return true;
}

// OFFSET: 0x00416287
// FUNCTION: fn_00825
void CNpcProvideExpInfoMgr::SetField50() {
  this->field_0050 = true;
}

// OFFSET: 0x0041628C
// FUNCTION: fn_00826
void CNpcProvideExpInfoMgr::Process() {
  if (this->field_0050) {
    return;
  }

  // GLOBAL: gl_00004
  static DWORD lastUpdateTime = timeGetTime();

  this->ProcessMessage();
  if (this->m_infos.empty()) {
    return;
  }

  lcInfo info = *this->m_infos.begin();
  this->m_infos.erase(this->m_infos.begin());
  if (timeGetTime() >= info.expireTime) {
    this->DeleteFromDB(info.index);
    this->SendTotalToZone();
  } else {
    this->m_infos.insert(info);
  }

  if (lastUpdateTime + 300000 <= timeGetTime()) {
    this->UpdateDB();
    lastUpdateTime = timeGetTime();
  }
}

// OFFSET: 0x00416396
// FUNCTION: fn_00827
void CNpcProvideExpInfoMgr::ProcessMessage() {
  if (WaitForSingleObject(this->m_messageQueue.GetSemaphoreHandle(), 0) != WAIT_OBJECT_0) {
    return;
  }

  std::tuple<bool, const unsigned int, const unsigned int, const unsigned int> message = this->m_messageQueue.Get();
  if (std::get<0>(message) != true) {
    return;
  }

  unsigned int param = std::get<2>(message);
  switch (std::get<1>(message)) {
  case N3MSGID(N3Object::CNpcProvideExpInfoMgr, 0): {
    std::vector<unsigned char> data = N3DataTransferMgr::GetObj()->Get(std::get<3>(message));
    if (data.size() >= sizeof(lcExpData)) {
      const lcExpData* expData = reinterpret_cast<const lcExpData*>(data.data());
      this->AddToDB(expData->field_0000, expData->field_0004, expData->field_0008, param);
    }
    break;
  }
  default:
    NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\cnpcprovideexpinfomgr.cpp", 393, "unknown message receive(Msg:0x%X)",
                      std::get<1>(message));
    break;
  }
}

// OFFSET: 0x00416438
// FUNCTION: fn_00828
void CNpcProvideExpInfoMgr::Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam) {
  this->m_messageQueue.Put(in_Msg, in_wParam, in_lParam);
}

// OFFSET: 0x00416444
// FUNCTION: fn_00829
void CNpcProvideExpInfoMgr::SendTotalToZone() {
  std::tuple<int, int, int> total = this->GetTotal();
  std::vector<unsigned char> data;
  int value2 = std::get<1>(total);
  int value3 = std::get<2>(total);
  data.insert(data.end(), reinterpret_cast<unsigned char*>(&value2), reinterpret_cast<unsigned char*>(&value2) + sizeof(value2));
  data.insert(data.end(), reinterpret_cast<unsigned char*>(&value3), reinterpret_cast<unsigned char*>(&value3) + sizeof(value3));
  N3MessageMgr::GetObj()->Post(CZsvrMgr::GetObj()->GetMyID(), N3MSGID(N3Object::CZsvrMgr, 1), std::get<0>(total),
                               N3DataTransferMgr::GetObj()->Put(data));
}

// OFFSET: 0x004164DF
// FUNCTION: fn_00830
void CNpcProvideExpInfoMgr::SaveToDB() {
  NODBCSessionHandler handler(g_globalDSN);
  SQLLEN indicator = 0;
  int serverId = CServerInfoMgr::GetObj()->m_LocalServerInfo.m_SID;
  std::string query("{call [Usp_UpdateNpcProvideExp](?,?,?)}");
  for (std::multiset<lcInfo>::iterator it = this->m_infos.begin(); it != this->m_infos.end(); ++it) {
    int remainTime = it->expireTime - timeGetTime();
    int index = it->index;
    handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &serverId, 0, &indicator);
    handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &index, 0, &indicator);
    handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &remainTime, 0, &indicator);

    SQLRETURN result = handler.ExecDirect(query);
    if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result && SQL_NO_DATA != result) {
      handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\cnpcprovideexpinfomgr.cpp", 206, NULL);
      handler.Disconnect();
    }
  }
}

// OFFSET: 0x0041663A
// FUNCTION: fn_00831
void CNpcProvideExpInfoMgr::UpdateDB() {
  for (std::multiset<lcInfo>::iterator it = m_infos.begin(); it != m_infos.end(); ++it) {
    CGlobalDBWorkPtr work = CGlobalDBManager::GetObj()->AllocWork("CUpdateNpcProvideExpInfo");
    if (work.Get() != NULL) {
      static_cast<CUpdateNpcProvideExpInfo*>(work.Get())->Set(it->index, it->expireTime - timeGetTime());
      CGlobalDBManager::GetObj()->RequestWork(work);
    }
  }
}
