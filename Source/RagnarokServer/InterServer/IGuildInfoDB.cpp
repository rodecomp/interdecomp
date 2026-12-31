#include <cstdio>
#include <cstring>
#include <ctime>
#include <set>
#include <string>
#include <utility>
#include <windows.h>
#include <sql.h>
#include <sqlext.h>

#include "RagnarokServer/InterServer/IGuildInfo.h"
#include "RagnarokServer/InterServer/IGuildInfoDB.h"
#include "RagnarokServer/InterServer/PartyDB.h"
#include "RagnarokServer/shared/NODBCSessionHandler.h"
#include "RagnarokServer/shared/TimeValue.h"

namespace std {
typedef _Tset_traits<unsigned long, less<unsigned long>, allocator<unsigned long>, false> GuildIdTraits;
typedef _Tree_node<unsigned long, void*> GuildIdNode;

// OFFSET: 0x004033A6
// FUNCTION: fn_00144
template <>
template <>
inline GuildIdNode* _Tree_comp_alloc<GuildIdTraits>::_Buynode(const unsigned long& _Val) {
  GuildIdNode* _Pnode = _Buynode0();
  _Pnode->_Color = _Red;
  _Pnode->_Isnil = false;
  _TRY_BEGIN
  _Alnode_traits::construct(_Getal(), addressof(_Pnode->_Myval), _Val);
  _CATCH_ALL
  _Freenode0(_Pnode);
  _RERAISE;
  _CATCH_END
  return (_Pnode);
}

// OFFSET: 0x0040360A
// FUNCTION: fn_00150
template <>
template <>
inline _Tree<GuildIdTraits>::iterator _Tree<GuildIdTraits>::_Insert_at(bool _Addleft, GuildIdNode* _Wherenode, const unsigned long& _Val,
                                                               _Not_a_node_tag _Node) {
  auto& _My_data = this->_Get_data();
  if (max_size() - 1 <= _My_data._Mysize) {
    _Destroy_if_node(_Node);
    _Xlength_error("map/set<T> too long");
  }

  GuildIdNode* _Newnode = _Buy_if_not_node(_Node, _Val);

  ++_My_data._Mysize;
  _Newnode->_Parent = _Wherenode;

  if (_Wherenode == _My_data._Myhead) {
    _My_data._Root() = _Newnode;
    _My_data._Lmost() = _Newnode;
    _My_data._Rmost() = _Newnode;
  } else if (_Addleft) {
    _Wherenode->_Left = _Newnode;
    if (_Wherenode == _My_data._Lmost()) {
      _My_data._Lmost() = _Newnode;
    }
  } else {
    _Wherenode->_Right = _Newnode;
    if (_Wherenode == _My_data._Rmost()) {
      _My_data._Rmost() = _Newnode;
    }
  }

  for (GuildIdNode* _Pnode = _Newnode; _Pnode->_Parent->_Color == this->_Red;) {
    if (_Pnode->_Parent == _Pnode->_Parent->_Parent->_Left) {
      _Wherenode = _Pnode->_Parent->_Parent->_Right;
      if (_Wherenode->_Color == this->_Red) {
        _Pnode->_Parent->_Color = this->_Black;
        _Wherenode->_Color = this->_Black;
        _Pnode->_Parent->_Parent->_Color = this->_Red;
        _Pnode = _Pnode->_Parent->_Parent;
      } else {
        if (_Pnode == _Pnode->_Parent->_Right) {
          _Pnode = _Pnode->_Parent;
          _My_data._Lrotate(_Pnode);
        }

        _Pnode->_Parent->_Color = this->_Black;
        _Pnode->_Parent->_Parent->_Color = this->_Red;
        _My_data._Rrotate(_Pnode->_Parent->_Parent);
      }
    } else {
      _Wherenode = _Pnode->_Parent->_Parent->_Left;
      if (_Wherenode->_Color == this->_Red) {
        _Pnode->_Parent->_Color = this->_Black;
        _Wherenode->_Color = this->_Black;
        _Pnode->_Parent->_Parent->_Color = this->_Red;
        _Pnode = _Pnode->_Parent->_Parent;
      } else {
        if (_Pnode == _Pnode->_Parent->_Left) {
          _Pnode = _Pnode->_Parent;
          _My_data._Rrotate(_Pnode);
        }

        _Pnode->_Parent->_Color = this->_Black;
        _Pnode->_Parent->_Parent->_Color = this->_Red;
        _My_data._Lrotate(_Pnode->_Parent->_Parent);
      }
    }
  }

  _My_data._Root()->_Color = this->_Black;
  return (iterator(_Newnode, addressof(_My_data)));
}
}

// OFFSET: 0x0041BD0C
// FUNCTION: fn_01002
CIGuildInfoDB::CIGuildInfoDB() {
}

// OFFSET: 0x0041BD38
// FUNCTION: fn_01003
CIGuildInfoDB::~CIGuildInfoDB() {
}

// OFFSET: 0x0041BD9C
// FUNCTION: fn_01005
int CIGuildInfoDB::ChangeGuildMaster(unsigned long guildId, unsigned long masterId, unsigned long newMasterId, unsigned long newMasterPosition) {
  int returnValue = 0;
  NODBCSessionHandler handler(g_characterDSN);
  SQLLEN indicator = 0;
  handler.BindParameter(1, SQL_PARAM_OUTPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &returnValue, 0, &indicator);
  handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &guildId, 0, &indicator);
  handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &masterId, 0, &indicator);
  handler.BindParameter(4, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &newMasterId, 0, &indicator);
  handler.BindParameter(5, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &newMasterPosition, 0, &indicator);

  SQLRETURN result = handler.ExecDirect("{ ? = call usp_change_guild_master( ?, ?, ?, ? ) }");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    if (SQL_NO_DATA != result) {
      handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfodb.cpp", 4335, nullptr);
      handler.Disconnect();
    }
    return 0;
  }

  result = handler.MoreResults();
  while (SQL_NO_DATA != result) {
    if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
      handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfodb.cpp", 4347, nullptr);
      handler.Disconnect();
      return 0;
    }

    result = handler.MoreResults();
  }

  return returnValue;
}

// OFFSET: 0x0041BEF9
// FUNCTION: fn_01006
int CIGuildInfoDB::DeleteGuildAllyInfo(unsigned long guildId) {
  NODBCSessionHandler handler(g_characterDSN);
  SQLLEN indicator = 0;
  handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &guildId, 0, &indicator);

  SQLRETURN result = handler.ExecDirect("{call DeleteGuildAllyInfo(?)}");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result && SQL_NO_DATA != result) {
    handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfodb.cpp", 2484, nullptr);
    handler.Disconnect();
    return 0;
  }

  return 1;
}

// OFFSET: 0x0041BFB8
// FUNCTION: fn_01007
int CIGuildInfoDB::DeleteGuildBanishInfo(unsigned long guildId) {
  NODBCSessionHandler handler(g_characterDSN);
  SQLLEN indicator = 0;
  handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &guildId, 0, &indicator);

  SQLRETURN result = handler.ExecDirect("{call DeleteGuildBanishInfo(?)}");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result && SQL_NO_DATA != result) {
    handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfodb.cpp", 2550, nullptr);
    handler.Disconnect();
    return 0;
  }

  return 1;
}

// OFFSET: 0x0041C077
// FUNCTION: fn_01008
int CIGuildInfoDB::DeleteGuildMPosition(unsigned long guildId) {
  NODBCSessionHandler handler(g_characterDSN);
  SQLLEN indicator = 0;
  handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &guildId, 0, &indicator);

  SQLRETURN result = handler.ExecDirect("{call DeleteGuildMPosition(?)}");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result && SQL_NO_DATA != result) {
    handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfodb.cpp", 2617, nullptr);
    handler.Disconnect();
    return 0;
  }

  return 1;
}

// OFFSET: 0x0041C136
// FUNCTION: fn_01009
int CIGuildInfoDB::DeleteGuildAllyInfo(unsigned long guildId, unsigned long opponentGuildId, int relation) {
  NODBCSessionHandler handler(g_characterDSN);
  SQLLEN indicator = 0;
  handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &guildId, 0, &indicator);
  handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &opponentGuildId, 0, &indicator);
  handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &relation, 0, &indicator);

  SQLRETURN result = handler.ExecDirect("{call DeleteGuildAllyInfo2(?, ?, ?)}");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result && SQL_NO_DATA != result) {
    handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfodb.cpp", 3126, nullptr);
    handler.Disconnect();
    return 0;
  }

  return 1;
}

// OFFSET: 0x0041C229
// FUNCTION: fn_01010
int CIGuildInfoDB::DeleteGuildBanishInfo(unsigned long guildId, unsigned long characterId) {
  NODBCSessionHandler handler(g_characterDSN);
  SQLLEN indicator = 0;
  handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &guildId, 0, &indicator);
  handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &characterId, 0, &indicator);

  SQLRETURN result = handler.ExecDirect("{call DeleteGuildBanishInfoByGID(?, ?)}");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result && SQL_NO_DATA != result) {
    handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfodb.cpp", 3189, nullptr);
    handler.Disconnect();
    return 0;
  }

  return 1;
}

// OFFSET: 0x0041C302
// FUNCTION: fn_01011
int CIGuildInfoDB::DeleteGuild(unsigned long guildId) {
  NODBCSessionHandler handler(g_characterDSN);
  SQLLEN indicator = 0;
  handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &guildId, 0, &indicator);

  SQLRETURN result = handler.ExecDirect("{call DeleteGuild(?)}");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result && SQL_NO_DATA != result) {
    handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfodb.cpp", 2421, nullptr);
    handler.Disconnect();
    return 0;
  }

  return 1;
}

// OFFSET: 0x0041C3C1
// FUNCTION: fn_01012
int CIGuildInfoDB::DeleteGuildMInfo(unsigned long characterId) {
  NODBCSessionHandler handler(g_characterDSN);
  SQLLEN indicator = 0;
  handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &characterId, 0, &indicator);

  SQLRETURN result = handler.ExecDirect("{call DeleteGuildMInfo(?)}");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result && SQL_NO_DATA != result) {
    handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfodb.cpp", 2017, nullptr);
    handler.Disconnect();
    return 0;
  }

  return 1;
}

// OFFSET: 0x0041C480
// FUNCTION: fn_01013
int CIGuildInfoDB::DeleteGuildNotice(unsigned long guildId) {
  NODBCSessionHandler handler(g_characterDSN);
  SQLLEN indicator = 0;
  handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &guildId, 0, &indicator);

  SQLRETURN result = handler.ExecDirect("{call DeleteGuildNotice(?)}");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result && SQL_NO_DATA != result) {
    handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfodb.cpp", 3060, nullptr);
    handler.Disconnect();
    return 0;
  }

  return 1;
}

// OFFSET: 0x0041C53F
// FUNCTION: fn_01014
int CIGuildInfoDB::DeleteGuildSkill(unsigned long guildId) {
  NODBCSessionHandler handler(g_characterDSN);
  SQLLEN indicator = 0;
  handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &guildId, 0, &indicator);

  SQLRETURN result = handler.ExecDirect("{call DeleteGuildSkill(?)}");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result && SQL_NO_DATA != result) {
    handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfodb.cpp", 3740, nullptr);
    handler.Disconnect();
    return 0;
  }

  return 1;
}

// OFFSET: 0x0041C5FE
// FUNCTION: fn_01015
bool CIGuildInfoDB::DeleteGuildStorage(unsigned long guildId) {
  NODBCSessionHandler handler(g_characterDSN);
  SQLLEN indicator = 0;
  handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &guildId, 0, &indicator);

  SQLRETURN result = handler.ExecDirect("{ call usp_DeleteGuildStorage( ? ) }");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    if (SQL_NO_DATA != result) {
      handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfodb.cpp", 4281, nullptr);
      handler.Disconnect();
    }
    return false;
  }

  return true;
}

// OFFSET: 0x0041C6C4
// FUNCTION: fn_01016
unsigned long CIGuildInfoDB::GetGuildId(unsigned long characterId) {
  NODBCSessionHandler handler(g_characterDSN);
  SQLLEN indicator = 0;
  handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &characterId, 0, &indicator);

  SQLRETURN result = handler.ExecDirect("{call GetGDIDByGID(?)}");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    if (SQL_NO_DATA != result) {
      handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfodb.cpp", 1431, nullptr);
      handler.Disconnect();
    }
    return 0;
  }

  unsigned long guildId = 0;
  handler.BindCol(1, SQL_C_SLONG, &guildId, 0, &indicator);

  result = handler.Fetch();
  if (SQL_NO_DATA == result) {
    guildId = 0;
    return 0;
  }

  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfodb.cpp", 1446, nullptr);
    handler.Disconnect();
    return 0;
  }

  return guildId;
}

// OFFSET: 0x0041C7C7
// FUNCTION: fn_01017
bool CIGuildInfoDB::GetGuildAgit(std::set<unsigned long>& guildIds) {
  NODBCSessionHandler handler(g_characterDSN);
  SQLRETURN result = handler.ExecDirect("{call GetGuildAgitDB}");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    if (SQL_NO_DATA != result) {
      handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfodb.cpp", 3851, nullptr);
      handler.Disconnect();
    }
    return false;
  }

  unsigned long guildId = 0;
  SQLLEN indicator = 0;
  handler.BindCol(1, SQL_C_SLONG, &guildId, 0, &indicator);

  while (true) {
    switch (handler.Fetch()) {
    case SQL_SUCCESS:
    case SQL_SUCCESS_WITH_INFO:
      guildIds.insert(guildId);
      break;
    case SQL_NO_DATA:
      return true;
    default:
      handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfodb.cpp", 3876, nullptr);
      handler.Disconnect();
      return false;
    }
  }
}

// OFFSET: 0x0041C8C2
// FUNCTION: fn_01018
int CIGuildInfoDB::GetGuildAllyInfo(unsigned long guildId, int* size, GUILDALLYINFO* allies) {
  NODBCSessionHandler handler(g_characterDSN);
  SQLLEN indicator = 0;
  handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &guildId, 0, &indicator);

  SQLRETURN result = handler.ExecDirect("{call GetGuildAllyInfo(?)}");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    if (SQL_NO_DATA != result) {
      handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfodb.cpp", 919, nullptr);
      handler.Disconnect();
    }
    return 0;
  }

  SQLLEN textIndicator = SQL_NTS;
  int count = 0;
  GUILDALLYINFO record = {0};
  handler.BindCol(1, SQL_C_SLONG, &record.GDID, 0, &indicator);
  handler.BindCol(2, SQL_C_SLONG, &record.OpponentGDID, 0, &indicator);
  handler.BindCol(3, SQL_C_CHAR, record.GuildName, sizeof(record.GuildName), &textIndicator);
  handler.BindCol(4, SQL_C_SLONG, &record.Relation, 0, &indicator);

  result = handler.Fetch();
  while (SQL_NO_DATA != result) {
    if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
      handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfodb.cpp", 940, nullptr);
      handler.Disconnect();
      return 0;
    }

    if (count > 6) {
      break;
    }

    memcpy(&allies[count], &record, sizeof(record));
    ++count;
    *size = count * sizeof(record);

    result = handler.Fetch();
  }

  return count;
}

// OFFSET: 0x0041CA5F
// FUNCTION: fn_01019
int CIGuildInfoDB::GetGuildBanishInfo(unsigned long guildId, int* size, GUILDBANISHINFO* banishes) {
  NODBCSessionHandler handler(g_characterDSN);
  SQLLEN indicator = 0;
  SQLLEN textIndicator = SQL_NTS;
  int count = 0;
  handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &guildId, 0, &indicator);

  SQLRETURN result = handler.ExecDirect("{call usp_get_guild_banish_info2(?)}");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    if (SQL_NO_DATA != result) {
      handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfodb.cpp", 1136, nullptr);
      handler.Disconnect();
    }
    return 0;
  }

  GUILDBANISHINFO record;
  handler.BindCol(1, SQL_C_SLONG, &record.GDID, 0, &indicator);
  handler.BindCol(2, SQL_C_CHAR, record.Reason, 40, &textIndicator);
  handler.BindCol(3, SQL_C_SLONG, &record.GID, 0, &indicator);
  handler.BindCol(4, SQL_C_SLONG, &record.AID, 0, &indicator);

  result = handler.Fetch();
  while (SQL_NO_DATA != result) {
    if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
      handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfodb.cpp", 1194, nullptr);
      handler.Disconnect();
      return 0;
    }

    if (count > 20) {
      break;
    }

    memcpy(&banishes[count], &record, sizeof(record));
    ++count;
    *size = count * sizeof(record);

    result = handler.Fetch();
  }

  return count;
}

// OFFSET: 0x0041CBF8
// FUNCTION: fn_01020
int CIGuildInfoDB::GetGuildInfo(unsigned long guildId, GUILDINFO* info) {
  NODBCSessionHandler handler(g_characterDSN);
  SQLLEN indicator = 0;
  handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &guildId, 0, &indicator);

  SQLRETURN result = handler.ExecDirect("{call usp_get_guild_info( ? ) }");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    if (SQL_NO_DATA != result) {
      handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfodb.cpp", 403, nullptr);
      handler.Disconnect();
    }
    return 0;
  }

  SQLLEN textIndicator = SQL_NTS;
  SQLLEN timeIndicator = SQL_NTS;
  SQL_TIMESTAMP_STRUCT timestamp;
  handler.BindCol(1, SQL_C_SLONG, &info->GDID, 0, &indicator);
  handler.BindCol(2, SQL_C_SLONG, &info->Level, 0, &indicator);
  handler.BindCol(3, SQL_C_CHAR, info->Name, sizeof(info->Name), &textIndicator);
  handler.BindCol(4, SQL_C_SLONG, &info->MaxUserNum, 0, &indicator);
  handler.BindCol(5, SQL_C_SLONG, &info->Honor, 0, &indicator);
  handler.BindCol(6, SQL_C_SLONG, &info->Virtue, 0, &indicator);
  handler.BindCol(7, SQL_C_SLONG, &info->Type, 0, &indicator);
  handler.BindCol(8, SQL_C_SLONG, &info->Class, 0, &indicator);
  handler.BindCol(9, SQL_C_SLONG, &info->Money, 0, &indicator);
  handler.BindCol(10, SQL_C_SLONG, &info->ArenaWin, 0, &indicator);
  handler.BindCol(11, SQL_C_SLONG, &info->ArenaLose, 0, &indicator);
  handler.BindCol(12, SQL_C_SLONG, &info->ArenaDrawn, 0, &indicator);
  handler.BindCol(13, SQL_C_CHAR, info->ManageLand, sizeof(info->ManageLand), &textIndicator);
  handler.BindCol(14, SQL_C_SLONG, &info->Exp, 0, &indicator);
  handler.BindCol(15, SQL_C_SLONG, &info->EmblemVersion, 0, &indicator);
  handler.BindCol(16, SQL_C_SLONG, &info->Point, 0, &indicator);
  handler.BindCol(17, SQL_C_CHAR, info->Desc, sizeof(info->Desc), &textIndicator);
  handler.BindCol(18, SQL_C_SLONG, &info->MasterGID, 0, &indicator);
  handler.BindCol(19, SQL_C_TYPE_TIMESTAMP, &timestamp, 8, &timeIndicator);

  result = handler.Fetch();
  if (SQL_NO_DATA == result) {
    return 0;
  }

  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfodb.cpp", 446, nullptr);
    handler.Disconnect();
    return 0;
  }

  info->LastMasterChangeTime = 0;
  if (SQL_NULL_DATA != timeIndicator) {
    tm time = {0};
    time.tm_year = timestamp.year - 1900;
    time.tm_mon = timestamp.month - 1;
    time.tm_mday = timestamp.day;
    time.tm_hour = timestamp.hour;
    time.tm_min = timestamp.minute;
    time.tm_sec = timestamp.second;
    info->LastMasterChangeTime = _mktime32(&time);
  }

  return 1;
}

// OFFSET: 0x0041CEDB
// FUNCTION: fn_01021
int CIGuildInfoDB::GetGuildMInfo(unsigned long guildId, int* size, GUILDMINFO* members) {
  NODBCSessionHandler handler(g_characterDSN);
  SQLLEN indicator = 0;
  SQLLEN textIndicator = SQL_NTS;
  int count = 0;
  handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &guildId, 0, &indicator);

  SQLRETURN result = handler.ExecDirect("{call usp_get_guild_member_Inof2(?)}");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    if (SQL_NO_DATA != result) {
      handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfodb.cpp", 729, nullptr);
      handler.Disconnect();
    }
    return 0;
  }

  GUILDMINFO record;
  handler.BindCol(1, SQL_C_SLONG, &record.GID, 0, &indicator);
  handler.BindCol(2, SQL_C_SLONG, &record.Level, 0, &indicator);
  handler.BindCol(3, SQL_C_SLONG, &record.job, 0, &indicator);
  handler.BindCol(4, SQL_C_CHAR, record.Memo, sizeof(record.Memo), &textIndicator);
  handler.BindCol(5, SQL_C_SLONG, &record.Service, 0, &indicator);
  handler.BindCol(6, SQL_C_SLONG, &record.MemberExp, 0, &indicator);
  handler.BindCol(7, SQL_C_SLONG, &record.GDID, 0, &indicator);
  handler.BindCol(8, SQL_C_SLONG, &record.AID, 0, &indicator);
  handler.BindCol(9, SQL_C_SLONG, &record.PositionID, 0, &indicator);
  record.sex = 0;
  record.headPalette = 0;
  record.head = 0;

  result = handler.Fetch();
  while (SQL_NO_DATA != result) {
    if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
      handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfodb.cpp", 802, nullptr);
      handler.Disconnect();
      return 0;
    }

    if (record.Level != 0) {
      if (count >= 76) {
        break;
      }

      memcpy(&members[count], &record, sizeof(record));
      ++count;
      *size = count * sizeof(record);
    }

    result = handler.Fetch();
  }

  return count;
}

// OFFSET: 0x0041D159
// FUNCTION: fn_01022
int CIGuildInfoDB::GetGuildMPosition(unsigned long guildId, int* size, GUILDMPOSITION* positions) {
  NODBCSessionHandler handler(g_characterDSN);
  SQLLEN indicator = 0;
  handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &guildId, 0, &indicator);

  SQLRETURN result = handler.ExecDirect("{call usp_GetGuildMPositionDB(?)}");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    if (SQL_NO_DATA != result) {
      handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfodb.cpp", 1296, nullptr);
      handler.Disconnect();
    }
    return 0;
  }

  SQLLEN textIndicator = SQL_NTS;
  int count = 0;
  GUILDMPOSITION record;
  handler.BindCol(1, SQL_C_SLONG, &record.GDID, 0, &indicator);
  handler.BindCol(2, SQL_C_SLONG, &record.Grade, 0, &indicator);
  handler.BindCol(3, SQL_C_CHAR, record.PosName, sizeof(record.PosName), &textIndicator);
  handler.BindCol(4, SQL_C_SLONG, &record.StorageRight, 0, &indicator);
  handler.BindCol(5, SQL_C_SLONG, &record.JoinRight, 0, &indicator);
  handler.BindCol(6, SQL_C_SLONG, &record.PenaltyRight, 0, &indicator);
  handler.BindCol(7, SQL_C_SLONG, &record.PositionID, 0, &indicator);
  handler.BindCol(8, SQL_C_SLONG, &record.Service, 0, &indicator);

  result = handler.Fetch();
  while (SQL_NO_DATA != result) {
    if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
      handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfodb.cpp", 1333, nullptr);
      handler.Disconnect();
      return 0;
    }

    if (count > 20) {
      break;
    }

    memcpy(&positions[count], &record, sizeof(record));
    ++count;
    *size = count * sizeof(record);

    result = handler.Fetch();
  }

  return count;
}

// OFFSET: 0x0041D33E
// FUNCTION: fn_01023
int CIGuildInfoDB::GetGuildNotice(unsigned long guildId, GUILDNOTICE* notice) {
  NODBCSessionHandler handler(g_characterDSN);
  SQLLEN indicator = 0;
  handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &guildId, 0, &indicator);

  SQLRETURN result = handler.ExecDirect("{call GetGuildNoticeDB(?)}");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    if (SQL_NO_DATA != result) {
      handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfodb.cpp", 1041, nullptr);
      handler.Disconnect();
    }
    return 0;
  }

  SQLLEN textIndicator = SQL_NTS;
  handler.BindCol(1, SQL_C_SLONG, &notice->GDID, 0, &indicator);
  handler.BindCol(2, SQL_C_CHAR, notice->Subject, sizeof(notice->Subject), &textIndicator);
  handler.BindCol(3, SQL_C_CHAR, notice->Notice, sizeof(notice->Notice), &textIndicator);

  result = handler.Fetch();
  if (SQL_NO_DATA == result) {
    return 0;
  }

  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfodb.cpp", 1059, nullptr);
    handler.Disconnect();
    return 0;
  }

  return 1;
}

// OFFSET: 0x0041D46B
// FUNCTION: fn_01024
std::pair<bool, unsigned long> CIGuildInfoDB::GetGuildStorePermission(unsigned long guildId) {
  NODBCSessionHandler handler(g_characterDSN);
  SQLLEN indicator = 0;
  handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &guildId, 0, &indicator);

  SQLRETURN result = handler.ExecDirect("{ call usp_GetGuildStorePermGID( ? ) }");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    if (SQL_NO_DATA != result) {
      handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfodb.cpp", 4111, nullptr);
      handler.Disconnect();
    }
    return std::pair<bool, unsigned long>(false, 0);
  }

  unsigned long characterId = 0;
  handler.BindCol(1, SQL_C_SLONG, &characterId, 0, &indicator);

  result = handler.Fetch();
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result && SQL_NO_DATA != result) {
    handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfodb.cpp", 4124, nullptr);
    handler.Disconnect();
    return std::pair<bool, unsigned long>(false, 0);
  }

  return std::pair<bool, unsigned long>(true, characterId);
}

// OFFSET: 0x0041D584
// FUNCTION: fn_01025
int CIGuildSkillDB::GetGuildSkill(unsigned long guildId, unsigned char* skillInfo, int* skillPoint) {
  NODBCSessionHandler handler(g_characterDSN);
  unsigned long id = guildId;
  SQLLEN indicator = 0;
  handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &id, 0, &indicator);

  SQLRETURN result = handler.ExecDirect("{call GetGuildSkill(?)}");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    if (SQL_NO_DATA != result) {
      handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfodb.cpp", 3344, nullptr);
      handler.Disconnect();
    }
    return -1;
  }

  SQLLEN pointIndicator = 0;
  SQLLEN skillIndicator = SQL_NTS;
  handler.BindCol(1, SQL_C_BINARY, skillInfo, 300, &skillIndicator);
  handler.BindCol(2, SQL_C_SLONG, skillPoint, 0, &pointIndicator);

  result = handler.Fetch();
  if (SQL_NO_DATA == result) {
    return 0;
  }

  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfodb.cpp", 3358, nullptr);
    handler.Disconnect();
    return -1;
  }

  return skillIndicator;
}

// OFFSET: 0x0041D6A9
// FUNCTION: fn_01026
int CIGuildInfoDB::InsertGuildAllyInfo(GUILDALLYINFO* ally) {
  NODBCSessionHandler handler(g_characterDSN);
  SQLLEN indicator = 0;
  SQLLEN textIndicator = SQL_NTS;
  handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &ally->GDID, 0, &indicator);
  handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &ally->OpponentGDID, 0, &indicator);
  handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, sizeof(ally->GuildName), 0, ally->GuildName, 0, &textIndicator);
  handler.BindParameter(4, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &ally->Relation, 0, &indicator);

  SQLRETURN result = handler.ExecDirect("{call InsertGuildAllyInfo(?,?,?,?)}");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    if (SQL_NO_DATA != result) {
      handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfodb.cpp", 2196, nullptr);
      handler.Disconnect();
    }
    return -1;
  }

  return 1;
}

// OFFSET: 0x0041D7C2
// FUNCTION: fn_01027
int CIGuildInfoDB::InsertGuildBanishInfo(GUILDBANISHINFO* banish) {
  NODBCSessionHandler handler(g_characterDSN);
  SQLLEN indicator = 0;
  SQLLEN textIndicator = SQL_NTS;
  handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &banish->GDID, 0, &indicator);
  handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, 40, 0, banish->Reason, 0, &textIndicator);
  handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &banish->GID, 0, &indicator);
  handler.BindParameter(4, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &banish->AID, 0, &indicator);

  SQLRETURN result = handler.ExecDirect("{call usp_insert_guild_banish_info2(?,?,?,?)}");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    if (SQL_NO_DATA != result) {
      handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfodb.cpp", 2108, nullptr);
      handler.Disconnect();
    }
    return -1;
  }

  return 1;
}

// OFFSET: 0x0041D8DB
// FUNCTION: fn_01028
int CIGuildInfoDB::InsertGuildMPosition(GUILDMPOSITION* position) {
  NODBCSessionHandler handler(g_characterDSN);
  SQLLEN indicator = 0;
  SQLLEN textIndicator = SQL_NTS;
  handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &position->GDID, 0, &indicator);
  handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &position->Grade, 0, &indicator);
  handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, sizeof(position->PosName), 0, position->PosName, 0, &textIndicator);
  handler.BindParameter(4, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &position->StorageRight, 0, &indicator);
  handler.BindParameter(5, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &position->JoinRight, 0, &indicator);
  handler.BindParameter(6, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &position->PenaltyRight, 0, &indicator);
  handler.BindParameter(7, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &position->PositionID, 0, &indicator);
  handler.BindParameter(8, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &position->Service, 0, &indicator);

  SQLRETURN result = handler.ExecDirect("{call usp_InsertGuildMPosition(?,?,?,?,?,?,?,?)}");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    if (SQL_NO_DATA != result) {
      handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfodb.cpp", 2289, nullptr);
      handler.Disconnect();
    }
    return -1;
  }

  return 1;
}

// OFFSET: 0x0041DA61
// FUNCTION: fn_01029
int CIGuildInfoDB::InsertGuildMInfo(GUILDMINFO* member) {
  NODBCSessionHandler handler(g_characterDSN);
  SQLLEN indicator = 0;
  SQLLEN textIndicator = SQL_NTS;
  handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &member->GID, 0, &indicator);
  handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &member->Level, 0, &indicator);
  handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &member->job, 0, &indicator);
  handler.BindParameter(4, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, sizeof(member->Memo), 0, member->Memo, 0, &textIndicator);
  handler.BindParameter(5, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &member->Service, 0, &indicator);
  handler.BindParameter(6, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &member->MemberExp, 0, &indicator);
  handler.BindParameter(7, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &member->GDID, 0, &indicator);
  handler.BindParameter(8, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &member->AID, 0, &indicator);
  handler.BindParameter(9, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &member->PositionID, 0, &indicator);

  SQLRETURN result = handler.ExecDirect("{call usp_insert_guild_member_info2(?,?,?,?,?,?,?,?,?)}");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    if (SQL_NO_DATA != result) {
      handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfodb.cpp", 1923, nullptr);
      handler.Disconnect();
    }
    return -1;
  }

  return 1;
}

// OFFSET: 0x0041DC03
// FUNCTION: fn_01030
int CIGuildInfoDB::InsertGuildNotice(unsigned long guildId) {
  NODBCSessionHandler handler(g_characterDSN);
  SQLLEN indicator = 0;
  handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &guildId, 0, &indicator);

  SQLRETURN result = handler.ExecDirect("{call InsertGuildNotice(?)}");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    if (SQL_NO_DATA != result) {
      handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfodb.cpp", 2929, nullptr);
      handler.Disconnect();
    }
    return -1;
  }

  return 1;
}

// OFFSET: 0x0041DCC1
// FUNCTION: fn_01031
void CIGuildSkillDB::InsertGuildSkill(unsigned long guildId, int skillPoint) {
  NODBCSessionHandler handler(g_characterDSN);
  SQLLEN indicator = 0;
  handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &guildId, 0, &indicator);
  handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &skillPoint, 0, &indicator);

  SQLRETURN result = handler.ExecDirect("{call InsertGuildSkill(?, ?)}");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result && SQL_NO_DATA != result) {
    handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfodb.cpp", 3680, nullptr);
    handler.Disconnect();
  }
}

// OFFSET: 0x0041DD94
// FUNCTION: fn_01032
int CIGuildInfoDB::InsertGuild(unsigned long masterId, const char* guildName) {
  NODBCSessionHandler handler(g_characterDSN);
  SQLLEN textIndicator = SQL_NTS;
  char name[24] = {0};
  SQLLEN indicator = 0;
  memcpy(name, guildName, sizeof(name));
  handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, sizeof(name), 0, name, 0, &textIndicator);
  handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &masterId, 0, &indicator);

  SQLRETURN result = handler.ExecDirect("{call usp_InsertGuild2( ?, ? )}");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    if (SQL_NO_DATA != result) {
      handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfodb.cpp", 39, nullptr);
      handler.Disconnect();
    }
    return -1;
  }

  int guildId = 0;
  handler.BindCol(1, SQL_C_SLONG, &guildId, 0, nullptr);

  result = handler.Fetch();
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    if (SQL_NO_DATA != result) {
      handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfodb.cpp", 52, nullptr);
      handler.Disconnect();
    }
    return -1;
  }

  return guildId;
}

// OFFSET: 0x0041DED7
// FUNCTION: fn_01033
int CIGuildInfoDB::UpdateGuildInfo(CIGuildInfo* guild) {
  NODBCSessionHandler handler(g_characterDSN);
  SQLLEN indicator = 0;
  SQLLEN textIndicator = SQL_NTS;
  SQLLEN timeIndicator = SQL_NTS;
  int GDID = guild->m_GDID;
  int level = guild->m_level;
  int maxUserNum = guild->m_maxUserNum;
  int honor = guild->m_honor;
  int virtue = guild->m_virtue;
  int type = guild->m_type;
  int guildClass = guild->m_class;
  int money = guild->m_money;
  int arenaWin = guild->m_arenaWin;
  int arenaLose = guild->m_arenaLose;
  int arenaDrawn = guild->m_arenaDrawn;
  int exp = guild->m_exp;
  int point = guild->m_point;
  int emblemVersion = guild->m_emblemVersion;
  int masterGID = guild->m_masterGID;
  TimeValue time(guild->m_lastMasterChangeTime);
  SQL_TIMESTAMP_STRUCT timestamp = time.fn_02625();
  handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &GDID, 0, &indicator);
  handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &level, 0, &indicator);
  handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, sizeof(guild->m_guildName), 0, guild->m_guildName, 0, &textIndicator);
  handler.BindParameter(4, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &maxUserNum, 0, &indicator);
  handler.BindParameter(5, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &honor, 0, &indicator);
  handler.BindParameter(6, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &virtue, 0, &indicator);
  handler.BindParameter(7, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &type, 0, &indicator);
  handler.BindParameter(8, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &guildClass, 0, &indicator);
  handler.BindParameter(9, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &money, 0, &indicator);
  handler.BindParameter(10, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &arenaWin, 0, &indicator);
  handler.BindParameter(11, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &arenaLose, 0, &indicator);
  handler.BindParameter(12, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &arenaDrawn, 0, &indicator);
  handler.BindParameter(13, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, sizeof(guild->m_manageLand), 0, guild->m_manageLand, 0, &textIndicator);
  handler.BindParameter(14, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &exp, 0, &indicator);
  handler.BindParameter(15, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &emblemVersion, 0, &indicator);
  handler.BindParameter(16, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &point, 0, &indicator);
  handler.BindParameter(17, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, sizeof(guild->m_desc), 0, guild->m_desc, 0, &textIndicator);
  handler.BindParameter(18, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &masterGID, 0, &indicator);
  handler.BindParameter(19, SQL_PARAM_INPUT, SQL_C_TYPE_TIMESTAMP, SQL_TYPE_TIMESTAMP, 22, 0, &timestamp, sizeof(timestamp), &timeIndicator);

  SQLRETURN result = handler.ExecDirect("{call UpdateGuildInfo2( ?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)}");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    if (SQL_NO_DATA != result) {
      handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfodb.cpp", 1578, nullptr);
      handler.Disconnect();
    }
    return -1;
  }

  return 1;
}

// OFFSET: 0x0041E22B
// FUNCTION: fn_01034
int CIGuildInfoDB::UpdateGuildMember(unsigned long guildId, unsigned long characterId, int service, int memberExp, int memberExpLevel, int memberExpPoint) {
  NODBCSessionHandler handler(g_characterDSN);
  SQLLEN indicator = 0;
  handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &guildId, 0, &indicator);
  handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &characterId, 0, &indicator);
  handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &service, 0, &indicator);
  handler.BindParameter(4, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &memberExp, 0, &indicator);
  handler.BindParameter(5, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &memberExpLevel, 0, &indicator);
  handler.BindParameter(6, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &memberExpPoint, 0, &indicator);

  SQLRETURN result = handler.ExecDirect("{call UpdateGuildMember(?,?,?,?,?,?)}");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    if (SQL_NO_DATA != result) {
      handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfodb.cpp", 3273, nullptr);
      handler.Disconnect();
    }
    return 0;
  }

  return 1;
}

// OFFSET: 0x0041E36C
// FUNCTION: fn_01035
int CIGuildInfoDB::UpdateGuildNotice(unsigned long guildId, const char* subject, const char* notice) {
  NODBCSessionHandler handler(g_characterDSN);
  SQLLEN indicator = 0;
  SQLLEN textIndicator = SQL_NTS;
  handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &guildId, 0, &indicator);
  handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, 60, 0, const_cast<char*>(subject), 0, &textIndicator);
  handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, 120, 0, const_cast<char*>(notice), 0, &textIndicator);

  SQLRETURN result = handler.ExecDirect("{call UpdateGuildNotice(?,?,?)}");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    if (SQL_NO_DATA != result) {
      handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfodb.cpp", 2995, nullptr);
      handler.Disconnect();
    }
    return 0;
  }

  return 1;
}

// OFFSET: 0x0041E464
// FUNCTION: fn_01036
bool CIGuildInfoDB::UpdateGuildStorePermission(unsigned long guildId, unsigned long characterId, int permission) {
  NODBCSessionHandler handler(g_characterDSN);
  SQLLEN indicator = 0;
  handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &guildId, 0, &indicator);
  handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &characterId, 0, &indicator);
  handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &permission, 0, &indicator);

  SQLRETURN result = handler.ExecDirect("{ call usp_UpdateGuildStorePermGID2( ?, ?, ? ) }");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    if (SQL_NO_DATA != result) {
      handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfodb.cpp", 4187, nullptr);
      handler.Disconnect();
    }
    return false;
  }

  return true;
}

// OFFSET: 0x0041E560
// FUNCTION: fn_01037
int CIGuildInfoDB::UpdateGuildMInfoPosition(unsigned long guildId, unsigned long characterId, int positionId) {
  NODBCSessionHandler handler(g_characterDSN);
  SQLLEN indicator = 0;
  handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &guildId, 0, &indicator);
  handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &characterId, 0, &indicator);
  handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &positionId, 0, &indicator);

  SQLRETURN result = handler.ExecDirect("{call UpdateGuildMInfoPos(?,?,?)}");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    if (SQL_NO_DATA != result) {
      handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfodb.cpp", 2792, nullptr);
      handler.Disconnect();
    }
    return 0;
  }

  return 1;
}

// OFFSET: 0x0041E653
// FUNCTION: fn_01038
bool CIGuildInfoDB::UpdateGuildMPosition(unsigned long guildId, GuildPositionUpdate* position, int value1, int value2, int value3) {
  NODBCSessionHandler handler(g_characterDSN);
  SQLLEN indicator = 0;
  SQLLEN textIndicator = SQL_NTS;
  handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &guildId, 0, &indicator);
  handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &position->field_0000, 0, &indicator);
  handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &position->field_000C, 0, &indicator);
  handler.BindParameter(4, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, sizeof(position->name), 0, position->name, 0, &textIndicator);
  handler.BindParameter(5, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &value1, 0, &indicator);
  handler.BindParameter(6, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &value2, 0, &indicator);
  handler.BindParameter(7, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &value3, 0, &indicator);

  SQLRETURN result = handler.ExecDirect("{call usp_UpdateGuildMPos(?,?,?,?,?,?,?)}");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    if (SQL_NO_DATA != result) {
      handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfodb.cpp", 2691, nullptr);
      handler.Disconnect();
    }
    return false;
  }

  return true;
}

// OFFSET: 0x0041E7CA
// FUNCTION: fn_01039
int CIGuildSkillDB::UpdateGuildSkill(unsigned long guildId, const unsigned char* skillInfo, int size, int skillPoint) {
  NODBCSessionHandler handler(g_characterDSN);

  if (size > 0) {
    unsigned char buffer[300];
    memset(buffer, 0, sizeof(buffer));
    SQLLEN indicator = 0;
    SQLLEN skillIndicator = size;
    SQLLEN pointIndicator = 0;
    handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &guildId, 0, &indicator);
    handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_BINARY, SQL_VARBINARY, size, 0, buffer, 0, &skillIndicator);
    handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &skillPoint, 0, &pointIndicator);
    memcpy(buffer, skillInfo, size);

    SQLRETURN result = handler.ExecDirect("{call UpdateGuildSkill(?, ?, ?)}");
    if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
      if (SQL_NO_DATA != result) {
        handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfodb.cpp", 3542, nullptr);
        handler.Disconnect();
      }
      return 0;
    }
  } else {
    SQLLEN indicator = 0;
    handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &guildId, 0, &indicator);

    SQLRETURN result = handler.ExecDirect("update skill set skillInfo=NULL where GDID = ?");
    if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
      if (SQL_NO_DATA != result) {
        handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfodb.cpp", 3557, nullptr);
        handler.Disconnect();
      }
      return 0;
    }
  }

  return 1;
}
