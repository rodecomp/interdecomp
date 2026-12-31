#include <windows.h>
#include <new>
#include <string>

#include "RagnarokServer/InterServer/Memorial_Dungeon/MemorialDungeonConfig.h"
#include "RagnarokServer/InterServer/Memorial_Dungeon/MemorialDungeonDBLogMgr.h"
#include "RagnarokServer/InterServer/Memorial_Dungeon/MemorialDungeonFactorGenerator.h"
#include "RagnarokServer/InterServer/Memorial_Dungeon/MemorialDungeonMgr.h"
#include "RagnarokServer/shared/N3MessageMgr.h"
#include "RagnarokServer/shared/NCriticalErrorLog.h"

namespace std {
typedef N2DualKeyMap<unsigned long, unsigned int, CMemorialDungeon*>::CObject MemorialDungeonObject;
typedef pair<const unsigned long, MemorialDungeonObject> MemorialDungeonPair;
typedef _Tree_node<MemorialDungeonPair, void*> MemorialDungeonNode;
typedef _Tmap_traits<unsigned long, MemorialDungeonObject, less<unsigned long>, allocator<MemorialDungeonPair>, 0> MemorialDungeonTraits;
typedef _Tree_val<_Tree_simple_types<MemorialDungeonPair> > MemorialDungeonTreeVal;
typedef N2DualKeyMap<unsigned long, unsigned long, CMemorialDungeonReservedPlayer>::CObject MemorialReservedObject;
typedef pair<const unsigned long, MemorialReservedObject> MemorialReservedPair;
typedef _Tree_node<MemorialReservedPair, void*> MemorialReservedNode;
typedef _Tmap_traits<unsigned long, MemorialReservedObject, less<unsigned long>, allocator<MemorialReservedPair>, 0> MemorialReservedTraits;
typedef pair<const unsigned int, unsigned long> MemorialDungeonKeyPair;
typedef _Tree_node<MemorialDungeonKeyPair, void*> MemorialDungeonKeyNode;
typedef _Tmap_traits<unsigned int, unsigned long, less<unsigned int>, allocator<MemorialDungeonKeyPair>, 0> MemorialDungeonKeyTraits;
typedef _Tree_val<_Tree_simple_types<MemorialDungeonKeyPair> > MemorialDungeonKeyTreeVal;

// OFFSET: 0x0042E582
// FUNCTION: fn_01554
template <>
template <>
pair<const unsigned long, MemorialReservedObject>::pair(pair<unsigned long, MemorialReservedObject>&& _Right)
    : first(_STD move(_Right.first)), second(_STD move(_Right.second)) {
}

// OFFSET: 0x0042E5B4
// FUNCTION: fn_01555
template <>
template <>
MemorialDungeonNode* _Tree_comp_alloc<MemorialDungeonTraits>::_Buynode(pair<unsigned long, MemorialDungeonObject>&& _Val) {
  MemorialDungeonNode* _Pnode = _Buynode0();
  _Pnode->_Color = _Red;
  _Pnode->_Isnil = false;
  _TRY_BEGIN
  _Alnode_traits::construct(_Getal(), _STD addressof(_Pnode->_Myval),
                            _STD forward<pair<unsigned long, MemorialDungeonObject> >(_Val));
  _CATCH_ALL
  _Freenode0(_Pnode);
  _RERAISE;
  _CATCH_END
  return (_Pnode);
}

// OFFSET: 0x0042E604
// FUNCTION: fn_01556
template <>
template <>
MemorialReservedNode* _Tree_comp_alloc<MemorialReservedTraits>::_Buynode(pair<unsigned long, MemorialReservedObject>&& _Val) {
  MemorialReservedNode* _Pnode = _Buynode0();
  _Pnode->_Color = _Red;
  _Pnode->_Isnil = false;
  _TRY_BEGIN
  _Alnode_traits::construct(_Getal(), _STD addressof(_Pnode->_Myval),
                            _STD forward<pair<unsigned long, MemorialReservedObject> >(_Val));
  _CATCH_ALL
  _Freenode0(_Pnode);
  _RERAISE;
  _CATCH_END
  return (_Pnode);
}

}

class CMemorialDungeonFileLog {
private:
  static CMemorialDungeonFileLog* m_cpSelf;

public:
  // INLINED
  static CMemorialDungeonFileLog* GetObj() {
    return m_cpSelf;
  }
  void fn_02615(const char* in_pSourceFileName, int in_SourceLineNum, int in_Type, unsigned long in_hPartyID, const char* in_pFmt, ...);
};

struct MemorialDungeonConfig {
  /* 0000 */ bool m_bExist;
  /* 0004 */ std::string unknown_0004;
  /* 001C */ char unknown_001C[0x2C];
  /* 0048 */ std::string m_MapName;
};

class CMemorialDungeonConfigMgr {
private:
  static CMemorialDungeonConfigMgr* m_cpSelf;

public:
  /* 0030 */ int m_Timeout;

  // INLINED
  static CMemorialDungeonConfigMgr* GetObj() {
    return m_cpSelf;
  }
  MemorialDungeonConfig fn_01121(const std::string in_Name);
};

class N2IDAllocator {
private:
  static N2IDAllocator* m_cpSelf;

public:
  // INLINED
  static N2IDAllocator* GetObj() {
    return m_cpSelf;
  }
  bool Insert(const unsigned short in_Type, const unsigned short in_MinID, const unsigned short in_MaxID);
};

class CPlaceMgr {
private:
  static CPlaceMgr* m_cpSelf;

public:
  // INLINED
  static CPlaceMgr* GetObj() {
    return m_cpSelf;
  }
  int fn_02578(const std::string in_MapName);
};

class CServerMgr {
private:
  static CServerMgr* m_cpSelf;

public:
  // INLINED
  static CServerMgr* GetObj() {
    return m_cpSelf;
  }
  int fn_02540(const int in_PlaceID, const int in_Type);
};

class CZsvrMgr {
public:
  static CZsvrMgr* m_cpSelf;

  int fn_00633(const int in_ZSID, const int in_PlaceID);
};

class CPartyMgr {
private:
  static CPartyMgr* m_cpSelf;

public:
  // INLINED
  static CPartyMgr* GetObj() {
    return m_cpSelf;
  }
  unsigned long fn_00497(const unsigned long in_hPartyID);
};

unsigned long fn_02776(const std::string in_Name);
void fn_01481(const int in_ZSID, const unsigned long in_hPartyID, const int in_Code, const std::string in_Name);
void fn_01482(const int in_ZSID, const unsigned long in_GID, const unsigned long in_AID, const int in_Code);
void fn_01484(const int in_ZSID, const unsigned long in_hPartyID, const std::string in_Name, const unsigned long in_Value1,
              const unsigned long in_Value2);
void fn_01485(const int in_ZSID, const unsigned long in_hPartyID, const int in_Code, const int in_Value);
void fn_01486(const int in_ZSID, const unsigned long in_hPartyID, const short in_Queue, const std::string in_Name);
void fn_01487(const int in_ZSID, const unsigned long in_hPartyID, const short in_Queue);
void fn_01488(const int in_ZSID, const int in_TargetZSID, const unsigned long in_MemorialDungeonID, const void* in_pInfo);
void fn_01545();
void fn_01550();
void fn_01120();

// GLOBAL: gl_00060
CMemorialDungeonMgr* CMemorialDungeonMgr::m_cpSelf = NULL;

// GLOBAL: gl_00061
unsigned long g_memorialDungeonSeq = 0;

// OFFSET: 0x0042EFA6
// FUNCTION: fn_01581
CMemorialDungeonMgr::~CMemorialDungeonMgr() {
  Destroy();
}

// OFFSET: 0x0042F1FF
// FUNCTION: fn_01592
void CMemorialDungeonMgr::fn_01592(const unsigned long in_hPartyID, const int in_Type) {
  switch (in_Type) {
  case 0:
    fn_01594(in_hPartyID);
    break;
  case 1:
  case 2:
    fn_01593(in_hPartyID);
    break;
  }
}

// OFFSET: 0x0042F434
// FUNCTION: fn_01595
bool CMemorialDungeonMgr::Init() {
  if (!N2IDAllocator::GetObj()->Insert(3, 1, 999)) {
    return false;
  }
  if (!CMemorialDungeonFactorGenerator::CreateInstance()) {
    return false;
  }
  if (!CMemorialDungeonDBLogMgr::CreateInstance()) {
    return false;
  }
  if (!CMemorialDungeonConfig::CreateInstance()) {
    return false;
  }
  if (!CMemorialDungeonConfig::GetObj()->Init()) {
    return false;
  }

  m_bConfig = CMemorialDungeonConfig::GetObj()->unknown_0038;
  return true;
}

// OFFSET: 0x0042F48D
// FUNCTION: fn_01596
bool CMemorialDungeonMgr::CreateInstance() {
  if (m_cpSelf != NULL) {
    return false;
  }
  if (!N2IDAllocator::GetObj()->Insert(2, 1, 1)) {
    return false;
  }

  m_cpSelf = new (std::nothrow) CMemorialDungeonMgr();
  if (m_cpSelf == NULL) {
    return false;
  }
  if (!m_cpSelf->isOK()) {
    delete m_cpSelf;
    m_cpSelf = NULL;
    return false;
  }
  return true;
}

// OFFSET: 0x0042FA5B
// FUNCTION: fn_01600
void CMemorialDungeonMgr::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}

// OFFSET: 0x0042FB8A
// FUNCTION: fn_01603
std::string CMemorialDungeon::GetName() {
  return m_MapName;
}
