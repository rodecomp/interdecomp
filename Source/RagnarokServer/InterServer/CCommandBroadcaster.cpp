#include "RagnarokServer/InterServer/CCommandBroadcaster.h"
#include <winsock2.h>
#include <windows.h>
#include <cstddef>
#include <new>
#include <vector>

#include "RagnarokServer/InterServer/ZSvr/CZsvrMgr.h"
#include "RagnarokServer/shared/N3DataTransferMgr.h"

enum { HEADER_IZ_COMMAND = 0x2ABC };

#pragma pack(push, 1)
struct PACKET_IZ_COMMAND {
  /* 0000 */ short header;
  /* 0002 */ short length;
  /* 0004 */ int command;
};
#pragma pack(pop)

static_assert(sizeof(PACKET_IZ_COMMAND) == 0x8, "");

// GLOBAL: gl_00143
CCommandBroadcaster* CCommandBroadcaster::m_cpSelf = NULL;

// OFFSET: 0x0040792E
// FUNCTION: fn_00361
CCommandBroadcaster::CCommandBroadcaster() : m_bOK(true) {
}

// OFFSET: 0x00407968
// FUNCTION: fn_00363
bool CCommandBroadcaster::Broadcast(const int in_Command, const unsigned int in_DataKey) {
  PACKET_IZ_COMMAND packet;
  packet.header = HEADER_IZ_COMMAND;
  packet.length = sizeof(packet);
  packet.command = in_Command;
  if (in_DataKey != -1) {
    std::vector<unsigned char> buffer;
    std::vector<unsigned char> data = N3DataTransferMgr::GetObj()->Get(in_DataKey);
    buffer.insert(buffer.end(), reinterpret_cast<unsigned char*>(&packet), reinterpret_cast<unsigned char*>(&packet) + sizeof(packet));
    buffer.insert(buffer.end(), data.data(), data.data() + data.size());
    PACKET_IZ_COMMAND* header = reinterpret_cast<PACKET_IZ_COMMAND*>(buffer.data());
    header->length = static_cast<short>(buffer.size());
    CZsvrMgr::GetObj()->SendAll(header->length, reinterpret_cast<const char*>(buffer.data()));
    return true;
  }
  CZsvrMgr::GetObj()->SendAll(sizeof(packet), reinterpret_cast<const char*>(&packet));
  return true;
}

// OFFSET: 0x00407A30
// FUNCTION: fn_00364
bool CCommandBroadcaster::CreateInstance() {
  if (m_cpSelf != NULL)
    return false;

  m_cpSelf = new (std::nothrow) CCommandBroadcaster();
  if (m_cpSelf != NULL && !m_cpSelf->isOK()) {
    delete m_cpSelf;
    m_cpSelf = NULL;
    return false;
  }
  return true;
}

// OFFSET: 0x00407A9A
// FUNCTION: fn_00365
void CCommandBroadcaster::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}
