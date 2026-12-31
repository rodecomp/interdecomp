#include "RagnarokServer/shared/NIPAddr.h"
#include <winsock2.h>

// OFFSET: 0x0043F12D
// FUNCTION: fn_02264
NIPAddr::NIPAddr(const unsigned long in_IPAddr) : m_IPAddr(in_IPAddr) {}

// OFFSET: 0x0043F142
// FUNCTION: fn_02265
NIPAddr::NIPAddr(std::string in_IPAddr) {
  this->Set(in_IPAddr);
}

// OFFSET: 0x0043F196
// FUNCTION: fn_02266
NIPAddr::~NIPAddr() {}

// OFFSET: 0x0043F19D
// FUNCTION: fn_02267
void NIPAddr::Set(std::string in_IPAddr) {
  this->m_IPAddr = inet_addr(in_IPAddr.c_str());
}
