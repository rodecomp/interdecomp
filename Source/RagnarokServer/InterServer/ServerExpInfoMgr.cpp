#include <cstddef>
#include "RagnarokServer/InterServer/ServerExpInfoMgr.h"

struct ErrorLogger;

void fn_00856(ErrorLogger* logger, const char* format, ...);

// GLOBAL: gl_00058
ErrorLogger* g_errorLogger = NULL;

// OFFSET: 0x00418482
// FUNCTION: fn_00905
bool CServerExpInfoMgr::SetExpInfo(int expRate, int deathRate, int dropRate) {
  if (expRate < this->m_minExpRate || expRate > this->m_maxExpRate) {
    fn_00856(g_errorLogger, "[EDD] exp restrict : min(%d), max(%d), cur(%d)", this->m_minExpRate, this->m_maxExpRate, expRate);
    return false;
  }
  if (deathRate < this->m_minDeathRate || deathRate > this->m_maxDeathRate) {
    fn_00856(g_errorLogger, "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\serverexpinfomgr.cpp", 294,
             "[EDD] death restrict : min(%d), max(%d), cur(%d)", this->m_minDeathRate, this->m_maxDeathRate, deathRate);
    return false;
  }
  if (dropRate < this->m_minDropRate || dropRate > this->m_maxDropRate) {
    fn_00856(g_errorLogger, "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\serverexpinfomgr.cpp", 300,
             "[EDD] drop restrict : min(%d), max(%d), cur(%d)", this->m_minDropRate, this->m_maxDropRate, dropRate);
    return false;
  }
  this->m_expRate = expRate;
  this->m_deathRate = deathRate;
  this->m_dropRate = dropRate;
  return true;
}
