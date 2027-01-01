#include "RagnarokServer/InterServer/MClientMgr.h"

namespace std {
typedef _Tree_val<_Tree_simple_types<pair<const int, CMClient*> > > MClientTreeVal;

// OFFSET: 0x00416CC8
// FUNCTION: fn_00857
template <>
template <>
pair<_Tree_iterator<MClientTreeVal>, bool> map<int, CMClient*>::_Try_emplace(const int& _Keyval) {
  _Tree_iterator<MClientTreeVal> _Where = _Mybase::lower_bound(_Keyval);
  if (_Where == _Mybase::end() || _DEBUG_LT_PRED(_Mybase::_Getcomp(), _Keyval, _Mybase::_Key(_Where._Ptr)))
    return (pair<_Tree_iterator<MClientTreeVal>, bool>(
        _Mybase::emplace_hint(_Where, piecewise_construct, _STD forward_as_tuple(_Keyval), _STD forward_as_tuple()),
        true));
  else
    return (pair<_Tree_iterator<MClientTreeVal>, bool>(_Where, false));
}
}

// OFFSET: 0x00416D4C
// FUNCTION: fn_00859
CMClientMgr::CMClientMgr() {
}

// OFFSET: 0x00416E31
// FUNCTION: fn_00862
CMClientMgr::~CMClientMgr() {
  ::DeleteCriticalSection(&m_CS);
}

// OFFSET: 0x00416F69
// FUNCTION: fn_00867
int CMClientMgr::Add(CMClient* client) {
  ::EnterCriticalSection(&m_CS);
  ++m_lastClientId;
  m_clients[m_lastClientId] = client;
  client->SetClientID(m_lastClientId);
  ::LeaveCriticalSection(&m_CS);
  return m_lastClientId;
}

// OFFSET: 0x00416FAF
// FUNCTION: fn_00868
CMClient* CMClientMgr::Alloc() {
  return m_clientPool.Alloc();
}

// OFFSET: 0x00416FB7
// FUNCTION: fn_00869
void CMClientMgr::Free(CMClient* client) {
  m_clientPool.Free(client);
}

// OFFSET: 0x004170D3
// FUNCTION: fn_00871
void CMClientMgr::Init(int count) {
  ::InitializeCriticalSection(&m_CS);
  m_clientPool.Init(count);
  m_lastClientId = 5;
}

// OFFSET: 0x004170FA
// FUNCTION: fn_00872
void CMClientMgr::Send(int clientId, short length, const char* data) {
  ::EnterCriticalSection(&m_CS);
  std::map<int, CMClient*>::iterator it = m_clients.find(clientId);
  if (it != m_clients.end()) {
    it->second->Send(length, data);
  }
  ::LeaveCriticalSection(&m_CS);
}
