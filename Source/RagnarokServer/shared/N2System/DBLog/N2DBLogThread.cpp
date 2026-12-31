#include "RagnarokServer/shared/N2System/DBLog/N2DBLogThread.h"

#include "RagnarokServer/shared/NCriticalErrorLog.h"

// OFFSET: 0x00463744
// FUNCTION: fn_03282
N2DBLogThread::N2DBLogThread(N2DBLogRequestQueue* in_pRequestQueue, std::string in_ConnectStr)
    : N2Thread("N2DBLogThread"), m_pRequestQueue(in_pRequestQueue), m_hSemaphore(NULL), m_ConnectStr(in_ConnectStr) {
  m_bOK = false;
  if (this->Init())
    m_bOK = true;
}

// OFFSET: 0x00463844
// FUNCTION: fn_03284
N2DBLogThread::~N2DBLogThread() {
  this->Destroy();
}

// OFFSET: 0x00463914
// FUNCTION: fn_03288
bool N2DBLogThread::Init() {
  m_hSemaphore = ::CreateSemaphoreA(NULL, 0, 0x7FFFFFFF, "");
  if (m_hSemaphore == NULL)
    return false;

  this->PostMessageToThread(MESSAGE_CONNECT);
  return true;
}

// OFFSET: 0x00463943
// FUNCTION: fn_03289
void N2DBLogThread::Destroy() {
  if (m_hSemaphore != NULL) {
    ::CloseHandle(m_hSemaphore);
    m_hSemaphore = NULL;
  }
}

// OFFSET: 0x004639B3
// FUNCTION: fn_03291
int N2DBLogThread::GetThreadMessage() {
  int message = MESSAGE_NONE;
  if (this->Get(message) == true)
    return message;
  return MESSAGE_NONE;
}

// OFFSET: 0x004639D3
// FUNCTION: fn_03292
bool N2DBLogThread::ProcessThreadMessage() {
  switch (this->GetThreadMessage()) {
  case MESSAGE_CONNECT:
    if (!m_ODBCCtrl.fn_02796(m_ConnectStr)) {
      this->PostMessageToThread(MESSAGE_CONNECT);
      NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\shared\\n2system\\dblog\\n2dblogthread.cpp", 53,
                                            "connect fail(%s)", m_ConnectStr.c_str());
    }
    break;
  case MESSAGE_QUIT:
    return false;
  }
  return true;
}

// OFFSET: 0x00463A95
// FUNCTION: fn_03294
void N2DBLogThread::PostMessageToThread(int in_Message) {
  this->Put(in_Message);
  ::ReleaseSemaphore(m_hSemaphore, 1, NULL);
}

// OFFSET: 0x00463AB8
// FUNCTION: fn_03295
void N2DBLogThread::PostThreadQuitMessage() {
  this->PostMessageToThread(MESSAGE_QUIT);
}

// OFFSET: 0x00463AC0
// FUNCTION: fn_03296
unsigned int N2DBLogThread::ThreadFunction() {
  for (;;) {
    if (!m_ODBCCtrl.isConnect()) {
      ::WaitForSingleObject(m_hSemaphore, INFINITE);
      if (!this->ProcessThreadMessage())
        return 0;
    } else {
      HANDLE handles[2] = {m_hSemaphore, m_pRequestQueue->GetSemaphoreHandle()};
      DWORD ret = ::WaitForMultipleObjects(2, handles, FALSE, INFINITE);
      if (ret == WAIT_OBJECT_0) {
        if (!this->ProcessThreadMessage())
          return 0;
      } else if (ret == WAIT_OBJECT_0 + 1) {
        N2DBLog* log = m_pRequestQueue->fn_02803();
        if (log != NULL) {
          if (!log->Process(m_ODBCCtrl)) {
            m_ODBCCtrl.Disconnect();
            this->PostMessageToThread(MESSAGE_CONNECT);
          }
          delete log;
        }
      }
    }
  }
}
