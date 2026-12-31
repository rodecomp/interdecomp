#include "RagnarokServer/shared/N2IDGenerator36.h"

#include <math.h>
#include <string.h>
#include <list>
#include <new>

// GLOBAL: gl_00159
N2IDGenerator36* N2IDGenerator36::m_cpSelf = NULL;

// GLOBAL: gl_00160
const char N2IDGenerator36::m_Table[36] = {'0', 'o', 'q', 'e', 'f', '6', 'u', 'k', '9', '4', 'd', '7', 'r', '2', 's', 'y', 't', '5', '3', 'i', 'v', '1', 'w', 'l', 'p', 'j', 'x', 'c', 'z', 'g', 'm', 'n', 'a', 'h', 'b', '8'};

// FOLDED: fn_00361
N2IDGenerator36::N2IDGenerator36() : m_bOK(true) {
}

// OFFSET: 0x00453AE1
// FUNCTION: fn_02684
bool N2IDGenerator36::CreateInstance() {
  if (m_cpSelf != NULL)
    return false;

  m_cpSelf = new (std::nothrow) N2IDGenerator36();
  if (m_cpSelf == NULL)
    return false;
  if (!m_cpSelf->isOK()) {
    delete m_cpSelf;
    m_cpSelf = NULL;
    return false;
  }
  return true;
}

// OFFSET: 0x00453B4B
// FUNCTION: fn_02685
void N2IDGenerator36::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}

// OFFSET: 0x00453B66
// FUNCTION: fn_02686
std::string N2IDGenerator36::Encode(int in_Value) {
  std::string text;
  int value = in_Value;
  std::list<int> digits;
  do {
    int digit = value % 36;
    value /= 36;
    digits.push_front(digit);
  } while (value != 0);

  for (std::list<int>::iterator itor = digits.begin(); itor != digits.end(); ++itor)
    text += m_Table[*itor];
  digits.clear();
  return text;
}

// OFFSET: 0x00453C0A
// FUNCTION: fn_02687
int N2IDGenerator36::Decode(const char* in_pText) {
  if (in_pText == NULL)
    return 0;

  int length = strlen(in_pText);
  int value = 0;
  for (int i = 0; i < length; ++i) {
    for (int digit = 0; digit < 36; ++digit) {
      if (in_pText[i] == m_Table[digit]) {
        value += static_cast<int>(pow(36.0f, length - i - 1)) * digit;
        break;
      }
    }
  }
  return value;
}
