#include <windows.h>
#include <sql.h>
#include <sqlext.h>
#include <cstring>
#include <set>
#include <string>
#include "RagnarokServer/InterServer/PartyDB.h"
#include "RagnarokServer/shared/NCriticalErrorLog.h"

namespace std {
typedef _Tset_traits<int, less<int>, allocator<int>, false> FriendGIDTraits;

template <>
template <>
_Tree<FriendGIDTraits>::_Pairib _Tree<FriendGIDTraits>::_Insert_nohint<int, _Not_a_node_tag>(bool _Leftish, int&& _Val, _Not_a_node_tag _Newnode);

// OFFSET: 0x004248F3
// FUNCTION: fn_01254
template <>
template <>
_Tree<FriendGIDTraits>::iterator _Tree<FriendGIDTraits>::_Insert_hint<int, _Not_a_node_tag>(const_iterator _Where, int&& _Val, _Not_a_node_tag _Newnode) {
  const_iterator _Next;
  bool _Leftish = false;
  auto& _My_data = this->_Get_data();
  _TRY_BEGIN
  if (size() == 0) {
    return (_Insert_at(true, _My_data._Myhead, _STD move(_Val), _Newnode));
  } else {
    if (_Where == begin()) {
      if (_DEBUG_LT_PRED(this->_Getcomp(), this->_Kfn(_Val), this->_Key(_Where._Ptr))) {
        return (_Insert_at(true, _Where._Ptr, _STD move(_Val), _Newnode));
      }
    } else if (_Where == end()) {
      if (_DEBUG_LT_PRED(this->_Getcomp(), this->_Key(_My_data._Rmost()), this->_Kfn(_Val))) {
        return (_Insert_at(false, _My_data._Rmost(), _STD move(_Val), _Newnode));
      }
    } else if (_DEBUG_LT_PRED(this->_Getcomp(), this->_Kfn(_Val), this->_Key(_Where._Ptr)) &&
               _DEBUG_LT_PRED(this->_Getcomp(), this->_Key((--(_Next = _Where))._Ptr), this->_Kfn(_Val))) {
      if (_Next._Ptr->_Right->_Isnil) {
        return (_Insert_at(false, _Next._Ptr, _STD move(_Val), _Newnode));
      } else {
        return (_Insert_at(true, _Where._Ptr, _STD move(_Val), _Newnode));
      }
    } else if (_DEBUG_LT_PRED(this->_Getcomp(), this->_Key(_Where._Ptr), this->_Kfn(_Val)) &&
               (++(_Next = _Where) == end() || _DEBUG_LT_PRED(this->_Getcomp(), this->_Kfn(_Val), this->_Key(_Next._Ptr)))) {
      if (_Where._Ptr->_Right->_Isnil) {
        return (_Insert_at(false, _Where._Ptr, _STD move(_Val), _Newnode));
      } else {
        return (_Insert_at(true, _Next._Ptr, _STD move(_Val), _Newnode));
      }
    }
  }
  _CATCH_ALL
  _Destroy_if_node(_Newnode);
  _RERAISE;
  _CATCH_END
  return (_Insert_nohint(_Leftish, _STD move(_Val), _Newnode).first);
}

// OFFSET: 0x004249F4
// FUNCTION: fn_01255
template <>
template <>
_Tree<FriendGIDTraits>::_Pairib _Tree<FriendGIDTraits>::_Insert_nohint<int, _Not_a_node_tag>(bool _Leftish, int&& _Val, _Not_a_node_tag _Newnode) {
  auto& _My_data = this->_Get_data();
  _TRY_BEGIN
  _Nodeptr _Wherenode = _My_data._Myhead;
  _Nodeptr _Trynode = _Wherenode->_Parent;
  bool _Addleft = true;
  while (!_Trynode->_Isnil) {
    _Wherenode = _Trynode;
    if (_Leftish) {
      _Addleft = !_DEBUG_LT_PRED(this->_Getcomp(), this->_Key(_Trynode), this->_Kfn(_Val));
    } else {
      _Addleft = _DEBUG_LT_PRED(this->_Getcomp(), this->_Kfn(_Val), this->_Key(_Trynode));
    }
    _Trynode = _Addleft ? _Trynode->_Left : _Trynode->_Right;
  }
  {
    iterator _Where = iterator(_Wherenode, _STD addressof(_My_data));
    if (!_Addleft) {
    } else if (_Where == begin()) {
      return (_Pairib(_Insert_at(true, _Wherenode, _STD move(_Val), _Newnode), true));
    } else {
      --_Where;
    }
    if (_DEBUG_LT_PRED(this->_Getcomp(), this->_Key(_Where._Ptr), this->_Kfn(_Val))) {
      return (_Pairib(_Insert_at(_Addleft, _Wherenode, _STD move(_Val), _Newnode), true));
    } else {
      _Destroy_if_node(_Newnode);
      return (_Pairib(_Where, false));
    }
  }
  _CATCH_ALL
  _Destroy_if_node(_Newnode);
  _RERAISE;
  _CATCH_END
}
}

class NODBCSessionHandler {
public:
  /* 0004 */ bool m_ready;
  /* 0008 */ void* m_session;
  /* 000C */ SQLHSTMT m_statement;

  NODBCSessionHandler(std::string databaseName);
  virtual ~NODBCSessionHandler();

  SQLRETURN fn_01920(SQLUSMALLINT column, SQLSMALLINT targetType, SQLPOINTER value, SQLLEN bufferLength, SQLLEN* indicator);
  SQLRETURN fn_01921(SQLUSMALLINT parameter, SQLSMALLINT inputOutputType, SQLSMALLINT valueType, SQLSMALLINT parameterType, SQLULEN columnSize,
                     SQLSMALLINT decimalDigits, SQLPOINTER value, SQLLEN bufferLength, SQLLEN* indicator);
  SQLRETURN fn_01922(std::string query);
  SQLRETURN fn_01923();
  void fn_02263(const char* file, int line, const char* message);
  void fn_02260();
};

struct FriendInfo {
  /* 0000 */ unsigned long AID;
  /* 0004 */ unsigned long GID;
};

struct FriendRecord {
  /* 0000 */ unsigned long AID;
  /* 0004 */ unsigned long GID;
  /* 0008 */ char unknown_0008[24];
};

static_assert(sizeof(FriendInfo) == 8, "");
static_assert(sizeof(FriendRecord) == 0x20, "");

enum { MAX_FRIENDS_LIST = 40 };

class CFriendDB {
public:
  CFriendDB();
  virtual ~CFriendDB();

  bool InsertFriend(unsigned long GID, unsigned long friendGID, unsigned long friendAID);
  int DeleteFriend(unsigned long GID, unsigned long friendGID);
  void DeleteFriends(unsigned long GID);
  int GetFriends(unsigned long GID, FriendInfo* friends);
  int GetFriendsRebuild(unsigned long GID, FriendInfo* friends);
  int MigrateFriends(unsigned long GID, FriendInfo* friends);
  void SaveFriend(unsigned long GID, const FriendInfo* friends, int count);
};

// GLOBAL: gl_00127
CFriendDB g_friendDB;

// OFFSET: 0x00424AAB
// FUNCTION: fn_01256
CFriendDB::CFriendDB() {
}

// OFFSET: 0x00424AB4
// FUNCTION: fn_01257
CFriendDB::~CFriendDB() {
}

// OFFSET: 0x00424ADD
// FUNCTION: fn_01259
bool CFriendDB::InsertFriend(unsigned long GID, unsigned long friendGID, unsigned long friendAID) {
  NODBCSessionHandler session(g_characterDSN);

  unsigned long paramGID = GID;
  unsigned long paramFriendGID = friendGID;
  unsigned long paramFriendAID = friendAID;
  SQLLEN lengthGID = 0;
  SQLLEN lengthFriendGID = 0;
  SQLLEN lengthFriendAID = 0;
  session.fn_01921(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &paramGID, 0, &lengthGID);
  session.fn_01921(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &paramFriendGID, 0, &lengthFriendGID);
  session.fn_01921(3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &paramFriendAID, 0, &lengthFriendAID);

  SQLRETURN result = session.fn_01922("{ call usp_InsertFriend_Rebuild( ?, ?, ? ) }");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    if (SQL_NO_DATA != result) {
      session.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\frienddb.cpp", 469, NULL);
      session.fn_02260();
    }
    return false;
  }
  return true;
}

// OFFSET: 0x00424BF1
// FUNCTION: fn_01260
int CFriendDB::DeleteFriend(unsigned long GID, unsigned long friendGID) {
  NODBCSessionHandler session(g_characterDSN);

  unsigned long paramGID = GID;
  unsigned long paramFriendGID = friendGID;
  SQLLEN lengthGID = 0;
  SQLLEN lengthFriendGID = 0;
  session.fn_01921(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &paramGID, 0, &lengthGID);
  session.fn_01921(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &paramFriendGID, 0, &lengthFriendGID);

  SQLRETURN result = session.fn_01922("{ call usp_DeleteFriend_Rebuild( ?, ? ) }");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    if (SQL_NO_DATA != result) {
      session.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\frienddb.cpp", 492, NULL);
      session.fn_02260();
    }
    return -1;
  }

  int deleted = 0;
  SQLLEN lengthDeleted = 0;
  session.fn_01920(1, SQL_C_LONG, &deleted, 0, &lengthDeleted);
  result = session.fn_01923();
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    if (SQL_NO_DATA != result) {
      session.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\frienddb.cpp", 506, NULL);
      session.fn_02260();
      return -1;
    }
    return 0;
  }
  return deleted;
}

// OFFSET: 0x00424D1E
// FUNCTION: fn_01261
void CFriendDB::DeleteFriends(unsigned long GID) {
  NODBCSessionHandler session(g_characterDSN);

  SQLLEN lengthGID = 0;
  session.fn_01921(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &GID, 0, &lengthGID);

  SQLRETURN result = session.fn_01922("{call DeleteFriends(?)}");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result && SQL_NO_DATA != result) {
    session.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\frienddb.cpp", 382, NULL);
    session.fn_02260();
  }
}

// OFFSET: 0x00424DD7
// FUNCTION: fn_01262
int CFriendDB::GetFriends(unsigned long GID, FriendInfo* friends) {
  if (friends == NULL) {
    return -1;
  }

  NODBCSessionHandler session(g_characterDSN);

  unsigned long paramGID = GID;
  SQLLEN lengthGID = 0;
  session.fn_01921(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &paramGID, 0, &lengthGID);

  SQLRETURN result = session.fn_01922("{call GetFriends(?)}");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    if (SQL_NO_DATA != result) {
      session.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\frienddb.cpp", 266, NULL);
      session.fn_02260();
    }
    return -1;
  }

  SQLLEN lengthFriends = SQL_NTS;
  friends->AID = 0;
  friends->GID = 0;
  session.fn_01920(1, SQL_C_BINARY, friends, sizeof(FriendInfo) * MAX_FRIENDS_LIST, &lengthFriends);
  result = session.fn_01923();
  if (SQL_NO_DATA == result) {
    return 0;
  }
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    session.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\frienddb.cpp", 283, NULL);
    session.fn_02260();
    return -1;
  }
  if (lengthFriends == SQL_NULL_DATA) {
    return 0;
  }
  return lengthFriends / sizeof(FriendInfo);
}

// OFFSET: 0x00424F07
// FUNCTION: fn_01263
int CFriendDB::GetFriendsRebuild(unsigned long GID, FriendInfo* friends) {
  if (friends == NULL) {
    return -1;
  }

  NODBCSessionHandler session(g_characterDSN);

  unsigned long paramGID = GID;
  SQLLEN lengthGID = 0;
  session.fn_01921(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &paramGID, 0, &lengthGID);

  SQLRETURN result = session.fn_01922("{ call usp_GetFriends_Rebuild( ? ) }");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    if (SQL_NO_DATA != result) {
      session.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\frienddb.cpp", 416, NULL);
      session.fn_02260();
    }
    return -1;
  }

  int count = 0;
  FriendInfo info = {};
  SQLLEN lengthFriendGID = 0;
  SQLLEN lengthFriendAID = 0;
  session.fn_01920(1, SQL_C_SLONG, &info.GID, 0, &lengthFriendGID);
  session.fn_01920(2, SQL_C_SLONG, &info.AID, 0, &lengthFriendAID);
  result = session.fn_01923();
  if (SQL_NO_DATA == result) {
    return this->MigrateFriends(GID, friends);
  }

  do {
    switch (result) {
    case SQL_ERROR:
    case SQL_NO_DATA:
      break;
    case SQL_SUCCESS:
    case SQL_SUCCESS_WITH_INFO:
      memcpy_s(friends, sizeof(FriendInfo), &info, sizeof(info));
      ++count;
      ++friends;
      break;
    default:
      session.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\frienddb.cpp", 445, NULL);
      session.fn_02260();
      return -1;
    }
    result = session.fn_01923();
  } while (result != SQL_NO_DATA);
  return count;
}

// OFFSET: 0x0042508B
// FUNCTION: fn_01264
int CFriendDB::MigrateFriends(unsigned long GID, FriendInfo* friends) {
  if (friends == NULL) {
    return -1;
  }

  NODBCSessionHandler session(g_characterDSN);

  unsigned long paramGID = GID;
  SQLLEN lengthGID = 0;
  session.fn_01921(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &paramGID, 0, &lengthGID);

  SQLRETURN result = session.fn_01922("{ call GetFriends( ? ) }");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    if (SQL_NO_DATA != result) {
      session.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\frienddb.cpp", 528, NULL);
      session.fn_02260();
    }
    return -1;
  }

  int count = 0;
  FriendRecord records[MAX_FRIENDS_LIST];
  SecureZeroMemory(records, sizeof(records));
  SQLLEN lengthRecords = SQL_NTS;
  session.fn_01920(1, SQL_C_BINARY, records, sizeof(records), &lengthRecords);
  result = session.fn_01923();
  switch (result) {
  case SQL_ERROR:
  case SQL_NO_DATA:
    break;
  case SQL_SUCCESS:
  case SQL_SUCCESS_WITH_INFO: {
    std::set<int> friendGIDs;
    count = lengthRecords / sizeof(FriendRecord);
    for (int i = 0; i < count; ++i) {
      if (friendGIDs.end() != friendGIDs.find(records[i].GID)) {
        --count;
      } else {
        this->InsertFriend(GID, records[i].GID, records[i].AID);
        friends[i].GID = records[i].GID;
        friends[i].AID = records[i].AID;
        friendGIDs.insert(friendGIDs.end(), records[i].GID);
      }
    }
    this->DeleteFriends(GID);
  } break;
  default:
    session.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\frienddb.cpp", 572, NULL);
    session.fn_02260();
    return -1;
  }
  return count;
}

// OFFSET: 0x004252F1
// FUNCTION: fn_01265
void CFriendDB::SaveFriend(unsigned long GID, const FriendInfo* friends, int count) {
  if (count == 0) {
    this->DeleteFriends(GID);
    return;
  }
  if (count > MAX_FRIENDS_LIST) {
    NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\frienddb.cpp", 39,
                                          "SaveFriend :: Number > MAX_FRIENDS_LIST");
    count = MAX_FRIENDS_LIST;
  }

  NODBCSessionHandler session(g_characterDSN);

  FriendInfo buffer[MAX_FRIENDS_LIST + 1];
  memset(buffer, 0, sizeof(buffer));
  SQLLEN lengthGID = 0;
  SQLLEN lengthFriends = count * sizeof(FriendInfo);
  memcpy(buffer, friends, count * sizeof(FriendInfo));
  session.fn_01921(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &GID, 0, &lengthGID);
  session.fn_01921(2, SQL_PARAM_INPUT, SQL_C_BINARY, SQL_VARBINARY, count * sizeof(FriendInfo), 0, buffer, 0, &lengthFriends);

  SQLRETURN result = session.fn_01922("{call UpdateFriends(?, ?)}");
  if (SQL_NO_DATA == result) {
    result = session.fn_01922("{call InsertFriends(?, ?)}");
    if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result && SQL_NO_DATA != result) {
      session.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\frienddb.cpp", 58, NULL);
      session.fn_02260();
    }
  } else if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    session.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\frienddb.cpp", 66, NULL);
    session.fn_02260();
  }
}
