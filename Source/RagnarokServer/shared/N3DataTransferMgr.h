#pragma once

#include <windows.h>
#include <map>
#include <string>
#include <vector>

class N3DataTransferMgr {
public:
  class lcData {
  public:
    /* 0004 */ std::vector<unsigned char> m_data;
    /* 0010 */ unsigned long m_Time;

  public:
    // OFFSET: 0x0043C802
    // FUNCTION: fn_02135
    lcData() : m_Time(0) {
    }

    // OFFSET: 0x0043C7C8
    // FUNCTION: fn_02134
    lcData(const std::vector<unsigned char>& in_data, const unsigned long in_Time) : m_data(in_data), m_Time(in_Time) {
    }

    // OFFSET: 0x0043C976
    // FUNCTION: fn_02140
    virtual ~lcData() {
    }

    // OFFSET: 0x0043C9BB
    // FUNCTION: fn_02141
    lcData& operator=(const lcData& in_Other) = default;
  };

private:
  static N3DataTransferMgr* m_cpSelf;
  /* 0004 */ bool m_bOK;
  /* 0008 */ CRITICAL_SECTION m_CS;

  typedef std::map<unsigned int, lcData> DATAMAP;
  /* 0020 */ DATAMAP m_DataMap;

public:
  // INLINED
  bool isOK() const {
    return m_bOK;
  }
  unsigned int Put(std::vector<unsigned char>& in_data);
  unsigned int Put(std::string in_str);
  std::vector<unsigned char> Get(const unsigned int in_Key);

public:
  static bool CreateInstance();
  static void DestroyInstance();
  // INLINED
  static N3DataTransferMgr* GetObj() {
    return m_cpSelf;
  }

private:
  N3DataTransferMgr();
  virtual ~N3DataTransferMgr();
};
