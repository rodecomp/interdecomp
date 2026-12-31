#pragma once

class N3Object {
public:
  enum {
    NetworkWorkThread = 0,
    ProcessMgr = 1,
    ClientMgr = 2,
    ClientWorkThread = 3,
    SteamObject = 4,
    InterServerClient = 5,
    GlobalDBMgr = 6,
    GlobalWorkThread = 7,
    CInstantMapMgr = 8,
    CInstantMap = 9,
    CMemorialDungeonMgr = 10,
    CMemorialDungeon = 11,
    PrivateDungeon = 12,
    PrivateDungeonWorkerThread = 13,
    CLogDBManager = 14,
    LogDBThread = 15,
    CInstantMapWorkerThread = 100,
    CInstantMapCtrl = 101,
    CZsvrMgr = 102,
    CZsvrAcceptThread = 103,
    CMsvrMgr = 104,
    CMsvrAcceptThread = 105,
    CNpcProvideExpInfoMgr = 106,
    CharacterWorkThread = 107,
    CharacterDBMgr = 108,
    ItemTradeLogMgr = 109,
    ItemTradeLogThread = 110,
    CASyncDBLogMgr = 111,
  };
/* 0004 */ private:
  const unsigned int m_MyID;

public:
  // INLINED
  const unsigned int GetMyID(void) const {
    return m_MyID;
  };

public:
  N3Object(void);
  virtual ~N3Object(void);
};

#define N3MSGID(in_Object, in_Msg) (((in_Object) << 16) | (in_Msg))
