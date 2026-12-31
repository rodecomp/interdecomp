#include "RagnarokServer/shared/NObject.h"

// GLOBAL: gl_00140
unsigned int NObject::m_LastID = 0;

// OFFSET: 0x004673C4
// FUNCTION: fn_03406
NObject::NObject() {
  m_MyID = ++m_LastID;
}

// OFFSET: 0x004673DB
// FUNCTION: fn_03407
NObject::~NObject() {
}
