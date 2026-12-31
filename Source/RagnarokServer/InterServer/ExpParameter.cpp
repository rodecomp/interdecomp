#include "RagnarokServer/InterServer/ExpParameter.h"

// OFFSET: 0x00418D96
// FUNCTION: fn_00916
CExpParameter::CExpParameter() {
}

// OFFSET: 0x00418DC1
// FUNCTION: fn_00917
CExpParameter::~CExpParameter() {
}

// OFFSET: 0x00418F51
// FUNCTION: fn_00920
int CExpParameter::GetGuildNextExp(short level) {
  if (level >= 99) {
    return 99999999;
  }

  std::map<short, int>::const_iterator iter = this->m_guildExpTable.find(level + 1);
  if (iter != this->m_guildExpTable.end()) {
    return iter->second;
  }
  return 0;
}
