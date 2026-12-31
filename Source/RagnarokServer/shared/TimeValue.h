#pragma once

#include <windows.h>
#include <sql.h>
#include <sqlext.h>

class TimeValue {
public:
  /* 0000 */ long m_time;

  TimeValue();
  TimeValue(long time);
  ~TimeValue();
  SQL_TIMESTAMP_STRUCT fn_02625();
  void fn_02626(int day, int hour, int minute);
  void fn_02627(short year, short month, short day, short hour);
};

static_assert(sizeof(TimeValue) == 0x4, "");
