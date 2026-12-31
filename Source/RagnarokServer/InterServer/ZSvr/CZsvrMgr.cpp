#include <cstddef>

class CZsvrMgr {
  static CZsvrMgr* m_cpSelf;

public:
  static void DestroyInstance();

  virtual ~CZsvrMgr();
};

// GLOBAL: gl_00003
CZsvrMgr* CZsvrMgr::m_cpSelf = NULL;

// OFFSET: 0x004327D2
// FUNCTION: fn_01691
void CZsvrMgr::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}
