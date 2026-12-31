#include "RagnarokServer/shared/TimeValue.h"

#include <time.h>

// OFFSET: 0x00404BF3
// FUNCTION: fn_00223
TimeValue::TimeValue() {
}

// OFFSET: 0x00450EEE
// FUNCTION: fn_02625
SQL_TIMESTAMP_STRUCT TimeValue::fn_02625() {
  SQL_TIMESTAMP_STRUCT timestamp = {0};
  __time32_t time = m_time;
  if (time < 0)
    time = 0;

  tm date = *_gmtime32(&time);
  timestamp.year = date.tm_year + 1900;
  timestamp.month = date.tm_mon + 1;
  timestamp.day = date.tm_mday;
  timestamp.hour = date.tm_hour;
  timestamp.minute = date.tm_min;
  timestamp.second = date.tm_sec;
  timestamp.fraction = 0;
  return timestamp;
}

// OFFSET: 0x00450F62
// FUNCTION: fn_02626
void TimeValue::fn_02626(int day, int hour, int minute) {
  tm* date = _gmtime32(&m_time);
  date->tm_mday += day;
  date->tm_hour += hour;
  date->tm_min += minute;
  m_time = _mktime32(date);
}

// OFFSET: 0x00450F8F
// FUNCTION: fn_02627
void TimeValue::fn_02627(short year, short month, short day, short hour) {
  tm date;
  date.tm_sec = 0;
  date.tm_min = 0;
  date.tm_hour = hour;
  date.tm_mday = day;
  date.tm_mon = month - 1;
  date.tm_year = year - 1900;
  m_time = _mktime32(&date);
}
