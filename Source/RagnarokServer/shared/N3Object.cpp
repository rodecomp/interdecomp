#include "RagnarokServer/shared/N3Object.h"

namespace {
  class N3ObjectIDGenerator {
  public:
    /* 0004 */ unsigned int m_ID;

    // INLINED
    N3ObjectIDGenerator() : m_ID(0) {
    }

    // INLINED
    virtual ~N3ObjectIDGenerator() {
    }

    // INLINED
    unsigned int Alloc() {
      return ++this->m_ID;
    }
  };

  // GLOBAL: gl_00017
  N3ObjectIDGenerator InstanceN3ObjectIDGenerator;
}

// OFFSET: 0x0043806F
// FUNCTION: fn_01927
N3Object::N3Object() : m_MyID(InstanceN3ObjectIDGenerator.Alloc()) {
}

// OFFSET: 0x00438086
// FUNCTION: fn_01928
N3Object::~N3Object() {
}
