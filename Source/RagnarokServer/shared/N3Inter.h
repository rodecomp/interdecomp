#pragma once

class N3Inter {
public:
  virtual void Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam) = 0;

public:
  // INLINED
  N3Inter() {
  }
  // OFFSET: 0x00402005
  // FUNCTION: fn_00073
  virtual ~N3Inter() {
  }
};
