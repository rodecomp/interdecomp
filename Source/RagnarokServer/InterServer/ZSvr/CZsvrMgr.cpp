#include "RagnarokServer/InterServer/ZSvr/CZsvrMgr.h"
#include <cstddef>
#include <map>
#include <new>

#include "RagnarokServer/InterServer/ZSvr/CZsvrAcceptHandler.h"
#include "RagnarokServer/shared/N3MessageMgr.h"
#include "RagnarokServer/shared/N3SyncObject.h"
#include "RagnarokServer/shared/NCriticalErrorLog.h"
#include "RagnarokServer/shared/NIPAddr.h"
#include "RagnarokServer/shared/NOutputTextMgr.h"

const char* fn_02420(const NIPAddr& in_IPAddr);

// GLOBAL: gl_00003
CZsvrMgr* CZsvrMgr::m_cpSelf = NULL;

// OFFSET: 0x00432599
// FUNCTION: fn_01684
CZsvrMgr::CZsvrMgr() {
  m_bOK = false;
  N3MessageMgr::GetObj()->Insert(GetMyID(), this);
  m_bOK = true;
}

// OFFSET: 0x0043260E
// FUNCTION: fn_01685
CZsvrMgr::~CZsvrMgr() {
  N3MessageMgr::GetObj()->Remove(GetMyID(), this);
}

// OFFSET: 0x004326D7
// FUNCTION: fn_01689
bool CZsvrMgr::CreateInstance() {
  if (m_cpSelf != NULL)
    return false;

  m_cpSelf = new (std::nothrow) CZsvrMgr();
  if (m_cpSelf == NULL)
    return false;
  if (!m_cpSelf->isOK()) {
    delete m_cpSelf;
    m_cpSelf = NULL;
    return false;
  }
  return true;
}

// OFFSET: 0x00432744
// FUNCTION: fn_01690
void CZsvrMgr::Disconnect(int zsid) {
  N3SyncObject sync(m_cs);

  std::map<int, CZServer*>::iterator it = m_zsvrs.find(zsid);
  if (it != m_zsvrs.end()) {
    CZServer* zsvr = it->second;
    zsvr->m_pStream->Close("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\zsvr\\czsvrmgr.cpp", 49, false);
    CZsvrAcceptHandler::GetObj()->Free(zsvr->m_pStream);
    Free(zsvr);
    m_zsvrs.erase(it);
  }
}

// OFFSET: 0x004327D2
// FUNCTION: fn_01691
void CZsvrMgr::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}

// OFFSET: 0x004327EA
// FUNCTION: fn_01692
void CZsvrMgr::Process() {
  ProcessMessage();

  N3SyncObject sync(m_cs);

  std::map<int, CZServer*>::iterator it = m_zsvrs.begin();
  while (it != m_zsvrs.end()) {
    CZServer* zsvr = it->second;
    if (zsvr->fn_00588() == -1 && zsvr->m_ErrorCnt < 4) {
      ++it;
      continue;
    }

    NOutputTextMgr::GetObj()->InsertFmt("ZSVR(%d) disconnected...(%s)", zsvr->GetZSID(), fn_02420(NIPAddr(zsvr->m_IPAddr)));
    zsvr->OnClose();

    if (zsvr->m_pStream->m_error != 0) {
      NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\zsvr\\czsvrmgr.cpp", 157,
                                            "io between servers closed. %d", zsvr->m_pStream->m_error);
    }
    NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\zsvr\\czsvrmgr.cpp", 159,
                                          "ZoneProcess Disconnected:%d, IsErrorServer:%d", zsvr->GetZSID(), zsvr->m_ErrorCnt);

    zsvr->m_pStream->Close("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\zsvr\\czsvrmgr.cpp", 162, false);
    CZsvrAcceptHandler::GetObj()->Free(zsvr->m_pStream);
    Free(zsvr);
    it = m_zsvrs.erase(it);
  }
}
