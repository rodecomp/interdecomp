#pragma once

#include <list>
#include <map>
#include <string>
#include <tuple>

struct MakerRankInfo {
  /* 0000 */ int charId;
  /* 0004 */ std::string charName;
  /* 001C */ int point;

  MakerRankInfo(int in_CharId, std::string in_CharName, int in_Point);
  MakerRankInfo(const MakerRankInfo&) = default;
  MakerRankInfo(MakerRankInfo&&) noexcept;
  MakerRankInfo& operator=(const MakerRankInfo&) = default;
  MakerRankInfo& operator=(MakerRankInfo&&) noexcept = default;

  // INLINED
  bool operator==(const MakerRankInfo& in_Other) const {
    return charId == in_Other.charId;
  }
  // INLINED
  bool operator<(const MakerRankInfo& in_Other) const {
    return point > in_Other.point;
  }
};

static_assert(sizeof(MakerRankInfo) == 0x20, "");

namespace std {
template <>
struct _Tuple_val<MakerRankInfo> {
  // INLINED
  template <class Other>
  _Tuple_val(Other&& value) : _Val(forward<Other>(value)) {}
  ~_Tuple_val();
  /* 0000 */ MakerRankInfo _Val;
};

typedef list<MakerRankInfo> MakerRankInfoList;
typedef _List_node<MakerRankInfo, void*> MakerRankInfoNode;
typedef MakerRankInfoList::iterator MakerRankInfoIter;

template <>
template <>
tuple<MakerRankInfo, MakerRankInfo>::tuple(_Exact_args_t, MakerRankInfo&, MakerRankInfo&);
template <>
template <>
tuple<MakerRankInfo, MakerRankInfo>::tuple(_Exact_args_t, MakerRankInfo&&, MakerRankInfo&&);
template <>
template <>
tuple<bool, MakerRankInfo, MakerRankInfo>::tuple(_Exact_args_t, bool&&, MakerRankInfo&, MakerRankInfo&);
template <>
template <>
tuple<bool, MakerRankInfo, MakerRankInfo>::tuple(_Exact_args_t, bool&&, MakerRankInfo&&, MakerRankInfo&&);
}

class MakerRankList {
public:
  /* 0000 */ std::list<MakerRankInfo> m_Infos;

  void Update(const MakerRankInfo& in_Info);
  std::tuple<bool, MakerRankInfo, MakerRankInfo> UpdateTopRanker(const MakerRankInfo& in_Info);
};

static_assert(sizeof(MakerRankList) == 0x8, "");

class CRankingMgr {
private:
  static CRankingMgr* m_cpSelf;

public:
  static bool CreateInstance();
  static void DestroyInstance();
  // INLINED
  static CRankingMgr* GetObj() {
    return m_cpSelf;
  }

private:
  /* 0000 */ bool m_bOK;
  /* 0004 */ std::map<int, MakerRankList> m_RankLists;

  CRankingMgr();

  bool Init();
  bool GetTopMakerRank(int in_Type, MakerRankList* out_pRankList);

public:
  ~CRankingMgr();

  // INLINED
  bool isOK() const {
    return m_bOK;
  }
  void ResetEffectHighRanker(const MakerRankInfo& in_Info);
  void SetEffectHighRanker(const int in_Type, const MakerRankInfo& in_Info);
  void Update(const int in_Type, const MakerRankInfo& in_Info);
  void SendRankList(const int in_Type);
  void SendAllRankLists();
};

static_assert(sizeof(CRankingMgr) == 0xC, "");
