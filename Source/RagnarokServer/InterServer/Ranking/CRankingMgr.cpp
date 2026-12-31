#include "RagnarokServer/InterServer/ZSvr/CZsvrMgr.h"
#include <algorithm>
#include <cstddef>
#include <cstring>
#include <new>

#include "RagnarokServer/InterServer/Ranking/CRankingMgr.h"
#include "RagnarokServer/InterServer/UserMgr.h"

namespace std {
// OFFSET: 0x0040F0D2
// FUNCTION: fn_00652
template <>
bool _Traits_equal<char_traits<char> >(const char* _Left, const size_t _Left_size, const char* _Right, const size_t _Right_size) noexcept {
  return (_Left_size == _Right_size && char_traits<char>::compare(_Left, _Right, _Left_size) == 0);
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
