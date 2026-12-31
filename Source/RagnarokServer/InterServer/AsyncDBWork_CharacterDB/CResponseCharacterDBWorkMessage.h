#pragma once

#include <windows.h>
#include <deque>
#include <utility>

#include "RagnarokServer/InterServer/AsyncDBWork_CharacterDB/CRequestCharacterDBWorkMessage.h"

class CResponseCharacterDBWorkMessage {
private:
  /* 0004 */ std::deque<CCharacterDBWorkPtr> m_WorkQueue;
  /* 0018 */ CRITICAL_SECTION m_CS;

public:
  CResponseCharacterDBWorkMessage();
  virtual ~CResponseCharacterDBWorkMessage();

  std::pair<bool, CCharacterDBWorkPtr> Pop();
  void Push(CCharacterDBWorkPtr in_Work);

private:
  void Init();
  void Release();
};

static_assert(sizeof(CResponseCharacterDBWorkMessage) == 0x30, "");
