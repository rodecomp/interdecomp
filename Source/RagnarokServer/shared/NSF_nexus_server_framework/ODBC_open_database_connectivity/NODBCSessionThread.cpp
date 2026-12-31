#include "RagnarokServer/shared/NSF_nexus_server_framework/ODBC_open_database_connectivity/NODBCSessionThread.h"

#include "RagnarokServer/shared/N3MessageMgr.h"
#include "RagnarokServer/shared/NSF_nexus_server_framework/ODBC_open_database_connectivity/NODBCSessionMgr.h"
#include "RagnarokServer/shared/NSF_nexus_server_framework/ODBC_open_database_connectivity/NODBCSessionObject.h"

// OFFSET: 0x004633C8
// FUNCTION: fn_03265
NODBCSessionThread::NODBCSessionThread() : N3Thread("ODBCSessionThread") {
  m_bOK = false;
  N3MessageMgr::GetObj()->Insert(GetMyID(), this);
  m_bOK = true;
}

// OFFSET: 0x00463457
// FUNCTION: fn_03266
NODBCSessionThread::~NODBCSessionThread() {
  N3MessageMgr::GetObj()->Remove(GetMyID(), this);
}

// OFFSET: 0x0046351D
// FUNCTION: fn_03270
void NODBCSessionThread::PostThreadQuitMessage() {
  m_MessageQueue.Put(MSG_QUIT, 0, 0);
}

// OFFSET: 0x0046353B
// FUNCTION: fn_03272
bool NODBCSessionThread::Begin() {
  return N3Thread::Begin();
}

// OFFSET: 0x00463543
// FUNCTION: fn_03273
void NODBCSessionThread::End() {
  N3Thread::End();
}

// OFFSET: 0x0046354B
// FUNCTION: fn_03274
unsigned int NODBCSessionThread::ThreadFunction() {
  while (true) {
    if (::WaitForSingleObject(m_MessageQueue.GetSemaphoreHandle(), INFINITE) == WAIT_OBJECT_0) {
      std::tr1::tuple<bool, const unsigned int, const unsigned int, const unsigned int> message = m_MessageQueue.Get();
      if (std::tr1::get<0>(message) == true) {
        switch (std::tr1::get<1>(message)) {
        case MSG_QUIT:
          return 0;
        case MSG_REQUEST_CONNECT: {
          NODBCSessionObject* cpSessionObject = reinterpret_cast<NODBCSessionObject*>(std::tr1::get<2>(message));
          if (cpSessionObject != NULL) {
            cpSessionObject->Connect();
            N3MessageMgr::GetObj()->Post(NODBCSessionMgr::GetObj()->GetMyID(), NODBCSessionMgr::MSG_CONNECT_COMPLETE,
                                         reinterpret_cast<unsigned int>(cpSessionObject), 0);
          }
          break;
        }
        }
      }
    }
    ::Sleep(10);
  }
}
