#include <winsock2.h>
#include <windows.h>
#include <sql.h>
#include <sqlext.h>
#include <new>
#include <string>

namespace std {

// OFFSET: 0x0042798A
// FUNCTION: fn_01296
template <>
size_t _Traits_find_last_of<char_traits<char> >(const char* in_Haystack, size_t in_HaySize, size_t in_StartAt, const char* in_Needle,
                                               size_t in_NeedleSize, false_type) noexcept {
  if (in_NeedleSize != 0 && in_HaySize != 0) {
    for (const char* matchTry = in_Haystack + _Min_value(in_StartAt, in_HaySize - 1);; --matchTry) {
      if (char_traits<char>::find(in_Needle, in_NeedleSize, *matchTry))
        return static_cast<size_t>(matchTry - in_Haystack);
      if (matchTry == in_Haystack)
        break;
    }
  }
  return static_cast<size_t>(-1);
}

// OFFSET: 0x00428355
// FUNCTION: fn_01315
template <>
constexpr bool _String_bitmap<char>::_Mark(const char* in_First, const char* in_Last) {
  for (const char* p = in_First; p != in_Last; ++p)
    _Matches[static_cast<unsigned char>(*p)] = true;
  return true;
}

// OFFSET: 0x004278BC
// FUNCTION: fn_01295
template <>
size_t _Traits_find_last_of<char_traits<char> >(const char* in_Haystack, size_t in_HaySize, size_t in_StartAt, const char* in_Needle,
                                               size_t in_NeedleSize, true_type) noexcept {
  if (in_NeedleSize != 0 && in_HaySize != 0) {
    _String_bitmap<char> matches;
    if (!matches._Mark(in_Needle, in_Needle + in_NeedleSize))
      return _Traits_find_last_of<char_traits<char> >(in_Haystack, in_HaySize, in_StartAt, in_Needle, in_NeedleSize, false_type{});
    for (const char* matchTry = in_Haystack + _Min_value(in_StartAt, in_HaySize - 1);; --matchTry) {
      if (matches._Match(*matchTry))
        return static_cast<size_t>(matchTry - in_Haystack);
      if (matchTry == in_Haystack)
        break;
    }
  }
  return static_cast<size_t>(-1);
}

// OFFSET: 0x004283C1
// FUNCTION: fn_01319
template <>
__declspec(noinline) basic_string<char>::size_type basic_string<char>::find_last_of(const char* in_Ptr, size_type in_Off) const noexcept {
  return _Traits_find_last_of<char_traits<char> >(_Get_data()._Myptr(), _Get_data()._Mysize, in_Off, in_Ptr,
                                                  char_traits<char>::length(in_Ptr), true_type());
}

template basic_string<char>::size_type basic_string<char>::find_last_of(const char*, basic_string<char>::size_type) const noexcept;
}
#include <utility>
#include <map>
#include <tuple>
#include <cstring>

namespace std {
// OFFSET: 0x004277D6
// FUNCTION: fn_01291
template <>
template <>
_Tuple_val<string>::_Tuple_val(const string& _Arg) : _Val(_STD forward<const string&>(_Arg)) {
}

typedef pair<const string, int> StringIntPair;
typedef _Tree_node<StringIntPair, void*> StringIntNode;
typedef _Tmap_traits<string, int, less<string>, allocator<StringIntPair>, 0> StringIntTraits;
typedef _Tree_val<_Tree_simple_types<StringIntPair> > StringIntTreeVal;

// OFFSET: 0x0042848B
// FUNCTION: fn_01322
template <>
template <>
StringIntNode* _Tree_comp_alloc<StringIntTraits>::_Buynode(piecewise_construct_t&& in_Piecewise, tuple<const string&>&& in_Key,
                                                           tuple<>&& in_Value) {
  StringIntNode* _Pnode = _Buynode0();
  _Pnode->_Color = _Red;
  _Pnode->_Isnil = false;
  _TRY_BEGIN
  _Alnode_traits::construct(_Getal(), addressof(_Pnode->_Myval), forward<piecewise_construct_t>(in_Piecewise),
                            forward<tuple<const string&> >(in_Key), forward<tuple<> >(in_Value));
  _CATCH_ALL
  _Freenode0(_Pnode);
  _RERAISE;
  _CATCH_END
  return (_Pnode);
}

// OFFSET: 0x00428714
// FUNCTION: fn_01326
template <>
template <>
void allocator_traits<allocator<StringIntNode> >::construct(allocator<StringIntNode>&, StringIntPair* const _Ptr, const piecewise_construct_t& _Piecewise,
                                                            tuple<string&&>&& _KeyTuple, tuple<>&& _ValueTuple) {
  ::new (const_cast<void*>(static_cast<const volatile void*>(_Ptr)))
      StringIntPair(_Piecewise, _STD forward<tuple<string&&> >(_KeyTuple), _STD forward<tuple<> >(_ValueTuple));
}

// OFFSET: 0x004284E8
// FUNCTION: fn_01323
template <>
template <>
_Tree_iterator<StringIntTreeVal> _Tree<StringIntTraits>::_Insert_hint(_Tree_const_iterator<StringIntTreeVal> _Where, StringIntPair& _Val,
                                                                      StringIntNode* _Newnode) {
  _Tree_const_iterator<StringIntTreeVal> _Next;
  bool _Leftish = false;
  auto& _My_data = this->_Get_data();
  _TRY_BEGIN
  if (size() == 0) {
    return (_Insert_at(true, _My_data._Myhead, _Val, _Newnode));
  } else if (_Where == begin()) {
    if (_DEBUG_LT_PRED(this->_Getcomp(), this->_Kfn(_Val), this->_Key(_Where._Ptr))) {
      return (_Insert_at(true, _Where._Ptr, _Val, _Newnode));
    }
  } else if (_Where == end()) {
    if (_DEBUG_LT_PRED(this->_Getcomp(), this->_Key(_My_data._Rmost()), this->_Kfn(_Val))) {
      return (_Insert_at(false, _My_data._Rmost(), _Val, _Newnode));
    }
  } else if (_DEBUG_LT_PRED(this->_Getcomp(), this->_Kfn(_Val), this->_Key(_Where._Ptr)) &&
             _DEBUG_LT_PRED(this->_Getcomp(), this->_Key((--(_Next = _Where))._Ptr), this->_Kfn(_Val))) {
    if (_Next._Ptr->_Right->_Isnil) {
      return (_Insert_at(false, _Next._Ptr, _Val, _Newnode));
    } else {
      return (_Insert_at(true, _Where._Ptr, _Val, _Newnode));
    }
  } else if (_DEBUG_LT_PRED(this->_Getcomp(), this->_Key(_Where._Ptr), this->_Kfn(_Val)) &&
             (++(_Next = _Where) == end() || _DEBUG_LT_PRED(this->_Getcomp(), this->_Kfn(_Val), this->_Key(_Next._Ptr)))) {
    if (_Where._Ptr->_Right->_Isnil) {
      return (_Insert_at(false, _Where._Ptr, _Val, _Newnode));
    } else {
      return (_Insert_at(true, _Next._Ptr, _Val, _Newnode));
    }
  }
  _CATCH_ALL
  _Destroy_if_node(_Newnode);
  _RERAISE;
  _CATCH_END
  return (_Insert_nohint(_Leftish, _Val, _Newnode).first);
}
}


#include "RagnarokServer/shared/N2Thread.h"
#include "RagnarokServer/shared/NCriticalErrorLog.h"
#include "RagnarokServer/shared/NOutputTextMgr.h"
#include "RagnarokServer/InterServer/CFullDumpAnalysisHelper.h"
#include "RagnarokServer/InterServer/PartyDB.h"
#include "RagnarokServer/InterServer/ProcessThread.h"
#include "RagnarokServer/NetLib/MemoryMgr.h"

class CIGuildInfo;

#include "RagnarokServer/InterServer/CNpcProvideExpInfoMgr.h"
#include "RagnarokServer/InterServer/GuildStorageMgr.h"
#include "RagnarokServer/InterServer/IGuildMgr.h"
#include "RagnarokServer/InterServer/Instant_Map/InstantMapMgr.h"
#include "RagnarokServer/InterServer/Memorial_Dungeon/MemorialDungeonMgr.h"
#include "RagnarokServer/InterServer/PartyMgr.h"
#include "RagnarokServer/InterServer/ServerManager/CMsvrMgr.h"
#include "RagnarokServer/InterServer/Statistics/StatisticsMgr.h"
#include "RagnarokServer/InterServer/UserMgr.h"

class CZsvrMgr {
public:
  static CZsvrMgr* m_cpSelf;
  void Process();
  void SendAll(short length, const char* data);
};

class CCharacterDBManager {
public:
  static CCharacterDBManager* m_cpSelf;
  void Process();
};

class NODBCSessionHandler {
public:
  /* 0004 */ bool m_ready;
  /* 0008 */ void* m_session;
  /* 000C */ SQLHSTMT m_statement;

  NODBCSessionHandler(std::string databaseName);
  virtual ~NODBCSessionHandler();

  SQLRETURN fn_01922(std::string query);
  std::string GetErrorString();
  void fn_02260();
};

class NMessageMgr {
public:
  static bool CreateInstance();
  static void DestroyInstance();
};

class CAsyncWorkMgr {
private:
  static CAsyncWorkMgr* m_cpSelf;

public:
  static bool CreateInstance(int in_ThreadNum);
  static void DestroyInstance();
  // INLINED
  static CAsyncWorkMgr* GetObj() {
    return m_cpSelf;
  }
  virtual void Process(unsigned int in_MaxCnt);
  bool fn_02255();
  void fn_02256();
  void fn_01406();
};

// INLINED
inline CAsyncWorkMgr* InstanceCAsyncWorkMgr() {
  return CAsyncWorkMgr::GetObj();
}

struct CProcessResultBase {
  /* 0000 */ int m_Line;
  /* 0004 */ std::string m_File;

  CProcessResultBase(bool in_bOK, const char* in_pFile, const int& in_Line);
  ~CProcessResultBase();
};

struct CProcessResult : public CProcessResultBase {
  /* 001C */ std::string m_Message;
  /* 0034 */ bool m_bOK;

  CProcessResult(bool in_bOK, const char* in_pMessage, const char* in_pFile, const int& in_Line);
  CProcessResult(bool in_bOK, const std::string& in_Message, const char* in_pFile, const int& in_Line);
  ~CProcessResult();
};

struct CProcessResultPair {
  /* 0000 */ CProcessResult m_Result;

  ~CProcessResultPair();
};

CProcessResultPair fn_01312();

// GLOBAL: gl_00056
const char* g_globalDSN = "global";

class CProcessThread : public N2Thread {
private:
  static CProcessThread* m_cpSelf;
  /* 002C */ bool m_bOK;
  /* 002D */ bool m_bQuit;

public:
  static bool CreateInstance();
  static void DestroyInstance();
  // INLINED
  static CProcessThread* GetObj() {
    return m_cpSelf;
  }
  // INLINED
  bool isOK() const {
    return m_bOK;
  }

private:
  CProcessThread();
  virtual ~CProcessThread();
  virtual unsigned int ThreadFunction();

public:
  virtual void PostThreadQuitMessage();

  bool Begin();
  void End();
};

static_assert(sizeof(CProcessThread) == 0x30, "");

// GLOBAL: gl_00225
CProcessThread* CProcessThread::m_cpSelf = NULL;

// OFFSET: 0x004279FC
// FUNCTION: fn_01297
CProcessThread::CProcessThread() : N2Thread("ProcessThread") {
  m_bOK = true;
  m_bQuit = false;
}

// OFFSET: 0x00427B25
// FUNCTION: fn_01301
CProcessThread::~CProcessThread() {
}

// OFFSET: 0x00427B9A
// FUNCTION: fn_01304
void DestroyProcess() {
  InstanceCAsyncWorkMgr()->fn_02256();
  CAsyncWorkMgr::DestroyInstance();
  NMessageMgr::DestroyInstance();
}

// OFFSET: 0x00427BAF
// FUNCTION: fn_01305
bool CProcessThread::CreateInstance() {
  if (m_cpSelf != NULL)
    return false;

  m_cpSelf = new (std::nothrow) CProcessThread();
  if (m_cpSelf == NULL)
    return false;

  if (!m_cpSelf->isOK()) {
    delete m_cpSelf;
    m_cpSelf = NULL;
    return false;
  }
  return true;
}

// OFFSET: 0x00427C19
// FUNCTION: fn_01306
void CProcessThread::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}

// OFFSET: 0x00427C84
// FUNCTION: fn_01308
CProcessThread* fn_01308() {
  return CProcessThread::GetObj();
}
// OFFSET: 0x00427C8A
// FUNCTION: fn_01309
std::pair<bool, std::string> CheckDBBoot() {
  NODBCSessionHandler characterSession(g_characterDSN);
  SQLRETURN result = characterSession.fn_01922("{ call usp_isvr_boot }");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    if (SQL_NO_DATA != result) {
      NCriticalErrorLog::GetObj()->WriteFmtAlways(
          "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\processthread.cpp", 391, "%s",
          characterSession.GetErrorString().c_str());
      characterSession.fn_02260();
    }
    return std::pair<bool, std::string>(std::pair<bool, const char*>(false, "CharcterDB - usp_isvr_boot call"));
  }

  {
    NODBCSessionHandler globalSession(g_globalDSN);
    result = globalSession.fn_01922("{ call usp_isvr_boot_gl }");
    if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
      if (SQL_NO_DATA != result) {
        NCriticalErrorLog::GetObj()->WriteFmtAlways(
            "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\processthread.cpp", 410, "%s",
            globalSession.GetErrorString().c_str());
        globalSession.fn_02260();
      }
      return std::pair<bool, std::string>(std::pair<bool, const char*>(false, "GlobalDB - usp_isvr_boot call"));
    }
  }
  return std::pair<bool, std::string>(std::pair<bool, const char*>(true, "good"));
}

// OFFSET: 0x00427E73
// FUNCTION: fn_01310
void CProcessThread::PostThreadQuitMessage() {
  m_bQuit = true;
}

// OFFSET: 0x00427E78
// FUNCTION: fn_01311
bool CProcessThread::Begin() {
  NOutputTextMgr::GetObj()->InsertFmt("service start...");
  if (N2Thread::Begin() == true) {
    CFullDumpAnalysisHelper::GetObj()->SetProcessThreadID(GetThreadID());
    return true;
  }
  return false;
}

// OFFSET: 0x0042802F
// FUNCTION: fn_01313
void CProcessThread::End() {
  NOutputTextMgr::GetObj()->InsertFmt("service stop...");
  N2Thread::End();
}






// OFFSET: 0x00427AE9
// FUNCTION: fn_01300
CProcessResultPair::~CProcessResultPair() {
}

// GLOBAL: gl_00215
unsigned long g_sleepTime;

// GLOBAL: gl_00237
int g_userCount;
// GLOBAL: gl_00238
int g_freeUserCount;
// GLOBAL: gl_00239
unsigned int g_partyExpOption;
// GLOBAL: gl_00240
int g_userPoolAllocSize;
// GLOBAL: gl_00241
int g_guildCount;
// GLOBAL: gl_00242
int g_guildPoolAllocSize;
// GLOBAL: gl_00243
DWORD g_maxProcessTime;

void DestroyProcess();




namespace std {

}


namespace std {
// OFFSET: 0x00427888
// FUNCTION: fn_01294
template <>
template <>
constexpr tuple<string, int>::tuple(_Exact_args_t, const char (&_This_arg)[76], int&& _Rest_arg)
    : _Mybase(_Exact_args_t{}, _STD forward<int>(_Rest_arg)), _Myfirst(_STD forward<const char (&)[76]>(_This_arg)) {
}

// OFFSET: 0x00427845
// FUNCTION: fn_01293
template <>
template <>
constexpr tuple<string, string, int>::tuple(_Exact_args_t, const char (&_This_arg)[30], const char (&_File)[76], int&& _Line)
    : _Mybase(_Exact_args_t{}, _STD forward<const char (&)[76]>(_File), _STD forward<int>(_Line)), _Myfirst(_STD forward<const char (&)[30]>(_This_arg)) {
}

// OFFSET: 0x00427805
// FUNCTION: fn_01292
template <>
template <>
constexpr tuple<string, string, int>::tuple(_Exact_args_t, const string& _This_arg, const char (&_File)[76], int&& _Line)
    : _Mybase(_Exact_args_t{}, _STD forward<const char (&)[76]>(_File), _STD forward<int>(_Line)), _Myfirst(_STD forward<const string&>(_This_arg)) {
}
}

// OFFSET: 0x00427A4D
// FUNCTION: fn_01298
CProcessResultBase::~CProcessResultBase() {
}

// OFFSET: 0x00427A93
// FUNCTION: fn_01299
CProcessResult::~CProcessResult() {
}


namespace std {
// OFFSET: 0x00428642
// FUNCTION: fn_01324
template <>
template <>
map<unsigned int, int>::_Pairib map<unsigned int, int>::_Try_emplace(const key_type& in_Key) {
  iterator where = lower_bound(in_Key);
  if (where == end() || key_comp()(in_Key, where->first))
    return _Pairib(emplace_hint(where, piecewise_construct, forward_as_tuple(in_Key), forward_as_tuple()), true);
  return _Pairib(where, false);
}

}

// OFFSET: 0x00427C31
// FUNCTION: fn_01307
template <>
int CMemoryMgr<CParty>::GetFreeSize() {
  N3SyncObject sync(m_cs);
  int count = 0;
  for (int i = 0; i < m_MemoryCnt; ++i) {
    if (!m_MemoryPool[i].m_bUsed)
      ++count;
  }
  return count;
}


// OFFSET: 0x0042804C
// FUNCTION: fn_01314
unsigned int CProcessThread::ThreadFunction() {
  CProcessResultPair result = fn_01312();
  if (!result.m_Result.m_bOK) {
    std::string file = result.m_Result.m_File;
    std::string message = result.m_Result.m_Message;
    std::string::size_type pos = file.find_last_of("\\", std::string::npos);
    if (pos != std::string::npos)
      file.assign(file.begin() + pos, file.end());
    char buffer[1024];
    memset(buffer, 0, sizeof(buffer));
    _snprintf_s(buffer, sizeof(buffer), _TRUNCATE, "%s(%d)\n %s", file.data(), result.m_Result.m_Line, message.data());
    MessageBoxA(NULL, buffer, "StartupError", 0);
    DestroyProcess();
    ExitProcess(0);
  }

  int count = 0;
  while (!m_bQuit) {
    DWORD startTime = timeGetTime();
    CFullDumpAnalysisHelper::GetObj()->fn_00304();
    CMemorialDungeonMgr::GetObj()->Update();
    CInstantMapMgr::GetObj()->Process();
    CStatisticsMgr::GetObj()->Process();
    CGlobalDBManager::m_cpSelf->fn_01826();
    CCharacterDBManager::m_cpSelf->Process();
    CZsvrMgr::m_cpSelf->Process();
    CIGuildMgr::GetObj()->Update();
    CMsvrMgr::GetObj()->Process();
    CNpcProvideExpInfoMgr::GetObj()->Process();
    CGuildStorageMgr::GetObj()->Process();
    CAsyncWorkMgr::GetObj()->Process(1000);

    if (count % 3 == 0) {
      g_userCount = g_userMgr.GetUserCount();
      g_freeUserCount = g_userMgr.GetFreeUserCount();
      g_partyExpOption = reinterpret_cast<int*>(&g_partyMgr)[2];
      g_userPoolAllocSize = g_partyMgr.m_partyPool.GetFreeSize();
      g_guildCount = static_cast<int>(CIGuildMgr::GetObj()->m_guilds.size());
      g_guildPoolAllocSize = CIGuildMgr::GetObj()->m_guildMPool.GetFreeSize();
    }

    DWORD elapsed = timeGetTime() - startTime;
    if (g_maxProcessTime < elapsed)
      g_maxProcessTime = elapsed;

    if (g_unknown4e2f20 == 1) {
      char packet[6];
      *reinterpret_cast<short*>(packet) = 0x29af;
      *reinterpret_cast<int*>(packet + 2) = static_cast<int>(time(NULL));
      CZsvrMgr::m_cpSelf->SendAll(6, packet);
      g_unknown4e2f20 = 0;
    }

    if (count > 100)
      Sleep(g_sleepTime);
    count = count < 101 ? count + 1 : 0;
  }

  DestroyProcess();
  return 0;
}

namespace std {
// OFFSET: 0x004286A7
// FUNCTION: fn_01325
template <>
template <>
map<string, int>::_Pairib map<string, int>::_Try_emplace(const key_type& in_Key) {
  iterator where = lower_bound(in_Key);
  if (where == end() || key_comp()(in_Key, where->first))
    return _Pairib(emplace_hint(where, piecewise_construct, forward_as_tuple(in_Key), forward_as_tuple()), true);
  return _Pairib(where, false);
}
}

template class std::map<std::string, int>;
template class std::map<unsigned int, int>;

typedef std::tuple<bool, std::string, std::string, int> ProcessResult;

// OFFSET: 0x00427EAB
// FUNCTION: fn_01312
ProcessResult InitializeProcess() {
  const std::pair<bool, std::string> bootResult = CheckDBBoot();
  if (!bootResult.first)
    return ProcessResult(false, bootResult.second, "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\processthread.cpp", 141);
  if (!NMessageMgr::CreateInstance())
    return ProcessResult(false, "NMessageMgr::CreateInstance()", "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\processthread.cpp", 145);
  if (!CAsyncWorkMgr::CreateInstance(20))
    return ProcessResult(false, "CAsyncWorkMgr::CreateInstance()", "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\processthread.cpp", 149);
  if (!InstanceCAsyncWorkMgr()->fn_02255())
    return ProcessResult(false, "InstanceCAsyncWorkMgr()->Start()", "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\processthread.cpp", 150);
  InstanceCAsyncWorkMgr()->fn_01406();
  return ProcessResult(true, "", "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\processthread.cpp", 166);
}
