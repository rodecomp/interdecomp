#pragma once

#include <string>

class NIPAddr;

const char* GetFormatString(const char* in_pFmt, ...);
std::string MaskODBCConnectionPassword(std::string in_ConnectStr);
const char* NIPAddapter(const NIPAddr& in_IPAddr);
