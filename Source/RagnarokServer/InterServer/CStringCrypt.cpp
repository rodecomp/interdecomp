#include "RagnarokServer/InterServer/CStringCrypt.h"

// OFFSET: 0x00408B20
// FUNCTION: fn_00406
CStringCrypt::CStringCrypt(const unsigned long in_Seed, const unsigned long in_Multiplier, const unsigned long in_Increment, const std::string in_Key)
    : NStringCrypt(in_Seed, in_Multiplier, in_Increment, in_Key) {
}

// OFFSET: 0x00408B91
// FUNCTION: fn_00407
CStringCrypt::~CStringCrypt() {
}
