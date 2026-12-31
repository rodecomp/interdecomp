#include "RagnarokServer/shared/N3MessageQueue.h"
#include "RagnarokServer/shared/N3SyncObject.h"

namespace std {
typedef deque<N3MessageQueue::lcData> N3MessageQueueDeque;

// OFFSET: 0x004382CF
// FUNCTION: fn_01936
template <>
void N3MessageQueueDeque::_Growmap(size_type _Count) {
  _Alpty _Almap(this->_Getal());
  size_type _Newsize = 0 < this->_Mapsize() ? this->_Mapsize() : 1;
  while (_Newsize - this->_Mapsize() < _Count || _Newsize < _DEQUEMAPSIZ) {
    if (max_size() / _DEQUESIZ - _Newsize < _Newsize) {
      _Xlen();
    }
    _Newsize *= 2;
  }
  _Count = _Newsize - this->_Mapsize();
  size_type _Myboff = this->_Myoff() / _DEQUESIZ;
  _Mapptr _Newmap = _Almap.allocate(this->_Mapsize() + _Count);
  _Mapptr _Myptr = _Newmap + _Myboff;
  _Myptr = _Uninitialized_copy(this->_Map() + _Myboff, this->_Map() + this->_Mapsize(), _Myptr, _Almap);
  if (_Myboff <= _Count) {
    _Myptr = _Uninitialized_copy(this->_Map(), this->_Map() + _Myboff, _Myptr, _Almap);
    _Uninitialized_value_construct_n(_Myptr, _Count - _Myboff, _Almap);
    _Uninitialized_value_construct_n(_Newmap, _Myboff, _Almap);
  } else {
    _Uninitialized_copy(this->_Map(), this->_Map() + _Count, _Myptr, _Almap);
    _Myptr = _Uninitialized_copy(this->_Map() + _Count, this->_Map() + _Myboff, _Newmap, _Almap);
    _Uninitialized_value_construct_n(_Myptr, _Count, _Almap);
  }
  _Destroy_range(this->_Map() + _Myboff, this->_Map() + this->_Mapsize(), _Almap);
  if (this->_Map() != _Mapptr()) {
    _Almap.deallocate(this->_Map(), this->_Mapsize());
  }
  this->_Map() = _Newmap;
  this->_Mapsize() += _Count;
}

// OFFSET: 0x004383C1
// FUNCTION: fn_01937
template <>
void N3MessageQueueDeque::_Tidy() {
  _Alpty _Almap(this->_Getal());
  while (!empty()) {
    pop_back();
  }
  for (size_type _Block = this->_Mapsize(); 0 < _Block;) {
    if (this->_Map()[--_Block] != pointer()) {
      this->_Getal().deallocate(this->_Map()[_Block], _DEQUESIZ);
      _Alpty_traits::destroy(_Almap, _STD addressof(this->_Map()[_Block]));
    }
  }
  if (this->_Map() != _Mapptr()) {
    _Almap.deallocate(this->_Map(), this->_Mapsize());
  }
  this->_Mapsize() = 0;
  this->_Map() = _Mapptr();
}

// OFFSET: 0x00438113
// FUNCTION: fn_01931
template <>
N3MessageQueueDeque::~deque() noexcept {
  _Tidy();
}
}


// OFFSET: 0x004380AF
// FUNCTION: fn_01930
N3MessageQueue::N3MessageQueue() : m_hSemaphore(NULL), m_bOK(false) {
  InitializeCriticalSection(&m_CS);
  m_hSemaphore = CreateSemaphoreA(NULL, 0, 0x7FFFFFFF, "");
  if (m_hSemaphore != NULL)
    m_bOK = true;
}

// OFFSET: 0x00438165
// FUNCTION: fn_01932
N3MessageQueue::~N3MessageQueue() {
  if (m_hSemaphore != NULL) {
    CloseHandle(m_hSemaphore);
    m_hSemaphore = NULL;
  }
  DeleteCriticalSection(&m_CS);
}

// OFFSET: 0x00438272
// FUNCTION: fn_01935
void N3MessageQueue::Put(const unsigned int in_Message, const unsigned int in_wParam, const unsigned int in_lParam) {
  N3SyncObject sync(m_CS);
  m_Queue.push_back(lcData(in_Message, in_wParam, in_lParam));
  ReleaseSemaphore(m_hSemaphore, 1, NULL);
}

// OFFSET: 0x004381F1
// FUNCTION: fn_01934
std::tr1::tuple<bool, const unsigned int, const unsigned int, const unsigned int> N3MessageQueue::Get() {
  N3SyncObject sync(m_CS);
  if (m_Queue.empty())
    return std::tr1::tuple<bool, const unsigned int, const unsigned int, const unsigned int>(false, 0, 0, 0);

  lcData data = m_Queue.front();
  m_Queue.pop_front();
  return std::tr1::tuple<bool, const unsigned int, const unsigned int, const unsigned int>(true, data.m_Message, data.m_wParam, data.m_lParam);
}
