#pragma once

#include <windows.h>
#include <set>
#include <tuple>

#include "RagnarokServer/shared/N3Inter.h"
#include "RagnarokServer/shared/N3MessageQueue.h"
#include "RagnarokServer/shared/N3Object.h"

class CNpcProvideExpInfoMgr : public N3Inter, public N3Object {
private:
  static CNpcProvideExpInfoMgr* m_cpSelf;

public:
  static bool CreateInstance();
  static void DestroyInstance();
  // INLINED
  static __forceinline CNpcProvideExpInfoMgr* GetObj() {
    return m_cpSelf;
  }

  struct lcInfo {
    // INLINED
    lcInfo(int index, int exp, int death, int drop, DWORD expireTime)
        : index(index), exp(exp), death(death), drop(drop), expireTime(expireTime) {}
    // OFFSET: 0x00415C99
    // FUNCTION: fn_00812
    lcInfo(const lcInfo& other)
        : index(other.index), exp(other.exp), death(other.death), drop(other.drop), expireTime(other.expireTime) {}

    // INLINED
    bool operator<(const lcInfo& other) const { return this->expireTime < other.expireTime; }

    /* 0000 */ int index;
    /* 0004 */ int exp;
    /* 0008 */ int death;
    /* 000C */ int drop;
    /* 0010 */ DWORD expireTime;
  };

  struct lcExpData {
    /* 0000 */ int exp;
    /* 0004 */ int death;
    /* 0008 */ int drop;
  };

  /* 000C */ std::multiset<lcInfo> m_infos;
  /* 0014 */ int m_lastIndex;
  /* 0018 */ N3MessageQueue m_messageQueue;
  /* 0050 */ bool m_isProcessStopped;
  /* 0051 */ bool m_isInitialized;

  // INLINED
  bool isOK() const {
    return m_isInitialized;
  }

  CNpcProvideExpInfoMgr();
  virtual void Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam);
  virtual ~CNpcProvideExpInfoMgr();
  virtual void StopProcess();

  void Insert(int index, int exp, int death, int drop, int time);
  void AddToDB(int exp, int death, int drop, int time);
  void DeleteFromDB(int index);
  std::tuple<int, int, int> GetTotal();
  bool LoadFromDB();
  void Process();
  void ProcessMessage();
  void SendTotalToZone();
  void SaveToDB();
  void UpdateDB();
};

static_assert(sizeof(CNpcProvideExpInfoMgr) == 0x54, "");
