#pragma once

#include <winsock2.h>
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <string>
#include <utility>
#include "RagnarokServer/InterServer/InterServer.h"
#include "RagnarokServer/InterServer/CClanMgr.h"
#include "RagnarokServer/InterServer/CCommandBroadcaster.h"
#include "RagnarokServer/InterServer/CEntryQueueMgr.h"
#include "RagnarokServer/InterServer/CFullDumpAnalysisHelper.h"
#include "RagnarokServer/InterServer/CInterServerConfigMgr.h"
#include "RagnarokServer/InterServer/CIsvrSchedulerIdentity.h"
#include "RagnarokServer/InterServer/CManagerAuth.h"
#include "RagnarokServer/InterServer/ExpParameter.h"
#include "RagnarokServer/InterServer/FriendDB.h"
#include "RagnarokServer/InterServer/GVar.h"
#include "RagnarokServer/InterServer/GuildStorageMgr.h"
#include "RagnarokServer/InterServer/MServerLog.h"
#include "RagnarokServer/InterServer/PartyDB.h"
#include "RagnarokServer/InterServer/ProcessThread.h"
#include "RagnarokServer/InterServer/Ranking/CRankingMgr.h"
#include "RagnarokServer/shared/CMapInfoMgr.h"
#include "RagnarokServer/shared/CMemorialDungeonFileLog.h"
#include "RagnarokServer/shared/CProgrammerSupportLog.h"
#include "RagnarokServer/shared/CServerInfoMgr.h"
#include "RagnarokServer/shared/N2IDGenerator36.h"
#include "RagnarokServer/shared/N2System/N2SystemMgr.h"
#include "RagnarokServer/shared/N3DataTransferMgr.h"
#include "RagnarokServer/shared/N3Inter.h"
#include "RagnarokServer/shared/N3MessageMgr.h"
#include "RagnarokServer/shared/N3MessageQueue.h"
#include "RagnarokServer/shared/N3Object.h"
#include "RagnarokServer/shared/N3Thread.h"
#include "RagnarokServer/shared/NIPAddr.h"
#include "RagnarokServer/InterServer/IGuildInfoDB.h"
#include "RagnarokServer/InterServer/IGuildMgr.h"
#include "RagnarokServer/InterServer/PartyMgr.h"
#include "RagnarokServer/InterServer/ServerManager/CMsvrMgr.h"
#include "RagnarokServer/InterServer/UserMgr.h"
#include "RagnarokServer/InterServer/ZSvr/CZsvrMgr.h"
#include "RagnarokServer/shared/NCriticalErrorLog.h"
#include "RagnarokServer/shared/NOutputTextMgr.h"
#include "RagnarokServer/shared/NSF_nexus_server_framework/ODBC_open_database_connectivity/NODBCSessionMgr.h"
#include "RagnarokServer/shared/shared.h"
#include "RagnarokServer/InterServer/CNpcProvideExpInfoMgr.h"
#include "RagnarokServer/InterServer/Instant_Map/InstantMapMgr.h"
#include "RagnarokServer/InterServer/Memorial_Dungeon/MemorialDungeonMgr.h"
#include "RagnarokServer/InterServer/ServerExpInfoMgr.h"
#include "RagnarokServer/InterServer/ServerManager/CMsvrAcceptHandler.h"
#include "RagnarokServer/InterServer/ServerManager/CMsvrAcceptThread.h"
#include "RagnarokServer/InterServer/Statistics/StatisticsMgr.h"
#include "RagnarokServer/InterServer/ZSvr/CZsvrAcceptHandler.h"
#include "RagnarokServer/shared/CServerInfoMgr.h"
#include "RagnarokServer/shared/MyMiniDumpUnhandledExceptionHandler.h"
#include "RagnarokServer/shared/N2System/DBLog/N2DBLogMgr.h"
#include "RagnarokServer/shared/ThreadSafeBuffer.h"

namespace std {
// OFFSET: 0x004255A2
// FUNCTION: fn_01270
template <>
inline basic_string<char>& basic_string<char>::operator=(basic_string<char>&& _Right) noexcept {
  if (this != _STD addressof(_Right)) {
    _Tidy_deallocate();
    this->_Move_alloc(_Right._Getal());
    _Assign_rv_contents(_STD move(_Right), bool_constant<_Always_equal_after_move<allocator<char> > >{});
  }
  return (*this);
}
// OFFSET: 0x0042552E
// FUNCTION: fn_01268
template <>
inline basic_string<char> operator+(basic_string<char>&& _Left, const char* const _Right) {
  return (_STD move(_Left.append(_Right)));
}
}
