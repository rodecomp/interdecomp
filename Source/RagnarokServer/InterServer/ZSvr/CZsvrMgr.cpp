#include "RagnarokServer/InterServer/ZSvr/CZsvrMgr.h"
#include <cstddef>
#include <map>
#include <new>
#include <tuple>
#include <vector>

#include "RagnarokServer/InterServer/ServerExpInfoMgr.h"
#include "RagnarokServer/InterServer/ZSvr/CZsvrAcceptHandler.h"
#include "RagnarokServer/shared/N3DataTransferMgr.h"
#include "RagnarokServer/shared/N3MessageMgr.h"
#include "RagnarokServer/shared/N3SyncObject.h"
#include "RagnarokServer/shared/NCriticalErrorLog.h"
#include "RagnarokServer/shared/NIPAddr.h"
#include "RagnarokServer/shared/NOutputTextMgr.h"

const char* fn_02420(const NIPAddr& in_IPAddr);

class CMClient {
public:
  int fn_00844();

private:
  char unknown_0000[0x78];
};

// GLOBAL: gl_00153
CMClient g_mClient;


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
    zsvr->m_stream->Close("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\zsvr\\czsvrmgr.cpp", 49, false);
    CZsvrAcceptHandler::GetObj()->Free(zsvr->m_stream);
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
    if (zsvr->fn_00588() == -1 && zsvr->m_count < 4) {
      ++it;
      continue;
    }

    NOutputTextMgr::GetObj()->InsertFmt("ZSVR(%d) disconnected...(%s)", zsvr->GetZSID(), fn_02420(NIPAddr(zsvr->m_IPAddr)));
    zsvr->OnClose();

    if (zsvr->m_stream->m_error != 0) {
      NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\zsvr\\czsvrmgr.cpp", 157,
                                            "io between servers closed. %d", zsvr->m_stream->m_error);
    }
    NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\zsvr\\czsvrmgr.cpp", 159,
                                          "ZoneProcess Disconnected:%d, IsErrorServer:%d", zsvr->GetZSID(), zsvr->m_count);

    zsvr->m_stream->Close("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\zsvr\\czsvrmgr.cpp", 162, false);
    CZsvrAcceptHandler::GetObj()->Free(zsvr->m_stream);
    Free(zsvr);
    it = m_zsvrs.erase(it);
  }
}

// OFFSET: 0x00432942
// FUNCTION: fn_01693
void CZsvrMgr::ProcessMessage() {
  if (::WaitForSingleObject(m_MessageQueue.GetSemaphoreHandle(), 0) != WAIT_OBJECT_0)
    return;

  std::tr1::tuple<bool, const unsigned int, const unsigned int, const unsigned int> message = m_MessageQueue.Get();
  if (std::tr1::get<0>(message) != true)
    return;

  switch (std::tr1::get<1>(message)) {
  case N3MSGID(N3Object::CZsvrMgr, 0): {
    std::vector<unsigned char> data = N3DataTransferMgr::GetObj()->Get(std::tr1::get<3>(message));
    if (data.size() >= 8) {
      unsigned long ipAddr = *reinterpret_cast<unsigned long*>(data.data());
      int zsid = *reinterpret_cast<int*>(data.data() + 4);
      SOCKET socket = std::tr1::get<2>(message);
      if (CZsvrAcceptHandler::GetObj()->OnAccept(socket, zsid, ipAddr) == false) {
        ::closesocket(socket);
        NOutputTextMgr::GetObj()->InsertFmt("ZSVR(%s) connect fail : OnZsvrConnect", fn_02420(NIPAddr(ipAddr)));
        NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\zsvr\\czsvrmgr.cpp", 101,
                                              "ZSVR(%s) connect fail : OnZsvrConnect", fn_02420(NIPAddr(ipAddr)));
      }
    }
    break;
  }
  case N3MSGID(N3Object::CZsvrMgr, 1): {
    std::vector<unsigned char> data = N3DataTransferMgr::GetObj()->Get(std::tr1::get<3>(message));
    if (data.size() >= 8) {
#pragma pack(push, 1)
      struct Packet {
        short packetType;
        int clientId;
        int expRate;
        int deathRate;
        int dropRate;
      };
#pragma pack(pop)
      Packet packet = {};
      packet.packetType = 0x2a3f;
      packet.clientId = g_mClient.fn_00844();
      packet.expRate = CServerExpInfoMgr::GetObj()->m_expFactor.m_rate * 1000 + std::tr1::get<2>(message);
      packet.deathRate = CServerExpInfoMgr::GetObj()->m_deathFactor.m_rate * 1000 + *reinterpret_cast<int*>(data.data());
      packet.dropRate = CServerExpInfoMgr::GetObj()->m_dropFactor.m_rate * 1000 + *reinterpret_cast<int*>(data.data() + 4);
      SendAll(sizeof(packet), reinterpret_cast<const char*>(&packet));
    }
    break;
  }
  default:
    NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\zsvr\\czsvrmgr.cpp", 126,
                                          "unknown message receive(Msg:0x%X)", std::tr1::get<1>(message));
    break;
  }
}
