#include "RagnarokServer/shared/NRecycleObject.h"

#include "RagnarokServer/shared/NSF_nexus_server_framework/AsyncWork/NAsyncWork.h"

// OFFSET: 0x0042968E
// FUNCTION: fn_01363
NRecycleObject::NRecycleObject(const std::string in_Name) : m_name(in_Name) {
}

// OFFSET: 0x0042962A
// FUNCTION: fn_01362
NAsyncWork::NAsyncWork(const std::string in_Name) : NRecycleObject(in_Name), m_Key(0) {
}
