#pragma once

#include <windows.h>
#include <deque>
#include <utility>

#include "RagnarokServer/InterServer/AsyncDBWork_GlobalDB/CRequestDBWorkMessage.h"

class CResponseDBWorkMessage {
private:
  /* 0004 */ std::deque<CGlobalDBWorkPtr> m_WorkQueue;
  /* 0018 */ CRITICAL_SECTION m_CS;

public:
  CResponseDBWorkMessage();
  virtual ~CResponseDBWorkMessage();

  std::pair<bool, CGlobalDBWorkPtr> Pop();
  void Push(CGlobalDBWorkPtr in_Work);

private:
  void Init();
  void Release();
};

static_assert(sizeof(CResponseDBWorkMessage) == 0x30, "");
