#include "RagnarokServer/shared/MemorialDungeonName.h"

#include <windows.h>
#include <cstdio>

#include "RagnarokServer/shared/N2IDGenerator36.h"

// OFFSET: 0x00455B11
// FUNCTION: fn_02776
unsigned long GetInstantMapFactor(const std::string in_Name) {
  unsigned long id = 0;
  if (in_Name.length() >= 9 && in_Name.c_str()[4] == '@') {
    char text[4];
    text[0] = in_Name.c_str()[0];
    text[1] = in_Name.c_str()[1];
    text[2] = in_Name.c_str()[2];
    text[3] = '\0';
    id = N2IDGenerator36::GetObj()->Decode(text);
  }
  return id;
}

// OFFSET: 0x00455B8B
// FUNCTION: fn_02777
std::string GetInstantMapName(const int in_ID, const std::string in_Name) {
  char buffer[MAX_PATH];
  if (N2IDGenerator36::GetObj()->Encode(in_ID).length() < 3) {
    if (N2IDGenerator36::GetObj()->Encode(in_ID).length() < 2) {
      _snprintf_s(buffer, sizeof(buffer), _TRUNCATE, "00");
      _snprintf_s(buffer + 2, sizeof(buffer) - 2, _TRUNCATE, "%s", N2IDGenerator36::GetObj()->Encode(in_ID).c_str());
    } else {
      _snprintf_s(buffer, sizeof(buffer), _TRUNCATE, "0");
      _snprintf_s(buffer + 1, sizeof(buffer) - 1, _TRUNCATE, "%s", N2IDGenerator36::GetObj()->Encode(in_ID).c_str());
    }
  } else {
    _snprintf_s(buffer, sizeof(buffer), _TRUNCATE, "%s", N2IDGenerator36::GetObj()->Encode(in_ID).c_str());
  }
  buffer[sizeof(buffer) - 1] = '\0';
  return std::string(buffer) + in_Name;
}
