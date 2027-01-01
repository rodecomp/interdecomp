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
  operator SQL_TIMESTAMP_STRUCT();
  void AddTime(int day, int hour, int minute);
  void SetTime(short year, short month, short day, short hour);
};

static_assert(sizeof(TimeValue) == 0x4, "");
