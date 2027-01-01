#include "RagnarokServer/InterServer/AsyncWork/CAsyncWorkSample.h"

#include <windows.h>
#include <timeapi.h>

// GLOBAL: gl_00236
const char* CAsyncWorkSample::m_cpWorkName = "Sample";

// OFFSET: 0x0042B695
// FUNCTION: fn_01448
CAsyncWorkSample::CAsyncWorkSample() : NAsyncWork(m_cpWorkName) {
}

// OFFSET: 0x0042B6E1
// FUNCTION: fn_01449
CAsyncWorkSample::~CAsyncWorkSample() {
}

// OFFSET: 0x0042B745
// FUNCTION: fn_01451
void CAsyncWorkSample::Set() {
  m_Key = ::timeGetTime();
}

// OFFSET: 0x0042B757
// FUNCTION: fn_01452
void CAsyncWorkSample::OnComplete() {
  ::Sleep(0);
}

// OFFSET: 0x0042B760
// FUNCTION: fn_01453
bool CAsyncWorkSample::Process() {
  ::Sleep(0);
  return false;
}
