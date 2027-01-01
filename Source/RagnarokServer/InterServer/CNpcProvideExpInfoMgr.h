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
    lcInfo(int index, int value1, int value2, int value3, DWORD expireTime)
        : index(index), field_0004(value1), field_0008(value2), field_000C(value3), expireTime(expireTime) {}
    // OFFSET: 0x00415C99
    // FUNCTION: fn_00812
    lcInfo(const lcInfo& other)
        : index(other.index), field_0004(other.field_0004), field_0008(other.field_0008), field_000C(other.field_000C), expireTime(other.expireTime) {}

    // INLINED
    bool operator<(const lcInfo& other) const { return this->expireTime < other.expireTime; }

    /* 0000 */ int index;
    /* 0004 */ int field_0004;
    /* 0008 */ int field_0008;
    /* 000C */ int field_000C;
    /* 0010 */ DWORD expireTime;
  };

  struct lcExpData {
    /* 0000 */ int field_0000;
    /* 0004 */ int field_0004;
    /* 0008 */ int field_0008;
  };

  /* 000C */ std::multiset<lcInfo> m_infos;
  /* 0014 */ int m_lastIndex;
  /* 0018 */ N3MessageQueue m_messageQueue;
  /* 0050 */ bool field_0050;
  /* 0051 */ bool m_isInitialized;

  // INLINED
  bool isOK() const {
    return m_isInitialized;
  }

  CNpcProvideExpInfoMgr();
  virtual void Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam);
  virtual ~CNpcProvideExpInfoMgr();
  virtual void SetField50();

  void Insert(int index, int value1, int value2, int value3, int time);
  void AddToDB(int value1, int value2, int value3, int time);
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
