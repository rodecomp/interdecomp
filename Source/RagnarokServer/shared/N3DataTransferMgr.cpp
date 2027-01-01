#include "RagnarokServer/shared/N3DataTransferMgr.h"

#include <time.h>
#include <new>

#include "RagnarokServer/shared/N3SyncObject.h"

namespace {
  class lcDataTransferKeyGenerator {
  public:
    /* 0004 */ unsigned int m_Cnt;

    // INLINED
    lcDataTransferKeyGenerator() : m_Cnt(0) {
    }

    // INLINED
    virtual ~lcDataTransferKeyGenerator() {
    }

    // INLINED
    unsigned int operator()() {
      return m_Cnt++;
    }
  };

  // GLOBAL: gl_00043
  lcDataTransferKeyGenerator InstancelcDataTransferKeyGenerator;
}

// GLOBAL: gl_00044
N3DataTransferMgr* N3DataTransferMgr::m_cpSelf = NULL;

// OFFSET: 0x0043C787
// FUNCTION: fn_02133
N3DataTransferMgr::N3DataTransferMgr() {
  m_bOK = false;
  ::InitializeCriticalSection(&m_CS);
  m_bOK = true;
}

// OFFSET: 0x0043C918
// FUNCTION: fn_02139
N3DataTransferMgr::~N3DataTransferMgr() {
  ::DeleteCriticalSection(&m_CS);
}

// OFFSET: 0x0043CA66
// FUNCTION: fn_02144
bool N3DataTransferMgr::CreateInstance() {
  if (m_cpSelf != NULL)
    return false;

  m_cpSelf = new (std::nothrow) N3DataTransferMgr();
  if (m_cpSelf == NULL)
    return false;
  if (!m_cpSelf->isOK()) {
    delete m_cpSelf;
    m_cpSelf = NULL;
    return false;
  }
  return true;
}

// OFFSET: 0x0043CAD0
// FUNCTION: fn_02145
void N3DataTransferMgr::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}

// OFFSET: 0x0043CAE8
// FUNCTION: fn_02146
std::vector<unsigned char> N3DataTransferMgr::Get(const unsigned int in_Key) {
  N3SyncObject sync(m_CS);

  DATAMAP::const_iterator iter = m_DataMap.find(in_Key);
  if (iter != m_DataMap.end())
    return iter->second.m_data;

  return std::vector<unsigned char>();
}

// OFFSET: 0x0043CB70
// FUNCTION: fn_02147
unsigned int N3DataTransferMgr::Put(std::vector<unsigned char>& in_data) {
  N3SyncObject sync(m_CS);

  const unsigned long now = _time32(NULL);
  const unsigned int key = InstancelcDataTransferKeyGenerator();
  m_DataMap[key] = lcData(in_data, now);

  DATAMAP::iterator iter = m_DataMap.begin();
  if (iter != m_DataMap.end() && iter->second.m_Time + 30 < now)
    m_DataMap.erase(iter);

  return key;
}

// OFFSET: 0x0043CC26
// FUNCTION: fn_02148
unsigned int N3DataTransferMgr::Put(std::string in_str) {
  return this->Put(std::vector<unsigned char>(in_str.begin(), in_str.end()));
}
