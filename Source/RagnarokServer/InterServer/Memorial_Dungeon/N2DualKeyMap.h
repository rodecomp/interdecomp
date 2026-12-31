#pragma once

#include <map>
#include <utility>

template <class K1, class K2, class T> class N2DualKeyMap {
public:
  class CObject {
  public:
    /* 0004 */ T m_Value;
    K2 m_Key2;

    CObject() {
    }
    // OFFSET: 0x0042ECDA
    // FUNCTION: fn_01572
    CObject(const T in_Value, const K2 in_Key2) : m_Value(in_Value), m_Key2(in_Key2) {
    }
    // OFFSET: 0x0042F00E
    // FUNCTION: fn_01582
    virtual ~CObject() {
    }
  };

  typedef std::map<K1, CObject> MAP1;
  typedef std::map<K2, K1> MAP2;

  class Iterator {
  public:
    /* 0004 */ typename MAP1::iterator m_Itor;

    Iterator() {
    }
    Iterator(const typename MAP1::iterator& in_Itor) : m_Itor(in_Itor) {
    }
    // INLINED
    virtual ~Iterator() {
    }

    T& operator*() {
      return m_Itor->second.m_Value;
    }
    T* operator->() {
      return &m_Itor->second.m_Value;
    }
    Iterator& operator++() {
      ++m_Itor;
      return *this;
    }
    bool operator==(const Iterator& in_Other) const {
      return in_Other.m_Itor == m_Itor;
    }
    bool operator!=(const Iterator& in_Other) const {
      return in_Other.m_Itor != m_Itor;
    }
  };

  /* 0004 */ MAP1 m_Map1;
  /* 000C */ MAP2 m_Map2;

  // OFFSET: 0x0042EB25
  // FUNCTION: fn_01566
  // OFFSET: 0x0042EAEE
  // FUNCTION: fn_01565
  N2DualKeyMap() {
  }
  // INLINED
  virtual ~N2DualKeyMap() {
  }

  // OFFSET: 0x00430C69
  // FUNCTION: fn_01621
  Iterator begin() {
    return Iterator(m_Map1.begin());
  }
  // OFFSET: 0x00430D3F
  // FUNCTION: fn_01624
  Iterator end() {
    return Iterator(m_Map1.end());
  }
  // OFFSET: 0x00430F7E
  // FUNCTION: fn_01631
  // OFFSET: 0x00430FCB
  // FUNCTION: fn_01632
  Iterator find(const K1 in_Key1) {
    return Iterator(m_Map1.find(in_Key1));
  }
  // OFFSET: 0x00431018
  // FUNCTION: fn_01633
  // OFFSET: 0x00431089
  // FUNCTION: fn_01634
  Iterator find2(const K2 in_Key2) {
    typename MAP2::iterator itor = m_Map2.find(in_Key2);
    if (itor == m_Map2.end()) {
      return Iterator(m_Map1.end());
    }
    return find(itor->second);
  }
  // OFFSET: 0x004310FA
  // FUNCTION: fn_01635
  // OFFSET: 0x004311AA
  // FUNCTION: fn_01636
  bool insert(const K1 in_Key1, const K2 in_Key2, const T in_Value) {
    std::pair<typename MAP1::iterator, bool> result = m_Map1.insert(std::make_pair(in_Key1, CObject(in_Value, in_Key2)));
    if (!result.second) {
      return false;
    }
    std::pair<typename MAP2::iterator, bool> result2 = m_Map2.insert(std::make_pair(in_Key2, in_Key1));
    if (!result2.second) {
      m_Map1.erase(result.first);
      return false;
    }
    return true;
  }
  // OFFSET: 0x00430D71
  // FUNCTION: fn_01625
  // OFFSET: 0x00430DE8
  // FUNCTION: fn_01626
  Iterator erase(const Iterator in_Itor) {
    typename MAP2::iterator itor2 = m_Map2.find(in_Itor.m_Itor->second.m_Key2);
    if (itor2 != m_Map2.end()) {
      m_Map2.erase(itor2);
    }
    return Iterator(m_Map1.erase(in_Itor.m_Itor));
  }
  // INLINED
  void clear() {
    m_Map1.clear();
    m_Map2.clear();
  }
  // INLINED
  unsigned int size() const {
    return (unsigned int)m_Map1.size();
  }
};
