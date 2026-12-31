#include <windows.h>

#include <map>

class N3SyncObject {
public:
  /* 0004 */ CRITICAL_SECTION& m_CS;

  N3SyncObject(CRITICAL_SECTION& in_CS);
  virtual ~N3SyncObject();
};

class CMClient;

class CMClientMgr {
public:
  /* 0004 */ int m_lastClientId;
  /* 0008 */ std::map<int, CMClient*> m_clients;
  /* 0010 */ char unknown_0010[0x24];
  /* 0034 */ CRITICAL_SECTION m_CS;

  virtual ~CMClientMgr();
};

class CMsvrMgr : public CMClientMgr {
public:
  static CMsvrMgr* m_cpSelf;

  static void DestroyInstance();

  /* 004C */ char unknown_004C[0x48];

  virtual ~CMsvrMgr();

  int GetClientCount();
};

// GLOBAL: gl_00011
CMsvrMgr* CMsvrMgr::m_cpSelf = NULL;

// OFFSET: 0x00432015
// FUNCTION: fn_01672
void CMsvrMgr::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}

// OFFSET: 0x0043202D
// FUNCTION: fn_01673
int CMsvrMgr::GetClientCount() {
  if (this == NULL) {
    return 0;
  }

  N3SyncObject sync(m_CS);
  return m_clients.size();
}
