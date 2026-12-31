#include "RagnarokServer/shared/NSF_nexus_server_framework/AsyncWork/NAsyncWorkThread.h"

#include "RagnarokServer/shared/NSF_nexus_server_framework/AsyncWork/NAsyncWork.h"
#include "RagnarokServer/shared/NSF_nexus_server_framework/AsyncWork/NAsyncWorkRequestQueue.h"
#include "RagnarokServer/shared/NSF_nexus_server_framework/AsyncWork/NAsyncWorkResponseQueue.h"
#include "RagnarokServer/shared/NMessageMgr.h"

// OFFSET: 0x00462DF0
// FUNCTION: fn_03246
NAsyncWorkThread::NAsyncWorkThread(NAsyncWorkRequestQueue* in_cpRequestQueue, NAsyncWorkResponseQueue* in_cpResponseQueue)
    : NThread("AsyncWorkThread"), m_cpRequestQueue(in_cpRequestQueue), m_cpResponseQueue(in_cpResponseQueue) {
  m_bOK = false;
  NMessageMgr::GetObj()->Insert(GetMyID(), this);
  m_bOK = true;
}

// OFFSET: 0x00462E8D
// FUNCTION: fn_03247
NAsyncWorkThread::~NAsyncWorkThread() {
  NMessageMgr::GetObj()->Remove(GetMyID(), this);
}

// OFFSET: 0x00462F7D
// FUNCTION: fn_03252
void NAsyncWorkThread::PostThreadQuitMessage() {
  m_MessageQueue.Put(MSG_QUIT, 0, 0);
}

// OFFSET: 0x00462F8F
// FUNCTION: fn_03253
void NAsyncWorkThread::Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam) {
  m_MessageQueue.Put(in_Msg, in_wParam, in_lParam);
}

// OFFSET: 0x00462F9B
// FUNCTION: fn_03254
bool NAsyncWorkThread::Begin() {
  return NThread::Begin();
}

// OFFSET: 0x00462FA3
// FUNCTION: fn_03255
void NAsyncWorkThread::End() {
  NThread::End();
}

// OFFSET: 0x00462FAB
// FUNCTION: fn_03256
unsigned int NAsyncWorkThread::ThreadFunction() {
  while (true) {
    HANDLE handles[2] = {m_MessageQueue.GetSemaphoreHandle(), m_cpRequestQueue->GetSemaphoreHandle()};
    DWORD ret = ::WaitForMultipleObjects(2, handles, FALSE, INFINITE);
    if (ret == WAIT_OBJECT_0) {
      std::tr1::tuple<bool, const unsigned int, const unsigned int, const unsigned int> message = m_MessageQueue.Get();
      if (std::tr1::get<0>(message) == true && std::tr1::get<1>(message) == MSG_QUIT)
        return 0;
    } else if (ret == WAIT_OBJECT_0 + 1) {
      NAsyncWorkPtr work = m_cpRequestQueue->Pop();
      if (work.Get() != NULL) {
        unsigned long long key = work.Get()->GetKey();
        if (work.Get()->Process())
          m_cpRequestQueue->PushFront(work);
        else
          m_cpResponseQueue->PushBack(work);
        m_cpRequestQueue->Complete(key);
      }
    }
  }
}
