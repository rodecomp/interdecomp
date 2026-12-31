#include "RagnarokServer/shared/NLuaState.h"
#include <cstddef>

extern "C" {
lua_State* luaL_newstate();
void lua_close(lua_State* L);
}

// OFFSET: 0x0043C168
// FUNCTION: fn_02118
NLuaState::NLuaState() : m_pLuaState(NULL), m_bOK(false) {
  if (this->Create()) {
    m_bOK = true;
  }
}

// OFFSET: 0x0043C18A
// FUNCTION: fn_02119
NLuaState::~NLuaState() {
  this->Destroy();
}

// OFFSET: 0x0043C1E6
// FUNCTION: fn_02121
bool NLuaState::Create() {
  m_pLuaState = luaL_newstate();
  return m_pLuaState != NULL;
}

// OFFSET: 0x0043C1F8
// FUNCTION: fn_02122
void NLuaState::Destroy() {
  if (m_pLuaState != NULL) {
    lua_close(m_pLuaState);
    m_pLuaState = NULL;
  }
}
