#include "RagnarokServer/InterServer/Statistics/MapStatisticLog.h"

namespace std {
typedef _Tmap_traits<string, int, less<string>, allocator<pair<const string, int> >, false> MapStatisticTraits;

// OFFSET: 0x00435116
// FUNCTION: fn_01781
template <>
void _Tree<MapStatisticTraits>::_Tidy() {
  erase(begin(), end());
}
}

// OFFSET: 0x00434EDD
// FUNCTION: fn_01777
CMAPStatisticLog::CMAPStatisticLog(long time, int value000C, const std::map<std::string, int>& value0010)
    : m_time(time), unknown_000C(value000C), unknown_0010(value0010) {
}

// OFFSET: 0x00434F29
// FUNCTION: fn_01778
CMAPStatisticLog::~CMAPStatisticLog() {
}
