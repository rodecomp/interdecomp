#pragma once

#include <map>

class CPacketSizeMgr {
public:
  struct Info {
    /* 0000 */ int type;
    /* 0004 */ int size;

    // INLINED
    Info(int in_Type, int in_Size) : type(in_Type), size(in_Size) {
    }
  };

  struct PacketSize {
    /* 0000 */ int size;
    /* 0004 */ int minSize;
    /* 0008 */ int replayFactor;

    // INLINED
    PacketSize(int in_Size, int in_MinSize, int in_ReplayFactor) : size(in_Size), minSize(in_MinSize), replayFactor(in_ReplayFactor) {
    }
  };

  CPacketSizeMgr();
  ~CPacketSizeMgr();

  Info IsFixedPacket(int header);

private:
  void Add(int header, int size, int minSize, int replayFactor);
  void InitPacketLen();
  void InitPacketLenWithClient();
  void InitPacketLenWithClientSecure();

  /* 0000 */ std::map<int, PacketSize> m_packetSizes;
};

static_assert(sizeof(CPacketSizeMgr) == 0x8, "");

extern CPacketSizeMgr g_packetSizeMgr;
