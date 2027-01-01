#include "RagnarokServer/InterServer/AsyncDBWork_CharacterDB/CCharacterDBManager.h"

#include <new>

#include "RagnarokServer/InterServer/CIsvrSchedulerIdentity.h"
#include "RagnarokServer/shared/N3MessageMgr.h"
#include "RagnarokServer/shared/NCriticalErrorLog.h"
#include "RagnarokServer/shared/NOutputTextMgr.h"

// GLOBAL: gl_00229
CCharacterDBManager* CCharacterDBManager::m_cpSelf = NULL;

namespace {
class lcCharacterinfoDBConnect : public N3SchedulerTask<CCharacterDBManager> {
public:
  /* 000C */ const unsigned int m_id;

  // OFFSET: 0x00401CF8
  // FUNCTION: fn_00063
  lcCharacterinfoDBConnect(unsigned int id, unsigned long delay)
      : N3SchedulerTask<CCharacterDBManager>(CIsvrSchedulerIdentity::GetObj()->Get(), timeGetTime() + delay), m_id(id) {
  }

  // OFFSET: 0x004020CB
  // FUNCTION: fn_00078
  virtual bool operator()(CCharacterDBManager* owner) {
    N3MessageMgr::GetObj()->Post(m_id, N3MSGID(N3Object::CharacterWorkThread, 1), 0, 0);
    return true;
  }
};

static_assert(sizeof(lcCharacterinfoDBConnect) == 0x10, "");
}

namespace std {
// OFFSET: 0x00402939
// FUNCTION: fn_00111
template <>
void _Ref_count<lcCharacterinfoDBConnect>::_Destroy() noexcept {
  delete _Ptr;
}

// OFFSET: 0x0040292D
// FUNCTION: fn_00110
template <>
void _Ref_count<lcCharacterinfoDBConnect>::_Delete_this() noexcept {
  delete this;
}
}

// OFFSET: 0x00401C19
// FUNCTION: fn_00062
CCharacterDBManager::CCharacterDBManager(const int in_ThreadCnt, const std::string& in_ConnectStr)
    : m_bOK(false), m_ThreadCnt(in_ThreadCnt), m_ConnectStr(in_ConnectStr) {
  if (m_Request.isOK()) {
    N3MessageMgr::GetObj()->Insert(this->GetMyID(), this);
    if (this->Init())
      m_bOK = true;
  }
}

// OFFSET: 0x00401F31
// FUNCTION: fn_00072
CCharacterDBManager::~CCharacterDBManager() {
  this->Release();
  N3MessageMgr::GetObj()->Remove(this->GetMyID(), this);
}

// OFFSET: 0x00402214
// FUNCTION: fn_00087
void CCharacterDBManager::ProcessResponse() {
  std::pair<bool, CCharacterDBWorkPtr> response = m_Response.Pop();
  if (response.first == true)
    response.second.Get()->OnComplete();
}

// OFFSET: 0x004022C4
// FUNCTION: fn_00089
void CCharacterDBManager::Connect() {
  for (std::vector<CCharacterDBThread*>::iterator itor = m_Threads.begin(); itor != m_Threads.end(); ++itor) {
    CCharacterDBThread* thread = *itor;
    m_scheduler.Insert(N3Scheduler<CCharacterDBManager>::TaskPtr(new (std::nothrow) lcCharacterinfoDBConnect(thread->GetMyID(), 1000)));
  }
}

// OFFSET: 0x00402354
// FUNCTION: fn_00090
bool CCharacterDBManager::Init() {
  for (int i = 0; i < m_ThreadCnt; ++i) {
    CCharacterDBThread* thread = new (std::nothrow) CCharacterDBThread(m_ConnectStr, &m_Request, &m_Response);
    if (thread == NULL)
      return false;

    if (!thread->N3Thread::isOK()) {
      delete thread;
      return false;
    }

    m_Threads.push_back(thread);
  }
  return true;
}

// OFFSET: 0x004023F7
// FUNCTION: fn_00091
bool CCharacterDBManager::CreateInstance(const std::string& in_ConnectStr) {
  m_cpSelf = new (std::nothrow) CCharacterDBManager(2, in_ConnectStr);
  if (m_cpSelf == NULL)
    return false;

  if (!m_cpSelf->isOK())
    return false;

  return true;
}

// OFFSET: 0x0040244A
// FUNCTION: fn_00092
void CCharacterDBManager::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}

// OFFSET: 0x00402463
// FUNCTION: fn_00093
void CCharacterDBManager::Release() {
  for (std::vector<CCharacterDBThread*>::iterator itor = m_Threads.begin(); itor != m_Threads.end(); ++itor) {
    delete *itor;
  }
}

// OFFSET: 0x004024AC
// FUNCTION: fn_00095
void CCharacterDBManager::ProcessMessage() {
  if (::WaitForSingleObject(m_MessageQueue.GetSemaphoreHandle(), 0) != WAIT_OBJECT_0)
    return;

  std::tr1::tuple<bool, const unsigned int, const unsigned int, const unsigned int> message = m_MessageQueue.Get();
  if (std::tr1::get<0>(message) == true) {
    switch (std::tr1::get<1>(message)) {
    case MSG_CONNECT_FAIL:
      this->OnConnectFail(std::tr1::get<2>(message));
      break;
    case MSG_DISCONNECT:
      this->OnDisconnect(std::tr1::get<2>(message));
      break;
    case MSG_CONNECT_SUCCESS:
      this->OnConnectSuccess(std::tr1::get<2>(message));
      break;
    }
  }
}

// OFFSET: 0x0040250F
// FUNCTION: fn_00096
void CCharacterDBManager::OnConnectFail(unsigned int id) {
  NOutputTextMgr::GetObj()->InsertFmt("[CharacterDB (%d) ] connect faid", id);
  NCriticalErrorLog::GetObj()->WriteFmt(
      "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\asyncdbwork(characterdb)\\ccharacterdbmanager.cpp", 175,
      "[CharacterDB (%d) ] connect fail", id);

  m_scheduler.Insert(N3Scheduler<CCharacterDBManager>::TaskPtr(new (std::nothrow) lcCharacterinfoDBConnect(id, 1000)));
}

// OFFSET: 0x004025BD
// FUNCTION: fn_00097
void CCharacterDBManager::OnConnectSuccess(unsigned int id) {
  NCriticalErrorLog::GetObj()->WriteFmt(
      "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\asyncdbwork(characterdb)\\ccharacterdbmanager.cpp", 167,
      "CCharacter(0x%X) database connect success", id);
  NOutputTextMgr::GetObj()->InsertFmt("CCharacter(0x%X) database connect success", id);
}

// OFFSET: 0x004025F6
// FUNCTION: fn_00098
void CCharacterDBManager::OnDisconnect(unsigned int id) {
  NOutputTextMgr::GetObj()->InsertFmt("[CharacterDB (%d) ] disconnect", id);
  NCriticalErrorLog::GetObj()->WriteFmt(
      "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\asyncdbwork(characterdb)\\ccharacterdbmanager.cpp", 185,
      "[CharacterDB (%d) ] disconnect", id);

  m_scheduler.Insert(N3Scheduler<CCharacterDBManager>::TaskPtr(new (std::nothrow) lcCharacterinfoDBConnect(id, 1000)));
}

// OFFSET: 0x0040271C
// FUNCTION: fn_00100
void CCharacterDBManager::Process() {
  this->ProcessMessage();
  m_scheduler.Process(this);
  this->ProcessResponse();
}

// OFFSET: 0x00402735
// FUNCTION: fn_00101
void CCharacterDBManager::Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam) {
  m_MessageQueue.Put(in_Msg, in_wParam, in_lParam);
}

// OFFSET: 0x00402741
// FUNCTION: fn_00102
bool CCharacterDBManager::Begin() {
  for (std::vector<CCharacterDBThread*>::iterator itor = m_Threads.begin(); itor != m_Threads.end(); ++itor) {
    if (!(*itor)->Begin())
      return false;
  }
  return true;
}

// OFFSET: 0x0040276C
// FUNCTION: fn_00103
void CCharacterDBManager::End() {
  for (std::vector<CCharacterDBThread*>::iterator itor = m_Threads.begin(); itor != m_Threads.end(); ++itor) {
    if (*itor != NULL)
      (*itor)->End();
  }
}

// FOLDED: fn_00121
CCharacterDBWorkPtr CCharacterDBManager::AllocWork(const std::string& in_Name) {
  return CCharacterDBWorkPtr(m_RecycleMgr.Alloc(in_Name), &m_RecycleMgr);
}

// FOLDED: fn_00818
void CCharacterDBManager::RequestWork(CCharacterDBWorkPtr in_Work) {
  m_Request.Push(in_Work);
}
