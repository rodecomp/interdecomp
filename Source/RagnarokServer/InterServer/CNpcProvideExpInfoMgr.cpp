class CNpcProvideExpInfoMgr {
public:
  /* 0000 */ char unknown_0000[0x50];
  /* 0050 */ bool field_0050;

  void SetField50();
};

// OFFSET: 0x00416287
// FUNCTION: fn_00825
void CNpcProvideExpInfoMgr::SetField50() {
  this->field_0050 = true;
}
