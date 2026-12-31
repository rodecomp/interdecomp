#include <winsock2.h>
#include <windows.h>
#include <mmsyscom.h>
#include <timeapi.h>
#include <sql.h>
#include <sqlext.h>
#include <set>
#include <string>
#include <tuple>
#include <vector>

#include "RagnarokServer/InterServer/ZSvr/CZsvrMgr.h"
#include "RagnarokServer/shared/CServerInfoMgr.h"
#include "RagnarokServer/shared/N3DataTransferMgr.h"
#include "RagnarokServer/shared/N3Inter.h"
#include "RagnarokServer/shared/N3MessageMgr.h"
#include "RagnarokServer/shared/N3MessageQueue.h"
#include "RagnarokServer/shared/N3Object.h"
#include "RagnarokServer/shared/NCriticalErrorLog.h"

class NODBCSessionHandler {
public:
  /* 0004 */ bool m_isReady;
  /* 0008 */ void* m_session;
  /* 000C */ SQLHSTMT m_statement;

  virtual ~NODBCSessionHandler();

  NODBCSessionHandler(std::string dsn);
  void fn_02260();
  void fn_02263(const char* file, int line, const char* message);
  SQLRETURN fn_01920(SQLUSMALLINT column, SQLSMALLINT targetType, SQLPOINTER value, SQLLEN bufferLength, SQLLEN* indicator);
  SQLRETURN fn_01921(SQLUSMALLINT parameter, SQLSMALLINT inputOutputType, SQLSMALLINT valueType, SQLSMALLINT parameterType, SQLULEN columnSize,
                     SQLSMALLINT decimalDigits, SQLPOINTER value, SQLLEN bufferLength, SQLLEN* indicator);
  SQLRETURN fn_01922(std::string query);
  SQLRETURN fn_01923();
};

class CNpcProvideExpInfoMgr : public N3Inter, public N3Object {
public:
  struct lcInfo {
    // INLINED
    lcInfo(int index, int value1, int value2, int value3, DWORD expireTime)
        : index(index), field_0004(value1), field_0008(value2), field_000C(value3), expireTime(expireTime) {}
    // OFFSET: 0x00415C99
    // FUNCTION: fn_00812
    lcInfo(const lcInfo& other)
        : index(other.index), field_0004(other.field_0004), field_0008(other.field_0008), field_000C(other.field_000C), expireTime(other.expireTime) {}

    // INLINED
    bool operator<(const lcInfo& other) const { return this->expireTime < other.expireTime; }

    /* 0000 */ int index;
    /* 0004 */ int field_0004;
    /* 0008 */ int field_0008;
    /* 000C */ int field_000C;
    /* 0010 */ DWORD expireTime;
  };

  struct lcExpData {
    /* 0000 */ int field_0000;
    /* 0004 */ int field_0004;
    /* 0008 */ int field_0008;
  };

  /* 000C */ std::multiset<lcInfo> m_infos;
  /* 0014 */ int m_lastIndex;
  /* 0018 */ N3MessageQueue m_messageQueue;
  /* 0050 */ bool field_0050;
  /* 0051 */ bool m_isInitialized;

  virtual void Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam);
  virtual ~CNpcProvideExpInfoMgr();
  virtual void SetField50();

  void fn_00817(int value1, int value2, int value3, int time);
  void fn_00821(int index);
  std::tuple<int, int, int> GetTotal();
  bool LoadFromDB();
  void Process();
  void ProcessMessage();
  void SendTotalToZone();
  void SaveToDB();
  void fn_00831();
};

static_assert(sizeof(CNpcProvideExpInfoMgr) == 0x54, "");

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
  handler.fn_01921(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &serverId, 0, &indicator);

  std::string query("{call Usp_GetNpcProvideExp(?)}");
  SQLRETURN result = handler.fn_01922(query);
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    if (SQL_NO_DATA != result) {
      handler.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\cnpcprovideexpinfomgr.cpp", 86, NULL);
      handler.fn_02260();
    }
    return false;
  }

  int index = 0;
  int value1 = 0;
  int value2 = 0;
  int value3 = 0;
  int time = 0;
  handler.fn_01920(1, SQL_C_SLONG, &index, 0, &indicator);
  handler.fn_01920(2, SQL_C_SLONG, &value1, 0, &indicator);
  handler.fn_01920(3, SQL_C_SLONG, &value2, 0, &indicator);
  handler.fn_01920(4, SQL_C_SLONG, &value3, 0, &indicator);
  handler.fn_01920(5, SQL_C_SLONG, &time, 0, &indicator);

  while (SQL_NO_DATA != (result = handler.fn_01923())) {
    if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
      handler.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\cnpcprovideexpinfomgr.cpp", 113, NULL);
      handler.fn_02260();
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
    this->fn_00821(info.index);
    this->SendTotalToZone();
  } else {
    this->m_infos.insert(info);
  }

  if (lastUpdateTime + 300000 <= timeGetTime()) {
    this->fn_00831();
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
      this->fn_00817(expData->field_0000, expData->field_0004, expData->field_0008, param);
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
    handler.fn_01921(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &serverId, 0, &indicator);
    handler.fn_01921(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &index, 0, &indicator);
    handler.fn_01921(3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &remainTime, 0, &indicator);

    SQLRETURN result = handler.fn_01922(query);
    if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result && SQL_NO_DATA != result) {
      handler.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\cnpcprovideexpinfomgr.cpp", 206, NULL);
      handler.fn_02260();
    }
  }
}
