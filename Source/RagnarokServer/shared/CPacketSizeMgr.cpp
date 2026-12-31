#include "RagnarokServer/shared/CPacketSizeMgr.h"

// OFFSET: 0x00450953
// FUNCTION: fn_02605
CPacketSizeMgr::Info CPacketSizeMgr::fn_02605(int header) {
  std::map<int, PacketSize>::iterator it = m_packetSizes.find(header);
  if (it == m_packetSizes.end())
    return Info(-1, 4);

  if (it->second.size == -1)
    return Info(0, it->second.minSize);
  if (it->second.size < 0)
    return Info(-1, 4);
  return Info(1, it->second.size);
}
