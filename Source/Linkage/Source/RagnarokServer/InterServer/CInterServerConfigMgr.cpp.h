#pragma once

#include "RagnarokServer/InterServer/CInterServerConfigMgr.h"
#include <windows.h>
#include <new>
#include "RagnarokServer/InterServer/CStringCrypt.h"
#include "RagnarokServer/InterServer/InterServer.h"

namespace std {
// OFFSET: 0x00408495
// FUNCTION: fn_00396
template <>
template <>
inline pair<bool, string>::pair(bool&& _Val1, string&& _Val2) noexcept : first(_STD forward<bool>(_Val1)), second(_STD forward<string>(_Val2)) {
}

// OFFSET: 0x0040852E
// FUNCTION: fn_00398
template <>
inline pair<bool, string> make_pair(bool&& _Val1, string&& _Val2) {
  return (pair<bool, string>(_STD forward<bool>(_Val1), _STD forward<string>(_Val2)));
}
}
