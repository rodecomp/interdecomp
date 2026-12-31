#include "RagnarokServer/shared/MyMiniDumpUnhandledExceptionHandler.h"

#include <imagehlp.h>
#include <io.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <algorithm>
#include <functional>
#include <new>
#include <string>
#include <vector>

typedef BOOL(WINAPI* MINIDUMPWRITEDUMP)(HANDLE hProcess, DWORD dwPid, HANDLE hFile, MINIDUMP_TYPE DumpType,
                                        const PMINIDUMP_EXCEPTION_INFORMATION ExceptionParam,
                                        const PMINIDUMP_USER_STREAM_INFORMATION UserStreamParam,
                                        const PMINIDUMP_CALLBACK_INFORMATION CallbackParam);

// GLOBAL: gl_00154
CMyMiniDumpUnhandledExceptionHandler* CMyMiniDumpUnhandledExceptionHandler::m_cpSelf = NULL;

// GLOBAL: gl_00155
UNHANDLEDEXCEPTION_OUTPUTFUNC CMyMiniDumpUnhandledExceptionHandler::m_pOutputFunc = NULL;

// GLOBAL: gl_00156
char CMyMiniDumpUnhandledExceptionHandler::m_MoudleFilePath[MAX_PATH];

// GLOBAL: gl_00157
char CMyMiniDumpUnhandledExceptionHandler::m_MoudleFileName[MAX_PATH];

namespace {

class CMyFile {
public:
  /* 0000 */ HANDLE m_hFile;

  // INLINED
  CMyFile(HANDLE in_hFile) : m_hFile(in_hFile) {
  }
  // OFFSET: 0x00452E6C
  // FUNCTION: fn_02666
  ~CMyFile() {
    if (m_hFile != INVALID_HANDLE_VALUE) {
      CloseHandle(m_hFile);
      m_hFile = INVALID_HANDLE_VALUE;
    }
  }
  DWORD Write(const char* in_pFmt, ...);
};

struct DumpFileOrder : public std::binary_function<std::string, std::string, bool> {
  // OFFSET: 0x00452EAF
  // FUNCTION: fn_02667
  bool operator()(std::string in_Left, std::string in_Right) const {
    return in_Left.compare(in_Right) > 0;
  }
};

// INLINED
inline const char* GetSystemTimeFmtStr(const SYSTEMTIME& in_Time) {
  // GLOBAL: gl_00158
  static char buffer[20];
  _snprintf_s(buffer, sizeof(buffer), _TRUNCATE, "%04d%02d%02d%02d%02d%02d", in_Time.wYear, in_Time.wMonth, in_Time.wDay, in_Time.wHour,
              in_Time.wMinute, in_Time.wSecond);
  return buffer;
}

}

namespace std {
// OFFSET: 0x004538E8
// FUNCTION: fn_02676
template <>
void string::_Swap_data(string& _Right, true_type) {
  const auto _My_data_mem = reinterpret_cast<unsigned char*>(addressof(this->_Get_data())) + _Memcpy_move_offset;
  const auto _Right_data_mem = reinterpret_cast<unsigned char*>(addressof(_Right._Get_data())) + _Memcpy_move_offset;
  unsigned char _Temp_mem[_Memcpy_move_size];
  memcpy(_Temp_mem, _My_data_mem, _Memcpy_move_size);
  memcpy(_My_data_mem, _Right_data_mem, _Memcpy_move_size);
  memcpy(_Right_data_mem, _Temp_mem, _Memcpy_move_size);
}
// OFFSET: 0x00453987
// FUNCTION: fn_02678
template <>
allocator<string>::pointer allocator<string>::allocate(const size_type _Count) {
  return (static_cast<pointer>(_Allocate<_New_alignof<value_type>>(_Get_size_of_n<sizeof(value_type)>(_Count))));
}
// OFFSET: 0x0045383D
// FUNCTION: fn_02673
template <>
vector<string>::size_type vector<string>::_Calculate_growth(const size_type _Newsize) const {
  const size_type _Oldcapacity = capacity();
  if (_Oldcapacity > max_size() - _Oldcapacity / 2) {
    return (_Newsize);
  }
  const size_type _Geometric = _Oldcapacity + _Oldcapacity / 2;
  if (_Geometric < _Newsize) {
    return (_Newsize);
  }
  return (_Geometric);
}
// OFFSET: 0x004538CB
// FUNCTION: fn_02675
template <>
void vector<string>::_Destroy(pointer _First, pointer _Last) {
  _Destroy_range(_First, _Last, this->_Getal());
}
// OFFSET: 0x00453868
// FUNCTION: fn_02674
template <>
void vector<string>::_Change_array(const pointer _Newvec, const size_type _Newsize, const size_type _Newcapacity) {
  this->_Orphan_all();
  if (this->_Myfirst() != pointer()) {
    _Destroy(this->_Myfirst(), this->_Mylast());
    this->_Getal().deallocate(this->_Myfirst(), capacity());
  }
  this->_Myfirst() = _Newvec;
  this->_Mylast() = _Newvec + _Newsize;
  this->_Myend() = _Newvec + _Newcapacity;
}
// OFFSET: 0x00453933
// FUNCTION: fn_02677
template <>
void vector<string>::_Tidy() {
  this->_Orphan_all();
  if (this->_Myfirst() != pointer()) {
    _Destroy(this->_Myfirst(), this->_Mylast());
    this->_Getal().deallocate(this->_Myfirst(), capacity());
    this->_Myfirst() = pointer();
    this->_Mylast() = pointer();
    this->_Myend() = pointer();
  }
}
// OFFSET: 0x00452635
// FUNCTION: fn_02653
template <>
string* _Move_backward_unchecked1<string*, string*>(string* _First, string* _Last, string* _Dest, _General_ptr_iterator_tag) {
  while (_First != _Last)
    *--_Dest = _STD move(*--_Last);
  return (_Dest);
}
// OFFSET: 0x0045265B
// FUNCTION: fn_02654
template <>
string* _Move_backward_unchecked<string*, string*>(string* _First, string* _Last, string* _Dest) {
  return _Move_backward_unchecked1(_First, _Last, _Dest, _Ptr_move_cat(_First, _Dest));
}

// OFFSET: 0x00452524
// FUNCTION: fn_02652
template <>
void _Med3_unchecked<string*, DumpFileOrder>(string* _First, string* _Mid, string* _Last, DumpFileOrder _Pred) {
  if (_DEBUG_LT_PRED(_Pred, *_Mid, *_First)) {
    _STD iter_swap(_Mid, _First);
  }
  if (_DEBUG_LT_PRED(_Pred, *_Last, *_Mid)) {
    _STD iter_swap(_Last, _Mid);
    if (_DEBUG_LT_PRED(_Pred, *_Mid, *_First)) {
      _STD iter_swap(_Mid, _First);
    }
  }
}
// OFFSET: 0x004522EF
// FUNCTION: fn_02649
template <>
void _Guess_median_unchecked<string*, DumpFileOrder>(string* _First, string* _Mid, string* _Last, DumpFileOrder _Pred) {
  using _Diff = _Iter_diff_t<string*>;
  const _Diff _Count = _Last - _First;
  if (40 < _Count) {
    const _Diff _Step = (_Count + 1) >> 3;
    const _Diff _Two_step = _Step << 1;
    _Med3_unchecked(_First, _First + _Step, _First + _Two_step, _Pred);
    _Med3_unchecked(_Mid - _Step, _Mid, _Mid + _Step, _Pred);
    _Med3_unchecked(_Last - _Two_step, _Last - _Step, _Last, _Pred);
    _Med3_unchecked(_First + _Step, _Mid, _Last - _Step, _Pred);
  } else {
    _Med3_unchecked(_First, _Mid, _Last, _Pred);
  }
}
// OFFSET: 0x00452B04
// FUNCTION: fn_02657
template <>
void _Push_heap_by_index<string*, string, DumpFileOrder>(string* _First, _Iter_diff_t<string*> _Hole, _Iter_diff_t<string*> _Top, string&& _Val, DumpFileOrder _Pred) {
  for (_Iter_diff_t<string*> _Idx = (_Hole - 1) >> 1; _Top < _Hole && _DEBUG_LT_PRED(_Pred, *(_First + _Idx), _Val); _Idx = (_Hole - 1) >> 1) {
    *(_First + _Hole) = _STD move(*(_First + _Idx));
    _Hole = _Idx;
  }
  *(_First + _Hole) = _STD move(_Val);
}
// OFFSET: 0x00452A31
// FUNCTION: fn_02656
template <>
void _Pop_heap_hole_by_index<string*, string, DumpFileOrder>(string* _First, _Iter_diff_t<string*> _Hole, _Iter_diff_t<string*> _Bottom, string&& _Val, DumpFileOrder _Pred) {
  using _Diff = _Iter_diff_t<string*>;
  const _Diff _Top = _Hole;
  _Diff _Idx = _Hole;
  const _Diff _Max_sequence_non_leaf = (_Bottom - 1) >> 1;
  while (_Idx < _Max_sequence_non_leaf) {
    _Idx = 2 * _Idx + 2;
    if (_DEBUG_LT_PRED(_Pred, *(_First + _Idx), *(_First + (_Idx - 1))))
      --_Idx;
    *(_First + _Hole) = _STD move(*(_First + _Idx));
    _Hole = _Idx;
  }
  if (_Idx == _Max_sequence_non_leaf && _Bottom % 2 == 0) {
    *(_First + _Hole) = _STD move(*(_First + (_Bottom - 1)));
    _Hole = _Bottom - 1;
  }
  _Push_heap_by_index(_First, _Hole, _Top, _STD move(_Val), _Pred);
}
// OFFSET: 0x004524AE
// FUNCTION: fn_02651
template <>
void _Make_heap_unchecked<string*, DumpFileOrder>(string* _First, string* _Last, DumpFileOrder _Pred) {
  _Iter_diff_t<string*> _Bottom = _Last - _First;
  for (_Iter_diff_t<string*> _Hole = _Bottom >> 1; 0 < _Hole;) {
    --_Hole;
    string _Val = _STD move(*(_First + _Hole));
    _Pop_heap_hole_by_index(_First, _Hole, _Bottom, _STD move(_Val), _Pred);
  }
}
// OFFSET: 0x00452B94
// FUNCTION: fn_02658
template <>
void _Sort_heap_unchecked<string*, DumpFileOrder>(string* _First, string* _Last, DumpFileOrder _Pred) {
  for (; 2 <= _Last - _First; --_Last) {
    _Pop_heap_unchecked(_First, _Last, _Pred);
  }
}
// OFFSET: 0x0045237D
// FUNCTION: fn_02650
template <>
string* _Insertion_sort_unchecked<string*, DumpFileOrder>(string* _First, string* const _Last, DumpFileOrder _Pred) {
  if (_First != _Last) {
    for (string* _Next = _First; ++_Next != _Last;) {
      string* _Next1 = _Next;
      string _Val = _STD move(*_Next);
      if (_DEBUG_LT_PRED(_Pred, _Val, *_First)) {
        _Move_backward_unchecked(_First, _Next, ++_Next1);
        *_First = _STD move(_Val);
      } else {
        for (string* _First1 = _Next1; _DEBUG_LT_PRED(_Pred, _Val, *--_First1); _Next1 = _First1) {
          *_Next1 = _STD move(*_First1);
        }
        *_Next1 = _STD move(_Val);
      }
    }
  }
  return (_Last);
}
// OFFSET: 0x00452679
// FUNCTION: fn_02655
template <>
pair<string*, string*> _Partition_by_median_guess_unchecked<string*, DumpFileOrder>(string* _First, string* _Last, DumpFileOrder _Pred) {
  string* _Mid = _First + ((_Last - _First) >> 1);
  _Guess_median_unchecked(_First, _Mid, _Last - 1, _Pred);
  string* _Pfirst = _Mid;
  string* _Plast = _Pfirst + 1;
  while (_First < _Pfirst && !_DEBUG_LT_PRED(_Pred, *(_Pfirst - 1), *_Pfirst) && !_Pred(*_Pfirst, *(_Pfirst - 1))) {
    --_Pfirst;
  }
  while (_Plast < _Last && !_DEBUG_LT_PRED(_Pred, *_Plast, *_Pfirst) && !_Pred(*_Pfirst, *_Plast)) {
    ++_Plast;
  }
  string* _Gfirst = _Plast;
  string* _Glast = _Pfirst;
  for (;;) {
    for (; _Gfirst < _Last; ++_Gfirst) {
      if (_DEBUG_LT_PRED(_Pred, *_Pfirst, *_Gfirst)) {
      } else if (_Pred(*_Gfirst, *_Pfirst)) {
        break;
      } else if (_Plast != _Gfirst) {
        _STD iter_swap(_Plast, _Gfirst);
        ++_Plast;
      } else {
        ++_Plast;
      }
    }
    for (; _First < _Glast; --_Glast) {
      if (_DEBUG_LT_PRED(_Pred, *(_Glast - 1), *_Pfirst)) {
      } else if (_Pred(*_Pfirst, *(_Glast - 1))) {
        break;
      } else if (--_Pfirst != _Glast - 1) {
        _STD iter_swap(_Pfirst, _Glast - 1);
      }
    }
    if (_Glast == _First && _Gfirst == _Last) {
      return (pair<string*, string*>(_Pfirst, _Plast));
    }
    if (_Glast == _First) {
      if (_Plast != _Gfirst) {
        _STD iter_swap(_Pfirst, _Plast);
      }
      ++_Plast;
      _STD iter_swap(_Pfirst, _Gfirst);
      ++_Pfirst;
      ++_Gfirst;
    } else if (_Gfirst == _Last) {
      if (--_Glast != --_Pfirst) {
        _STD iter_swap(_Glast, _Pfirst);
      }
      _STD iter_swap(_Pfirst, --_Plast);
    } else {
      _STD iter_swap(_Gfirst, --_Glast);
      ++_Gfirst;
    }
  }
}
// OFFSET: 0x00452C13
// FUNCTION: fn_02659
template <>
void _Sort_unchecked<string*, DumpFileOrder>(string* _First, string* _Last, _Iter_diff_t<string*> _Ideal, DumpFileOrder _Pred) {
  _Iter_diff_t<string*> _Count;
  while (_ISORT_MAX < (_Count = _Last - _First) && 0 < _Ideal) {
    auto _Mid = _Partition_by_median_guess_unchecked(_First, _Last, _Pred);
    _Ideal = (_Ideal >> 1) + (_Ideal >> 2);
    if (_Mid.first - _First < _Last - _Mid.second) {
      _Sort_unchecked(_First, _Mid.first, _Ideal, _Pred);
      _First = _Mid.second;
    } else {
      _Sort_unchecked(_Mid.second, _Last, _Ideal, _Pred);
      _Last = _Mid.first;
    }
  }
  if (_ISORT_MAX < _Count) {
    _Make_heap_unchecked(_First, _Last, _Pred);
    _Sort_heap_unchecked(_First, _Last, _Pred);
  } else if (2 <= _Count) {
    _Insertion_sort_unchecked(_First, _Last, _Pred);
  }
}
// OFFSET: 0x00452DF0
// FUNCTION: fn_02664
template <>
_Uninitialized_backout_al<string*, allocator<string>>::~_Uninitialized_backout_al() {
  _Destroy_range(_First, _Last, _Al);
}
// OFFSET: 0x00452CFA
// FUNCTION: fn_02661
template <>
string* _Uninitialized_move_al_unchecked<string*, string*, allocator<string>>(string* _First, string* const _Last, string* const _Dest, allocator<string>& _Al, _General_ptr_iterator_tag, _Unused_parameter) {
  _Uninitialized_backout_al<string*, allocator<string>> _Backout{_Dest, _Al};
  for (; _First != _Last; ++_First) {
    _Backout._Emplace_back(_STD move(*_First));
  }
  return (_Backout._Release());
}
// OFFSET: 0x00452CD7
// FUNCTION: fn_02660
template <>
string* _Uninitialized_move<string*, string*, allocator<string>>(string* const _First, string* const _Last, string* _Dest, allocator<string>& _Al) {
  const auto _UFirst = _Get_unwrapped(_First);
  const auto _ULast = _Get_unwrapped(_Last);
  const auto _UDest = _Get_unwrapped_n(_Dest, _Idl_distance<string*>(_UFirst, _ULast));
  _Seek_wrapped(_Dest, _Uninitialized_move_al_unchecked(_UFirst, _ULast, _UDest, _Al, _Ptr_move_cat(_UFirst, _UDest),
                                                         _Uses_default_construct_t<allocator<string>, decltype(_Unfancy(_UDest)), decltype(_STD move(*_UFirst))>()));
  return (_Dest);
}
// OFFSET: 0x004521FA
// FUNCTION: fn_02648
template <>
template <>
string* vector<string>::_Emplace_reallocate<string>(string* const _Whereptr, string&& _Val) {
  const size_type _Whereoff = static_cast<size_type>(_Whereptr - this->_Myfirst());
  _Alty& _Al = this->_Getal();
  const size_type _Oldsize = size();
  if (_Oldsize == max_size()) {
    _Xlength();
  }
  const size_type _Newsize = _Oldsize + 1;
  const size_type _Newcapacity = _Calculate_growth(_Newsize);
  const pointer _Newvec = _Al.allocate(_Newcapacity);
  const pointer _Constructed_last = _Newvec + _Whereoff + 1;
  pointer _Constructed_first = _Constructed_last;
  _TRY_BEGIN
  _Alty_traits::construct(_Al, _Unfancy(_Newvec + _Whereoff), _STD forward<string>(_Val));
  _Constructed_first = _Newvec + _Whereoff;
  if (_Whereptr == this->_Mylast()) {
    _Umove_if_noexcept(this->_Myfirst(), this->_Mylast(), _Newvec);
  } else {
    _Umove(this->_Myfirst(), _Whereptr, _Newvec);
    _Constructed_first = _Newvec;
    _Umove(_Whereptr, this->_Mylast(), _Newvec + _Whereoff + 1);
  }
  _CATCH_ALL
  _Destroy(_Constructed_first, _Constructed_last);
  _Al.deallocate(_Newvec, _Newcapacity);
  _RERAISE;
  _CATCH_END
  _Change_array(_Newvec, _Newsize, _Newcapacity);
  return (this->_Myfirst() + _Whereoff);
}
// OFFSET: 0x00452D43
// FUNCTION: fn_02662
template <>
template <>
decltype(auto) vector<string>::emplace_back<string>(string&& _Val) {
  if (_Has_unused_capacity()) {
    return (_Emplace_back_with_unused_capacity(_STD forward<string>(_Val)));
  }
  _Emplace_reallocate(this->_Mylast(), _STD forward<string>(_Val));
}
// OFFSET: 0x00452E38
// FUNCTION: fn_02665
template <>
vector<string>::~vector() noexcept {
  _Tidy();
}
}

// OFFSET: 0x00452D6C
// FUNCTION: fn_02663
CMyMiniDumpUnhandledExceptionHandler::CMyMiniDumpUnhandledExceptionHandler(UNHANDLEDEXCEPTION_OUTPUTFUNC in_pOutputFunc) : m_bOK(false) {
  m_pOutputFunc = in_pOutputFunc;
  GetModuleFileNameA(NULL, m_MoudleFilePath, MAX_PATH);
  if (strrchr(m_MoudleFilePath, '\\') == NULL)
    return;

  strncpy_s(m_MoudleFileName, MAX_PATH, strrchr(m_MoudleFilePath, '\\') + 1, _TRUNCATE);
  *strrchr(m_MoudleFilePath, '\\') = '\0';
  *strrchr(m_MoudleFileName, '.') = '\0';
  SetUnhandledExceptionFilter(UnhandledExceptionHandler);
  m_bOK = true;
}

// OFFSET: 0x00452EF5
// FUNCTION: fn_02668
bool CMyMiniDumpUnhandledExceptionHandler::CreateInstance(UNHANDLEDEXCEPTION_OUTPUTFUNC in_pOutputFunc) {
  if (m_cpSelf != NULL)
    return false;

  m_cpSelf = new (std::nothrow) CMyMiniDumpUnhandledExceptionHandler(in_pOutputFunc);
  if (m_cpSelf == NULL)
    return false;
  if (!m_cpSelf->isOK()) {
    delete m_cpSelf;
    m_cpSelf = NULL;
    return false;
  }
  m_cpSelf->DeleteOldDumps();
  return true;
}

// OFFSET: 0x00452F69
// FUNCTION: fn_02669
void CMyMiniDumpUnhandledExceptionHandler::DeleteOldDumps() {
  char findPath[MAX_PATH] = "unknown.dmp";
  _snprintf_s(findPath, MAX_PATH, _TRUNCATE, "%s\\%s.*.dmp", m_MoudleFilePath, m_MoudleFileName);

  std::vector<std::string> files;
  WIN32_FIND_DATAA data = {0};
  HANDLE hFind = FindFirstFileA(findPath, &data);
  if (hFind != INVALID_HANDLE_VALUE) {
    do {
      files.push_back(data.cFileName);
    } while (FindNextFileA(hFind, &data));
    FindClose(hFind);
  }

  std::sort(files.begin(), files.end(), DumpFileOrder());
  for (int i = 1; static_cast<size_t>(i) <= files.size(); ++i) {
    if (i <= 2)
      continue;
    char path[MAX_PATH] = {0};
    _snprintf_s(path, MAX_PATH, _TRUNCATE, "%s\\%s", m_MoudleFilePath, files[i - 1].c_str());
    _unlink(path);
  }
}

// OFFSET: 0x00453126
// FUNCTION: fn_02670
void CMyMiniDumpUnhandledExceptionHandler::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}

// OFFSET: 0x00453141
// FUNCTION: fn_02671
LONG WINAPI CMyMiniDumpUnhandledExceptionHandler::UnhandledExceptionHandler(EXCEPTION_POINTERS* in_pExceptionInfo) {
  int i;
  SYSTEMTIME st;
  GetLocalTime(&st);

  LONG ret = EXCEPTION_CONTINUE_SEARCH;

  char szDbgHelpPath[MAX_PATH] = {0};
  _snprintf_s(szDbgHelpPath, MAX_PATH, _TRUNCATE, "%s\\DBGHELP.DLL", m_MoudleFilePath);
  HMODULE hDll = LoadLibraryA(szDbgHelpPath);
  if (hDll == NULL)
    hDll = LoadLibraryA("DBGHELP.DLL");

  if (hDll != NULL) {
    MINIDUMPWRITEDUMP pDump = (MINIDUMPWRITEDUMP)GetProcAddress(hDll, "MiniDumpWriteDump");
    if (pDump != NULL) {
      char szDumpPath[MAX_PATH] = "unknown.dmp";
      _snprintf_s(szDumpPath, MAX_PATH, _TRUNCATE, "%s\\%s.%s.dmp", m_MoudleFilePath, m_MoudleFileName,
                  GetSystemTimeFmtStr(st));
      HANDLE hFile = CreateFileA(szDumpPath, GENERIC_WRITE, FILE_SHARE_WRITE, NULL, CREATE_ALWAYS,
                                 FILE_ATTRIBUTE_NORMAL, NULL);
      if (hFile != INVALID_HANDLE_VALUE) {
        MINIDUMP_EXCEPTION_INFORMATION ExInfo;
        ExInfo.ThreadId = GetCurrentThreadId();
        ExInfo.ExceptionPointers = in_pExceptionInfo;
        ExInfo.ClientPointers = FALSE;
        if (pDump(GetCurrentProcess(), GetCurrentProcessId(), hFile, MiniDumpWithFullMemory, &ExInfo, NULL, NULL))
          ret = EXCEPTION_EXECUTE_HANDLER;
        CloseHandle(hFile);
      }
    }
  }

  SymSetOptions(SYMOPT_UNDNAME | SYMOPT_DEFERRED_LOADS | SYMOPT_LOAD_LINES);
  if (SymInitialize(GetCurrentProcess(), NULL, TRUE)) {
    CMyFile file(CreateFileA("StackDump.txt", GENERIC_WRITE, 0, NULL, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL));
    if (file.m_hFile == INVALID_HANDLE_VALUE)
      goto LOutput;
    {
      SetFilePointer(file.m_hFile, 0, NULL, FILE_END);
      file.Write("*------------------------------------------------------------*\r\n");
      file.Write("\xb3\xaf\xc2\xa5:%d\xb3\xe2%d\xbf\xf9%d\xc0\xcf_%d\xbd\xc3%d\xba\xd0%d\xc3\xca\r\n", st.wYear,
                 st.wMonth, st.wDay, st.wHour, st.wMinute, st.wSecond);
      file.Write("Process:%x\r\n", GetCurrentProcessId());
      file.Write("Thread:%x\r\n", GetCurrentThreadId());
      file.Write("\r\n");
      file.Write("Exception Type:0x%08x\r\n", in_pExceptionInfo->ExceptionRecord->ExceptionCode);

      HANDLE hProcess = GetCurrentProcess();
      HANDLE hThread = GetCurrentThread();
      CONTEXT* pContext = in_pExceptionInfo->ContextRecord;

      STACKFRAME sf = {0};
      sf.AddrPC.Offset = pContext->Eip;
      sf.AddrPC.Mode = AddrModeFlat;
      sf.AddrStack.Offset = pContext->Esp;
      sf.AddrStack.Mode = AddrModeFlat;
      sf.AddrFrame.Offset = pContext->Ebp;
      sf.AddrFrame.Mode = AddrModeFlat;

      file.Write("\r\n");
      file.Write("eax: 0x%08x\tebx: 0x%08x\r\n", pContext->Eax, pContext->Ebx);
      file.Write("ecx: 0x%08x\tedx: 0x%08x\r\n", pContext->Ecx, pContext->Edx);
      file.Write("esi: 0x%08x\tedi: 0x%08x\r\n", pContext->Esi, pContext->Edi);
      file.Write("ebp: 0x%08x\tesp: 0x%08x\r\n", pContext->Ebp, pContext->Esp);
      file.Write("\r\n");

      for (i = 0; i < 512; ++i) {
        if (sf.AddrPC.Offset == 0)
          break;
        if (!StackWalk(IMAGE_FILE_MACHINE_I386, hProcess, hThread, &sf, pContext, NULL,
                       SymFunctionTableAccess, SymGetModuleBase, NULL))
          break;

        DWORD dwDisplacement = 0;
        BYTE symbolBuffer[256] = {0};
        IMAGEHLP_SYMBOL* pSymbol = reinterpret_cast<IMAGEHLP_SYMBOL*>(symbolBuffer);
        pSymbol->SizeOfStruct = sizeof(IMAGEHLP_SYMBOL);
        pSymbol->MaxNameLength = sizeof(symbolBuffer) - 3;
        if (SymGetSymFromAddr(hProcess, sf.AddrPC.Offset, &dwDisplacement, pSymbol))
          file.Write("0x%08x - %s() + %xh\r\n", sf.AddrPC.Offset, pSymbol->Name,
                     sf.AddrPC.Offset - pSymbol->Address);
        else
          file.Write("0x%08x - [Unknown Symbol:Error %d]\r\n", sf.AddrPC.Offset, GetLastError());

        IMAGEHLP_MODULE module = { sizeof(IMAGEHLP_MODULE), 0 };
        if (SymGetModuleInfo(hProcess, sf.AddrPC.Offset, &module)) {
          file.Write("\t\t\t\tImageName:%s\r\n", module.ImageName);
          file.Write("\t\t\t\tLoadedImageName:%s\r\n", module.LoadedImageName);
        }

        IMAGEHLP_LINE line = { sizeof(IMAGEHLP_LINE), 0 };
        for (int j = 0; j < 512; ++j) {
          if (SymGetLineFromAddr(hProcess, sf.AddrPC.Offset - j, &dwDisplacement, &line)) {
            file.Write("\t\t\t\tFileName:%s\r\n", line.FileName);
            file.Write("\t\t\t\tLineNumber:%d\r\n", line.LineNumber);
            break;
          }
        }
      }

      DWORD dwStack = pContext->Esp;
      file.Write("\r\n");
      file.Write("stack %08x - %08x\r\n", dwStack, dwStack + 1024);
      for (int row = 0; row < 16; ++row) {
        file.Write("%08X : ", dwStack);
        for (i = 0; i < 16; ++i)
          file.Write("%02X ", ((BYTE*)dwStack)[i]);
        file.Write("\r\n");
        dwStack += 16;
      }

      SymCleanup(hProcess);
    }
  }

LOutput:
  if (m_pOutputFunc != NULL)
    m_pOutputFunc();

  return ret;
}

// OFFSET: 0x004537B5
// FUNCTION: fn_02672
DWORD CMyFile::Write(const char* in_pFmt, ...) {
  char buffer[1024] = {0};
  va_list ap;
  va_start(ap, in_pFmt);
  _vsnprintf_s(buffer, sizeof(buffer), _TRUNCATE, in_pFmt, ap);
  va_end(ap);

  DWORD written = 0;
  WriteFile(m_hFile, buffer, strlen(buffer), &written, NULL);
  return written;
}

