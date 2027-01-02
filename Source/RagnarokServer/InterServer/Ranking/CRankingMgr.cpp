#include "RagnarokServer/InterServer/ZSvr/CZsvrMgr.h"
#include <algorithm>
#include <cstddef>
#include <cstring>
#include <list>
#include <map>
#include <new>
#include <string>
#include <tuple>
#include <windows.h>
#include <sql.h>
#include <sqlext.h>

#include "RagnarokServer/InterServer/PartyDB.h"
#include "RagnarokServer/InterServer/Ranking/CRankingMgr.h"
#include "RagnarokServer/InterServer/UserMgr.h"
#include "RagnarokServer/shared/NODBCSessionHandler.h"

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

struct PACKET_IZ_SET_EFFECT_HIGH_RANKER {
  /* 0000 */ short header;
  /* 0002 */ int charId;
  /* 0006 */ int type;
};

struct PACKET_IZ_RESET_EFFECT_HIGH_RANKER {
  /* 0000 */ short header;
  /* 0002 */ int charId;
};
#pragma pack(pop)

static_assert(sizeof(MAKER_RANK_DATA) == 0x140, "");
static_assert(sizeof(PACKET_IZ_RANK_LIST) == 0x144, "");
static_assert(sizeof(PACKET_IZ_SET_EFFECT_HIGH_RANKER) == 0xA, "");
static_assert(sizeof(PACKET_IZ_RESET_EFFECT_HIGH_RANKER) == 0x6, "");

// GLOBAL: gl_00132
CRankingMgr* CRankingMgr::m_cpSelf = NULL;

// OFFSET: 0x0040F2CA
// FUNCTION: fn_00661
MakerRankInfo::MakerRankInfo(MakerRankInfo&&) noexcept = default;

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
    if (!GetTopMakerRank(iter->first, &iter->second))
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

// OFFSET: 0x00433337
// FUNCTION: fn_01714
bool CRankingMgr::GetTopMakerRank(int in_Type, MakerRankList* out_pRankList) {
  NODBCSessionHandler session(g_characterDSN);
  SQLLEN indicator = 0;
  session.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &in_Type, 0, &indicator);

  SQLRETURN result = session.ExecDirect("{call GetTopMakerRank(?)}");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    if (SQL_NO_DATA != result) {
      session.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\ranking\\crankingmgr.cpp", 176, NULL);
      session.Disconnect();
    }
    return false;
  }

  SQLLEN charNameIndicator = SQL_NTS;
  int charId = 0;
  char charName[24] = {0};
  int type = -1;
  int point = 0;
  session.BindCol(1, SQL_C_SLONG, &charId, 0, &indicator);
  session.BindCol(2, SQL_C_CHAR, charName, sizeof(charName), &charNameIndicator);
  session.BindCol(3, SQL_C_SLONG, &type, 0, &indicator);
  session.BindCol(4, SQL_C_SLONG, &point, 0, &indicator);

  for (int i = 0; i < 10; ++i) {
    switch (session.Fetch()) {
    case SQL_SUCCESS:
    case SQL_SUCCESS_WITH_INFO:
      out_pRankList->Update(MakerRankInfo(charId, charName, point));
      break;
    case SQL_NO_DATA:
      return true;
    default:
      session.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\ranking\\crankingmgr.cpp", 234, NULL);
      session.Disconnect();
      return false;
    }
  }
  return true;
}

// OFFSET: 0x004334EA
// FUNCTION: fn_01715
void CRankingMgr::ResetEffectHighRanker(const MakerRankInfo& in_Info) {
  if (in_Info.charName.empty())
    return;

  unsigned long AID = 0;
  int zsid = g_userMgr.SearchZoneServerID(in_Info.charName.c_str(), &AID);
  if (zsid != -1) {
    PACKET_IZ_RESET_EFFECT_HIGH_RANKER packet;
    packet.header = 0x2AB7;
    packet.charId = in_Info.charId;
    CZsvrMgr::GetObj()->Send(zsid, sizeof(packet), reinterpret_cast<const char*>(&packet));
  }
}

// OFFSET: 0x00433541
// FUNCTION: fn_01716
void CRankingMgr::SetEffectHighRanker(const int in_Type, const MakerRankInfo& in_Info) {
  if (in_Info.charName.empty())
    return;

  unsigned long AID = 0;
  int zsid = g_userMgr.SearchZoneServerID(in_Info.charName.c_str(), &AID);
  if (zsid != -1) {
    PACKET_IZ_SET_EFFECT_HIGH_RANKER packet;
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
