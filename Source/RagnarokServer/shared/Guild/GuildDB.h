#pragma once

#include <string>

class CGuildDB {
public:
  CGuildDB();
  virtual ~CGuildDB();

  std::string GetGuildName(unsigned long guildId);
};
