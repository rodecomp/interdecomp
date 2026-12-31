#include "RagnarokServer/InterServer/Memorial_Dungeon/MemorialDungeonDBLog.h"

// OFFSET: 0x0042DF15
// FUNCTION: fn_01536
CMemorialDungeonDBLog::CMemorialDungeonDBLog(const int in_Type, const std::string in_MemorialDungeonName, const std::string in_Name,
                                             const unsigned long in_hPartyID, const int in_Value)
    : m_Type(in_Type), m_MemorialDungeonName(in_MemorialDungeonName), m_Name(in_Name), m_hPartyID(in_hPartyID), m_Value(in_Value) {
  m_bOK = true;
}

// OFFSET: 0x0042DFA4
// FUNCTION: fn_01537
CMemorialDungeonDBLog::~CMemorialDungeonDBLog() {
}
