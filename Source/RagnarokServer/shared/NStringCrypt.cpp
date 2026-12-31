#include "RagnarokServer/shared/NStringCrypt.h"

#include <vector>

namespace {

class CStringModulatorPseudoRandom {
private:
  /* 0004 */ unsigned long m_Random;
  /* 0008 */ const unsigned long m_Multiplier;
  /* 000C */ const unsigned long m_Increment;

public:
  // INLINED
  CStringModulatorPseudoRandom(const unsigned long in_Seed, const unsigned long in_Multiplier, const unsigned long in_Increment)
      : m_Random(in_Seed), m_Multiplier(in_Multiplier), m_Increment(in_Increment) {
  }

  // OFFSET: 0x0043E654
  // FUNCTION: fn_02238
  virtual ~CStringModulatorPseudoRandom() {
  }

  // INLINED
  unsigned char Get() {
    m_Random = m_Random * m_Multiplier + m_Increment;
    return (unsigned char)m_Random;
  }
};

static_assert(sizeof(CStringModulatorPseudoRandom) == 0x10, "");

}

// OFFSET: 0x0043E5FB
// FUNCTION: fn_02237
NStringCrypt::NStringCrypt(const unsigned long in_Seed, const unsigned long in_Multiplier, const unsigned long in_Increment, const std::string in_Key)
    : m_Seed(in_Seed), m_Multiplier(in_Multiplier), m_Increment(in_Increment), m_Key(in_Key) {
}

// OFFSET: 0x0043E65B
// FUNCTION: fn_02239
NStringCrypt::~NStringCrypt() {
}

// OFFSET: 0x0043E6E5
// FUNCTION: fn_02242
std::pair<bool, std::string> NStringCrypt::Decrypt(const std::string in_Text) const {
  if (in_Text.size() % 3 != 0)
    return std::make_pair(false, "radix error");

  CStringModulatorPseudoRandom modulator(m_Seed, m_Multiplier, m_Increment);

  std::vector<int> digits;
  for (std::string::const_iterator iter = in_Text.begin(); iter != in_Text.end(); ++iter) {
    for (unsigned int i = 0; i < m_Key.size(); ++i) {
      if (m_Key[i] == *iter) {
        digits.push_back(static_cast<int>(i));
        break;
      }
    }
  }

  std::string text;
  const int radix = m_Key.size() - 1;
  const unsigned int count = digits.size() / 3;
  for (unsigned int i = 1; i <= count; ++i) {
    const int index = (i - 1) * 3;
    int value = (digits[index] * radix + digits[index + 1]) * radix + digits[index + 2];
    value ^= modulator.Get();
    text += (char)value;
  }
  return std::make_pair(true, text);
}
