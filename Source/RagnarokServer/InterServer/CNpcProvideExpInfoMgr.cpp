#include <winsock2.h>
#include <windows.h>
#include <mmsyscom.h>
#include <timeapi.h>
#include <sql.h>
#include <sqlext.h>
#include <new>
#include <set>
#include <string>
#include <tuple>
#include <vector>

#include "RagnarokServer/InterServer/AsyncDBWork_GlobalDB/CInsertNpcProvideExpInfo.h"
#include "RagnarokServer/InterServer/AsyncDBWork_GlobalDB/CRecycleGlobalDBMgr.h"
#include "RagnarokServer/InterServer/AsyncDBWork_GlobalDB/CRequestDBWorkMessage.h"
#include "RagnarokServer/InterServer/AsyncDBWork_GlobalDB/CUpdateNpcProvideExpInfo.h"
#include "RagnarokServer/InterServer/CNpcProvideExpInfoMgr.h"
#include "RagnarokServer/InterServer/ZSvr/CZsvrMgr.h"
#include "RagnarokServer/shared/CServerInfoMgr.h"
#include "RagnarokServer/shared/N3DataTransferMgr.h"
#include "RagnarokServer/shared/N3MessageMgr.h"
#include "RagnarokServer/shared/NCriticalErrorLog.h"

namespace std {
typedef _Tree_node<CNpcProvideExpInfoMgr::lcInfo, void*> _InfoNode;
typedef _Tset_traits<CNpcProvideExpInfoMgr::lcInfo, less<CNpcProvideExpInfoMgr::lcInfo>, allocator<CNpcProvideExpInfoMgr::lcInfo>, true> _InfoTraits;
typedef _Tree_val<_Tree_simple_types<CNpcProvideExpInfoMgr::lcInfo> > _InfoTreeVal;

template <>
_InfoNode* _Tree_comp_alloc<_InfoTraits>::_Buynode0();
template <>
void _Tree_comp_alloc<_InfoTraits>::_Freenode0(_InfoNode*);

// OFFSET: 0x00415A07
// FUNCTION: fn_00807
template <>
template <>
_InfoNode* _Tree_comp_alloc<_InfoTraits>::_Buynode<CNpcProvideExpInfoMgr::lcInfo&>(CNpcProvideExpInfoMgr::lcInfo& _Val) {
  _InfoNode* _Pnode = _Buynode0();
  _Pnode->_Color = _Red;
  _Pnode->_Isnil = false;
  _TRY_BEGIN
  _Alnode_traits::construct(_Getal(), _STD addressof(_Pnode->_Myval), _STD forward<CNpcProvideExpInfoMgr::lcInfo&>(_Val));
  _CATCH_ALL
  _Freenode0(_Pnode);
  _RERAISE;
  _CATCH_END
  return (_Pnode);
}

// OFFSET: 0x00416703
// FUNCTION: fn_00832
template <>
_InfoNode* _Tree_comp_alloc<_InfoTraits>::_Buyheadnode() {
  _Alnode& _Al = _Getal();
  _InfoNode* _Pnode = _Al.allocate(1);
  _TRY_BEGIN
  _Alnode_traits::construct(_Al, _STD addressof(_Pnode->_Left), _Pnode);
  _Alnode_traits::construct(_Al, _STD addressof(_Pnode->_Parent), _Pnode);
  _Alnode_traits::construct(_Al, _STD addressof(_Pnode->_Right), _Pnode);
  _CATCH_ALL
  _Al.deallocate(_Pnode, 1);
  _RERAISE;
  _CATCH_END
  _Pnode->_Color = _Black;
  _Pnode->_Isnil = true;
  return (_Pnode);
}


// OFFSET: 0x00416750
// FUNCTION: fn_00833
template <>
_InfoNode* _Tree_comp_alloc<_InfoTraits>::_Buynode0() {
  _Alnode& _Al = _Getal();
  _InfoNode* _Pnode = _Al.allocate(1);
  auto& _My_data = _Get_data();
  _TRY_BEGIN
  _Alnode_traits::construct(_Al, _STD addressof(_Pnode->_Left), _My_data._Myhead);
  _Alnode_traits::construct(_Al, _STD addressof(_Pnode->_Parent), _My_data._Myhead);
  _Alnode_traits::construct(_Al, _STD addressof(_Pnode->_Right), _My_data._Myhead);
  _CATCH_ALL
  _Al.deallocate(_Pnode, 1);
  _RERAISE;
  _CATCH_END
  return (_Pnode);
}

// OFFSET: 0x00415BFB
// FUNCTION: fn_00810
template <>
multiset<CNpcProvideExpInfoMgr::lcInfo>::multiset() : _Mybase(key_compare()) {
}

// OFFSET: 0x004167A3
// FUNCTION: fn_00834
template <>
void _Tree<_InfoTraits>::_Erase(_InfoNode* _Rootnode) {
  for (_InfoNode* _Pnode = _Rootnode; !_Pnode->_Isnil; _Rootnode = _Pnode) {
    _Erase(_Pnode->_Right);
    _Pnode = _Pnode->_Left;
    _Alnode& _Al = this->_Getal();
    _Alnode_traits::destroy(_Al, _STD addressof(_Rootnode->_Myval));
    _InfoNode::_Freenode0(_Al, _Rootnode);
  }
}

// OFFSET: 0x004167DB
// FUNCTION: fn_00835
template <>
void _Tree_comp_alloc<_InfoTraits>::_Freenode0(_InfoNode* _Pnode) {
  _InfoNode::_Freenode0(_Getal(), _Pnode);
}

// OFFSET: 0x004167EE
// FUNCTION: fn_00836
template <>
void _Tree<_InfoTraits>::clear() noexcept {
  _InfoTreeVal& _My_data = this->_Get_data();
  _InfoNode* _Head = _My_data._Myhead;
  _Erase(_My_data._Root());
  _My_data._Root() = _Head;
  _My_data._Lmost() = _Head;
  _My_data._Rmost() = _Head;
  _My_data._Mysize = 0;
}

// OFFSET: 0x0041688C
// FUNCTION: fn_00838
template <>
_Tree<_InfoTraits>::iterator _Tree<_InfoTraits>::erase(const_iterator _Where) {
  auto& _My_data = this->_Get_data();
  const_iterator _Successor = _Where;
  ++_Successor;
  _InfoNode* _Erasednode = _My_data._Extract(_Where);
  _Alnode& _Al = this->_Getal();
  _Alnode_traits::destroy(_Al, addressof(_Erasednode->_Myval));
  _InfoNode::_Freenode0(_Al, _Erasednode);
  return iterator(_Successor._Ptr, addressof(_My_data));
}

// OFFSET: 0x0041683F
// FUNCTION: fn_00837
template <>
_Tree<_InfoTraits>::iterator _Tree<_InfoTraits>::erase(const_iterator _First, const_iterator _Last) {
  if (_First == begin() && _Last == end()) {
    clear();
    return begin();
  }
  while (_First != _Last) {
    erase(_First++);
  }
  return iterator(_First._Ptr, addressof(this->_Get_data()));
}
}

class NODBCSessionHandler {
public:
  /* 0004 */ bool m_isReady;
  /* 0008 */ void* m_session;
  /* 000C */ SQLHSTMT m_statement;

  virtual ~NODBCSessionHandler();

  NODBCSessionHandler(std::string dsn);
  void fn_02260();
  void fn_02263(const char* file, int line, const char* message);
  SQLRETURN fn_01920(SQLUSMALLINT column, SQLSMALLINT targetType, SQLPOINTER value, SQLLEN bufferLength, SQLLEN* indicator);
  SQLRETURN fn_01921(SQLUSMALLINT parameter, SQLSMALLINT inputOutputType, SQLSMALLINT valueType, SQLSMALLINT parameterType, SQLULEN columnSize,
                     SQLSMALLINT decimalDigits, SQLPOINTER value, SQLLEN bufferLength, SQLLEN* indicator);
  SQLRETURN fn_01922(std::string query);
  SQLRETURN fn_01923();
};


class CGlobalDBManager {
private:
  static CGlobalDBManager* m_cpSelf;

  /* 0000 */ char unknown_0000[0x70];
  /* 0070 */ CRequestDBWorkMessage m_Request;
  /* 00A8 */ char unknown_00A8[0x3C];
  /* 00E4 */ CRecycleGlobalDBMgr m_RecycleMgr;

public:
  // INLINED
  static CGlobalDBManager* GetObj() {
    return m_cpSelf;
  }

  CGlobalDBWorkPtr fn_00121(const std::string& in_Name);
  void fn_00818(CGlobalDBWorkPtr in_Work);
};

static_assert(sizeof(CGlobalDBManager) == 0x124, "");

// GLOBAL: gl_00192
CGlobalDBManager* CGlobalDBManager::m_cpSelf = NULL;

// OFFSET: 0x00402CF6
// FUNCTION: fn_00121
CGlobalDBWorkPtr CGlobalDBManager::fn_00121(const std::string& in_Name) {
  return CGlobalDBWorkPtr(m_RecycleMgr.Alloc(in_Name), &m_RecycleMgr);
}

// GLOBAL: gl_00207
CNpcProvideExpInfoMgr* CNpcProvideExpInfoMgr::m_cpSelf = NULL;

// OFFSET: 0x00415C26
// FUNCTION: fn_00811
CNpcProvideExpInfoMgr::CNpcProvideExpInfoMgr() : m_lastIndex(0), field_0050(false), m_isInitialized(false) {
  N3MessageMgr::GetObj()->Insert(this->GetMyID(), this);
  this->m_isInitialized = true;
}

// OFFSET: 0x00415D56
// FUNCTION: fn_00815
CNpcProvideExpInfoMgr::~CNpcProvideExpInfoMgr() {
}


// OFFSET: 0x00415DFF
// FUNCTION: fn_00817
void CNpcProvideExpInfoMgr::fn_00817(int value1, int value2, int value3, int time) {
  CGlobalDBWorkPtr work = CGlobalDBManager::GetObj()->fn_00121("CInsertNpcProvideExpInfo");
  if (work.Get() != NULL) {
    ++m_lastIndex;
    static_cast<CInsertNpcProvideExpInfo*>(work.Get())->Set(m_lastIndex, value1, value2, value3, time);
    CGlobalDBManager::GetObj()->fn_00818(work);
  }
}

// OFFSET: 0x00415EA8
// FUNCTION: fn_00818
void CGlobalDBManager::fn_00818(CGlobalDBWorkPtr in_Work) {
  m_Request.Push(in_Work);
}

// OFFSET: 0x00415EED
// FUNCTION: fn_00819
void CNpcProvideExpInfoMgr::Insert(int index, int value1, int value2, int value3, int time) {
  this->m_infos.insert(lcInfo(index, value1, value2, value3, timeGetTime() + time));
  this->SendTotalToZone();
}

// OFFSET: 0x00415F3B
// FUNCTION: fn_00820
bool CNpcProvideExpInfoMgr::CreateInstance() {
  if (m_cpSelf != NULL) {
    return false;
  }

  m_cpSelf = new (std::nothrow) CNpcProvideExpInfoMgr();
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


// OFFSET: 0x00415FA6
// FUNCTION: fn_00821
void CNpcProvideExpInfoMgr::fn_00821(int index) {
  CGlobalDBWorkPtr work = CGlobalDBManager::GetObj()->fn_00121("CDeleteNpcProvideExpInfo");
  if (work.Get() != NULL) {
    static_cast<CDeleteNpcProvideExpInfo*>(work.Get())->Set(index);
    CGlobalDBManager::GetObj()->fn_00818(work);
  }
}

// OFFSET: 0x0041603C
// FUNCTION: fn_00822
void CNpcProvideExpInfoMgr::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}

// OFFSET: 0x00416055
// FUNCTION: fn_00823
std::tuple<int, int, int> CNpcProvideExpInfoMgr::GetTotal() {
  int value1 = 0;
  int value2 = 0;
  int value3 = 0;
  for (std::multiset<lcInfo>::iterator it = this->m_infos.begin(); it != this->m_infos.end(); ++it) {
    value1 += it->field_0004;
    value2 += it->field_0008;
    value3 += it->field_000C;
  }
  return std::tuple<int, int, int>(value1, value2, value3);
}

// OFFSET: 0x004160A2
// FUNCTION: fn_00824
bool CNpcProvideExpInfoMgr::LoadFromDB() {
  NODBCSessionHandler handler(g_globalDSN);
  SQLLEN indicator = 0;
  int serverId = CServerInfoMgr::GetObj()->m_LocalServerInfo.m_SID;
  handler.fn_01921(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &serverId, 0, &indicator);

  std::string query("{call Usp_GetNpcProvideExp(?)}");
  SQLRETURN result = handler.fn_01922(query);
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    if (SQL_NO_DATA != result) {
      handler.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\cnpcprovideexpinfomgr.cpp", 86, NULL);
      handler.fn_02260();
    }
    return false;
  }

  int index = 0;
  int value1 = 0;
  int value2 = 0;
  int value3 = 0;
  int time = 0;
  handler.fn_01920(1, SQL_C_SLONG, &index, 0, &indicator);
  handler.fn_01920(2, SQL_C_SLONG, &value1, 0, &indicator);
  handler.fn_01920(3, SQL_C_SLONG, &value2, 0, &indicator);
  handler.fn_01920(4, SQL_C_SLONG, &value3, 0, &indicator);
  handler.fn_01920(5, SQL_C_SLONG, &time, 0, &indicator);

  while (SQL_NO_DATA != (result = handler.fn_01923())) {
    if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
      handler.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\cnpcprovideexpinfomgr.cpp", 113, NULL);
      handler.fn_02260();
      return false;
    }

    this->m_infos.insert(lcInfo(index, value1, value2, value3, timeGetTime() + time));
  }

  this->m_lastIndex = index;
  return true;
}

// OFFSET: 0x00416287
// FUNCTION: fn_00825
void CNpcProvideExpInfoMgr::SetField50() {
  this->field_0050 = true;
}

// OFFSET: 0x0041628C
// FUNCTION: fn_00826
void CNpcProvideExpInfoMgr::Process() {
  if (this->field_0050) {
    return;
  }

  // GLOBAL: gl_00004
  static DWORD lastUpdateTime = timeGetTime();

  this->ProcessMessage();
  if (this->m_infos.empty()) {
    return;
  }

  lcInfo info = *this->m_infos.begin();
  this->m_infos.erase(this->m_infos.begin());
  if (timeGetTime() >= info.expireTime) {
    this->fn_00821(info.index);
    this->SendTotalToZone();
  } else {
    this->m_infos.insert(info);
  }

  if (lastUpdateTime + 300000 <= timeGetTime()) {
    this->fn_00831();
    lastUpdateTime = timeGetTime();
  }
}

// OFFSET: 0x00416396
// FUNCTION: fn_00827
void CNpcProvideExpInfoMgr::ProcessMessage() {
  if (WaitForSingleObject(this->m_messageQueue.GetSemaphoreHandle(), 0) != WAIT_OBJECT_0) {
    return;
  }

  std::tuple<bool, const unsigned int, const unsigned int, const unsigned int> message = this->m_messageQueue.Get();
  if (std::get<0>(message) != true) {
    return;
  }

  unsigned int param = std::get<2>(message);
  switch (std::get<1>(message)) {
  case N3MSGID(N3Object::CNpcProvideExpInfoMgr, 0): {
    std::vector<unsigned char> data = N3DataTransferMgr::GetObj()->Get(std::get<3>(message));
    if (data.size() >= sizeof(lcExpData)) {
      const lcExpData* expData = reinterpret_cast<const lcExpData*>(data.data());
      this->fn_00817(expData->field_0000, expData->field_0004, expData->field_0008, param);
    }
    break;
  }
  default:
    NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\cnpcprovideexpinfomgr.cpp", 393, "unknown message receive(Msg:0x%X)",
                      std::get<1>(message));
    break;
  }
}

// OFFSET: 0x00416438
// FUNCTION: fn_00828
void CNpcProvideExpInfoMgr::Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam) {
  this->m_messageQueue.Put(in_Msg, in_wParam, in_lParam);
}

// OFFSET: 0x00416444
// FUNCTION: fn_00829
void CNpcProvideExpInfoMgr::SendTotalToZone() {
  std::tuple<int, int, int> total = this->GetTotal();
  std::vector<unsigned char> data;
  int value2 = std::get<1>(total);
  int value3 = std::get<2>(total);
  data.insert(data.end(), reinterpret_cast<unsigned char*>(&value2), reinterpret_cast<unsigned char*>(&value2) + sizeof(value2));
  data.insert(data.end(), reinterpret_cast<unsigned char*>(&value3), reinterpret_cast<unsigned char*>(&value3) + sizeof(value3));
  N3MessageMgr::GetObj()->Post(CZsvrMgr::GetObj()->GetMyID(), N3MSGID(N3Object::CZsvrMgr, 1), std::get<0>(total),
                               N3DataTransferMgr::GetObj()->Put(data));
}

// OFFSET: 0x004164DF
// FUNCTION: fn_00830
void CNpcProvideExpInfoMgr::SaveToDB() {
  NODBCSessionHandler handler(g_globalDSN);
  SQLLEN indicator = 0;
  int serverId = CServerInfoMgr::GetObj()->m_LocalServerInfo.m_SID;
  std::string query("{call [Usp_UpdateNpcProvideExp](?,?,?)}");
  for (std::multiset<lcInfo>::iterator it = this->m_infos.begin(); it != this->m_infos.end(); ++it) {
    int remainTime = it->expireTime - timeGetTime();
    int index = it->index;
    handler.fn_01921(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &serverId, 0, &indicator);
    handler.fn_01921(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &index, 0, &indicator);
    handler.fn_01921(3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &remainTime, 0, &indicator);

    SQLRETURN result = handler.fn_01922(query);
    if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result && SQL_NO_DATA != result) {
      handler.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\cnpcprovideexpinfomgr.cpp", 206, NULL);
      handler.fn_02260();
    }
  }
}

// OFFSET: 0x0041663A
// FUNCTION: fn_00831
void CNpcProvideExpInfoMgr::fn_00831() {
  for (std::multiset<lcInfo>::iterator it = m_infos.begin(); it != m_infos.end(); ++it) {
    CGlobalDBWorkPtr work = CGlobalDBManager::GetObj()->fn_00121("CUpdateNpcProvideExpInfo");
    if (work.Get() != NULL) {
      static_cast<CUpdateNpcProvideExpInfo*>(work.Get())->Set(it->index, it->expireTime - timeGetTime());
      CGlobalDBManager::GetObj()->fn_00818(work);
    }
  }
}
