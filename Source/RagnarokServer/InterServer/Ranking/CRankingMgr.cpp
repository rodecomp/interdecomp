#include "RagnarokServer/InterServer/ZSvr/CZsvrMgr.h"
#include <algorithm>
#include <cstddef>
#include <cstring>
#include <list>
#include <map>
#include <new>
#include <string>
#include <tuple>

#include "RagnarokServer/InterServer/Ranking/CRankingMgr.h"
#include "RagnarokServer/InterServer/UserMgr.h"

namespace std {
// OFFSET: 0x0040F0D2
// FUNCTION: fn_00652
template <>
bool _Traits_equal<char_traits<char> >(const char* _Left, const size_t _Left_size, const char* _Right, const size_t _Right_size) noexcept {
  return (_Left_size == _Right_size && char_traits<char>::compare(_Left, _Right, _Left_size) == 0);
}

typedef tuple<MakerRankInfo, MakerRankInfo> MakerRankInfoPair;
typedef tuple<bool, MakerRankInfo, MakerRankInfo> MakerRankUpdateResult;
typedef _Tmap_traits<int, MakerRankList, less<int>, allocator<pair<const int, MakerRankList> >, false> MakerRankListTraits;

// OFFSET: 0x0040EC9D
// FUNCTION: fn_00639
template <>
template <>
MakerRankInfoPair::tuple(_Exact_args_t, MakerRankInfo& _This_arg, MakerRankInfo& _Rest_arg)
    : _Mybase(_Exact_args_t{}, _Rest_arg), _Myfirst(_This_arg) {
}

// OFFSET: 0x0040ECDC
// FUNCTION: fn_00640
template <>
template <>
MakerRankInfoPair::tuple(_Exact_args_t, MakerRankInfo&& _This_arg, MakerRankInfo&& _Rest_arg)
    : _Mybase(_Exact_args_t{}, _STD forward<MakerRankInfo>(_Rest_arg)), _Myfirst(_STD forward<MakerRankInfo>(_This_arg)) {
}

// OFFSET: 0x0040ED1B
// FUNCTION: fn_00641
template <>
template <>
MakerRankUpdateResult::tuple(_Exact_args_t, bool&& _This_arg, MakerRankInfo& _Rest_arg0, MakerRankInfo& _Rest_arg1)
    : _Mybase(_Exact_args_t{}, _Rest_arg0, _Rest_arg1), _Myfirst(_STD forward<bool>(_This_arg)) {
}

// OFFSET: 0x0040ED58
// FUNCTION: fn_00642
template <>
template <>
MakerRankUpdateResult::tuple(_Exact_args_t, bool&& _This_arg, MakerRankInfo&& _Rest_arg0, MakerRankInfo&& _Rest_arg1)
    : _Mybase(_Exact_args_t{}, _STD forward<MakerRankInfo>(_Rest_arg0), _STD forward<MakerRankInfo>(_Rest_arg1)), _Myfirst(_STD forward<bool>(_This_arg)) {
}

// OFFSET: 0x0040EEEF
// FUNCTION: fn_00648
// OFFSET: 0x0040EE68
// FUNCTION: fn_00647
template <>
template <class _Fty, class... _ArgTys>
basic_string<char>& basic_string<char>::_Reallocate_grow_by(const size_type _Size_increase, _Fty _Fn, _ArgTys... _Args) {
  auto& _My_data = this->_Get_data();
  const size_type _Old_size = _My_data._Mysize;
  if (max_size() - _Old_size < _Size_increase)
    _Xlen();
  const size_type _New_size = _Old_size + _Size_increase;
  const size_type _Old_capacity = _My_data._Myres;
  const size_type _New_capacity = _Calculate_growth(_New_size);
  auto& _Al = this->_Getal();
  const pointer _New_ptr = _Al.allocate(_New_capacity + 1);
  _My_data._Orphan_all();
  _My_data._Mysize = _New_size;
  _My_data._Myres = _New_capacity;
  char* const _Raw_new = _Unfancy(_New_ptr);
  if (this->_BUF_SIZE <= _Old_capacity) {
    const pointer _Old_ptr = _My_data._Bx._Ptr;
    _Fn(_Raw_new, _Unfancy(_Old_ptr), _Old_size, _Args...);
    _Al.deallocate(_Old_ptr, _Old_capacity + 1);
    _My_data._Bx._Ptr = _New_ptr;
  } else {
    _Fn(_Raw_new, _My_data._Bx._Buf, _Old_size, _Args...);
    _Alty_traits::construct(_Al, _STD addressof(_My_data._Bx._Ptr), _New_ptr);
  }
  return (*this);
}

// OFFSET: 0x0040EF7F
// FUNCTION: fn_00649
template <>
template <>
basic_string<char>& basic_string<char>::_Replace_range(const const_iterator _First, const const_iterator _Last,
                                                       const char* const _First2, const char* const _Last2, true_type) {
  return (replace(static_cast<size_type>(_First - cbegin()), static_cast<size_type>(_Last - _First), _First2,
                  static_cast<size_type>(_Last2 - _First2)));
}

// OFFSET: 0x0040F144
// FUNCTION: fn_00654
template <>
template <>
basic_string<char>::iterator basic_string<char>::insert(const const_iterator _Where, const char* const _First, const char* const _Last) {
  const difference_type _Off = _Where - begin();
  replace(_Where, _Where, _First, _Last);
  return (begin() + _Off);
}

template void basic_string<char>::reserve(const size_type);

// OFFSET: 0x00432EA7
// FUNCTION: fn_01704
template <>
_Tree<MakerRankListTraits>::~_Tree() noexcept {
  _Tidy();
}

// OFFSET: 0x0041562D
// FUNCTION: fn_00795
template <>
void list<MakerRankInfo>::_Splice_same(const_iterator _Where, list& _Right, const_iterator _First, const_iterator _Last,
                                       size_type _Count) {
  if (this != _STD addressof(_Right)) {
    _Incsize(_Count);
    _Right._Mysize() -= _Count;
  }
  _First._Ptr->_Prev->_Next = _Last._Ptr;
  _Last._Ptr->_Prev->_Next = _Where._Ptr;
  _Where._Ptr->_Prev->_Next = _First._Ptr;
  _Nodeptr _Pnode = _Where._Ptr->_Prev;
  _Where._Ptr->_Prev = _Last._Ptr->_Prev;
  _Last._Ptr->_Prev = _First._Ptr->_Prev;
  _First._Ptr->_Prev = _Pnode;
}

// OFFSET: 0x00432F00
// FUNCTION: fn_01705
template <>
list<MakerRankInfo>::~list() noexcept {
  _Tidy();
}

}

#pragma pack(push, 1)
struct MAKER_RANK_DATA {
  /* 0000 */ int charId[10];
  /* 0028 */ char charName[10][24];
  /* 0118 */ int point[10];
};

struct PACKET_IZ_RANK_LIST {
  /* 0000 */ short header;
  /* 0002 */ short type;
  /* 0004 */ MAKER_RANK_DATA data;
};

struct PACKET_IZ_RANK_2AB6 {
  /* 0000 */ short header;
  /* 0002 */ int charId;
  /* 0006 */ int type;
};

struct PACKET_IZ_RANK_2AB7 {
  /* 0000 */ short header;
  /* 0002 */ int charId;
};
#pragma pack(pop)

static_assert(sizeof(MAKER_RANK_DATA) == 0x140, "");
static_assert(sizeof(PACKET_IZ_RANK_LIST) == 0x144, "");
static_assert(sizeof(PACKET_IZ_RANK_2AB6) == 0xA, "");
static_assert(sizeof(PACKET_IZ_RANK_2AB7) == 0x6, "");

// GLOBAL: gl_00132
CRankingMgr* CRankingMgr::m_cpSelf = NULL;

// OFFSET: 0x0040F36C
// FUNCTION: fn_00663
MakerRankInfo::MakerRankInfo(int in_CharId, std::string in_CharName, int in_Point) : charId(in_CharId), charName(in_CharName), point(in_Point) {
}

// OFFSET: 0x00432E2B
// FUNCTION: fn_01702
CRankingMgr::CRankingMgr() {
  m_bOK = false;
  if (Init())
    m_bOK = true;
}

// OFFSET: 0x0043300D
// FUNCTION: fn_01709
CRankingMgr::~CRankingMgr() {
}

// OFFSET: 0x004330A7
// FUNCTION: fn_01711
bool CRankingMgr::Init() {
  m_RankLists.insert(std::map<int, MakerRankList>::value_type(0, MakerRankList()));
  m_RankLists.insert(std::map<int, MakerRankList>::value_type(1, MakerRankList()));
  m_RankLists.insert(std::map<int, MakerRankList>::value_type(2, MakerRankList()));
  m_RankLists.insert(std::map<int, MakerRankList>::value_type(3, MakerRankList()));

  for (std::map<int, MakerRankList>::iterator iter = m_RankLists.begin(); iter != m_RankLists.end(); ++iter) {
    if (!fn_01714(iter->first, &iter->second))
      return false;
  }
  return true;
}

// OFFSET: 0x0043329E
// FUNCTION: fn_01712
bool CRankingMgr::CreateInstance() {
  if (m_cpSelf != NULL)
    return false;

  m_cpSelf = new (std::nothrow) CRankingMgr();
  if (m_cpSelf == NULL)
    return false;
  if (!m_cpSelf->isOK()) {
    delete m_cpSelf;
    m_cpSelf = NULL;
    return false;
  }
  return true;
}

// OFFSET: 0x00433312
// FUNCTION: fn_01713
void CRankingMgr::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}

// OFFSET: 0x004334EA
// FUNCTION: fn_01715
void CRankingMgr::fn_01715(const MakerRankInfo& in_Info) {
  if (in_Info.charName.empty())
    return;

  unsigned long AID = 0;
  int zsid = g_userMgr.SearchZoneServerID(in_Info.charName.c_str(), &AID);
  if (zsid != -1) {
    PACKET_IZ_RANK_2AB7 packet;
    packet.header = 0x2AB7;
    packet.charId = in_Info.charId;
    CZsvrMgr::GetObj()->Send(zsid, sizeof(packet), reinterpret_cast<const char*>(&packet));
  }
}

// OFFSET: 0x00433541
// FUNCTION: fn_01716
void CRankingMgr::fn_01716(const int in_Type, const MakerRankInfo& in_Info) {
  if (in_Info.charName.empty())
    return;

  unsigned long AID = 0;
  int zsid = g_userMgr.SearchZoneServerID(in_Info.charName.c_str(), &AID);
  if (zsid != -1) {
    PACKET_IZ_RANK_2AB6 packet;
    packet.header = 0x2AB6;
    packet.charId = in_Info.charId;
    packet.type = in_Type;
    CZsvrMgr::GetObj()->Send(zsid, sizeof(packet), reinterpret_cast<const char*>(&packet));
  }
}

// OFFSET: 0x004335B3
// FUNCTION: fn_01717
void CRankingMgr::SendRankList(const int in_Type) {
  std::map<int, MakerRankList>::iterator iter = m_RankLists.find(in_Type);
  if (iter != m_RankLists.end()) {
    PACKET_IZ_RANK_LIST packet;
    memset(&packet.data, 0, sizeof(packet.data));
    packet.header = 0x29A1;
    packet.type = in_Type;
    int count = 0;
    for (std::list<MakerRankInfo>::iterator info = iter->second.m_Infos.begin(); info != iter->second.m_Infos.end() && count < 10; ++info, ++count) {
      packet.data.charId[count] = info->charId;
      strncpy_s(packet.data.charName[count], sizeof(packet.data.charName[count]), info->charName.c_str(), _TRUNCATE);
      packet.data.point[count] = info->point;
    }
    CZsvrMgr::GetObj()->SendAll(sizeof(packet), reinterpret_cast<const char*>(&packet));
  }
}

// OFFSET: 0x0043369F
// FUNCTION: fn_01718
void CRankingMgr::SendAllRankLists() {
  for (std::map<int, MakerRankList>::iterator iter = m_RankLists.begin(); iter != m_RankLists.end(); ++iter)
    SendRankList(iter->first);
}

// OFFSET: 0x004336CF
// FUNCTION: fn_01719
void MakerRankList::Update(const MakerRankInfo& in_Info) {
  std::list<MakerRankInfo>::iterator iter = std::find(m_Infos.begin(), m_Infos.end(), in_Info);
  if (iter != m_Infos.end())
    iter->point = in_Info.point;
  else
    m_Infos.push_back(in_Info);
  m_Infos.sort();
}
