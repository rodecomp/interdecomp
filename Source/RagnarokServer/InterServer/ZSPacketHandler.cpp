#include <windows.h>
#include <cstring>
#include <new>
#include <string>
#include <ctime>
#include <malloc.h>
#include <vector>
#include <list>
#include <utility>
#include <cstdio>
#include <memory>

#include "RagnarokServer/InterServer/AsyncWork/CAsyncWorkMgr.h"
#include "RagnarokServer/InterServer/CClanMgr.h"
#include "RagnarokServer/InterServer/CCommandBroadcaster.h"
#include "RagnarokServer/InterServer/CEntryQueueMgr.h"
#include "RagnarokServer/InterServer/CNpcProvideExpInfoMgr.h"
#include "RagnarokServer/InterServer/PartyAsyncWork/CAsyncWorkUpdatePartyMemberInfo.h"
#include "RagnarokServer/InterServer/PartyMgr.h"
#include "RagnarokServer/InterServer/Ranking/CRankingMgr.h"
#include "RagnarokServer/InterServer/UserMgr.h"
#include "RagnarokServer/NetLib/PacketQueue.h"
#include "RagnarokServer/shared/NCriticalErrorLog.h"
#include "RagnarokServer/shared/N3MessageMgr.h"
#include "RagnarokServer/shared/N3DataTransferMgr.h"
#include "RagnarokServer/InterServer/Instant_Map/InstantMapCreateResult.h"
#include "RagnarokServer/shared/NMemoryHelper.h"
#include "RagnarokServer/InterServer/CIsvrSchedulerIdentity.h"
#include "RagnarokServer/InterServer/MClient.h"
#include "RagnarokServer/InterServer/ServerExpInfoMgr.h"
#include "RagnarokServer/shared/CPacketSizeMgr.h"
#include "RagnarokServer/shared/CServerInfoMgr.h"
#include "RagnarokServer/shared/NOutputTextMgr.h"

#pragma pack(push, 1)
struct PACKET_ZI_ACTOR_INIT {
  /* 0000 */ short header;
  /* 0002 */ char unknown_0002[8];
};

struct PACKET_ZI_CHANGE_EXPOPTION2 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long partyID;
  /* 0006 */ int AID;
  /* 000A */ int expOption;
};

struct PACKET_ZI_CHANGE_GROUP_MASTER {
  /* 0000 */ short header;
  /* 0002 */ unsigned long partyID;
  /* 0006 */ int masterAID;
  /* 000A */ int newMasterAID;
};

struct PACKET_ZI_DELETE_FRIENDS {
  /* 0000 */ short header;
  /* 0002 */ unsigned long AID;
  /* 0006 */ unsigned long friendAID;
  /* 000A */ unsigned long friendGID;
};

struct PACKET_ZI_REQ_DELETE_RELATED_GUILD {
  /* 0000 */ short header;
  /* 0002 */ unsigned long GDID;
  /* 0006 */ unsigned long opponentGDID;
  /* 000A */ int relation;
};

struct PACKET_ZI_EXPEL_GROUP_MEMBER {
  /* 0000 */ short header;
  /* 0002 */ unsigned long AID;
  /* 0006 */ unsigned long partyID;
  /* 000A */ char characterName[24];
};

struct PACKET_ZI_REQ_MAKE_GUILD {
  /* 0000 */ short header;
  /* 0002 */ int GID;
  /* 0006 */ unsigned long AID;
  /* 000A */ unsigned long guildName[6];
};

struct PACKET_ZI_REQ_DISORGANIZE_GUILD {
  /* 0000 */ short header;
  /* 0002 */ unsigned long GDID;
  /* 0006 */ int AID;
  /* 000A */ int GID;
  /* 000E */ char key[40];
};

struct PACKET_ZI_REQ_JOIN_GUILD {
  /* 0000 */ short header;
  /* 0002 */ int AID;
  /* 0006 */ int inviterGID;
  /* 000A */ int inviterAID;
  /* 000E */ unsigned long GID;
};

struct PACKET_ZI_VERSION {
  /* 0000 */ short header;
  /* 0002 */ char version[4];
};

struct PACKET_IZ_BROADCASTING_SPECIAL_ITEM_OBTAIN {
  /* 0000 */ short header;
  /* 0002 */ unsigned short length;
};

struct PACKET_ZI_CHAT_PARTY {
  /* 0000 */ short header;
  /* 0002 */ unsigned short length;
  /* 0004 */ unsigned long AID;
  /* 0008 */ unsigned long partyID;
  /* 000C */ char text[1];
};

struct PACKET_ZI_2F17 {
  /* 0000 */ short header;
  /* 0002 */ int unknown_0002;
  /* 0006 */ int unknown_0006;
};

struct PACKET_ZI_2AE6 {
  /* 0000 */ short header;
  /* 0002 */ int unknown_0002;
  /* 0006 */ char unknown_0006;
};

struct PACKET_ZI_2F19 {
  /* 0000 */ short header;
  /* 0002 */ int unknown_0002;
};

struct PACKET_ZI_INSTANTMAP_ALLOW {
  /* 0000 */ short header;
  /* 0002 */ int why;
  /* 0006 */ char bAllow;
};

struct PACKET_ZI_GROUPINFO_CHANGE {
  /* 0000 */ short header;
  /* 0002 */ unsigned long partyID;
  /* 0006 */ int AID;
  /* 000A */ int expOption;
};

struct PACKET_ZI_GUILD_CHANGEOWNER_AGIT {
  /* 0000 */ short header;
  /* 0002 */ unsigned long oldGDID;
  /* 0006 */ unsigned long newGDID;
  /* 000A */ char mapName[16];
};

struct PACKET_ZI_OTHER_ZONE_PC_SEND_MSG {
  /* 0000 */ short header;
  /* 0002 */ short msg;
  /* 0004 */ unsigned long AID;
};

struct PACKET_ZI_REQ_USER_COUNT {
  /* 0000 */ short header;
  /* 0002 */ int AID;
};

struct PACKET_ZI_SEEK_PARTY {
  /* 0000 */ short header;
  /* 0002 */ char seekInfo[52];
};

struct PACKET_ZI_SERVERSTATE {
  /* 0000 */ short header;
  /* 0002 */ int managerId;
  /* 0006 */ char state[16];
};

struct PACKET_ZI_SERVERSTATE_CHANNELING {
  /* 0000 */ short header;
  /* 0002 */ int managerId;
  /* 0006 */ char state[36];
};

struct PACKET_ZI_SERVERSTATE_HAN_GAME {
  /* 0000 */ short header;
  /* 0002 */ int managerId;
  /* 0006 */ char state[20];
};

struct PACKET_ZI_UPDATE_MAKERRANK {
  /* 0000 */ short header;
  /* 0002 */ short type;
  /* 0004 */ int GID;
  /* 0008 */ int point;
  /* 000C */ char characterName[24];
};

struct PACKET_ZI_FAMILY_END {
  /* 0000 */ short header;
  /* 0002 */ unsigned long GID;
  /* 0006 */ int familyIndex;
  /* 000A */ char characterName[24];
};

struct PACKET_ZI_INSTANTMAP_CREATE_RES {
  /* 0000 */ short header;
  /* 0002 */ unsigned long hRequester;
  /* 0006 */ char mapName[16];
  /* 0016 */ int mapID;
  /* 001A */ unsigned char bSuccess;
};

struct ENTRY_QUEUE_NAME {
  /* 0000 */ char name[24];
};

struct PACKET_ZI_ENTRY_QUEUE_NAME {
  /* 0000 */ short header;
  /* 0002 */ short length;
};

struct PACKET_ZI_INSTANTMAP_ERROR {
  /* 0000 */ short header;
  /* 0002 */ unsigned long hRequester;
  /* 0006 */ int wParam;
  /* 000A */ int lParam;
};

struct PACKET_IZ_USER_COUNT {
  /* 0000 */ short header;
  /* 0002 */ int AID;
  /* 0006 */ int count;
};

struct PACKET_IM_SERVERSTATE {
  /* 0000 */ short header;
  /* 0002 */ char state[16];
};

struct PACKET_IM_SERVERSTATE_CHANNELING {
  /* 0000 */ short header;
  /* 0002 */ char state[36];
};

struct PACKET_IM_SERVERSTATE_HAN_GAME {
  /* 0000 */ short header;
  /* 0002 */ char state[20];
};

struct SERVERSTATE_HAN_GAME_BUFFER {
  /* 0000 */ short header;
  /* 0002 */ int managerId;
  /* 0006 */ char prefix[sizeof(PACKET_ZI_SERVERSTATE_HAN_GAME::state) - sizeof(PACKET_IM_SERVERSTATE_HAN_GAME::header)];
  /* 0018 */ PACKET_IM_SERVERSTATE_HAN_GAME reply;
};

static_assert(sizeof(SERVERSTATE_HAN_GAME_BUFFER) == 0x2E, "");
static_assert(offsetof(SERVERSTATE_HAN_GAME_BUFFER, reply) + offsetof(PACKET_IM_SERVERSTATE_HAN_GAME, state) == sizeof(PACKET_ZI_SERVERSTATE_HAN_GAME), "");

struct PACKET_IZ_FAMILY_END {
  /* 0000 */ short header;
  /* 0002 */ unsigned long AID;
  /* 0006 */ unsigned long GID;
  /* 000A */ int familyIndex;
};

struct PACKET_ZI_DIVORCE {
  /* 0000 */ short header;
  /* 0002 */ unsigned long GID;
  /* 0006 */ char characterName[24];
};

struct PACKET_ZI_EMBLEM_VERSION {
  /* 0000 */ short header;
  /* 0002 */ unsigned long GDID;
  /* 0006 */ int emblemVersion;
  /* 000A */ int AID;
};

struct PACKET_ZI_CALL_REFUSED {
  /* 0000 */ short header;
  /* 0002 */ unsigned long AID;
  /* 0006 */ char characterName[24];
};

struct PACKET_ZI_MEMORIALDUNGEON_COMMAND {
  /* 0000 */ short header;
  /* 0002 */ unsigned long GID;
  /* 0006 */ unsigned long AID;
  /* 000A */ char partyName[24];
  /* 0022 */ int command;
};

struct PACKET_ZI_MEMORIALDUNGEON_OPENSTATE {
  /* 0000 */ short header;
  /* 0002 */ int request;
  /* 0006 */ int requestGID;
  /* 000A */ int requestAID;
};

struct PACKET_IZ_MEMORIALDUNGEON_OPENSTATE {
  /* 0000 */ short header;
  /* 0002 */ unsigned char bOpen;
  /* 0003 */ int toGID;
  /* 0007 */ int toAID;
};

struct PACKET_ZI_ENTRY_QUEUE_RANKING {
  /* 0000 */ short header;
  /* 0002 */ int AID;
  /* 0006 */ int GID;
  /* 000A */ char queueName[24];
};

struct PACKET_ZI_ENTRY_QUEUE_MOVE_ROOM {
  /* 0000 */ short header;
  /* 0002 */ unsigned long AID;
  /* 0006 */ unsigned long GID;
  /* 000A */ char mapName[16];
  /* 001A */ int xPos;
  /* 001E */ int yPos;
};

struct PACKET_ZI_LOBBY_MOVE_ROOM {
  /* 0000 */ short header;
  /* 0002 */ unsigned long AID;
  /* 0006 */ unsigned long GID;
  /* 000A */ char mapName[16];
  /* 001A */ int xPos;
  /* 001E */ int yPos;
};

struct PACKET_ZI_ENTRY_QUEUE_ADMISSION {
  /* 0000 */ short header;
  /* 0002 */ unsigned long AID;
  /* 0006 */ unsigned long GID;
  /* 000A */ char queueName[24];
};

struct PACKET_ZI_ACK_WHISPER02 {
  /* 0000 */ short header;
  /* 0002 */ int senderAID;
  /* 0006 */ char sender[24];
  /* 001E */ int receiverGID;
  /* 0022 */ char result;
};

struct PACKET_IZ_ENTRY_QUEUE_MOVE_ROOM {
  /* 0000 */ short header;
  /* 0002 */ unsigned long GID;
  /* 0006 */ char mapName[16];
  /* 0016 */ int xPos;
  /* 001A */ int yPos;
};

struct PACKET_IZ_ENTRY_QUEUE_ADMISSION {
  /* 0000 */ short header;
  /* 0002 */ unsigned long GID;
  /* 0006 */ char queueName[24];
};

struct PACKET_IZ_ACK_WHISPER02 {
  /* 0000 */ short header;
  /* 0002 */ int senderAID;
  /* 0006 */ int receiverGID;
  /* 000A */ char result;
};

struct PACKET_ZI_MAKE_GROUP {
  /* 0000 */ short header;
  /* 0002 */ unsigned long AID;
  /* 0006 */ int GID;
  /* 000A */ char partyName[24];
  /* 0022 */ unsigned char itemPickupRule;
  /* 0023 */ unsigned char itemDivisionRule;
};

struct PACKET_IZ_ACK_MAKE_GROUP {
  /* 0000 */ short header;
  /* 0002 */ unsigned long AID;
  /* 0006 */ unsigned long partyID;
  /* 000A */ char partyName[24];
  /* 0022 */ unsigned char result;
};

struct PACKET_ZI_MOVE_SERVER {
  /* 0000 */ short header;
  /* 0002 */ unsigned long AID;
  /* 0006 */ unsigned long GID;
  /* 000A */ char characterName[24];
};

struct PACKET_ZI_LOBBY_ADMISSION {
  /* 0000 */ short header;
  /* 0002 */ unsigned long AID;
  /* 0006 */ unsigned long GID;
  /* 000A */ char queueName[24];
  /* 0022 */ char lobbyName[24];
};

struct PACKET_IZ_LOBBY_ADMISSION {
  /* 0000 */ short header;
  /* 0002 */ unsigned long GID;
  /* 0006 */ char queueName[24];
  /* 001E */ char lobbyName[24];
};

struct PACKET_ZI_CLAN_CHAT {
  /* 0000 */ short header;
  /* 0002 */ short length;
  /* 0004 */ int clanID;
  /* 0008 */ int AID;
  /* 000C */ char text[1];
};

struct PACKET_ZI_GROUPINFO_CHANGE_V2 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long partyID;
  /* 0006 */ unsigned long AID;
  /* 000A */ int isFamily;
  /* 000E */ int expOption;
  /* 0012 */ unsigned char itemPickupRule;
  /* 0013 */ unsigned char itemDivisionRule;
};

struct PACKET_ZI_ACK_CHK_PROCESSTIME {
  /* 0000 */ short header;
  /* 0002 */ __time32_t interProcessTime;
  /* 0006 */ __time32_t zoneProcessTime;
};

struct PACKET_ZI_LOBBY_ADMISSION_V2 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long AID;
  /* 0006 */ unsigned long GID;
  /* 000A */ char queueName[24];
  /* 0022 */ char lobbyName[24];
  /* 003A */ unsigned char campCode;
  /* 003B */ short xPos;
  /* 003D */ short yPos;
};

struct PACKET_IZ_LOBBY_ADMISSION_V2 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long GID;
  /* 0006 */ char queueName[24];
  /* 001E */ char lobbyName[24];
  /* 0036 */ unsigned char campCode;
  /* 0037 */ short xPos;
  /* 0039 */ short yPos;
};

struct PACKET_ZI_EXIT {
  /* 0000 */ short header;
  /* 0002 */ unsigned long AID;
  /* 0006 */ unsigned long GID;
  /* 000A */ char characterName[24];
};

struct PACKET_ZI_BUY_BARGAIN_SALE_ITEM {
  /* 0000 */ short header;
  /* 0002 */ unsigned long itemID;
  /* 0006 */ unsigned short count;
};

struct RELAY_BARGAIN_SALE_SOLD {
  /* 0000 */ unsigned long itemID;
  /* 0004 */ unsigned long count;
  /* 0008 */ short tab;
};

struct PACKET_ZI_ENTRY_QUEUE_ADMISSION_REFUSE {
  /* 0000 */ short header;
  /* 0002 */ unsigned long AID;
  /* 0006 */ unsigned long GID;
  /* 000A */ char queueName[24];
};

struct PACKET_IZ_NOTIFY_ENTRY_QUEUE_ADMISSION_REFUSE {
  /* 0000 */ short header;
  /* 0002 */ unsigned long AID;
  /* 0006 */ unsigned long GID;
  /* 000A */ char queueName[24];
};

struct PACKET_ZI_MEMORIALDUNGEON_SUBSCRIPTION {
  /* 0000 */ short header;
  /* 0002 */ char dungeonName[61];
  /* 003F */ char partyName[61];
  /* 007C */ unsigned long partyID;
  /* 0080 */ unsigned long AID;
  /* 0084 */ unsigned long GID;
};

struct PACKET_IZ_MEMORIALDUNGEON_MSG {
  /* 0000 */ short header;
  /* 0002 */ unsigned long GID;
  /* 0006 */ unsigned long AID;
  /* 000A */ int notify;
  /* 000E */ char dungeonName[61];
};

struct PACKET_ZI_MEMORIALDUNGEON_VISA {
  /* 0000 */ short header;
  /* 0002 */ unsigned long GID;
  /* 0006 */ unsigned long AID;
};

struct PACKET_ZI_NOTIFY_ENTRY_QUEUE_RANKING {
  /* 0000 */ short header;
  /* 0002 */ unsigned long AID;
  /* 0006 */ unsigned long GID;
  /* 000A */ char queueName[24];
  /* 0022 */ int ranking;
};

struct PACKET_IZ_NOTIFY_ENTRY_QUEUE_RANKING {
  /* 0000 */ short header;
  /* 0002 */ unsigned long GID;
  /* 0006 */ char queueName[24];
  /* 001E */ int ranking;
};

struct PACKET_ZI_NPC_PROVIDE_EXPINFO {
  /* 0000 */ short header;
  /* 0002 */ int expRate;
  /* 0006 */ int deathRate;
  /* 000A */ int dropRate;
  /* 000E */ unsigned int duration;
};

struct PACKET_ZI_PARTY_JOIN_REQ {
  /* 0000 */ short header;
  /* 0002 */ unsigned long AID;
  /* 0006 */ unsigned long partyID;
  /* 000A */ char characterName[24];
};

struct PACKET_IZ_PARTY_JOIN_REQ {
  /* 0000 */ short header;
  /* 0002 */ unsigned long AID;
  /* 0006 */ unsigned long partyID;
  /* 000A */ char partyName[24];
};

struct PACKET_ZI_PARTY_JOIN_REQ_ACK {
  /* 0000 */ short header;
  /* 0002 */ unsigned long AID;
  /* 0006 */ unsigned long partyID;
  /* 000A */ int answer;
};

struct PACKET_ZI_STATEINFO {
  /* 0000 */ short header;
  /* 0002 */ int usedMemoryKBytes;
  /* 0006 */ int npcCount;
};

struct PACKET_ZI_REQ_ADD_FRIENDS {
  /* 0000 */ short header;
  /* 0002 */ unsigned long AID;
  /* 0006 */ unsigned long GID;
  /* 000A */ char characterName[24];
};

struct PACKET_IZ_REQ_ADD_FRIENDS {
  /* 0000 */ short header;
  /* 0002 */ unsigned long GID;
  /* 0006 */ unsigned long reqAID;
  /* 000A */ unsigned long reqGID;
  /* 000E */ char characterName[24];
};

struct PACKET_ZI_BARGAIN_SALE_ITEM {
  /* 0000 */ short header;
  /* 0002 */ unsigned long itemID;
};

struct PACKET_ZI_ENTRY_QUEUE_DELETE_GID {
  /* 0000 */ short header;
  /* 0002 */ unsigned long GID;
};

struct PACKET_ZI_REQ_USER_CLANINFO {
  /* 0000 */ short header;
  /* 0002 */ unsigned long GID;
};

struct PACKET_ZI_REQ_CLOSE_GUILD_STORAGE {
  /* 0000 */ short header;
  /* 0002 */ unsigned char isTimeOver;
  /* 0003 */ unsigned long GDID;
  /* 0007 */ unsigned long GID;
  /* 000B */ unsigned long zsid;
};

struct PACKET_ZI_REQ_ENTRY_QUEUE_CANCEL {
  /* 0000 */ short header;
  /* 0002 */ unsigned long AID;
  /* 0006 */ unsigned long GID;
  /* 000A */ char queueName[24];
};

struct PACKET_ZI_REQ_OPEN_GUILD_STORAGE {
  /* 0000 */ short header;
  /* 0002 */ unsigned long GDID;
  /* 0006 */ unsigned long GID;
  /* 000A */ unsigned long zsid;
};

struct PACKET_ZI_REQ_GUILDSTORAGE_PERM {
  /* 0000 */ short header;
  /* 0002 */ unsigned long GDID;
  /* 0006 */ unsigned long AID;
  /* 000A */ unsigned long GID;
};

struct PACKET_ZI_REQ_JOIN_GUILD2 {
  /* 0000 */ short header;
  /* 0002 */ unsigned long AID;
  /* 0006 */ unsigned long GID;
  /* 000A */ char characterName[24];
};

struct PACKET_IZ_ACK_REQ_JOIN_GUILD {
  /* 0000 */ short header;
  /* 0002 */ int AID;
  /* 0006 */ unsigned long inviterAID;
  /* 000A */ int GDID;
  /* 000E */ unsigned char result;
};

struct PACKET_ZI_REQ_LEAVE_GROUP {
  /* 0000 */ short header;
  /* 0002 */ unsigned long AID;
  /* 0006 */ unsigned long GID;
};

struct PACKET_ZI_RESULT_ENTRY_QUEUE {
  /* 0000 */ short header;
  /* 0002 */ unsigned long AID;
  /* 0006 */ unsigned long GID;
  /* 000A */ unsigned char result;
  /* 000B */ char queueName[24];
};

struct PACKET_IZ_RESULT_ENTRY_QUEUE {
  /* 0000 */ short header;
  /* 0002 */ unsigned long GID;
  /* 0006 */ unsigned char result;
  /* 0007 */ char queueName[24];
};

struct PACKET_ZI_RESULT_LOBBY_ADMISSION {
  /* 0000 */ short header;
  /* 0002 */ unsigned long AID;
  /* 0006 */ unsigned long GID;
  /* 000A */ unsigned char result;
  /* 000B */ char queueName[24];
  /* 0023 */ char lobbyName[24];
};

struct PACKET_IZ_RESULT_LOBBY_ADMISSION {
  /* 0000 */ short header;
  /* 0002 */ unsigned long GID;
  /* 0006 */ unsigned char result;
  /* 0007 */ char queueName[24];
  /* 001F */ char lobbyName[24];
};

struct PACKET_ZI_MACRO_DETECTOR_IMAGE {
  /* 0000 */ short header;
  /* 0002 */ unsigned long imageID;
};

struct PACKET_IZ_ADD_FRIENDS {
  /* 0000 */ short header;
  /* 0002 */ short result;
  /* 0004 */ unsigned long AID;
  /* 0008 */ unsigned long friendAID;
  /* 000C */ unsigned long friendGID;
  /* 0010 */ char characterName[24];
};

struct PACKET_IZ_PARTY_JOIN_REQ_ACK {
  /* 0000 */ short header;
  /* 0002 */ unsigned long AID;
  /* 0006 */ char characterName[24];
  /* 001E */ int result;
};

struct PACKET_ZI_WHISPER02 {
  /* 0000 */ short header;
  /* 0002 */ unsigned short length;
  /* 0004 */ int senderAID;
  /* 0008 */ int senderGID;
  /* 000C */ char sender[24];
  /* 0024 */ char receiver[24];
  /* 003C */ char senderAccountName[24];
  /* 0054 */ char text[1];
};

struct PACKET_IZ_WHISPER02 {
  /* 0000 */ short header;
  /* 0002 */ unsigned short length;
  /* 0004 */ unsigned long receiverAID;
  /* 0008 */ int senderAID;
  /* 000C */ int senderGID;
  /* 0010 */ char sender[24];
  /* 0028 */ char senderAccountName[24];
  /* 0040 */ char text[1];
};

struct PACKET_ZI_REQ_ENTRY_QUEUE_APPLY {
  /* 0000 */ short header;
  /* 0002 */ unsigned long AID;
  /* 0006 */ unsigned long GID;
  /* 000A */ char queueName[24];
  /* 0022 */ short type;
  /* 0024 */ unsigned long GDID;
};

struct PACKET_IZ_ENTRY_QUEUE_PARTY {
  /* 0000 */ short header;
  /* 0002 */ unsigned short length;
  /* 0004 */ unsigned long AID;
  /* 0008 */ unsigned long GID;
  /* 000C */ char queueName[24];
  /* 0024 */ short entryType;
};

struct PACKET_ZI_ACK_REQ_ADD_FRIENDS {
  /* 0000 */ short header;
  /* 0002 */ unsigned long AID;
  /* 0006 */ unsigned long GID;
  /* 000A */ unsigned long friendAID;
  /* 000E */ unsigned long friendGID;
  /* 0012 */ short result;
};

struct PACKET_ZI_JOIN_GROUP {
  /* 0000 */ short header;
  /* 0002 */ unsigned long AID;
  /* 0006 */ unsigned long partyID;
  /* 000A */ int result;
};

struct PACKET_IZ_ACK_REQ_JOIN_GROUP {
  /* 0000 */ short header;
  /* 0002 */ unsigned long AID;
  /* 0006 */ char characterName[24];
  /* 001E */ unsigned char result;
};

struct PACKET_IZ_REQ_JOIN_GROUP {
  /* 0000 */ short header;
  /* 0002 */ unsigned long AID;
  /* 0006 */ unsigned long partyID;
  /* 000A */ char partyName[24];
};

struct PACKET_ZI_LEVELUP {
  /* 0000 */ short header;
  /* 0002 */ short length;
  /* 0004 */ unsigned long GID;
  /* 0008 */ unsigned long AID;
};

struct PACKET_ZI_LOGON {
  /* 0000 */ short header;
  /* 0002 */ unsigned long AID;
  /* 0006 */ unsigned long GID;
  /* 000A */ int sex;
  /* 000E */ short head;
  /* 0010 */ short headPalette;
  /* 0012 */ short level;
  /* 0014 */ short job;
  /* 0016 */ char accountName[24];
  /* 002E */ char characterName[24];
  /* 0046 */ char mapName[16];
};

struct PACKET_ZI_MAPMOVE {
  /* 0000 */ short header;
  /* 0002 */ unsigned long AID;
  /* 0006 */ char mapName[16];
};

struct PACKET_ZI_MOVE_GID {
  /* 0000 */ short header;
  /* 0002 */ int type;
  /* 0006 */ unsigned long AID;
  /* 000A */ int xPos;
  /* 000E */ int yPos;
  /* 0012 */ char name[24];
  /* 002A */ int targetGID;
};

struct PACKET_ZI_MOVE {
  /* 0000 */ short header;
  /* 0002 */ int type;
  /* 0006 */ unsigned long AID;
  /* 000A */ int xPos;
  /* 000E */ int yPos;
  /* 0012 */ char name[24];
};

struct PACKET_ZI_MOVE_2 {
  /* 0000 */ short header;
  /* 0002 */ int type;
  /* 0006 */ unsigned long AID;
  /* 000A */ int xPos;
  /* 000E */ int yPos;
  /* 0012 */ unsigned long targetAID;
  /* 0016 */ int targetGID;
  /* 001A */ char name[24];
};

struct PACKET_IZ_MOVE {
  /* 0000 */ short header;
  /* 0002 */ int type;
  /* 0006 */ unsigned long AID;
  /* 000A */ unsigned long targetAID;
  /* 000E */ int xPos;
  /* 0012 */ int yPos;
  /* 0016 */ char mapName[16];
  /* 0026 */ char characterName[24];
};

struct PACKET_ZI_BROADCAST {
  /* 0000 */ short header;
  /* 0002 */ unsigned short length;
  /* 0004 */ char text[1];
};

struct PACKET_ZI_ENTRY_QUEUE_ADMISSION_ACCEPT {
  /* 0000 */ short header;
  /* 0002 */ int AID;
  /* 0006 */ int GID;
  /* 000A */ char queueName[24];
  /* 0022 */ char mapName[16];
  /* 0032 */ int xPos;
  /* 0036 */ int yPos;
};

struct PACKET_IZ_NOTIFY_ENTRY_QUEUE_ADMISSION_ACCEPT {
  /* 0000 */ short header;
  /* 0002 */ int AID;
  /* 0006 */ int GID;
  /* 000A */ char queueName[24];
  /* 0022 */ char mapName[16];
  /* 0032 */ int xPos;
  /* 0036 */ int yPos;
};

struct PACKET_IZ_RESULT_ENTRY_QUEUE_ADMISSION_ACCEPT {
  /* 0000 */ short header;
  /* 0002 */ int GID;
  /* 0006 */ unsigned char result;
  /* 0007 */ char queueName[24];
};

struct PACKET_ZI_LOBBY_ADMISSION_ACCEPT {
  /* 0000 */ short header;
  /* 0002 */ int AID;
  /* 0006 */ int GID;
  /* 000A */ char queueName[24];
  /* 0022 */ char lobbyName[24];
  /* 003A */ char mapName[16];
  /* 004A */ int xPos;
  /* 004E */ int yPos;
};

struct PACKET_IZ_NOTIFY_LOBBY_ADMISSION_ACCEPT {
  /* 0000 */ short header;
  /* 0002 */ int AID;
  /* 0006 */ int GID;
  /* 000A */ char queueName[24];
  /* 0022 */ char lobbyName[24];
  /* 003A */ char mapName[16];
  /* 004A */ int xPos;
  /* 004E */ int yPos;
};

struct PACKET_IZ_RESULT_LOBBY_ADMISSION_FAIL {
  /* 0000 */ short header;
  /* 0002 */ int GID;
  /* 0006 */ unsigned char result;
  /* 0007 */ char queueName[24];
  /* 001F */ char lobbyName[24];
};

struct PACKET_ZI_LOBBY_ADMISSION_REFUSE {
  /* 0000 */ short header;
  /* 0002 */ int AID;
  /* 0006 */ int GID;
  /* 000A */ char queueName[24];
  /* 0022 */ char lobbyName[24];
};

struct PACKET_IZ_NOTIFY_LOBBY_ADMISSION_REFUSE {
  /* 0000 */ short header;
  /* 0002 */ int AID;
  /* 0006 */ int GID;
  /* 000A */ char queueName[24];
  /* 0022 */ char lobbyName[24];
};

struct ENTRY_QUEUE_USER {
  /* 0000 */ unsigned long AID;
  /* 0004 */ unsigned long GID;
};

struct PACKET_ZI_INFO_ENTRY_QUEUE_APPLY {
  /* 0000 */ short header;
  /* 0002 */ short length;
  /* 0004 */ unsigned char type;
  /* 0005 */ char queueName[24];
  /* 001D */ int ranking;
  /* 0021 */ ENTRY_QUEUE_USER users[1];
};

struct PACKET_IZ_INFO_ENTRY_QUEUE_APPLY {
  /* 0000 */ short header;
  /* 0002 */ unsigned long GID;
  /* 0006 */ char queueName[24];
  /* 001E */ int ranking;
};

struct PACKET_ZI_JOB_CHANGE {
  /* 0000 */ short header;
  /* 0002 */ int GID;
  /* 0006 */ unsigned long AID;
  /* 000A */ short job;
};

struct PACKET_ZI_MEMORIALDUNGEON_SUBSCRIPTION2 {
  /* 0000 */ short header;
  /* 0002 */ short length;
  /* 0004 */ char partyName[61];
  /* 0041 */ unsigned long partyID;
  /* 0045 */ unsigned long AID;
  /* 0049 */ int GID;
  /* 004D */ char dungeonName[1];
};

struct PACKET_IZ_MEMORIALDUNGEON_MSG2 {
  /* 0000 */ short header;
  /* 0002 */ short length;
  /* 0004 */ int GID;
  /* 0008 */ unsigned long AID;
  /* 000C */ int notify;
};

struct PACKET_IZ_REQ_EDIT_EXP {
  /* 0000 */ short header;
  /* 0002 */ int clientId;
  /* 0006 */ int expRate;
  /* 000A */ int deathRate;
  /* 000E */ int dropRate;
};

struct PACKET_ZI_REQ_JOIN_CLAN {
  /* 0000 */ short header;
  /* 0002 */ unsigned long clanID;
  /* 0006 */ unsigned long AID;
  /* 000A */ unsigned long GID;
};

struct PACKET_ZI_REQ_LEAVE_CLAN {
  /* 0000 */ short header;
  /* 0002 */ unsigned long AID;
  /* 0006 */ unsigned long clanID;
  /* 000A */ unsigned long GID;
};

struct PACKET_ZS_GUILD {
  /* 0000 */ short header;
  /* 0002 */ unsigned long GDID;
};

struct PACKET_ZS_GUILD2 {
  /* 0000 */ short header;
  /* 0002 */ short length;
  /* 0004 */ unsigned long GDID;
};

struct PACKET_ZS_HEADER {
  /* 0000 */ short header;
};
#pragma pack(pop)

class CIGuildInfo {
public:
  /* 0000 */ char hiddenMembers_0000[0x178];
  /* 0178 */ int m_emblemVersion;

  void ChangeGroupMaster(int masterAID, int newMasterAID);
  void SendChat(int AID, int length, char* buffer);
  void SetExpOption(int expOption, char isBroadcast);
  BOOL IsValidLevelRange();
  void SendExpOption(int AID, int expOption);
  BOOL IsMaster(unsigned long GID);
  void GetOnlineMemberList(std::list<std::pair<int, int>>& members);
};

class CIGuildMgr {
  static CIGuildMgr* m_cpSelf;

public:
  /* 0000 */ char hiddenMembers_0000[0x4C];

  // INLINED
  static CIGuildMgr* GetObj() {
    return m_cpSelf;
  }

  CIGuildInfo* SearchGuild(unsigned long GDID);
  void GuildInfoUpdate(unsigned long GDID);
  void ExpelMember(unsigned long AID, unsigned long partyID, char* characterName);
  void MakeGuild(int zsid, unsigned long AID, int GID, unsigned long* guildName);
  void DeleteRelatedGuild(unsigned long GDID, unsigned long opponentGDID, int relation, int isDeletedFromDB);
  void DisorganizeGuild(int zsid, unsigned long GDID, int AID, int GID);
  void RequestJoinGuild(int zsid, int AID, unsigned long GID, int inviterGID, int inviterAID);
  void AllyGuild(int zsid, int GDID, char* packet);
  void HostileGuild(int GDID, char* packet);
  void DispatchPacket(int zsid, short packetType, unsigned long GDID, unsigned short length, char* buffer);
  void ChangeAgitGuild(unsigned long oldGDID, unsigned long newGDID);
};

class CZsvrMgr {
  static CZsvrMgr* m_cpSelf;

public:
  // INLINED
  static CZsvrMgr* GetObj() {
    return m_cpSelf;
  }

  virtual ~CZsvrMgr();

  void SendAll(short length, void* buffer);
  void Send(int zsid, short length, const char* data);
};

class CZServer;

template <class T> class N3SchedulerTask {
public:
  /* 0004 */ int m_ID;
  /* 0008 */ unsigned long m_Time;

  // INLINED
  N3SchedulerTask(const int in_ID, const unsigned long in_Time) : m_ID(in_ID), m_Time(in_Time) {
  }
  // FOLDED: fn_00076
  virtual bool Execute(T* in_pObject) {
    return true;
  }
  // INLINED
  virtual ~N3SchedulerTask() {
  }
};

class CZSScheduler {
public:
  typedef std::shared_ptr<N3SchedulerTask<CZServer>> TASK;

  void Insert(const TASK& in_Task);
};

class CZServer {
public:
  virtual void OnClose();
  virtual void GetType();
  virtual void GetClientType();
  virtual void AddErrorCnt(const char* path, int line, int count, DWORD time);
  virtual void Init();
  virtual void Send(int length, char* data);
  void LeaveMap(std::string mapName);
  int GetZSID();
  void EnterMap(std::string mapName);
  void SendInstantMapResult(unsigned long GID, unsigned char result, std::string queueName);
  // INLINED
  int GetHSID() const {
    return m_hsid;
  }

  /* 0004 */ char hiddenMembers_0004[0x34];
  /* 0038 */ int m_zsid;
  /* 003C */ char hiddenMembers_003C[0x18];
  /* 0054 */ int m_hsid;
  /* 0058 */ CZSScheduler m_scheduler;
  /* 005C */ char hiddenMembers_005C[0x24];
  /* 0080 */ int m_bRefuseCreateInstantMap;
  /* 0084 */ unsigned long m_connectSeq;
};

void SendPacket_IZ_REQ_EDIT_EXP(CZServer* client);

class CMsvrMgr {
  static CMsvrMgr* m_cpSelf;

public:
  // INLINED
  static CMsvrMgr* GetObj() {
    return m_cpSelf;
  }

  void Send(int clientId, short length, void* buffer);
};

class CMemorialDungeonMgr {
  static CMemorialDungeonMgr* m_cpSelf;

public:
  /* 0000 */ char hiddenMembers_0000[5];
  /* 0005 */ unsigned char m_bConfig;

  // INLINED
  static CMemorialDungeonMgr* GetObj() {
    return m_cpSelf;
  }

  void DisconnectZSvr(int zsid);
  void Command(unsigned long partyID, int command);
  void PlayerLeave(unsigned long GID, unsigned long AID, std::string mapName);
  void Subscription(int zsid, unsigned long AID, unsigned long GID, std::string dungeonName, std::string subscriptionPartyName, unsigned long partyID,
                std::string partyName);
  bool Exist(unsigned long partyID);
  void Visa(int GID, unsigned long AID, unsigned long partyID);
  void SendMemorialDungeonList(const int in_ZSID, const unsigned int& in_Time);
  void PlayerEnter(unsigned long partyID, unsigned long GID, unsigned long AID, std::string mapName);
  void PlayerJoin(int zsid, unsigned long GID, unsigned long AID, unsigned long partyID, std::string mapName);
};

class CGuildStorageMgr {
  static CGuildStorageMgr* m_cpSelf;

public:
  // INLINED
  static CGuildStorageMgr* GetObj() {
    return m_cpSelf;
  }

  void PushMessage(unsigned int message, unsigned int param1, unsigned int param2, unsigned int param3, unsigned int param4);
};

// GLOBAL: gl_00144
int g_maxDelayZSID;

// GLOBAL: gl_00145
double g_maxZoneReplyDelay;

// GLOBAL: gl_00146
double g_maxInterReceiveDelay;

// GLOBAL: gl_00133
int g_userCounterEnabled;

std::string GetErrorString(DWORD errorCode);

static_assert(sizeof(PACKET_ZI_REQ_ENTRY_QUEUE_APPLY) == 0x28, "");
static_assert(sizeof(PACKET_IZ_ENTRY_QUEUE_PARTY) == 0x26, "");

template <class HEADER, class ENTRY, int MAX_ENTRIES> class CVariablePacket {
private:
  /* 0000 */ std::vector<unsigned char> m_buffer;

public:
  CVariablePacket();

  // INLINED
  HEADER* GetHeader() {
    return reinterpret_cast<HEADER*>(m_buffer.data());
  }
  // INLINED
  void AddEntry(const ENTRY& entry) {
    const unsigned char* data = reinterpret_cast<const unsigned char*>(&entry);
    m_buffer.insert(m_buffer.end(), data, data + sizeof(ENTRY));
  }
  // INLINED
  size_t GetLength() const {
    return m_buffer.size();
  }
};

class CInstantMapMgr {
  static CInstantMapMgr* m_cpSelf;
public:
  // INLINED
  static CInstantMapMgr* GetObj() {
    return m_cpSelf;
  }
  void SendInstantMapList(const int in_ZSID, const unsigned int& in_CreateIndex);
};

class CMemorialDungeonFileLog {
  static CMemorialDungeonFileLog* m_cpSelf;
public:
  // INLINED
  static CMemorialDungeonFileLog* GetObj() {
    return m_cpSelf;
  }
  void WriteLog(const char* path, int line, int type, unsigned long partyID, const char* format, ...);
};

// GLOBAL: gl_00185
int g_broadcastLog;

namespace {
class lcConnectStep : public N3SchedulerTask<CZServer> {
public:
  /* 000C */ char unknown_000C[4];
  /* 0010 */ int m_unknown0010;
  /* 0014 */ int m_unknown0014;

  // INLINED
  lcConnectStep() : N3SchedulerTask<CZServer>(CIsvrSchedulerIdentity::GetObj()->Get(), timeGetTime()), m_unknown0010(1), m_unknown0014(0) {
  }
};

static_assert(sizeof(lcConnectStep) == 0x18, "");
}

namespace std {
// OFFSET: 0x0040EFAD
// FUNCTION: fn_00650
template <>
template <>
inline void shared_ptr<N3SchedulerTask<CZServer> >::_Setp(lcConnectStep* _Px, false_type) {
  _TRY_BEGIN
  _Set_ptr_rep_and_enable_shared(_Px, new _Ref_count<lcConnectStep>(_Px));
  _CATCH_ALL
  delete _Px;
  _RERAISE;
  _CATCH_END
}
}

class CZSPacketHandler : public CPacketHandler {
public:
  /* 0008 */ CZServer* m_client;
  /* 000C */ unsigned long m_lastRecvTime;
  int DispatchPacket(short header, int length);

  void OnAllyGuild(int length);
  void OnBroadcastPartyBooking(short header, short length);
  void OnChangeExpOption(int length);
  void OnChangeOwnerAgit(int length);
  void OnCloseByReason(DWORD reason);
  void OnOtherZonePCSendMsg(const PACKET_ZI_OTHER_ZONE_PC_SEND_MSG* packet);
  void OnReqHostileGuild(int length);
  void OnReqUserCount(int length);
  void OnSeekParty(int length);
  void OnSeekPartyMember(int length);
  void OnServerState(int length);
  void OnServerStateChanneling(int length);
  void OnServerStateHanGame(int length);
  void OnUpdateMakerRank(int length);
  void OnXX_DISCONNECT(int length);
  void OnZI_FAMILY_END(const PACKET_ZI_FAMILY_END* packet);
  void OnZI_ENTRY_QUEUE_NAME(const PACKET_ZI_ENTRY_QUEUE_NAME* packet);
  void OnZI_INSTANTMAP_CREATE_RES(const PACKET_ZI_INSTANTMAP_CREATE_RES* packet);
  void OnZI_INSTANTMAP_ERROR(const PACKET_ZI_INSTANTMAP_ERROR* packet);
  void OnActorInit(int length);
  void OnChangeExpOption2(int length);
  void OnChangeGroupMaster(int length);
  void OnClose();
  void OnDeleteFriends(int length);
  void OnDeleteRelatedGuild(int length);
  void OnDisconnectAll(int length);
  void OnExpelGroupMember(int length);
  void OnMakeGuild(int length);
  void OnReqDisorganizeGuild(int length);
  void OnReqJoinGuild(int length);
  void OnServerEntry(int length);
  void OnVersion(int length);
  void OnZI_REFINING_BROADCAST(char* packet);
  void OnZI_BROADCASTING_SPECIAL_ITEM_OBTAIN(std::vector<char>& packet);
  void OnZI_CHAT_PARTY(const PACKET_ZI_CHAT_PARTY* packet);
  void RelayToAllZServer(const PACKET_ZI_2F17* packet);
  void RelayToAllZServer(const PACKET_ZI_2AE6* packet);
  void RelayToAllZServer(const PACKET_ZI_2F19* packet);
  void OnZI_INSTANTMAP_ALLOW(const PACKET_ZI_INSTANTMAP_ALLOW* packet);
  void OnZI_MEMORIALDUNGEON_VISA(const PACKET_ZI_MEMORIALDUNGEON_VISA* packet);
  void OnZI_PING(const PACKET_ZI_STATEINFO* packet);
  void OnZI_STATEINFO(const PACKET_ZI_STATEINFO* packet);
  void OnZI_REQ_CLOSE_GUILD_STORAGE(const PACKET_ZI_REQ_CLOSE_GUILD_STORAGE* packet);
  void OnZI_REQ_GUILDSTORAGE_PERM(const PACKET_ZI_REQ_GUILDSTORAGE_PERM* packet);
  void OnZI_REQ_OPEN_GUILD_STORAGE(const PACKET_ZI_REQ_OPEN_GUILD_STORAGE* packet);
  void OnZI_MACRO_DETECTOR_IMAGE(const PACKET_ZI_MACRO_DETECTOR_IMAGE* packet);
  void OnAckChkProcessTime(int length);
  void OnDivorce(int length);
  void OnEmblemVersion();
  void OnExit(int length);
  void OnGroupInfoChangeV2(int length);
  void OnMakeGroup2(int length);
  void OnServerMove(int length);
  void OnZI_ACK_WHISPER02(const PACKET_ZI_ACK_WHISPER02* packet);
  void OnZI_CALL_REFUSED(const PACKET_ZI_CALL_REFUSED* packet);
  void OnZI_BUY_BARGAIN_SALE_ITEM(PACKET_ZI_BUY_BARGAIN_SALE_ITEM packet);
  void OnZI_CLAN_CHAT(int length);
  void OnZI_ENTRY_QUEUE_ADMISSION(const PACKET_ZI_ENTRY_QUEUE_ADMISSION* packet);
  void OnZI_ENTRY_QUEUE_ADMISSION_REFUSE(const PACKET_ZI_ENTRY_QUEUE_ADMISSION_REFUSE* packet);
  void OnZI_ENTRY_QUEUE_MOVE_ROOM(const PACKET_ZI_ENTRY_QUEUE_MOVE_ROOM* packet);
  void OnZI_ENTRY_QUEUE_RANKING(const PACKET_ZI_ENTRY_QUEUE_RANKING* packet);
  void OnZI_LOBBY_ADMISSION(const PACKET_ZI_LOBBY_ADMISSION* packet);
  void OnZI_LOBBY_ADMISSION_V2(const PACKET_ZI_LOBBY_ADMISSION_V2* packet);
  void OnZI_LOBBY_MOVE_ROOM(const PACKET_ZI_LOBBY_MOVE_ROOM* packet);
  void OnZI_MEMORIALDUNGEON_COMMAND(const PACKET_ZI_MEMORIALDUNGEON_COMMAND* packet);
  void OnZI_MEMORIALDUNGEON_OPENSTATE(const PACKET_ZI_MEMORIALDUNGEON_OPENSTATE* packet);
  void OnZI_REQ_ENTRY_QUEUE_APPLY(const PACKET_ZI_REQ_ENTRY_QUEUE_APPLY* packet);
  void OnZI_WHISPER02(const PACKET_ZI_WHISPER02* packet);
  void OnZI_MEMORIALDUNGEON_SUBSCRIPTION(PACKET_ZI_MEMORIALDUNGEON_SUBSCRIPTION* packet);
  void OnZI_NOTIFY_ENTRY_QUEUE_RANKING(const PACKET_ZI_NOTIFY_ENTRY_QUEUE_RANKING* packet);
  void OnZI_NPC_PROVIDE_EXPINFO(const PACKET_ZI_NPC_PROVIDE_EXPINFO* packet);
  void OnZI_PARTY_JOIN_REQ(const PACKET_ZI_PARTY_JOIN_REQ* packet);
  void OnZI_PARTY_JOIN_REQ_ACK(const PACKET_ZI_PARTY_JOIN_REQ_ACK* packet);
  void OnZI_REQ_ADD_FRIENDS(const PACKET_ZI_REQ_ADD_FRIENDS* packet);
  void OnZI_BARGAIN_SALE_ITEM_INSERT(const PACKET_ZI_BARGAIN_SALE_ITEM* packet);
  void OnZI_REQ_ENTRY_QUEUE_CANCEL(const PACKET_ZI_REQ_ENTRY_QUEUE_CANCEL* packet);
  void OnZI_REQ_JOIN_GUILD2(const PACKET_ZI_REQ_JOIN_GUILD2* packet);
  void OnZI_REQ_LEAVE_GROUP(const PACKET_ZI_REQ_LEAVE_GROUP* packet);
  void OnZI_BARGAIN_SALE_ITEM_END(const PACKET_ZI_BARGAIN_SALE_ITEM* packet);
  void OnZI_RESULT_ENTRY_QUEUE_ADMISSION_ACCEPT(const PACKET_ZI_RESULT_ENTRY_QUEUE* packet);
  void OnZI_RESULT_ENTRY_QUEUE_ADMISSION_REFUSE(const PACKET_ZI_RESULT_ENTRY_QUEUE* packet);
  void OnZI_RESULT_ENTRY_QUEUE_APPLY(const PACKET_ZI_RESULT_ENTRY_QUEUE* packet);
  void OnZI_RESULT_ENTRY_QUEUE_CANCEL(const PACKET_ZI_RESULT_ENTRY_QUEUE* packet);
  void OnZI_RESULT_LOBBY_ADMISSION_ACCEPT(const PACKET_ZI_RESULT_LOBBY_ADMISSION* packet);
  void OnZI_RESULT_LOBBY_ADMISSION_REFUSE(const PACKET_ZI_RESULT_LOBBY_ADMISSION* packet);
  void OnAckReqAddFriends(int length);
  void OnJoinGroup(int length);
  void OnLevelUp(int length);
  void OnLogon(int length);
  void OnMapMove(int length);
  int OnProcess();
  void OnReqJoinGroup(int length);
  void OnUserMoveGID(int length);
  void OnUserMove(int length);
  void OnUserMove2(int length);
  void OnXX_CONNECT(int length);
  void OnZI_BROADCAST(const PACKET_ZI_BROADCAST* packet);
  void OnZI_ENTRY_QUEUE_ADMISSION_ACCEPT(const PACKET_ZI_ENTRY_QUEUE_ADMISSION_ACCEPT* packet);
  void OnZI_INFO_ENTRY_QUEUE_APPLY(const PACKET_ZI_INFO_ENTRY_QUEUE_APPLY* packet);
  void OnZI_JOB_CHANGE(const PACKET_ZI_JOB_CHANGE* packet);
  void OnZI_LOBBY_ADMISSION_ACCEPT(const PACKET_ZI_LOBBY_ADMISSION_ACCEPT* packet);
  void OnZI_LOBBY_ADMISSION_REFUSE(const PACKET_ZI_LOBBY_ADMISSION_REFUSE* packet);
  void OnZI_MEMORIALDUNGEON_SUBSCRIPTION2(int length);
  void SetMyOwner(CZServer* client);
};

// OFFSET: 0x00415023
// FUNCTION: fn_00784
static void SendPacket_IZ_ADD_FRIENDS(int zsid, short result, unsigned long AID, unsigned long friendAID, unsigned long friendGID, const char* characterName) {
  PACKET_IZ_ADD_FRIENDS sendPacket = {};
  sendPacket.header = 0x299C;
  sendPacket.result = result;
  sendPacket.AID = AID;
  sendPacket.friendAID = friendAID;
  sendPacket.friendGID = friendGID;
  memcpy_s(sendPacket.characterName, sizeof(sendPacket.characterName), characterName, sizeof(sendPacket.characterName));
  CZsvrMgr::GetObj()->Send(zsid, sizeof(sendPacket), reinterpret_cast<const char*>(&sendPacket));
}

// OFFSET: 0x0041509C
// FUNCTION: fn_00785
void SendPacket_IZ_REQ_EDIT_EXP(CZServer* client) {
  PACKET_IZ_REQ_EDIT_EXP sendPacket = {};
  sendPacket.header = 0x2A3F;
  sendPacket.clientId = g_mClient.GetClientID();
  std::tuple<int, int, int> total = CNpcProvideExpInfoMgr::GetObj()->GetTotal();
  sendPacket.expRate = CServerExpInfoMgr::GetObj()->m_expFactor.m_rate * 1000 + std::get<0>(total);
  sendPacket.deathRate = CServerExpInfoMgr::GetObj()->m_deathFactor.m_rate * 1000 + std::get<1>(total);
  sendPacket.dropRate = CServerExpInfoMgr::GetObj()->m_dropFactor.m_rate * 1000 + std::get<2>(total);
  client->Send(sizeof(sendPacket), reinterpret_cast<char*>(&sendPacket));
}

// OFFSET: 0x00415129
// FUNCTION: fn_00786
static void SendPacket_IZ_PARTY_JOIN_REQ_ACK(int zsid, const char* characterName, unsigned long AID, int result) {
  PACKET_IZ_PARTY_JOIN_REQ_ACK sendPacket = {};
  sendPacket.header = 0x29CD;
  strncpy(sendPacket.characterName, characterName, sizeof(sendPacket.characterName));
  sendPacket.AID = AID;
  sendPacket.result = result;
  CZsvrMgr::GetObj()->Send(zsid, sizeof(sendPacket), reinterpret_cast<const char*>(&sendPacket));
}

// OFFSET: 0x00415197
// FUNCTION: fn_00787
void CZSPacketHandler::SetMyOwner(CZServer* client) {
  m_client = client;
}

// OFFSET: 0x004151A4
// FUNCTION: fn_00788
std::tuple<bool, MakerRankInfo, MakerRankInfo> MakerRankList::UpdateTopRanker(const MakerRankInfo& in_Info) {
  MakerRankInfo oldTop = !m_Infos.empty() ? m_Infos.front() : MakerRankInfo(0, "", 0);
  std::list<MakerRankInfo>::iterator iter = std::find(m_Infos.begin(), m_Infos.end(), in_Info);
  if (iter != m_Infos.end())
    iter->point = in_Info.point;
  else
    m_Infos.push_back(in_Info);
  m_Infos.sort();
  MakerRankInfo newTop = m_Infos.front();
  if (oldTop.charId != newTop.charId) {
    return std::tuple<bool, MakerRankInfo, MakerRankInfo>(true, oldTop, newTop);
  }
  return std::tuple<bool, MakerRankInfo, MakerRankInfo>(false, MakerRankInfo(0, "", 0), MakerRankInfo(0, "", 0));
}

// OFFSET: 0x00415402
// FUNCTION: fn_00789
void CRankingMgr::Update(const int in_Type, const MakerRankInfo& in_Info) {
  std::map<int, MakerRankList>::iterator iter = m_RankLists.find(in_Type);
  if (iter != m_RankLists.end()) {
    std::tuple<bool, MakerRankInfo, MakerRankInfo> result = iter->second.UpdateTopRanker(in_Info);
    SendRankList(in_Type);
    bool isChanged = std::get<0>(result);
    MakerRankInfo oldTop = std::get<1>(result);
    MakerRankInfo newTop = std::get<2>(result);
    if (isChanged == true) {
      ResetEffectHighRanker(oldTop);
      SetEffectHighRanker(in_Type, newTop);
    }
  }
}

// OFFSET: 0x0040F1C0
// FUNCTION: fn_00657
// OFFSET: 0x0040F1FF
// FUNCTION: fn_00658
template <class HEADER, class ENTRY, int MAX_ENTRIES> CVariablePacket<HEADER, ENTRY, MAX_ENTRIES>::CVariablePacket() : m_buffer(sizeof(HEADER)) {
  m_buffer.reserve(sizeof(HEADER) + sizeof(ENTRY) * MAX_ENTRIES);
}

// OFFSET: 0x0040F3D7
// FUNCTION: fn_00665
CInstantMapCreateResult::CInstantMapCreateResult(std::string in_MapName, int in_MapID, unsigned char in_bSuccess)
    : m_MapName(in_MapName), m_MapID(in_MapID), m_bSuccess(in_bSuccess) {
}

// OFFSET: 0x00410FA8
// FUNCTION: fn_00684
void CZSPacketHandler::OnActorInit(int length) {
  PACKET_ZI_ACTOR_INIT packet;
  m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
}

// OFFSET: 0x004110A4
// FUNCTION: fn_00687
void CZSPacketHandler::OnChangeExpOption2(int length) {
  PACKET_ZI_CHANGE_EXPOPTION2 packet;
  m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
  CParty* party = g_partyMgr.SearchParty(packet.partyID);
  if (party != NULL) {
    party->SetExpOption(packet.expOption, 1);
  }
}

// OFFSET: 0x004110ED
// FUNCTION: fn_00688
void CZSPacketHandler::OnChangeExpOption(int length) {
  PACKET_ZI_GROUPINFO_CHANGE packet;
  m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
  CParty* party = g_partyMgr.SearchParty(packet.partyID);
  if (party != NULL) {
    if (packet.expOption == 1) {
      if (party->IsValidLevelRange() == FALSE) {
        party->SendExpOption(packet.AID, 2);
      } else {
        party->SetExpOption(packet.expOption, 1);
      }
    } else {
      party->SetExpOption(packet.expOption, 1);
    }
  }
}

// OFFSET: 0x00411157
// FUNCTION: fn_00689
void CZSPacketHandler::OnChangeGroupMaster(int length) {
  PACKET_ZI_CHANGE_GROUP_MASTER packet;
  m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
  CParty* party = g_partyMgr.SearchParty(packet.partyID);
  if (party != NULL) {
    party->ChangeGroupMaster(packet.masterAID, packet.newMasterAID);
  }
}

// OFFSET: 0x00411279
// FUNCTION: fn_00692
void CZSPacketHandler::OnClose() {
  PACKET_ZS_HEADER packet;
  packet.header = 0x29C9;
  m_recvQueue->resetANDinsert(sizeof(packet), reinterpret_cast<const char*>(&packet));
}

// OFFSET: 0x00411296
// FUNCTION: fn_00693
void CZSPacketHandler::OnDeleteFriends(int length) {
  PACKET_ZI_DELETE_FRIENDS packet;
  m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
  g_userMgr.DeleteFriend(packet.AID, packet.friendAID, packet.friendGID);
}

// OFFSET: 0x004112D5
// FUNCTION: fn_00694
void CZSPacketHandler::OnDeleteRelatedGuild(int length) {
  PACKET_ZI_REQ_DELETE_RELATED_GUILD packet;
  m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
  CIGuildMgr::GetObj()->DeleteRelatedGuild(packet.GDID, packet.opponentGDID, packet.relation, 0);
}

// OFFSET: 0x00411317
// FUNCTION: fn_00695
void CZSPacketHandler::OnDisconnectAll(int length) {
  PACKET_ZS_HEADER packet;
  m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
  PACKET_ZS_HEADER sendPacket = packet;
  sendPacket.header = 0x292F;
  CZsvrMgr::GetObj()->SendAll(sizeof(sendPacket), &sendPacket);
}

// OFFSET: 0x00411516
// FUNCTION: fn_00699
void CZSPacketHandler::OnExpelGroupMember(int length) {
  PACKET_ZI_EXPEL_GROUP_MEMBER packet;
  m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
  g_partyMgr.ExpelMember(packet.AID, packet.partyID, packet.characterName);
}

// OFFSET: 0x004119FC
// FUNCTION: fn_00705
void CZSPacketHandler::OnMakeGuild(int length) {
  PACKET_ZI_REQ_MAKE_GUILD packet;
  m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
  CIGuildMgr::GetObj()->MakeGuild(m_client->m_zsid, packet.AID, packet.GID, packet.guildName);
}

// OFFSET: 0x00411D32
// FUNCTION: fn_00709
void CZSPacketHandler::OnReqDisorganizeGuild(int length) {
  PACKET_ZI_REQ_DISORGANIZE_GUILD packet;
  m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
  CIGuildMgr::GetObj()->DisorganizeGuild(m_client->m_zsid, packet.GDID, packet.AID, packet.GID);
}

// OFFSET: 0x00411ED6
// FUNCTION: fn_00712
void CZSPacketHandler::OnReqJoinGuild(int length) {
  PACKET_ZI_REQ_JOIN_GUILD packet;
  m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
  CIGuildMgr::GetObj()->RequestJoinGuild(m_client->m_zsid, packet.AID, packet.GID, packet.inviterGID, packet.inviterAID);
}

// OFFSET: 0x00412078
// FUNCTION: fn_00716
void CZSPacketHandler::OnServerEntry(int length) {
  struct Packet {
    int unknown_0000;
    int unknown_0004;
  } packet;
  m_recvQueue->GetData(length, reinterpret_cast<char*>(&packet));
}

// OFFSET: 0x00412769
// FUNCTION: fn_00725
void CZSPacketHandler::OnVersion(int length) {
  struct Packet {
    int unknown_0000;
    int unknown_0004;
  } packet;
  m_recvQueue->GetData(6, reinterpret_cast<char*>(&packet));
  NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\zspackethandler.cpp", 1673,
                                        "ZoneProcess Connected:%d", m_client->m_zsid);
}

// OFFSET: 0x004127A7
// FUNCTION: fn_00726
void CZSPacketHandler::OnZI_REFINING_BROADCAST(char* packet) {
  *reinterpret_cast<short*>(packet) = 0x2F0A;
  CZsvrMgr::GetObj()->SendAll(0x20, packet);
}

// OFFSET: 0x00412C8B
// FUNCTION: fn_00734
void CZSPacketHandler::OnZI_CHAT_PARTY(const PACKET_ZI_CHAT_PARTY* packet) {
  const int textLength = packet->length - offsetof(PACKET_ZI_CHAT_PARTY, text);
  CParty* party = g_partyMgr.SearchParty(packet->partyID);
  if (party != NULL) {
    party->SendChat(packet->AID, textLength, packet->text);
  }
}

// OFFSET: 0x00412CC0
// FUNCTION: fn_00735
void CZSPacketHandler::RelayToAllZServer(const PACKET_ZI_2F17* packet) {
  PACKET_ZI_2F17 sendPacket;
  sendPacket.header = 0x2F18;
  sendPacket.unknown_0002 = packet->unknown_0002;
  sendPacket.unknown_0006 = packet->unknown_0006;
  CZsvrMgr::GetObj()->SendAll(sizeof(sendPacket), &sendPacket);
}

// OFFSET: 0x00412D07
// FUNCTION: fn_00736
void CZSPacketHandler::RelayToAllZServer(const PACKET_ZI_2AE6* packet) {
  PACKET_ZI_2AE6 sendPacket;
  sendPacket.header = 0x2AE7;
  sendPacket.unknown_0002 = packet->unknown_0002;
  sendPacket.unknown_0006 = packet->unknown_0006;
  CZsvrMgr::GetObj()->SendAll(sizeof(sendPacket), &sendPacket);
}

// OFFSET: 0x00412D39
// FUNCTION: fn_00737
void CZSPacketHandler::RelayToAllZServer(const PACKET_ZI_2F19* packet) {
  PACKET_ZI_2F19 sendPacket;
  sendPacket.header = 0x2F1A;
  sendPacket.unknown_0002 = packet->unknown_0002;
  CZsvrMgr::GetObj()->SendAll(sizeof(sendPacket), &sendPacket);
}

// OFFSET: 0x00410FD4
// FUNCTION: fn_00685
void CZSPacketHandler::OnAllyGuild(int length) {
  char packet[0xC00];
  m_recvQueue->GetData(length, packet);
  CIGuildMgr::GetObj()->AllyGuild(m_client->m_zsid, *reinterpret_cast<int*>(packet + 2), packet);
}

// OFFSET: 0x00411029
// FUNCTION: fn_00686
void CZSPacketHandler::OnBroadcastPartyBooking(short header, short length) {
  char packet[0x100];
  memset(packet, 0, sizeof(packet));
  m_recvQueue->GetData(length, packet);
  memcpy(packet, &header, sizeof(header));
  CZsvrMgr::GetObj()->SendAll(length, packet);
}

// OFFSET: 0x004111A1
// FUNCTION: fn_00690
void CZSPacketHandler::OnChangeOwnerAgit(int length) {
  PACKET_ZI_GUILD_CHANGEOWNER_AGIT packet;
  m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
  CIGuildMgr::GetObj()->ChangeAgitGuild(packet.oldGDID, packet.newGDID);
  PACKET_ZI_GUILD_CHANGEOWNER_AGIT sendPacket;
  sendPacket.header = 0x298D;
  sendPacket.oldGDID = packet.oldGDID;
  sendPacket.newGDID = packet.newGDID;
  memcpy(sendPacket.mapName, packet.mapName, 16);
  CZsvrMgr::GetObj()->SendAll(sizeof(sendPacket), &sendPacket);
}

// OFFSET: 0x00411216
// FUNCTION: fn_00691
void CZSPacketHandler::OnCloseByReason(DWORD reason) {
  NCriticalErrorLog::GetObj()->WriteFmtAlways("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\zspackethandler.cpp", 129,
                                              "StreamObject Close : %d : %s", reason, GetErrorString(reason).c_str());
  OnClose();
}

// OFFSET: 0x00411B5B
// FUNCTION: fn_00707
void CZSPacketHandler::OnOtherZonePCSendMsg(const PACKET_ZI_OTHER_ZONE_PC_SEND_MSG* packet) {
  if (packet->AID != 0) {
    int zsid = g_userMgr.SearchZoneServerID(packet->AID);
    if (zsid != 0) {
      PACKET_ZI_OTHER_ZONE_PC_SEND_MSG sendPacket;
      sendPacket.header = 0x2A95;
      sendPacket.msg = packet->msg;
      sendPacket.AID = packet->AID;
      CZsvrMgr::GetObj()->Send(zsid, sizeof(sendPacket), reinterpret_cast<const char*>(&sendPacket));
    }
  }
}

// OFFSET: 0x00411D7C
// FUNCTION: fn_00710
void CZSPacketHandler::OnReqHostileGuild(int length) {
  char packet[0xD8];
  m_recvQueue->GetData(length, packet);
  CIGuildMgr::GetObj()->HostileGuild(*reinterpret_cast<int*>(packet + 2), packet);
}

// OFFSET: 0x00411F23
// FUNCTION: fn_00713
void CZSPacketHandler::OnReqUserCount(int length) {
  PACKET_ZI_REQ_USER_COUNT packet;
  m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
  if (g_userCounterEnabled == 1) {
    PACKET_IZ_USER_COUNT sendPacket;
    sendPacket.header = 0x291D;
    sendPacket.AID = packet.AID;
    sendPacket.count = g_userMgr.GetUserCount();
    m_client->Send(sizeof(sendPacket), reinterpret_cast<char*>(&sendPacket));
  }
}

// OFFSET: 0x00411F86
// FUNCTION: fn_00714
void CZSPacketHandler::OnSeekParty(int length) {
  PACKET_ZI_SEEK_PARTY packet;
  m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
  PACKET_ZI_SEEK_PARTY sendPacket;
  sendPacket.header = 0x29EF;
  memcpy(sendPacket.seekInfo, packet.seekInfo, 24);
  *reinterpret_cast<int*>(sendPacket.seekInfo + 24) = *reinterpret_cast<int*>(packet.seekInfo + 24);
  *reinterpret_cast<int*>(sendPacket.seekInfo + 28) = *reinterpret_cast<int*>(packet.seekInfo + 28);
  memcpy(sendPacket.seekInfo + 32, packet.seekInfo + 32, 16);
  *reinterpret_cast<int*>(sendPacket.seekInfo + 48) = *reinterpret_cast<int*>(packet.seekInfo + 48);
  CZsvrMgr::GetObj()->SendAll(sizeof(sendPacket), &sendPacket);
}

// OFFSET: 0x00411FFF
// FUNCTION: fn_00715
void CZSPacketHandler::OnSeekPartyMember(int length) {
  PACKET_ZI_SEEK_PARTY packet;
  m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
  PACKET_ZI_SEEK_PARTY sendPacket;
  sendPacket.header = 0x29F1;
  memcpy(sendPacket.seekInfo, packet.seekInfo, 24);
  *reinterpret_cast<int*>(sendPacket.seekInfo + 24) = *reinterpret_cast<int*>(packet.seekInfo + 24);
  *reinterpret_cast<int*>(sendPacket.seekInfo + 28) = *reinterpret_cast<int*>(packet.seekInfo + 28);
  memcpy(sendPacket.seekInfo + 32, packet.seekInfo + 32, 16);
  *reinterpret_cast<int*>(sendPacket.seekInfo + 48) = *reinterpret_cast<int*>(packet.seekInfo + 48);
  CZsvrMgr::GetObj()->SendAll(sizeof(sendPacket), &sendPacket);
}

// OFFSET: 0x0041212E
// FUNCTION: fn_00718
void CZSPacketHandler::OnServerState(int length) {
  PACKET_ZI_SERVERSTATE packet = {};
  m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
  PACKET_IM_SERVERSTATE sendPacket;
  SecureZeroMemory(&sendPacket, sizeof(sendPacket));
  memcpy(sendPacket.state, packet.state, 16);
  sendPacket.header = 0x2AFE;
  CMsvrMgr::GetObj()->Send(packet.managerId, sizeof(sendPacket), &sendPacket);
}

// OFFSET: 0x00412201
// FUNCTION: fn_00720
void CZSPacketHandler::OnServerStateHanGame(int length) {
  SERVERSTATE_HAN_GAME_BUFFER buffer;
  char* data = reinterpret_cast<char*>(&buffer);
  m_recvQueue->GetData(sizeof(PACKET_ZI_SERVERSTATE_HAN_GAME), data);
  memcpy(buffer.reply.state, data + offsetof(PACKET_ZI_SERVERSTATE_HAN_GAME, state), sizeof(buffer.reply.state));
  buffer.reply.header = 0x2B07;
  CMsvrMgr::GetObj()->Send(buffer.managerId, sizeof(buffer.reply), &buffer.reply);
}

// OFFSET: 0x004126FC
// FUNCTION: fn_00724
void CZSPacketHandler::OnUpdateMakerRank(int length) {
  PACKET_ZI_UPDATE_MAKERRANK packet;
  m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
  CRankingMgr::GetObj()->Update(packet.type, MakerRankInfo(packet.GID, packet.characterName, packet.point));
}

// OFFSET: 0x004121A6
// FUNCTION: fn_00719
void CZSPacketHandler::OnServerStateChanneling(int length) {
  PACKET_ZI_SERVERSTATE_CHANNELING packet;
  m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
  PACKET_IM_SERVERSTATE_CHANNELING sendPacket;
  sendPacket.header = 0x2B08;
  memcpy(sendPacket.state, packet.state, 36);
  CMsvrMgr::GetObj()->Send(packet.managerId, sizeof(sendPacket), &sendPacket);
}

// OFFSET: 0x00412912
// FUNCTION: fn_00728
void CZSPacketHandler::OnXX_DISCONNECT(int length) {
  CEntryQueueMgr::GetObj()->RemoveZoneServer(m_client->m_zsid);
  CMemorialDungeonMgr::GetObj()->DisconnectZSvr(m_client->m_zsid);
  m_client->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\zspackethandler.cpp", 3382, 4, timeGetTime());
  NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\zspackethandler.cpp", 3384,
                                        "\xc1\xa4\xbb\xf3\xc1\xbe\xb7\xe1 : %d", m_client->m_zsid);
}

// OFFSET: 0x00412E04
// FUNCTION: fn_00739
void CZSPacketHandler::OnZI_FAMILY_END(const PACKET_ZI_FAMILY_END* packet) {
  CUserData* user = g_userMgr.SearchUserByName(packet->characterName, packet->GID);
  if (user != NULL) {
    PACKET_IZ_FAMILY_END sendPacket;
    sendPacket.header = 0x2EFB;
    sendPacket.AID = user->m_AID;
    sendPacket.GID = user->m_GID;
    sendPacket.familyIndex = packet->familyIndex;
    CZsvrMgr::GetObj()->Send(user->m_zoneServerID, sizeof(sendPacket), reinterpret_cast<const char*>(&sendPacket));
  }
}

// OFFSET: 0x00413149
// FUNCTION: fn_00744
void CZSPacketHandler::OnZI_ENTRY_QUEUE_NAME(const PACKET_ZI_ENTRY_QUEUE_NAME* packet) {
  const int size = packet->length - static_cast<int>(sizeof(PACKET_ZI_ENTRY_QUEUE_NAME));
  const int count = size / static_cast<int>(sizeof(ENTRY_QUEUE_NAME));
  if (size % static_cast<int>(sizeof(ENTRY_QUEUE_NAME)) != 0) {
    return;
  }

  const ENTRY_QUEUE_NAME* queues = reinterpret_cast<const ENTRY_QUEUE_NAME*>(packet + 1);
  for (int i = 0; i < count; ++i) {
    CEntryQueueMgr::GetObj()->InsertQueue(queues[i].name, m_client->GetZSID());
  }
}

// OFFSET: 0x0041334D
// FUNCTION: fn_00748
void CZSPacketHandler::OnZI_INSTANTMAP_CREATE_RES(const PACKET_ZI_INSTANTMAP_CREATE_RES* packet) {
  CInstantMapCreateResult* result = new (std::nothrow) CInstantMapCreateResult(std::string(packet->mapName), packet->mapID, packet->bSuccess);
  if (result != NULL) {
    N3MessageMgr::GetObj()->Post(packet->hRequester, 0x90004, reinterpret_cast<unsigned int>(result), 0);
  }
}

// OFFSET: 0x004133C9
// FUNCTION: fn_00749
void CZSPacketHandler::OnZI_INSTANTMAP_ERROR(const PACKET_ZI_INSTANTMAP_ERROR* packet) {
  N3MessageMgr::GetObj()->Post(packet->hRequester, 0x90005, packet->wParam, packet->lParam);
  NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\zspackethandler.cpp", 3347,
                                        "\xc0\xce\xbd\xba\xc5\xcf\xc6\xae\xb8\xca: \xc1\xb8\xbc\xad\xb9\xf6(%d)\xbf\xa1\xbc\xad \xbf\xc0\xb7\xf9\xb8\xa6 \xb3\xd1\xb0\xdc\xc1\xd6\xbe\xfa\xb4\xd9.",
                                        m_client->GetZSID());
}

// OFFSET: 0x004113D4
// FUNCTION: fn_00697
void CZSPacketHandler::OnEmblemVersion() {
  PACKET_ZI_EMBLEM_VERSION packet = {};
  m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
  CIGuildInfo* guild = CIGuildMgr::GetObj()->SearchGuild(packet.GDID);
  if (guild != NULL) {
    guild->m_emblemVersion = packet.emblemVersion;
    CIGuildMgr::GetObj()->GuildInfoUpdate(packet.GDID);
    PACKET_ZI_EMBLEM_VERSION sendPacket;
    sendPacket.header = 0x2F32;
    sendPacket.GDID = packet.GDID;
    sendPacket.emblemVersion = packet.emblemVersion;
    sendPacket.AID = packet.AID;
    CZsvrMgr::GetObj()->SendAll(sizeof(sendPacket), &sendPacket);
  }
}

// OFFSET: 0x00412A0F
// FUNCTION: fn_00730
void CZSPacketHandler::OnZI_CALL_REFUSED(const PACKET_ZI_CALL_REFUSED* packet) {
  int zsid = g_userMgr.SearchZoneServerID(packet->AID);
  if (zsid != 0) {
    PACKET_ZI_CALL_REFUSED sendPacket = {};
    sendPacket.header = 0x2EFD;
    sendPacket.AID = packet->AID;
    memcpy_s(sendPacket.characterName, 24, packet->characterName, 24);
    CZsvrMgr::GetObj()->Send(zsid, sizeof(sendPacket), reinterpret_cast<const char*>(&sendPacket));
  }
}

// OFFSET: 0x00413901
// FUNCTION: fn_00756
void CZSPacketHandler::OnZI_MEMORIALDUNGEON_COMMAND(const PACKET_ZI_MEMORIALDUNGEON_COMMAND* packet) {
  if (packet->command == 2) {
    CParty* party = g_partyMgr.SearchPartyByName(packet->partyName);
    if (party == NULL) {
      return;
    }
    CMemorialDungeonMgr::GetObj()->Command(party->GetPartyID(), packet->command);
  } else {
    CUserData* user = g_userMgr.SearchUser(packet->AID, packet->GID);
    if (user == NULL) {
      return;
    }
    CParty* party = g_partyMgr.SearchParty(user->m_groupID);
    if (party == NULL) {
      return;
    }
    CMemorialDungeonMgr::GetObj()->Command(user->m_groupID, packet->command);
  }
}

// OFFSET: 0x004130BB
// FUNCTION: fn_00743
void CZSPacketHandler::OnZI_ENTRY_QUEUE_MOVE_ROOM(const PACKET_ZI_ENTRY_QUEUE_MOVE_ROOM* packet) {
  int zsid = g_userMgr.SearchZoneServerID(packet->GID, packet->AID);
  if (zsid != 0) {
    PACKET_IZ_ENTRY_QUEUE_MOVE_ROOM sendPacket = {};
    sendPacket.header = 0x2A64;
    sendPacket.GID = packet->GID;
    strncpy_s(sendPacket.mapName, sizeof(sendPacket.mapName), packet->mapName, _TRUNCATE);
    sendPacket.xPos = packet->xPos;
    sendPacket.yPos = packet->yPos;
    CZsvrMgr::GetObj()->Send(zsid, sizeof(sendPacket), reinterpret_cast<const char*>(&sendPacket));
  }
}

// OFFSET: 0x00413873
// FUNCTION: fn_00755
void CZSPacketHandler::OnZI_LOBBY_MOVE_ROOM(const PACKET_ZI_LOBBY_MOVE_ROOM* packet) {
  int zsid = g_userMgr.SearchZoneServerID(packet->GID, packet->AID);
  if (zsid != 0) {
    PACKET_IZ_ENTRY_QUEUE_MOVE_ROOM sendPacket = {};
    sendPacket.header = 0x2A66;
    sendPacket.GID = packet->GID;
    strncpy_s(sendPacket.mapName, sizeof(sendPacket.mapName), packet->mapName, _TRUNCATE);
    sendPacket.xPos = packet->xPos;
    sendPacket.yPos = packet->yPos;
    CZsvrMgr::GetObj()->Send(zsid, sizeof(sendPacket), reinterpret_cast<const char*>(&sendPacket));
  }
}

// OFFSET: 0x00412E6C
// FUNCTION: fn_00740
void CZSPacketHandler::OnZI_ENTRY_QUEUE_ADMISSION(const PACKET_ZI_ENTRY_QUEUE_ADMISSION* packet) {
  int zsid = g_userMgr.SearchZoneServerID(packet->GID, packet->AID);
  if (zsid == 0) {
    CEntryQueueMgr::GetObj()->CancelUser(packet->GID);
  } else {
    PACKET_IZ_ENTRY_QUEUE_ADMISSION sendPacket = {};
    sendPacket.header = 0x2A4F;
    sendPacket.GID = packet->GID;
    strncpy_s(sendPacket.queueName, sizeof(sendPacket.queueName), packet->queueName, _TRUNCATE);
    CZsvrMgr::GetObj()->Send(zsid, sizeof(sendPacket), reinterpret_cast<const char*>(&sendPacket));
  }
}

// OFFSET: 0x0041297D
// FUNCTION: fn_00729
void CZSPacketHandler::OnZI_ACK_WHISPER02(const PACKET_ZI_ACK_WHISPER02* packet) {
  char characterName[24] = {};
  _snprintf_s(characterName, sizeof(characterName), _TRUNCATE, "%s", packet->sender);
  unsigned long AID = 0;
  int zsid = g_userMgr.SearchZoneServerID(characterName, &AID);
  if (zsid != -1) {
    PACKET_IZ_ACK_WHISPER02 sendPacket;
    sendPacket.header = 0x2EE8;
    sendPacket.senderAID = packet->senderAID;
    sendPacket.receiverGID = packet->receiverGID;
    sendPacket.result = packet->result;
    CZsvrMgr::GetObj()->Send(zsid, sizeof(sendPacket), reinterpret_cast<const char*>(&sendPacket));
  }
}

// OFFSET: 0x00412090
// FUNCTION: fn_00717
void CZSPacketHandler::OnServerMove(int length) {
  PACKET_ZI_MOVE_SERVER packet;
  m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
  CUserData* user = g_userMgr.SearchUser(packet.AID, packet.GID);
  if (user != NULL) {
    m_client->LeaveMap(std::string(user->m_mapName));
    CMemorialDungeonMgr::GetObj()->PlayerLeave(user->m_GID, user->m_AID, std::string(user->m_mapName));
  }
  g_userMgr.MoveServer(m_client->m_zsid, packet.AID, packet.GID, packet.characterName);
}

// OFFSET: 0x004134EF
// FUNCTION: fn_00751
void CZSPacketHandler::OnZI_LOBBY_ADMISSION(const PACKET_ZI_LOBBY_ADMISSION* packet) {
  int zsid = g_userMgr.SearchZoneServerID(packet->GID, packet->AID);
  if (zsid == 0) {
    CEntryQueueMgr::GetObj()->CancelUser(packet->GID);
  } else {
    PACKET_IZ_LOBBY_ADMISSION sendPacket = {};
    sendPacket.header = 0x2A59;
    sendPacket.GID = packet->GID;
    strncpy_s(sendPacket.queueName, 24, packet->queueName, _TRUNCATE);
    strncpy_s(sendPacket.lobbyName, 24, packet->lobbyName, _TRUNCATE);
    CZsvrMgr::GetObj()->Send(zsid, sizeof(sendPacket), reinterpret_cast<const char*>(&sendPacket));
  }
}

// OFFSET: 0x00412D65
// FUNCTION: fn_00738
void CZSPacketHandler::OnZI_CLAN_CHAT(int length) {
  PACKET_ZI_CLAN_CHAT* packet = static_cast<PACKET_ZI_CLAN_CHAT*>(_malloca(length));
  if (packet != NULL) {
    m_recvQueue->GetData(length, reinterpret_cast<char*>(packet));
    if (packet->length == length) {
      CClanMgr::GetObj()->SendClanMessage(packet->clanID, packet->AID, packet->text, packet->length - 0xC);
    }
    _freea(packet);
  }
}

// OFFSET: 0x004137BF
// FUNCTION: fn_00754
void CZSPacketHandler::OnZI_LOBBY_ADMISSION_V2(const PACKET_ZI_LOBBY_ADMISSION_V2* packet) {
  int zsid = g_userMgr.SearchZoneServerID(packet->GID, packet->AID);
  if (zsid == 0) {
    CEntryQueueMgr::GetObj()->CancelUser(packet->GID);
  } else {
    PACKET_IZ_LOBBY_ADMISSION_V2 sendPacket = {};
    sendPacket.header = 0x2A89;
    sendPacket.GID = packet->GID;
    strncpy_s(sendPacket.queueName, sizeof(sendPacket.queueName), packet->queueName, _TRUNCATE);
    strncpy_s(sendPacket.lobbyName, sizeof(sendPacket.lobbyName), packet->lobbyName, _TRUNCATE);
    sendPacket.campCode = packet->campCode;
    sendPacket.xPos = packet->xPos;
    sendPacket.yPos = packet->yPos;
    CZsvrMgr::GetObj()->Send(zsid, sizeof(sendPacket), reinterpret_cast<const char*>(&sendPacket));
  }
}

// OFFSET: 0x0041145F
// FUNCTION: fn_00698
void CZSPacketHandler::OnExit(int length) {
  PACKET_ZI_EXIT packet;
  m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
  CUserData* user = g_userMgr.SearchUser(packet.AID, packet.GID);
  if (user != NULL) {
    m_client->LeaveMap(std::string(user->m_mapName));
    CMemorialDungeonMgr::GetObj()->PlayerLeave(user->m_GID, user->m_AID, std::string(user->m_mapName));
  }
  g_userMgr.DeleteUser(m_client->GetZSID(), packet.characterName);
  CEntryQueueMgr::GetObj()->CancelUser(packet.GID);
  CClanMgr::GetObj()->LogoutMember(packet.GID);
}

// OFFSET: 0x00413C47
// FUNCTION: fn_00759
void CZSPacketHandler::OnZI_MEMORIALDUNGEON_SUBSCRIPTION(PACKET_ZI_MEMORIALDUNGEON_SUBSCRIPTION* packet) {
  packet->dungeonName[sizeof(packet->dungeonName) - 1] = 0;
  packet->partyName[sizeof(packet->partyName) - 1] = 0;
  CParty* party = g_partyMgr.SearchParty(packet->partyID);
  if (party != NULL && packet->AID == party->GetMasterAID()) {
    CMemorialDungeonMgr::GetObj()->Subscription(m_client->GetHSID(), packet->AID, packet->GID, std::string(packet->dungeonName),
                                            std::string(packet->partyName), packet->partyID, std::string(party->GetPartyName()));
  } else {
    PACKET_IZ_MEMORIALDUNGEON_MSG sendPacket = {};
    sendPacket.header = 0x29CA;
    sendPacket.notify = 0;
    memcpy(sendPacket.dungeonName, packet->dungeonName, sizeof(sendPacket.dungeonName));
    sendPacket.AID = packet->AID;
    sendPacket.dungeonName[sizeof(sendPacket.dungeonName) - 1] = 0;
    sendPacket.GID = packet->GID;
    m_client->Send(sizeof(sendPacket), reinterpret_cast<char*>(&sendPacket));
  }
}

// OFFSET: 0x00413D4C
// FUNCTION: fn_00760
void CZSPacketHandler::OnZI_MEMORIALDUNGEON_VISA(const PACKET_ZI_MEMORIALDUNGEON_VISA* packet) {
  CUserData* user = g_userMgr.SearchUser(packet->AID, packet->GID);
  if (user != NULL) {
    CMemorialDungeonMgr::GetObj()->Visa(packet->GID, packet->AID, user->m_groupID);
  }
}

// OFFSET: 0x00413D80
// FUNCTION: fn_00761
void CZSPacketHandler::OnZI_NOTIFY_ENTRY_QUEUE_RANKING(const PACKET_ZI_NOTIFY_ENTRY_QUEUE_RANKING* packet) {
  int zsid = g_userMgr.SearchZoneServerID(packet->GID, packet->AID);
  if (zsid != 0) {
    PACKET_IZ_NOTIFY_ENTRY_QUEUE_RANKING sendPacket = {};
    sendPacket.header = 0x2A83;
    sendPacket.GID = packet->GID;
    strncpy_s(sendPacket.queueName, sizeof(sendPacket.queueName), packet->queueName, _TRUNCATE);
    sendPacket.ranking = packet->ranking;
    CZsvrMgr::GetObj()->Send(zsid, sizeof(sendPacket), reinterpret_cast<const char*>(&sendPacket));
  }
}

// OFFSET: 0x00413E0C
// FUNCTION: fn_00762
void CZSPacketHandler::OnZI_NPC_PROVIDE_EXPINFO(const PACKET_ZI_NPC_PROVIDE_EXPINFO* packet) {
  std::vector<unsigned char> data;
  data.insert(data.end(), reinterpret_cast<const unsigned char*>(&packet->expRate), reinterpret_cast<const unsigned char*>(&packet->expRate + 1));
  data.insert(data.end(), reinterpret_cast<const unsigned char*>(&packet->deathRate), reinterpret_cast<const unsigned char*>(&packet->deathRate + 1));
  data.insert(data.end(), reinterpret_cast<const unsigned char*>(&packet->dropRate), reinterpret_cast<const unsigned char*>(&packet->dropRate + 1));
  N3MessageMgr::GetObj()->Post(CNpcProvideExpInfoMgr::GetObj()->GetMyID(), N3MSGID(N3Object::CNpcProvideExpInfoMgr, 0), packet->duration,
                               N3DataTransferMgr::GetObj()->Put(data));
}

// OFFSET: 0x00413EA6
// FUNCTION: fn_00763
void CZSPacketHandler::OnZI_PARTY_JOIN_REQ(const PACKET_ZI_PARTY_JOIN_REQ* packet) {
  CUserData* user = g_userMgr.SearchUserByName(packet->characterName, 0);
  if (user == NULL) {
    SendPacket_IZ_PARTY_JOIN_REQ_ACK(m_client->GetZSID(), packet->characterName, packet->AID, 7);
    return;
  }
  if (user->m_groupID != 0) {
    return;
  }
  if (CMemorialDungeonMgr::GetObj()->Exist(packet->partyID)) {
    SendPacket_IZ_PARTY_JOIN_REQ_ACK(m_client->GetZSID(), packet->characterName, packet->AID, 10);
    return;
  }
  if (g_partyMgr.SearchPartyID(user->m_GID) != 0) {
    SendPacket_IZ_PARTY_JOIN_REQ_ACK(m_client->GetZSID(), packet->characterName, packet->AID, 0);
    return;
  }
  CParty* party = g_partyMgr.SearchParty(packet->partyID);
  if (party == NULL) {
    return;
  }
  int maxMemberCount = g_partyMgr.m_maxMemberCount;
  if (party->GetMemberCount() >= maxMemberCount) {
    SendPacket_IZ_PARTY_JOIN_REQ_ACK(m_client->GetZSID(), packet->characterName, packet->AID, 3);
    return;
  }
  PACKET_IZ_PARTY_JOIN_REQ sendPacket = {};
  sendPacket.header = 0x29CE;
  sendPacket.AID = user->m_AID;
  sendPacket.partyID = packet->partyID;
  g_partyMgr.GetPartyName(packet->partyID, sendPacket.partyName);
  g_userMgr.SendToZoneServer(sendPacket.AID, sizeof(sendPacket), reinterpret_cast<const char*>(&sendPacket));
}

// OFFSET: 0x00413FB9
// FUNCTION: fn_00764
void CZSPacketHandler::OnZI_PARTY_JOIN_REQ_ACK(const PACKET_ZI_PARTY_JOIN_REQ_ACK* packet) {
  CParty* party = g_partyMgr.SearchParty(packet->partyID);
  if (party == NULL) {
    return;
  }
  CUserData* user = g_userMgr.SearchUser(packet->AID, 0);
  if (user == NULL || user->m_groupID != 0) {
    return;
  }
  if (packet->answer != 2) {
    SendPacket_IZ_PARTY_JOIN_REQ_ACK(g_userMgr.SearchZoneServerID(party->GetMasterAID()), user->m_characterName, party->GetMasterAID(), packet->answer);
    return;
  }
  int result = 2;
  switch (g_partyMgr.JoinParty(party, user)) {
  case 1:
    result = 3;
    break;
  case 2:
    result = 4;
    break;
  case 4:
    party->GetPartyID();
    party->SendExpOption(user->m_AID, party->GetExpOption());
    party->SendGroupList(user->m_AID);
    CMemorialDungeonMgr::GetObj()->PlayerJoin(m_client->GetHSID(), user->m_GID, user->m_AID, party->GetPartyID(), std::string(user->m_mapName));
    break;
  case 5:
    result = 10;
    break;
  default:
    result = 6;
    break;
  }
  SendPacket_IZ_PARTY_JOIN_REQ_ACK(g_userMgr.SearchZoneServerID(party->GetMasterAID()), user->m_characterName, party->GetMasterAID(), result);
}

// OFFSET: 0x004140E7
// FUNCTION: fn_00765
void CZSPacketHandler::OnZI_PING(const PACKET_ZI_STATEINFO* packet) {
  *reinterpret_cast<int*>(reinterpret_cast<char*>(m_client) + 0x74) = packet->usedMemoryKBytes;
  *reinterpret_cast<int*>(reinterpret_cast<char*>(m_client) + 0x78) = packet->npcCount;
}

// FOLDED: fn_00765
void CZSPacketHandler::OnZI_STATEINFO(const PACKET_ZI_STATEINFO* packet) {
  *reinterpret_cast<int*>(reinterpret_cast<char*>(m_client) + 0x74) = packet->usedMemoryKBytes;
  *reinterpret_cast<int*>(reinterpret_cast<char*>(m_client) + 0x78) = packet->npcCount;
}

// OFFSET: 0x00414105
// FUNCTION: fn_00766
void CZSPacketHandler::OnZI_REQ_ADD_FRIENDS(const PACKET_ZI_REQ_ADD_FRIENDS* packet) {
  unsigned long AID = packet->AID;
  unsigned long GID = packet->GID;
  std::string characterName(packet->characterName);
  CUserData* user = g_userMgr.SearchUser(AID, GID);
  if (user == NULL) {
    return;
  }
  CUserData* target = g_userMgr.SearchUserByName(characterName.c_str(), 0);
  if (target == NULL) {
    SendPacket_IZ_ADD_FRIENDS(user->m_zoneServerID, 7, AID, 0, 0, user->m_characterName);
    return;
  }
  PACKET_IZ_REQ_ADD_FRIENDS sendPacket = {};
  sendPacket.header = 0x2F10;
  sendPacket.GID = target->m_GID;
  sendPacket.reqAID = AID;
  sendPacket.reqGID = GID;
  memcpy_s(sendPacket.characterName, sizeof(sendPacket.characterName), user->m_characterName, sizeof(user->m_characterName));
  CZsvrMgr::GetObj()->Send(target->m_zoneServerID, sizeof(sendPacket), reinterpret_cast<const char*>(&sendPacket));
}

// OFFSET: 0x004141DD
// FUNCTION: fn_00767
void CZSPacketHandler::OnZI_BARGAIN_SALE_ITEM_INSERT(const PACKET_ZI_BARGAIN_SALE_ITEM* packet) {
  if (packet->itemID != 0) {
    unsigned long itemID = packet->itemID;
    std::vector<unsigned char> data;
    data.reserve(sizeof(itemID));
    data.insert(data.end(), reinterpret_cast<unsigned char*>(&itemID), reinterpret_cast<unsigned char*>(&itemID + 1));
    unsigned int dataKey = N3DataTransferMgr::GetObj()->Put(data);
    CCommandBroadcaster::GetObj()->Broadcast(1, dataKey);
  }
}

// OFFSET: 0x00414260
// FUNCTION: fn_00768
void CZSPacketHandler::OnZI_REQ_CLOSE_GUILD_STORAGE(const PACKET_ZI_REQ_CLOSE_GUILD_STORAGE* packet) {
  if (packet->GID != 0) {
    CGuildStorageMgr::GetObj()->PushMessage(0x730002, packet->GDID, packet->GID, packet->zsid, packet->isTimeOver);
  }
}

// OFFSET: 0x0041480B
// FUNCTION: fn_00770
void CZSPacketHandler::OnZI_REQ_ENTRY_QUEUE_CANCEL(const PACKET_ZI_REQ_ENTRY_QUEUE_CANCEL* packet) {
  std::string queueName;
  if (CEntryQueueMgr::GetObj()->GetQueueName(packet->GID, queueName)) {
    int zsid = CEntryQueueMgr::GetObj()->SearchZoneServerID(queueName);
    if (queueName == packet->queueName && zsid != -1) {
      PACKET_ZI_REQ_ENTRY_QUEUE_CANCEL sendPacket = {};
      sendPacket.header = 0x2A4B;
      sendPacket.AID = packet->AID;
      sendPacket.GID = packet->GID;
      strncpy_s(sendPacket.queueName, sizeof(sendPacket.queueName), packet->queueName, _TRUNCATE);
      CZsvrMgr::GetObj()->Send(zsid, sizeof(sendPacket), reinterpret_cast<const char*>(&sendPacket));
      return;
    }
    PACKET_IZ_RESULT_ENTRY_QUEUE sendPacket = {};
    sendPacket.header = 0x2A4D;
    sendPacket.result = 3;
    sendPacket.GID = packet->GID;
    strncpy_s(sendPacket.queueName, sizeof(sendPacket.queueName), packet->queueName, _TRUNCATE);
    m_client->Send(sizeof(sendPacket), reinterpret_cast<char*>(&sendPacket));
  }
}

// OFFSET: 0x00414936
// FUNCTION: fn_00771
void CZSPacketHandler::OnZI_REQ_GUILDSTORAGE_PERM(const PACKET_ZI_REQ_GUILDSTORAGE_PERM* packet) {
  if (packet->GDID != 0) {
    CGuildStorageMgr::GetObj()->PushMessage(0x730004, packet->GDID, packet->AID, packet->GID, 0);
  }
}

// OFFSET: 0x00414A56
// FUNCTION: fn_00774
void CZSPacketHandler::OnZI_REQ_OPEN_GUILD_STORAGE(const PACKET_ZI_REQ_OPEN_GUILD_STORAGE* packet) {
  if (packet->GID != 0) {
    CGuildStorageMgr::GetObj()->PushMessage(0x730000, packet->GDID, packet->GID, packet->zsid, 0);
  }
}

// OFFSET: 0x00414961
// FUNCTION: fn_00772
void CZSPacketHandler::OnZI_REQ_JOIN_GUILD2(const PACKET_ZI_REQ_JOIN_GUILD2* packet) {
  CUserData* user = g_userMgr.SearchUserByName(packet->characterName, 0);
  if (user == NULL) {
    int zsid = g_userMgr.SearchZoneServerID(packet->GID, packet->AID);
    PACKET_IZ_ACK_REQ_JOIN_GUILD sendPacket;
    sendPacket.header = 0x2954;
    sendPacket.inviterAID = packet->AID;
    sendPacket.GDID = 0;
    sendPacket.AID = 0;
    sendPacket.result = 4;
    CZsvrMgr::GetObj()->Send(zsid, sizeof(sendPacket), reinterpret_cast<const char*>(&sendPacket));
  } else {
    int zsid = g_userMgr.SearchZoneServerID(user->m_AID);
    CIGuildMgr::GetObj()->RequestJoinGuild(zsid, user->m_AID, user->m_GID, packet->GID, packet->AID);
  }
}

// OFFSET: 0x004149F8
// FUNCTION: fn_00773
void CZSPacketHandler::OnZI_REQ_LEAVE_GROUP(const PACKET_ZI_REQ_LEAVE_GROUP* packet) {
  if (g_partyMgr.LeaveParty(packet->AID, packet->GID) == true) {
    PACKET_ZI_REQ_LEAVE_GROUP sendPacket;
    sendPacket.header = 0x29DB;
    sendPacket.AID = packet->AID;
    sendPacket.GID = packet->GID;
    m_client->Send(sizeof(sendPacket), reinterpret_cast<char*>(&sendPacket));
  }
}

// OFFSET: 0x00414A81
// FUNCTION: fn_00775
void CZSPacketHandler::OnZI_BARGAIN_SALE_ITEM_END(const PACKET_ZI_BARGAIN_SALE_ITEM* packet) {
  if (packet->itemID != 0) {
    unsigned long itemID = packet->itemID;
    std::vector<unsigned char> data;
    data.reserve(sizeof(itemID));
    data.insert(data.end(), reinterpret_cast<unsigned char*>(&itemID), reinterpret_cast<unsigned char*>(&itemID + 1));
    unsigned int dataKey = N3DataTransferMgr::GetObj()->Put(data);
    CCommandBroadcaster::GetObj()->Broadcast(2, dataKey);
  }
}

// OFFSET: 0x00414B04
// FUNCTION: fn_00776
void CZSPacketHandler::OnZI_RESULT_ENTRY_QUEUE_ADMISSION_ACCEPT(const PACKET_ZI_RESULT_ENTRY_QUEUE* packet) {
  int zsid = g_userMgr.SearchZoneServerID(packet->GID, packet->AID);
  if (zsid != 0) {
    PACKET_IZ_RESULT_ENTRY_QUEUE sendPacket = {};
    sendPacket.header = 0x2A53;
    sendPacket.GID = packet->GID;
    sendPacket.result = packet->result;
    strncpy_s(sendPacket.queueName, sizeof(sendPacket.queueName), packet->queueName, _TRUNCATE);
    CZsvrMgr::GetObj()->Send(zsid, sizeof(sendPacket), reinterpret_cast<const char*>(&sendPacket));
  }
}

// OFFSET: 0x00414B8C
// FUNCTION: fn_00777
void CZSPacketHandler::OnZI_RESULT_ENTRY_QUEUE_ADMISSION_REFUSE(const PACKET_ZI_RESULT_ENTRY_QUEUE* packet) {
  if (packet->result == 1) {
    CEntryQueueMgr::GetObj()->RemoveUser(packet->GID);
  }
  int zsid = g_userMgr.SearchZoneServerID(packet->GID, packet->AID);
  if (zsid != 0) {
    PACKET_IZ_RESULT_ENTRY_QUEUE sendPacket = {};
    sendPacket.header = 0x2A57;
    sendPacket.GID = packet->GID;
    sendPacket.result = packet->result;
    strncpy_s(sendPacket.queueName, sizeof(sendPacket.queueName), packet->queueName, _TRUNCATE);
    CZsvrMgr::GetObj()->Send(zsid, sizeof(sendPacket), reinterpret_cast<const char*>(&sendPacket));
  }
}

// OFFSET: 0x00414C28
// FUNCTION: fn_00778
void CZSPacketHandler::OnZI_RESULT_ENTRY_QUEUE_APPLY(const PACKET_ZI_RESULT_ENTRY_QUEUE* packet) {
  int zsid = g_userMgr.SearchZoneServerID(packet->GID, packet->AID);
  if (zsid != 0) {
    if (packet->result != 1) {
      CEntryQueueMgr::GetObj()->RemoveUser(packet->GID);
    }
    PACKET_IZ_RESULT_ENTRY_QUEUE sendPacket = {};
    sendPacket.header = 0x2A47;
    sendPacket.GID = packet->GID;
    sendPacket.result = packet->result;
    strncpy_s(sendPacket.queueName, sizeof(sendPacket.queueName), packet->queueName, _TRUNCATE);
    CZsvrMgr::GetObj()->Send(zsid, sizeof(sendPacket), reinterpret_cast<const char*>(&sendPacket));
  }
}

// OFFSET: 0x00414CC6
// FUNCTION: fn_00779
void CZSPacketHandler::OnZI_RESULT_ENTRY_QUEUE_CANCEL(const PACKET_ZI_RESULT_ENTRY_QUEUE* packet) {
  if (packet->result == 1) {
    CEntryQueueMgr::GetObj()->RemoveUser(packet->GID);
  }
  int zsid = g_userMgr.SearchZoneServerID(packet->GID, packet->AID);
  if (zsid != 0) {
    PACKET_IZ_RESULT_ENTRY_QUEUE sendPacket = {};
    sendPacket.header = 0x2A4D;
    sendPacket.GID = packet->GID;
    sendPacket.result = packet->result;
    strncpy_s(sendPacket.queueName, sizeof(sendPacket.queueName), packet->queueName, _TRUNCATE);
    CZsvrMgr::GetObj()->Send(zsid, sizeof(sendPacket), reinterpret_cast<const char*>(&sendPacket));
  }
}

// OFFSET: 0x00414D62
// FUNCTION: fn_00780
void CZSPacketHandler::OnZI_RESULT_LOBBY_ADMISSION_ACCEPT(const PACKET_ZI_RESULT_LOBBY_ADMISSION* packet) {
  int zsid = g_userMgr.SearchZoneServerID(packet->GID, packet->AID);
  if (zsid != 0) {
    PACKET_IZ_RESULT_LOBBY_ADMISSION sendPacket = {};
    sendPacket.header = 0x2A5D;
    sendPacket.GID = packet->GID;
    sendPacket.result = packet->result;
    strncpy_s(sendPacket.queueName, sizeof(sendPacket.queueName), packet->queueName, _TRUNCATE);
    strncpy_s(sendPacket.lobbyName, sizeof(sendPacket.lobbyName), packet->lobbyName, _TRUNCATE);
    CZsvrMgr::GetObj()->Send(zsid, sizeof(sendPacket), reinterpret_cast<const char*>(&sendPacket));
  }
}

// OFFSET: 0x00414DF6
// FUNCTION: fn_00781
void CZSPacketHandler::OnZI_RESULT_LOBBY_ADMISSION_REFUSE(const PACKET_ZI_RESULT_LOBBY_ADMISSION* packet) {
  if (packet->result == 1) {
    CEntryQueueMgr::GetObj()->RemoveUser(packet->GID);
  }
  int zsid = g_userMgr.SearchZoneServerID(packet->GID, packet->AID);
  if (zsid != 0) {
    PACKET_IZ_RESULT_LOBBY_ADMISSION sendPacket = {};
    sendPacket.header = 0x2A61;
    sendPacket.GID = packet->GID;
    sendPacket.result = packet->result;
    strncpy_s(sendPacket.queueName, sizeof(sendPacket.queueName), packet->queueName, _TRUNCATE);
    strncpy_s(sendPacket.lobbyName, sizeof(sendPacket.lobbyName), packet->lobbyName, _TRUNCATE);
    CZsvrMgr::GetObj()->Send(zsid, sizeof(sendPacket), reinterpret_cast<const char*>(&sendPacket));
  }
}

// OFFSET: 0x00414E9E
// FUNCTION: fn_00782
void CZSPacketHandler::OnZI_MACRO_DETECTOR_IMAGE(const PACKET_ZI_MACRO_DETECTOR_IMAGE* packet) {
  PACKET_ZI_MACRO_DETECTOR_IMAGE sendPacket;
  sendPacket.header = 0x2EF5;
  sendPacket.imageID = packet->imageID;
  CZsvrMgr::GetObj()->SendAll(sizeof(sendPacket), &sendPacket);
}

// OFFSET: 0x00414ECA
// FUNCTION: fn_00783
void CZSPacketHandler::OnZI_WHISPER02(const PACKET_ZI_WHISPER02* packet) {
  char characterName[24] = {};
  _snprintf_s(characterName, sizeof(characterName), _TRUNCATE, "%s", packet->receiver);
  unsigned long AID = 0;
  int zsid = g_userMgr.SearchZoneServerID(characterName, &AID);
  if (zsid != -1) {
    int textLength = packet->length - 0x54;
    int sendLength = textLength + 0x40;
    PACKET_IZ_WHISPER02* sendPacket = static_cast<PACKET_IZ_WHISPER02*>(_malloca(sendLength));
    if (sendPacket != NULL) {
      sendPacket->header = 0x2EE6;
      sendPacket->length = sendLength;
      sendPacket->receiverAID = AID;
      sendPacket->senderAID = packet->senderAID;
      sendPacket->senderGID = packet->senderGID;
      memcpy_s(sendPacket->sender, sizeof(sendPacket->sender), packet->sender, sizeof(packet->sender));
      memcpy_s(sendPacket->senderAccountName, sizeof(sendPacket->senderAccountName), packet->senderAccountName, sizeof(packet->senderAccountName));
      memcpy_s(sendPacket->text, textLength, packet->text, textLength);
      CZsvrMgr::GetObj()->Send(zsid, sendPacket->length, reinterpret_cast<const char*>(sendPacket));
      _freea(sendPacket);
    }
  } else {
    PACKET_IZ_ACK_WHISPER02 sendPacket;
    sendPacket.header = 0x2EE8;
    sendPacket.senderAID = packet->senderAID;
    sendPacket.receiverGID = 0;
    sendPacket.result = 1;
    m_client->Send(sizeof(sendPacket), reinterpret_cast<char*>(&sendPacket));
  }
}

// OFFSET: 0x0041573A
// FUNCTION: fn_00800
std::string GetErrorString(DWORD errorCode) {
  if (errorCode == 0) {
    return "CAsyncStream::NONE";
  }
  if (errorCode == 1) {
    return "CAsyncStream::ERR_RECVQUEUEOVERFLOW";
  }
  if (errorCode == 2) {
    return "CAsyncStream::ERR_SENDQUEUEOVERFLOW";
  }
  char message[256] = "unknown";
  FormatMessageA(FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS, NULL, errorCode, MAKELANGID(LANG_ENGLISH, SUBLANG_ENGLISH_US), message,
                 sizeof(message), NULL);
  return message;
}

// OFFSET: 0x0041428E
// FUNCTION: fn_00769
void CZSPacketHandler::OnZI_REQ_ENTRY_QUEUE_APPLY(const PACKET_ZI_REQ_ENTRY_QUEUE_APPLY* packet) {
  CUserData* user = g_userMgr.SearchUser(packet->AID, packet->GID);
  if (user == NULL) {
    m_client->SendInstantMapResult(packet->GID, 8, std::string(packet->queueName));
    return;
  }
  std::string queueName;
  if (CEntryQueueMgr::GetObj()->GetQueueName(packet->GID, queueName) == true) {
    if (queueName != packet->queueName) {
      m_client->SendInstantMapResult(packet->GID, 3, std::string(packet->queueName));
    } else {
      m_client->SendInstantMapResult(packet->GID, 7, std::string(packet->queueName));
    }
    return;
  }
  int zsid = CEntryQueueMgr::GetObj()->SearchZoneServerID(std::string(packet->queueName));
  if (zsid == -1) {
    m_client->SendInstantMapResult(packet->GID, 3, std::string(packet->queueName));
    return;
  }
  switch (packet->type) {
  case 1: {
    CEntryQueueMgr::GetObj()->InsertUser(packet->GID, packet->AID, std::string(packet->queueName));
    CVariablePacket<PACKET_IZ_ENTRY_QUEUE_PARTY, ENTRY_QUEUE_MEMBER, 1> sendPacket;
    sendPacket.GetHeader()->header = 0x2A45;
    sendPacket.GetHeader()->AID = packet->AID;
    sendPacket.GetHeader()->GID = packet->GID;
    strncpy_s(sendPacket.GetHeader()->queueName, sizeof(sendPacket.GetHeader()->queueName), packet->queueName, _TRUNCATE);
    sendPacket.GetHeader()->entryType = packet->type;
    ENTRY_QUEUE_MEMBER entry(user->m_AID, user->m_GID, std::string(user->m_characterName), user->m_job, user->m_level);
    sendPacket.AddEntry(entry);
    sendPacket.GetHeader()->length = static_cast<unsigned short>(sendPacket.GetLength());
    CZsvrMgr::GetObj()->Send(zsid, sendPacket.GetHeader()->length, reinterpret_cast<const char*>(sendPacket.GetHeader()));
  } break;
  case 2: {
    CParty* party = g_partyMgr.SearchParty(user->m_groupID);
    if (party == NULL) {
      return;
    }
    if (packet->AID != party->GetMasterAID()) {
      m_client->SendInstantMapResult(packet->GID, 9, std::string(packet->queueName));
      return;
    }
    std::list<unsigned long> GIDs;
    party->GetOnlineMembers(GIDs);
    if (GIDs.size() == 0) {
      return;
    }
    for (std::list<unsigned long>::iterator it = GIDs.begin(); it != GIDs.end(); ++it) {
      if (CEntryQueueMgr::GetObj()->GetQueueName(*it, queueName) == true) {
        m_client->SendInstantMapResult(packet->GID, 7, std::string(packet->queueName));
        return;
      }
    }
    if (party->IsAnyMemberInBattleField() == true) {
      m_client->SendInstantMapResult(packet->GID, 15, std::string(packet->queueName));
      return;
    }
    party->EnterQueue(zsid, packet->AID, packet->GID, std::string(packet->queueName), packet->type);
  } break;
  case 3:
    break;
  case 4: {
    CIGuildInfo* guild = CIGuildMgr::GetObj()->SearchGuild(packet->GDID);
    if (guild == NULL) {
      return;
    }
    if (!guild->IsMaster(packet->GID)) {
      m_client->SendInstantMapResult(packet->GID, 9, std::string(packet->queueName));
      return;
    }
    std::list<std::pair<int, int>> members;
    guild->GetOnlineMemberList(members);
    if (members.size() == 0) {
      return;
    }
    for (std::list<std::pair<int, int>>::iterator it = members.begin(); it != members.end(); ++it) {
      if (CEntryQueueMgr::GetObj()->GetQueueName(it->second, queueName) == true) {
        m_client->SendInstantMapResult(packet->GID, 7, std::string(packet->queueName));
        return;
      }
    }
    for (std::list<std::pair<int, int>>::iterator it = members.begin(); it != members.end(); ++it) {
      CUserData* member = g_userMgr.SearchUser(it->first, it->second);
      if (member != NULL) {
        if (CEntryQueueMgr::GetObj()->IsBattleFieldMap(std::string(member->m_mapName)) == true) {
          m_client->SendInstantMapResult(packet->GID, 15, std::string(packet->queueName));
          return;
        }
      }
    }
    CVariablePacket<PACKET_IZ_ENTRY_QUEUE_PARTY, ENTRY_QUEUE_MEMBER, 100> sendPacket;
    sendPacket.GetHeader()->header = 0x2A45;
    sendPacket.GetHeader()->AID = packet->AID;
    sendPacket.GetHeader()->GID = packet->GID;
    strncpy_s(sendPacket.GetHeader()->queueName, sizeof(sendPacket.GetHeader()->queueName), packet->queueName, _TRUNCATE);
    sendPacket.GetHeader()->entryType = packet->type;
    for (std::list<std::pair<int, int>>::iterator it = members.begin(); it != members.end(); ++it) {
      CUserData* member = g_userMgr.SearchUser(it->first, it->second);
      if (member != NULL) {
        ENTRY_QUEUE_MEMBER entry(member->m_AID, member->m_GID, std::string(member->m_characterName), member->m_job, member->m_level);
        sendPacket.AddEntry(entry);
        CEntryQueueMgr::GetObj()->InsertUser(member->m_GID, member->m_AID, std::string(packet->queueName));
      }
    }
    size_t length = sendPacket.GetLength();
    if (length > sizeof(PACKET_IZ_ENTRY_QUEUE_PARTY)) {
      sendPacket.GetHeader()->length = static_cast<unsigned short>(length);
      CZsvrMgr::GetObj()->Send(zsid, sendPacket.GetHeader()->length, reinterpret_cast<const char*>(sendPacket.GetHeader()));
    }
  } break;
  }
}

// OFFSET: 0x0040F6F7
// FUNCTION: fn_00680
int CZSPacketHandler::DispatchPacket(short header, int length) {
  switch (header) {
  case 0x2A16: {
    std::vector<char> packet(length, 0);
    m_recvQueue->GetData(length, packet.data());
    OnZI_BROADCASTING_SPECIAL_ITEM_OBTAIN(packet);
    break;
  }
  case 0x29DC: {
    PACKET_ZI_MEMORIALDUNGEON_OPENSTATE packet = {};
    m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
    OnZI_MEMORIALDUNGEON_OPENSTATE(&packet);
    break;
  }
  case 0x29D7: {
    PACKET_ZI_MEMORIALDUNGEON_VISA packet = {};
    m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
    OnZI_MEMORIALDUNGEON_VISA(&packet);
    break;
  }
  case 0x29D5: {
    PACKET_ZI_MEMORIALDUNGEON_COMMAND packet = {};
    m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
    OnZI_MEMORIALDUNGEON_COMMAND(&packet);
    break;
  }
  case 0x29CF: {
    PACKET_ZI_PARTY_JOIN_REQ_ACK packet = {};
    m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
    OnZI_PARTY_JOIN_REQ_ACK(&packet);
    break;
  }
  case 0x29CC: {
    PACKET_ZI_PARTY_JOIN_REQ packet = {};
    m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
    OnZI_PARTY_JOIN_REQ(&packet);
    break;
  }
  case 0x29C8: {
    PACKET_ZS_HEADER packet = {};
    m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
    OnXX_CONNECT(reinterpret_cast<int>(&packet));
    break;
  }
  case 0x29C9: {
    PACKET_ZS_HEADER packet = {};
    m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
    OnXX_DISCONNECT(reinterpret_cast<int>(&packet));
    break;
  }
  case 0x29C7: {
    PACKET_ZI_INSTANTMAP_ALLOW packet = {};
    m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
    OnZI_INSTANTMAP_ALLOW(&packet);
    break;
  }
  case 0x29C6: {
    PACKET_ZI_STATEINFO packet;
    m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
    OnZI_PING(&packet);
    break;
  }
  case 0x29C4: {
    PACKET_ZI_INSTANTMAP_ERROR packet;
    m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
    OnZI_INSTANTMAP_ERROR(&packet);
    break;
  }
  case 0x29BF: {
    PACKET_ZI_INSTANTMAP_CREATE_RES packet;
    m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
    OnZI_INSTANTMAP_CREATE_RES(&packet);
    break;
  }
  case 0x29BC: {
    PACKET_ZI_MEMORIALDUNGEON_SUBSCRIPTION packet = {};
    m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
    OnZI_MEMORIALDUNGEON_SUBSCRIPTION(&packet);
    break;
  }
  case 0x2992:
    OnVersion(length);
    break;
  case 0x2975:
    OnLevelUp(length);
    break;
  case 0x2904:
    OnServerEntry(length);
    break;
  case 0x291C:
    OnReqUserCount(length);
    break;
  case 0x2A42: {
    PACKET_ZI_INFO_ENTRY_QUEUE_APPLY* packet = static_cast<PACKET_ZI_INFO_ENTRY_QUEUE_APPLY*>(_malloca(length));
    m_recvQueue->GetData(length, reinterpret_cast<char*>(packet));
    OnZI_INFO_ENTRY_QUEUE_APPLY(packet);
    _freea(packet);
    break;
  }
  case 0x291E: {
    PACKET_ZI_BROADCAST* packet = static_cast<PACKET_ZI_BROADCAST*>(_malloca(length));
    if (packet != NULL) {
      m_recvQueue->GetData(length, reinterpret_cast<char*>(packet));
      OnZI_BROADCAST(packet);
      _freea(packet);
    }
    break;
  }
  case 0x2916:
    OnLogon(length);
    break;
  case 0x2917:
    OnExit(length);
    break;
  case 0x298E:
    OnMakeGroup2(length);
    break;
  case 0x2923:
    OnReqJoinGroup(length);
    break;
  case 0x2931:
    OnChangeExpOption(length);
    break;
  case 0x2993:
    OnChangeExpOption2(length);
    break;
  case 0x2926:
    OnJoinGroup(length);
    break;
  case 0x2927: {
    PACKET_ZI_REQ_LEAVE_GROUP packet = {};
    m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
    OnZI_REQ_LEAVE_GROUP(&packet);
    break;
  }
  case 0x2928:
    OnExpelGroupMember(length);
    break;
  case 0x292B:
    OnMapMove(length);
    break;
  case 0x292D: {
    PACKET_ZI_CHAT_PARTY* packet = static_cast<PACKET_ZI_CHAT_PARTY*>(_malloca(length));
    if (packet != NULL) {
      m_recvQueue->GetData(length, reinterpret_cast<char*>(packet));
      OnZI_CHAT_PARTY(packet);
      _freea(packet);
    }
    break;
  }
  case 0x2930:
    OnDisconnectAll(length);
    break;
  case 0x2935:
    OnServerState(length);
    break;
  case 0x29C1:
    OnServerStateHanGame(length);
    break;
  case 0x2A19:
    OnServerStateChanneling(length);
    break;
  case 0x2988:
    OnUserMove(length);
    break;
  case 0x2990:
    OnUserMoveGID(length);
    break;
  case 0x2997:
    OnDivorce(length);
    break;
  case 0x2951:
    OnReqJoinGuild(length);
    break;
  case 0x2961:
    OnAllyGuild(length);
    break;
  case 0x2964:
    OnReqHostileGuild(length);
    break;
  case 0x296A:
    OnActorInit(length);
    break;
  case 0x297B:
    OnChangeOwnerAgit(length);
    break;
  case 0x2968:
    OnDeleteRelatedGuild(length);
    break;
  case 0x294A:
    OnReqDisorganizeGuild(length);
    break;
  case 0x297A: {
    char buffer[0x2800] = {};
    PACKET_ZS_GUILD2 guildPacket;
    m_recvQueue->PeekData(sizeof(guildPacket), reinterpret_cast<char*>(&guildPacket));
    m_recvQueue->GetData(length, buffer);
    break;
  }
  case 0x2946:
  case 0x2948:
  case 0x2953:
  case 0x295F:
  case 0x296D:
  case 0x2976:
  case 0x298A:
  case 0x2A21:
  case 0x2A23:
  case 0x2A8C:
  case 0x2EF9: {
    char buffer[0x2800] = {};
    PACKET_ZS_GUILD guildPacket;
    m_recvQueue->PeekData(sizeof(guildPacket), reinterpret_cast<char*>(&guildPacket));
    m_recvQueue->GetData(length, buffer);
    CIGuildMgr::GetObj()->DispatchPacket(m_client->m_zsid, guildPacket.header, guildPacket.GDID, length, buffer);
    break;
  }
  case 0x293E:
  case 0x2942:
  case 0x294C:
  case 0x296B:
  case 0x2985: {
    char buffer[0x2800] = {};
    PACKET_ZS_GUILD2 guildPacket;
    m_recvQueue->PeekData(sizeof(guildPacket), reinterpret_cast<char*>(&guildPacket));
    m_recvQueue->GetData(length, buffer);
    CIGuildMgr::GetObj()->DispatchPacket(m_client->m_zsid, guildPacket.header, guildPacket.GDID, length, buffer);
    break;
  }
  case 0x299D:
    OnDeleteFriends(length);
    break;
  case 0x299B:
    OnAckReqAddFriends(length);
    break;
  case 0x299F:
    OnServerMove(length);
    break;
  case 0x29A2:
    OnUpdateMakerRank(length);
    break;
  case 0x29B0:
    OnAckChkProcessTime(length);
    break;
  case 0x29E8:
    OnGroupInfoChangeV2(length);
    break;
  case 0x29EA:
    OnChangeGroupMaster(length);
    break;
  case 0x29EE:
    OnSeekParty(length);
    break;
  case 0x29F0:
    OnSeekPartyMember(length);
    break;
  case 0x2A1A:
    OnBroadcastPartyBooking(0x2A1B, 0x36);
    break;
  case 0x2A1C:
    OnBroadcastPartyBooking(0x2A1D, 6);
    break;
  case 0x2A1E:
    OnBroadcastPartyBooking(0x2A1F, 0x12);
    break;
  case 0x2A44: {
    PACKET_ZI_REQ_ENTRY_QUEUE_APPLY packet = {};
    m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
    OnZI_REQ_ENTRY_QUEUE_APPLY(&packet);
    break;
  }
  case 0x2A46: {
    PACKET_ZI_RESULT_ENTRY_QUEUE packet = {};
    m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
    OnZI_RESULT_ENTRY_QUEUE_APPLY(&packet);
    break;
  }
  case 0x2A4A: {
    PACKET_ZI_REQ_ENTRY_QUEUE_CANCEL packet = {};
    m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
    OnZI_REQ_ENTRY_QUEUE_CANCEL(&packet);
    break;
  }
  case 0x2A4C: {
    PACKET_ZI_RESULT_ENTRY_QUEUE packet = {};
    m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
    OnZI_RESULT_ENTRY_QUEUE_CANCEL(&packet);
    break;
  }
  case 0x2A4E: {
    PACKET_ZI_ENTRY_QUEUE_ADMISSION packet = {};
    m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
    OnZI_ENTRY_QUEUE_ADMISSION(&packet);
    break;
  }
  case 0x2A50: {
    PACKET_ZI_ENTRY_QUEUE_ADMISSION_ACCEPT packet = {};
    m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
    OnZI_ENTRY_QUEUE_ADMISSION_ACCEPT(&packet);
    break;
  }
  case 0x2A52: {
    PACKET_ZI_RESULT_ENTRY_QUEUE packet = {};
    m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
    OnZI_RESULT_ENTRY_QUEUE_ADMISSION_ACCEPT(&packet);
    break;
  }
  case 0x2A54: {
    PACKET_ZI_ENTRY_QUEUE_ADMISSION_REFUSE packet = {};
    m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
    OnZI_ENTRY_QUEUE_ADMISSION_REFUSE(&packet);
    break;
  }
  case 0x2A56: {
    PACKET_ZI_RESULT_ENTRY_QUEUE packet = {};
    m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
    OnZI_RESULT_ENTRY_QUEUE_ADMISSION_REFUSE(&packet);
    break;
  }
  case 0x2A58: {
    PACKET_ZI_LOBBY_ADMISSION packet = {};
    m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
    OnZI_LOBBY_ADMISSION(&packet);
    break;
  }
  case 0x2A88: {
    PACKET_ZI_LOBBY_ADMISSION_V2 packet = {};
    m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
    OnZI_LOBBY_ADMISSION_V2(&packet);
    break;
  }
  case 0x2A5A: {
    PACKET_ZI_LOBBY_ADMISSION_ACCEPT packet = {};
    m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
    OnZI_LOBBY_ADMISSION_ACCEPT(&packet);
    break;
  }
  case 0x2A5C: {
    PACKET_ZI_RESULT_LOBBY_ADMISSION packet = {};
    m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
    OnZI_RESULT_LOBBY_ADMISSION_ACCEPT(&packet);
    break;
  }
  case 0x2A5E: {
    PACKET_ZI_LOBBY_ADMISSION_REFUSE packet = {};
    m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
    OnZI_LOBBY_ADMISSION_REFUSE(&packet);
    break;
  }
  case 0x2A60: {
    PACKET_ZI_RESULT_LOBBY_ADMISSION packet = {};
    m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
    OnZI_RESULT_LOBBY_ADMISSION_REFUSE(&packet);
    break;
  }
  case 0x2A63: {
    PACKET_ZI_ENTRY_QUEUE_MOVE_ROOM packet = {};
    m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
    OnZI_ENTRY_QUEUE_MOVE_ROOM(&packet);
    break;
  }
  case 0x2A65: {
    PACKET_ZI_LOBBY_MOVE_ROOM packet = {};
    m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
    OnZI_LOBBY_MOVE_ROOM(&packet);
    break;
  }
  case 0x2A67: {
    PACKET_ZI_ENTRY_QUEUE_NAME* packet = static_cast<PACKET_ZI_ENTRY_QUEUE_NAME*>(_malloca(length));
    m_recvQueue->GetData(length, reinterpret_cast<char*>(packet));
    OnZI_ENTRY_QUEUE_NAME(packet);
    _freea(packet);
    break;
  }
  case 0x2A78: {
    PACKET_ZI_ENTRY_QUEUE_DELETE_GID packet = {};
    m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
    CEntryQueueMgr::GetObj()->RemoveUser(packet.GID);
    break;
  }
  case 0x2A80: {
    PACKET_ZI_ENTRY_QUEUE_RANKING packet = {};
    m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
    OnZI_ENTRY_QUEUE_RANKING(&packet);
    break;
  }
  case 0x2A86: {
    PACKET_ZI_JOB_CHANGE packet = {};
    m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
    OnZI_JOB_CHANGE(&packet);
    break;
  }
  case 0x2A82: {
    PACKET_ZI_NOTIFY_ENTRY_QUEUE_RANKING packet = {};
    m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
    OnZI_NOTIFY_ENTRY_QUEUE_RANKING(&packet);
    break;
  }
  case 0x2A30:
  case 0x2A8E: {
    short packet;
    m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
    break;
  }
  case 0x2A90: {
    PACKET_ZI_STATEINFO packet;
    m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
    OnZI_STATEINFO(&packet);
    break;
  }
  case 0x2A79:
    OnZI_MEMORIALDUNGEON_SUBSCRIPTION2(length);
    break;
  case 0x2A8A: {
    PACKET_ZI_REQ_JOIN_GUILD2 packet = {};
    m_recvQueue->GetData(length, reinterpret_cast<char*>(&packet));
    OnZI_REQ_JOIN_GUILD2(&packet);
    break;
  }
  case 0x2A2A:
    OnUserMove2(length);
    break;
  case 0x2A94: {
    PACKET_ZI_OTHER_ZONE_PC_SEND_MSG packet = {};
    m_recvQueue->GetData(length, reinterpret_cast<char*>(&packet));
    OnOtherZonePCSendMsg(&packet);
    break;
  }
  case 0x2AA2: {
    PACKET_ZI_REQ_JOIN_CLAN packet = {};
    m_recvQueue->GetData(length, reinterpret_cast<char*>(&packet));
    CClanMgr::GetObj()->ReqJoinClan(packet.clanID, packet.AID, packet.GID);
    break;
  }
  case 0x2AA3: {
    PACKET_ZI_REQ_LEAVE_CLAN packet = {};
    m_recvQueue->GetData(length, reinterpret_cast<char*>(&packet));
    CClanMgr::GetObj()->ReqLeaveClan(packet.AID, packet.clanID, packet.GID);
    break;
  }
  case 0x2AA6:
    OnZI_CLAN_CHAT(length);
    break;
  case 0x2AAA: {
    PACKET_ZI_REQ_USER_CLANINFO packet = {};
    m_recvQueue->GetData(length, reinterpret_cast<char*>(&packet));
    CClanMgr::GetObj()->ReqUserClanInfo(m_client->GetZSID(), packet.GID);
    break;
  }
  case 0x2AAC: {
    PACKET_ZI_NPC_PROVIDE_EXPINFO packet = {};
    m_recvQueue->GetData(length, reinterpret_cast<char*>(&packet));
    OnZI_NPC_PROVIDE_EXPINFO(&packet);
    break;
  }
  case 0x2AAD: {
    char packet[6] = {};
    m_recvQueue->GetData(sizeof(packet), packet);
    break;
  }
  case 0x2ABD: {
    PACKET_ZI_BARGAIN_SALE_ITEM packet = {};
    m_recvQueue->GetData(length, reinterpret_cast<char*>(&packet));
    OnZI_BARGAIN_SALE_ITEM_INSERT(&packet);
    break;
  }
  case 0x2ABE: {
    PACKET_ZI_BARGAIN_SALE_ITEM packet = {};
    m_recvQueue->GetData(length, reinterpret_cast<char*>(&packet));
    OnZI_BARGAIN_SALE_ITEM_END(&packet);
    break;
  }
  case 0x2AC0: {
    PACKET_ZI_BUY_BARGAIN_SALE_ITEM packet = {};
    m_recvQueue->GetData(length, reinterpret_cast<char*>(&packet));
    OnZI_BUY_BARGAIN_SALE_ITEM(packet);
    break;
  }
  case 0x2AC6: {
    PACKET_ZI_REQ_OPEN_GUILD_STORAGE packet = {};
    m_recvQueue->GetData(length, reinterpret_cast<char*>(&packet));
    OnZI_REQ_OPEN_GUILD_STORAGE(&packet);
    break;
  }
  case 0x2AC8: {
    PACKET_ZI_REQ_CLOSE_GUILD_STORAGE packet = {};
    m_recvQueue->GetData(length, reinterpret_cast<char*>(&packet));
    OnZI_REQ_CLOSE_GUILD_STORAGE(&packet);
    break;
  }
  case 0x2AE6: {
    PACKET_ZI_2AE6 packet = {};
    m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
    RelayToAllZServer(&packet);
    break;
  }
  case 0x2EE5: {
    PACKET_ZI_WHISPER02* packet = static_cast<PACKET_ZI_WHISPER02*>(_malloca(length));
    if (packet != NULL) {
      m_recvQueue->GetData(length, reinterpret_cast<char*>(packet));
      OnZI_WHISPER02(packet);
      _freea(packet);
    }
    break;
  }
  case 0x2EE7: {
    PACKET_ZI_ACK_WHISPER02 packet;
    m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
    OnZI_ACK_WHISPER02(&packet);
    break;
  }
  case 0x2EEB: {
    PACKET_ZI_REQ_GUILDSTORAGE_PERM packet = {};
    m_recvQueue->GetData(length, reinterpret_cast<char*>(&packet));
    OnZI_REQ_GUILDSTORAGE_PERM(&packet);
    break;
  }
  case 0x2EEF: {
    char packet[7] = {};
    m_recvQueue->GetData(sizeof(packet), packet);
    break;
  }
  case 0x2F3B: {
    char packet[7] = {};
    m_recvQueue->GetData(sizeof(packet), packet);
    break;
  }
  case 0x2EF4: {
    PACKET_ZI_MACRO_DETECTOR_IMAGE packet = {};
    m_recvQueue->GetData(length, reinterpret_cast<char*>(&packet));
    OnZI_MACRO_DETECTOR_IMAGE(&packet);
    break;
  }
  case 0x2937:
  case 0x2A20:
  case 0x2EF6:
    OnMakeGuild(length);
    break;
  case 0x2EFC: {
    PACKET_ZI_CALL_REFUSED packet = {};
    m_recvQueue->GetData(length, reinterpret_cast<char*>(&packet));
    OnZI_CALL_REFUSED(&packet);
    break;
  }
  case 0x2EFA: {
    PACKET_ZI_FAMILY_END packet = {};
    m_recvQueue->GetData(length, reinterpret_cast<char*>(&packet));
    OnZI_FAMILY_END(&packet);
    break;
  }
  case 0x2F01: {
    char packet[7] = {};
    m_recvQueue->GetData(length, packet);
    break;
  }
  case 0x2F2B: {
    char packet[11] = {};
    m_recvQueue->GetData(sizeof(packet), packet);
    break;
  }
  case 0x2F17: {
    PACKET_ZI_2F17 packet = {};
    m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
    RelayToAllZServer(&packet);
    break;
  }
  case 0x2F19: {
    PACKET_ZI_2F19 packet = {};
    m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
    RelayToAllZServer(&packet);
    break;
  }
  case 0x2F31:
    OnEmblemVersion();
    break;
  case 0x2F09: {
    char packet[32] = {};
    m_recvQueue->GetData(length, packet);
    OnZI_REFINING_BROADCAST(packet);
    break;
  }
  case 0x2F0D:
  case 0x2F1B: {
    char packet[14] = {};
    m_recvQueue->GetData(length, packet);
    break;
  }
  case 0x2F0F: {
    PACKET_ZI_REQ_ADD_FRIENDS packet = {};
    m_recvQueue->GetData(length, reinterpret_cast<char*>(&packet));
    OnZI_REQ_ADD_FRIENDS(&packet);
    break;
  }
  case 0x2F1D: {
    char* packet = static_cast<char*>(_malloca(length));
    if (packet != NULL) {
      m_recvQueue->GetData(length, packet);
      _freea(packet);
    }
    break;
  }
  case 0x2F29: {
    char packet[18] = {};
    m_recvQueue->GetData(length, packet);
    break;
  }
  case 0x2F2D:
  case 0x2F2F: {
    char packet[26] = {};
    m_recvQueue->GetData(length, packet);
    break;
  }
  case 0x2F37: {
    char packet[33] = {};
    m_recvQueue->GetData(length, packet);
    break;
  }
  case 0x2F15:
  case 0x2F33:
    break;
  case 0x2911:
    return 0;
  default:
    m_client->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\zspackethandler.cpp", 0x659, 4, timeGetTime());
    m_recvQueue->Reset();
    NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\zspackethandler.cpp", 0x65D,
                                          "ZSPacketHandler not header:%d:%d, freesize:%d, recvQueuesize:%d", header, m_client->GetZSID(),
                                          m_recvQueue->GetFreeSize(), m_recvQueue->GetSize());
    return 0;
  }
  return -1;
}

// OFFSET: 0x00410E2B
// FUNCTION: fn_00682
void CZSPacketHandler::OnAckChkProcessTime(int length) {
  __time32_t timer;
  __time32_t currentTime = _time32(&timer);
  PACKET_ZI_ACK_CHK_PROCESSTIME packet;
  m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
  double zoneReplyDelay = _difftime32(packet.zoneProcessTime, packet.interProcessTime);
  double interReceiveDelay = _difftime32(currentTime, packet.zoneProcessTime);
  if (zoneReplyDelay > g_maxZoneReplyDelay) {
    g_maxZoneReplyDelay = zoneReplyDelay;
    g_maxDelayZSID = m_client->GetZSID();
  }
  if (interReceiveDelay > g_maxInterReceiveDelay) {
    g_maxInterReceiveDelay = interReceiveDelay;
    g_maxDelayZSID = m_client->GetZSID();
  }
}

// OFFSET: 0x00411348
// FUNCTION: fn_00696
void CZSPacketHandler::OnDivorce(int length) {
  PACKET_ZI_DIVORCE packet;
  m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
  CUserData* user = g_userMgr.SearchUserByName(packet.characterName, packet.GID);
  if (user != NULL) {
    PACKET_ZI_DIVORCE sendPacket = {};
    sendPacket.header = 0x2998;
    sendPacket.GID = packet.GID;
    memcpy(sendPacket.characterName, packet.characterName, sizeof(sendPacket.characterName));
    CZsvrMgr::GetObj()->Send(user->m_zoneServerID, sizeof(sendPacket), reinterpret_cast<const char*>(&sendPacket));
  }
}

// OFFSET: 0x00411556
// FUNCTION: fn_00700
void CZSPacketHandler::OnGroupInfoChangeV2(int length) {
  PACKET_ZI_GROUPINFO_CHANGE_V2 packet;
  m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
  CParty* party = g_partyMgr.SearchParty(packet.partyID);
  if (party != NULL && party->GetMasterAID() == packet.AID) {
    PARTY_OPTION option;
    option.expOption = 1;
    if (packet.isFamily == 1) {
      option.expOption = packet.expOption;
    } else if (packet.expOption == 1) {
      if (party->IsValidLevelRange() != 0) {
        party->SetExpOption(1, 0);
      } else {
        option.expOption = 2;
      }
    } else {
      option.expOption = 0;
    }
    option.itemRule.divide = packet.itemDivisionRule;
    option.itemRule.pickup = packet.itemPickupRule;
    party->ChangeOption(option);
  }
}

// OFFSET: 0x00411964
// FUNCTION: fn_00704
void CZSPacketHandler::OnMakeGroup2(int length) {
  PACKET_ZI_MAKE_GROUP packet;
  m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
  if (g_partyMgr.SearchPartyID(packet.GID) == 0) {
    unsigned long partyID;
    int result = g_partyMgr.MakeParty(packet.AID, packet.GID, &partyID, packet.partyName, packet.itemPickupRule, packet.itemDivisionRule);
    PACKET_IZ_ACK_MAKE_GROUP sendPacket;
    sendPacket.header = 0x2921;
    sendPacket.AID = packet.AID;
    sendPacket.partyID = partyID;
    sendPacket.result = result;
    memcpy(sendPacket.partyName, packet.partyName, sizeof(sendPacket.partyName));
    m_client->Send(sizeof(sendPacket), reinterpret_cast<char*>(&sendPacket));
  }
}

// OFFSET: 0x00412BD1
// FUNCTION: fn_00733
void CZSPacketHandler::OnZI_BUY_BARGAIN_SALE_ITEM(PACKET_ZI_BUY_BARGAIN_SALE_ITEM packet) {
  if (packet.itemID != 0) {
    RELAY_BARGAIN_SALE_SOLD sendPacket = {};
    sendPacket.itemID = packet.itemID;
    sendPacket.count = packet.count;
    std::string data;
    data.reserve(sizeof(sendPacket));
    data.insert(data.end(), reinterpret_cast<char*>(&sendPacket), reinterpret_cast<char*>(&sendPacket) + sizeof(sendPacket));
    CCommandBroadcaster::GetObj()->Broadcast(0, N3DataTransferMgr::GetObj()->Put(data));
  }
}

// OFFSET: 0x00412FEB
// FUNCTION: fn_00742
void CZSPacketHandler::OnZI_ENTRY_QUEUE_ADMISSION_REFUSE(const PACKET_ZI_ENTRY_QUEUE_ADMISSION_REFUSE* packet) {
  int zsid = CEntryQueueMgr::GetObj()->SearchZoneServerID(std::string(packet->queueName));
  if (zsid == -1) {
    PACKET_IZ_RESULT_ENTRY_QUEUE sendPacket = {};
    sendPacket.header = 0x2A57;
    sendPacket.GID = packet->GID;
    sendPacket.result = 3;
    strncpy_s(sendPacket.queueName, sizeof(sendPacket.queueName), packet->queueName, _TRUNCATE);
    m_client->Send(sizeof(sendPacket), reinterpret_cast<char*>(&sendPacket));
    return;
  }

  PACKET_IZ_NOTIFY_ENTRY_QUEUE_ADMISSION_REFUSE sendPacket = {};
  sendPacket.header = 0x2A55;
  sendPacket.AID = packet->AID;
  sendPacket.GID = packet->GID;
  strncpy_s(sendPacket.queueName, sizeof(sendPacket.queueName), packet->queueName, _TRUNCATE);
  CZsvrMgr::GetObj()->Send(zsid, sizeof(sendPacket), reinterpret_cast<const char*>(&sendPacket));
}

// OFFSET: 0x004131AE
// FUNCTION: fn_00745
void CZSPacketHandler::OnZI_ENTRY_QUEUE_RANKING(const PACKET_ZI_ENTRY_QUEUE_RANKING* packet) {
  int zsid = CEntryQueueMgr::GetObj()->SearchZoneServerID(std::string(packet->queueName));
  if (zsid != -1) {
    PACKET_ZI_ENTRY_QUEUE_RANKING sendPacket = {};
    sendPacket.header = 0x2A81;
    sendPacket.AID = packet->AID;
    sendPacket.GID = packet->GID;
    strncpy_s(sendPacket.queueName, sizeof(sendPacket.queueName), packet->queueName, _TRUNCATE);
    CZsvrMgr::GetObj()->Send(zsid, sizeof(sendPacket), reinterpret_cast<const char*>(&sendPacket));
  }
}

// OFFSET: 0x00413974
// FUNCTION: fn_00757
void CZSPacketHandler::OnZI_MEMORIALDUNGEON_OPENSTATE(const PACKET_ZI_MEMORIALDUNGEON_OPENSTATE* packet) {
  switch (packet->request) {
  case 0:
    CMemorialDungeonMgr::GetObj()->m_bConfig = 1;
    break;
  case 1:
    CMemorialDungeonMgr::GetObj()->m_bConfig = 0;
    break;
  }
  PACKET_IZ_MEMORIALDUNGEON_OPENSTATE sendPacket = {};
  sendPacket.header = 0x29DD;
  sendPacket.bOpen = CMemorialDungeonMgr::GetObj()->m_bConfig;
  sendPacket.toAID = packet->requestAID;
  sendPacket.toGID = packet->requestGID;
  m_client->Send(sizeof(sendPacket), reinterpret_cast<char*>(&sendPacket));
}

// OFFSET: 0x00412BAC
// FUNCTION: fn_00732
void CZSPacketHandler::OnZI_BROADCASTING_SPECIAL_ITEM_OBTAIN(std::vector<char>& packet) {
  PACKET_IZ_BROADCASTING_SPECIAL_ITEM_OBTAIN* header = reinterpret_cast<PACKET_IZ_BROADCASTING_SPECIAL_ITEM_OBTAIN*>(&packet[0]);
  header->header = 0x2A17;
  CZsvrMgr::GetObj()->SendAll(header->length, header);
}

// OFFSET: 0x00413322
// FUNCTION: fn_00747
void CZSPacketHandler::OnZI_INSTANTMAP_ALLOW(const PACKET_ZI_INSTANTMAP_ALLOW* packet) {
  if (packet->bAllow == 1) {
    if (m_client->m_bRefuseCreateInstantMap > 0) {
      m_client->m_bRefuseCreateInstantMap--;
    }
  } else {
    m_client->m_bRefuseCreateInstantMap++;
  }
}

// OFFSET: 0x00410ECE
// FUNCTION: fn_00683
void CZSPacketHandler::OnAckReqAddFriends(int length) {
  PACKET_ZI_ACK_REQ_ADD_FRIENDS packet = {};
  m_recvQueue->GetData(sizeof(packet), (char*)&packet);
  switch (packet.result) {
  case 5:
    g_userMgr.AddFriend(packet.friendAID, packet.friendGID, packet.AID, packet.GID);
    break;
  case 1:
  case 6: {
    CUserData* user = g_userMgr.SearchUser(packet.AID, packet.GID);
    if (user != NULL) {
      CUserData* friendUser = g_userMgr.SearchUser(packet.friendAID, packet.friendGID);
      if (friendUser != NULL)
        SendPacket_IZ_ADD_FRIENDS(user->m_zoneServerID, packet.result, packet.AID, packet.friendAID, packet.friendGID, friendUser->m_characterName);
    }
    break;
  }
  default: {
    CUserData* user = g_userMgr.SearchUser(packet.AID, packet.GID);
    if (user != NULL)
      SendPacket_IZ_ADD_FRIENDS(user->m_zoneServerID, packet.result, packet.AID, packet.friendAID, packet.friendGID, user->m_characterName);
    break;
  }
  }
}

// OFFSET: 0x004115F6
// FUNCTION: fn_00701
void CZSPacketHandler::OnJoinGroup(int length) {
  PACKET_ZI_JOIN_GROUP packet;
  m_recvQueue->GetData(sizeof(packet), reinterpret_cast<char*>(&packet));
  CUserData* user = g_userMgr.SearchUser(packet.AID, 0);
  if (user != NULL) {
    unsigned long masterAID = g_partyMgr.GetMasterAID(packet.partyID);
    if (masterAID != 0) {
      PACKET_IZ_ACK_REQ_JOIN_GROUP sendPacket;
      sendPacket.header = 0x2924;
      sendPacket.AID = masterAID;
      memcpy(sendPacket.characterName, user->m_characterName, sizeof(sendPacket.characterName));
      if (packet.result == 1 && user->m_groupID == 0) {
        int result = g_partyMgr.JoinParty(packet.AID, packet.partyID);
        if (result != 0) {
          sendPacket.result = result;
          if (result == 1) {
            sendPacket.result = 2;
          }
        }
      } else {
        sendPacket.result = 1;
      }
      g_userMgr.SendToZoneServer(masterAID, sizeof(sendPacket), reinterpret_cast<const char*>(&sendPacket));
      if (sendPacket.result == 2) {
        CParty* party = g_partyMgr.SearchParty(packet.partyID);
        if (party != NULL) {
          party->SendExpOption(user->m_AID, party->GetExpOption());
        }
        g_partyMgr.SendGroupList(packet.AID, packet.partyID);
      }
    }
  }
}

// OFFSET: 0x004116EC
// FUNCTION: fn_00702
void CZSPacketHandler::OnLevelUp(int length) {
  char buffer[1024];
  m_recvQueue->GetData(length, buffer);
  PACKET_ZI_LEVELUP* packet = reinterpret_cast<PACKET_ZI_LEVELUP*>(buffer);
  CUserData* user = g_userMgr.SearchUser(packet->AID, packet->GID);
  if (user != NULL) {
    user->m_level++;
    CParty* party = g_partyMgr.SearchParty(user->m_groupID);
    if (party != NULL) {
      CHARINFO_IN_GROUP* member = party->SearchMember(user->m_AID);
      if (member != NULL) {
        member->m_level = user->m_level;
        NAsyncWorkPtr workPtr(CAsyncWorkMgr::GetObj()->GetRecycleObjectPoolMgr(), CAsyncWorkUpdatePartyMemberInfo::m_cpWorkName);
        CAsyncWorkUpdatePartyMemberInfo* work = static_cast<CAsyncWorkUpdatePartyMemberInfo*>(workPtr.Get());
        if (work != NULL) {
          work->Set(user->m_groupID, user->m_GID, user->m_level, user->m_job);
          CAsyncWorkMgr::GetObj()->Request(workPtr);
        }
      }
    }
  }
}

// OFFSET: 0x004117E0
// FUNCTION: fn_00703
void CZSPacketHandler::OnLogon(int length) {
  PACKET_ZI_LOGON packet;
  m_recvQueue->GetData(sizeof(packet), (char*)&packet);
  CUserData user;
  memset(&user, 0, sizeof(user));
  user.m_AID = packet.AID;
  user.m_GID = packet.GID;
  user.m_zoneServerID = m_client->m_zsid;
  user.m_groupID = 0;
  user.m_sex = packet.sex;
  user.m_job = packet.job;
  user.m_level = packet.level;
  user.m_head = packet.head;
  user.m_headPalette = packet.headPalette;
  memcpy(user.m_mapName, packet.mapName, sizeof(user.m_mapName));
  memcpy(user.m_accountName, packet.accountName, sizeof(user.m_accountName));
  memcpy(user.m_characterName, packet.characterName, sizeof(user.m_characterName));
  user.m_friendCount = 0;
  if (g_userMgr.AddUser(m_client->GetZSID(), &user) == 0)
    return;
  CUserData* foundUser = g_userMgr.SearchUser(packet.AID, packet.GID);
  if (foundUser != NULL) {
    m_client->EnterMap(std::string(foundUser->m_mapName));
    CMemorialDungeonMgr::GetObj()->PlayerJoin(m_client->GetHSID(), foundUser->m_GID, foundUser->m_AID, foundUser->m_groupID, std::string(foundUser->m_mapName));
  }
}

// OFFSET: 0x00411A47
// FUNCTION: fn_00706
void CZSPacketHandler::OnMapMove(int length) {
  PACKET_ZI_MAPMOVE packet;
  m_recvQueue->GetData(sizeof(packet), (char*)&packet);
  CUserData* user = g_userMgr.SearchUser(packet.AID, 0);
  if (user != NULL) {
    std::string oldMapName(user->m_mapName);
    memcpy(user->m_mapName, packet.mapName, 16);
    m_client->LeaveMap(oldMapName);
    m_client->EnterMap(std::string(user->m_mapName));
    CMemorialDungeonMgr::GetObj()->PlayerLeave(user->m_GID, user->m_AID, oldMapName);
    CMemorialDungeonMgr::GetObj()->PlayerEnter(user->m_groupID, user->m_GID, user->m_AID, std::string(user->m_mapName));
    g_partyMgr.SendMemberMapName(user->m_groupID, user->m_AID, user->m_mapName);
  }
}

// OFFSET: 0x00411BA9
// FUNCTION: fn_00708
int CZSPacketHandler::OnProcess() {
  struct {
    /* 0000 */ short header;
    /* 0002 */ unsigned short length;
  } packet = {};
  int queueSize = m_recvQueue->GetSize();
  if (queueSize < 2)
    return -1;
  m_recvQueue->PeekData(queueSize >= (int)sizeof(packet) ? sizeof(packet) : sizeof(packet.header), (char*)&packet);
  CPacketSizeMgr::Info info = g_packetSizeMgr.IsFixedPacket(packet.header);
  if (info.type == 1) {
    packet.length = (unsigned short)info.size;
  } else if (info.type == 0) {
    if (queueSize < (int)sizeof(packet))
      return -1;
    if (packet.length < info.size) {
      NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\zspackethandler.cpp", 0xB3,
                                           "variable packet size minimum guarantee. header(%d) packetSize(%d) min(%d)", packet.header, packet.length, info.size);
      return 0;
    }
  } else {
    NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\zspackethandler.cpp", 0xBA,
                                         "unknown packet receive header(%d)", packet.header);
    return 0;
  }
  if (packet.length == 0 || packet.length > 0xFFDC) {
    NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\zspackethandler.cpp", 0xC1,
                                         "packetsize:%d, Freesize:%d, Size:%d, header:%d", packet.length, m_recvQueue->GetFreeSize(), m_recvQueue->GetSize(), packet.header);
    return 0;
  }
  if (queueSize < packet.length)
    return -1;
  int result = DispatchPacket(packet.header, packet.length);
  if (result != -1) {
    NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\zspackethandler.cpp", 0xDD,
                                         "packetsize:%d, Freesize:%d, Size:%d, header:%d", packet.length, m_recvQueue->GetFreeSize(), m_recvQueue->GetSize(), packet.header);
    return result;
  }
  m_lastRecvTime = timeGetTime();
  return -1;
}

// OFFSET: 0x00411DC7
// FUNCTION: fn_00711
void CZSPacketHandler::OnReqJoinGroup(int length) {
#pragma pack(push, 1)
  struct PACKET_ZI_REQ_JOIN_GROUP {
    /* 0000 */ short header;
    /* 0002 */ int requestAID;
    /* 0006 */ unsigned long AID;
    /* 000A */ unsigned long partyID;
  } packet;
#pragma pack(pop)
  m_recvQueue->GetData(sizeof(packet), (char*)&packet);
  CUserData* user = g_userMgr.SearchUser(packet.AID, 0);
  if (user == NULL)
    return;

  PACKET_IZ_ACK_REQ_JOIN_GROUP sendPacket;
  if (g_partyMgr.SearchPartyID(user->m_GID) != 0) {
    sendPacket.header = 0x2924;
    sendPacket.AID = packet.requestAID;
    memcpy(sendPacket.characterName, user->m_characterName, sizeof(sendPacket.characterName));
    sendPacket.result = 0;
    m_client->Send(sizeof(sendPacket), (char*)&sendPacket);
    return;
  }

  CParty* party = g_partyMgr.SearchParty(packet.partyID);
  if (party == NULL)
    return;
  if (party->GetMemberCount() >= g_partyMgr.GetMaxMemberCount()) {
    sendPacket.header = 0x2924;
    sendPacket.AID = packet.requestAID;
    memcpy(sendPacket.characterName, user->m_characterName, sizeof(sendPacket.characterName));
    sendPacket.result = 3;
    m_client->Send(sizeof(sendPacket), (char*)&sendPacket);
    return;
  }

  PACKET_IZ_REQ_JOIN_GROUP invitePacket;
  invitePacket.header = 0x2925;
  invitePacket.AID = packet.AID;
  invitePacket.partyID = packet.partyID;
  g_partyMgr.GetPartyName(packet.partyID, invitePacket.partyName);
  g_userMgr.SendToZoneServer(packet.AID, sizeof(invitePacket), (const char*)&invitePacket);
}

// OFFSET: 0x00412409
// FUNCTION: fn_00722
void CZSPacketHandler::OnUserMove(int length) {
  PACKET_ZI_MOVE packet;
  m_recvQueue->GetData(sizeof(packet), (char*)&packet);
  int type = packet.type;
  unsigned long AID = packet.AID;
  int xPos = packet.xPos;
  int yPos = packet.yPos;

  PACKET_IZ_MOVE sendPacket;
  sendPacket.type = type;
  sendPacket.header = 0x2989;
  CUserData* sender = g_userMgr.SearchUser(AID, 0);
  if (sender == NULL)
    return;

  int zsid;
  switch (type) {
  case 0: {
    CUserData* target = g_userMgr.SearchUserByAccountName(packet.name, 0);
    if (target == NULL)
      return;
    zsid = target->m_zoneServerID;
    sendPacket.targetAID = target->m_AID;
    sendPacket.AID = AID;
    memcpy(sendPacket.characterName, sender->m_characterName, sizeof(sendPacket.characterName));
    break;
  }
  case 1: {
    CUserData* target = g_userMgr.SearchUserByName(packet.name, 0);
    if (target == NULL)
      return;
    zsid = target->m_zoneServerID;
    sendPacket.targetAID = target->m_AID;
    sendPacket.AID = AID;
    memcpy(sendPacket.characterName, sender->m_characterName, sizeof(sendPacket.characterName));
    break;
  }
  case 2: {
    CUserData* target = g_userMgr.SearchUserByAccountName(packet.name, 0);
    if (target == NULL)
      return;
    zsid = target->m_zoneServerID;
    sendPacket.xPos = xPos;
    sendPacket.yPos = yPos;
    memcpy(sendPacket.mapName, sender->m_mapName, sizeof(sendPacket.mapName));
    sendPacket.targetAID = target->m_AID;
    break;
  }
  case 3: {
    CUserData* target = g_userMgr.SearchUserByName(packet.name, 0);
    if (target == NULL)
      return;
    zsid = target->m_zoneServerID;
    sendPacket.xPos = xPos;
    sendPacket.yPos = yPos;
    memcpy(sendPacket.mapName, sender->m_mapName, sizeof(sendPacket.mapName));
    sendPacket.targetAID = target->m_AID;
    break;
  }
  default:
    return;
  }

  if (CServerInfoMgr::GetObj()->IsSameDestinationOne(m_client->m_zsid, zsid))
    CZsvrMgr::GetObj()->Send(zsid, sizeof(sendPacket), (char*)&sendPacket);
}

// OFFSET: 0x0041225C
// FUNCTION: fn_00721
void CZSPacketHandler::OnUserMoveGID(int length) {
  PACKET_ZI_MOVE_GID packet;
  m_recvQueue->GetData(sizeof(packet), (char*)&packet);
  int type = packet.type;
  unsigned long AID = packet.AID;
  int xPos = packet.xPos;
  int yPos = packet.yPos;

  PACKET_IZ_MOVE sendPacket;
  sendPacket.type = type;
  sendPacket.header = 0x2989;
  CUserData* sender = g_userMgr.SearchUser(AID, 0);
  if (sender == NULL)
    return;

  int zsid;
  switch (type) {
  case 0: {
    CUserData* target = g_userMgr.SearchUserByAccountName(packet.name, packet.targetGID);
    if (target == NULL)
      return;
    zsid = target->m_zoneServerID;
    sendPacket.targetAID = target->m_AID;
    sendPacket.AID = AID;
    memcpy(sendPacket.characterName, sender->m_characterName, sizeof(sendPacket.characterName));
    break;
  }
  case 1: {
    CUserData* target = g_userMgr.SearchUserByName(packet.name, packet.targetGID);
    if (target == NULL)
      return;
    zsid = target->m_zoneServerID;
    sendPacket.targetAID = target->m_AID;
    sendPacket.AID = AID;
    memcpy(sendPacket.characterName, sender->m_characterName, sizeof(sendPacket.characterName));
    break;
  }
  case 2: {
    CUserData* target = g_userMgr.SearchUserByAccountName(packet.name, packet.targetGID);
    if (target == NULL)
      return;
    zsid = target->m_zoneServerID;
    sendPacket.xPos = xPos;
    sendPacket.yPos = yPos;
    memcpy(sendPacket.mapName, sender->m_mapName, sizeof(sendPacket.mapName));
    sendPacket.targetAID = target->m_AID;
    break;
  }
  case 3: {
    CUserData* target = g_userMgr.SearchUserByName(packet.name, packet.targetGID);
    if (target == NULL)
      return;
    zsid = target->m_zoneServerID;
    sendPacket.xPos = xPos;
    sendPacket.yPos = yPos;
    memcpy(sendPacket.mapName, sender->m_mapName, sizeof(sendPacket.mapName));
    sendPacket.targetAID = target->m_AID;
    break;
  }
  case 4: {
    CUserData* target = g_userMgr.SearchUserByName(packet.name, packet.targetGID);
    if (target == NULL)
      return;
    zsid = target->m_zoneServerID;
    sendPacket.xPos = xPos;
    sendPacket.yPos = yPos;
    memcpy(sendPacket.mapName, sender->m_mapName, sizeof(sendPacket.mapName));
    sendPacket.targetAID = target->m_AID;
    sendPacket.AID = AID;
    break;
  }
  default:
    return;
  }

  if (CServerInfoMgr::GetObj()->IsSameDestinationOne(m_client->m_zsid, zsid))
    CZsvrMgr::GetObj()->Send(zsid, sizeof(sendPacket), (char*)&sendPacket);
}

// OFFSET: 0x00412549
// FUNCTION: fn_00723
void CZSPacketHandler::OnUserMove2(int length) {
  PACKET_ZI_MOVE_2 packet;
  m_recvQueue->GetData(sizeof(packet), (char*)&packet);
  int type = packet.type;
  unsigned long AID = packet.AID;
  int xPos = packet.xPos;
  int yPos = packet.yPos;

  PACKET_IZ_MOVE sendPacket;
  sendPacket.type = type;
  sendPacket.header = 0x2989;
  CUserData* sender = g_userMgr.SearchUser(AID, 0);
  if (sender == NULL)
    return;

  int zsid;
  switch (type) {
  case 0: {
    CUserData* target = g_userMgr.SearchUser(packet.targetAID, packet.targetGID);
    if (target == NULL)
      return;
    zsid = target->m_zoneServerID;
    sendPacket.targetAID = target->m_AID;
    sendPacket.AID = AID;
    memcpy(sendPacket.characterName, sender->m_characterName, sizeof(sendPacket.characterName));
    break;
  }
  case 1: {
    CUserData* target = g_userMgr.SearchUserByName(packet.name, 0);
    if (target == NULL)
      return;
    zsid = target->m_zoneServerID;
    sendPacket.targetAID = target->m_AID;
    sendPacket.AID = AID;
    memcpy(sendPacket.characterName, sender->m_characterName, sizeof(sendPacket.characterName));
    break;
  }
  case 2: {
    CUserData* target = g_userMgr.SearchUser(packet.targetAID, packet.targetGID);
    if (target == NULL)
      return;
    zsid = target->m_zoneServerID;
    sendPacket.xPos = xPos;
    sendPacket.yPos = yPos;
    memcpy(sendPacket.mapName, sender->m_mapName, sizeof(sendPacket.mapName));
    sendPacket.targetAID = target->m_AID;
    break;
  }
  case 3: {
    CUserData* target = g_userMgr.SearchUserByName(packet.name, 0);
    if (target == NULL)
      return;
    zsid = target->m_zoneServerID;
    sendPacket.xPos = xPos;
    sendPacket.yPos = yPos;
    memcpy(sendPacket.mapName, sender->m_mapName, sizeof(sendPacket.mapName));
    sendPacket.targetAID = target->m_AID;
    break;
  }
  case 5: {
    CUserData* target = g_userMgr.SearchUser(packet.targetAID, packet.targetGID);
    if (target == NULL)
      return;
    zsid = target->m_zoneServerID;
    sendPacket.xPos = xPos;
    sendPacket.yPos = yPos;
    memcpy_s(sendPacket.mapName, sizeof(sendPacket.mapName), sender->m_mapName, sizeof(sender->m_mapName));
    sendPacket.targetAID = target->m_AID;
    sendPacket.AID = AID;
    break;
  }
  default:
    return;
  }

  if (CServerInfoMgr::GetObj()->IsSameDestinationOne(m_client->m_zsid, zsid))
    CZsvrMgr::GetObj()->Send(zsid, sizeof(sendPacket), (char*)&sendPacket);
}

// OFFSET: 0x004127C7
// FUNCTION: fn_00727
void CZSPacketHandler::OnXX_CONNECT(int length) {
  struct PACKET_IZ_AUTH_ACK {
    /* 0000 */ short header;
  } sendPacket;
  sendPacket.header = 0x2A3C;
  m_client->Send(sizeof(sendPacket), (char*)&sendPacket);
  NOutputTextMgr::GetObj()->InsertFmt("ZSVR(%d) auth... complete", m_client->GetZSID());
  CInstantMapMgr::GetObj()->SendInstantMapList(m_client->GetZSID(), m_client->m_connectSeq);
  CMemorialDungeonMgr::GetObj()->SendMemorialDungeonList(m_client->GetZSID(), m_client->m_connectSeq);
  SendPacket_IZ_REQ_EDIT_EXP(m_client);
  CClanMgr::GetObj()->SendConnectInfoAll(m_client->GetZSID());
  lcConnectStep* step = new (std::nothrow) lcConnectStep;
  m_client->m_scheduler.Insert(CZSScheduler::TASK(step));
}

// OFFSET: 0x00412A8E
// FUNCTION: fn_00731
void CZSPacketHandler::OnZI_BROADCAST(const PACKET_ZI_BROADCAST* packet) {
  int length = packet->length;
  int textLength = length - 4;
  const char* text = packet->text;
  PACKET_ZI_BROADCAST* sendPacket = static_cast<PACKET_ZI_BROADCAST*>(_malloca(length));
  if (sendPacket != NULL) {
    sendPacket->header = 0x291F;
    sendPacket->length = length;
    memcpy_s(sendPacket->text, length - 4, text, textLength);
    CZsvrMgr::GetObj()->SendAll(sendPacket->length, sendPacket);
    _freea(sendPacket);
  }
  if (g_broadcastLog == 1) {
    FILE* file = fopen("BroadCastLog.log", "a");
    if (file != NULL) {
      std::string broadcastText(text, textLength);
      fprintf(file, " BroadCastLog = %s \n", broadcastText.c_str());
      fclose(file);
    }
  }
}

// OFFSET: 0x00412EFC
// FUNCTION: fn_00741
void CZSPacketHandler::OnZI_ENTRY_QUEUE_ADMISSION_ACCEPT(const PACKET_ZI_ENTRY_QUEUE_ADMISSION_ACCEPT* packet) {
  int zsid = CEntryQueueMgr::GetObj()->SearchZoneServerID(std::string(packet->queueName));
  if (zsid == -1) {
    PACKET_IZ_RESULT_ENTRY_QUEUE_ADMISSION_ACCEPT sendPacket = {};
    sendPacket.header = 0x2A53;
    sendPacket.GID = packet->GID;
    sendPacket.result = 3;
    strncpy_s(sendPacket.queueName, sizeof(sendPacket.queueName), packet->queueName, _TRUNCATE);
    m_client->Send(sizeof(sendPacket), reinterpret_cast<char*>(&sendPacket));
    return;
  }

  PACKET_IZ_NOTIFY_ENTRY_QUEUE_ADMISSION_ACCEPT sendPacket = {};
  sendPacket.header = 0x2A51;
  sendPacket.AID = packet->AID;
  sendPacket.GID = packet->GID;
  strncpy_s(sendPacket.queueName, sizeof(sendPacket.queueName), packet->queueName, _TRUNCATE);
  strncpy_s(sendPacket.mapName, sizeof(sendPacket.mapName), packet->mapName, _TRUNCATE);
  sendPacket.xPos = packet->xPos;
  sendPacket.yPos = packet->yPos;
  CZsvrMgr::GetObj()->Send(zsid, sizeof(sendPacket), reinterpret_cast<const char*>(&sendPacket));
}

// OFFSET: 0x0041323A
// FUNCTION: fn_00746
void CZSPacketHandler::OnZI_INFO_ENTRY_QUEUE_APPLY(const PACKET_ZI_INFO_ENTRY_QUEUE_APPLY* packet) {
  if (packet->type == 1) {
    PACKET_IZ_INFO_ENTRY_QUEUE_APPLY sendPacket = {};
    sendPacket.header = 0x2A43;
    sendPacket.GID = -1;
    strncpy_s(sendPacket.queueName, sizeof(sendPacket.queueName), packet->queueName, _TRUNCATE);
    sendPacket.ranking = packet->ranking;

    const size_t usersLength = packet->length - offsetof(PACKET_ZI_INFO_ENTRY_QUEUE_APPLY, users);
    if (usersLength % sizeof(ENTRY_QUEUE_USER) != 0) {
      return;
    }

    const size_t count = usersLength / sizeof(ENTRY_QUEUE_USER);
    const ENTRY_QUEUE_USER* user = packet->users;
    for (size_t i = 0; i < count; ++i, ++user) {
      int zsid = g_userMgr.SearchZoneServerID(user->GID, user->AID);
      if (zsid != 0) {
        sendPacket.GID = user->GID;
        CZsvrMgr::GetObj()->Send(zsid, sizeof(sendPacket), reinterpret_cast<const char*>(&sendPacket));
      }
    }
  } else {
    const size_t usersLength = packet->length - offsetof(PACKET_ZI_INFO_ENTRY_QUEUE_APPLY, users);
    if (usersLength % sizeof(ENTRY_QUEUE_USER) != 0) {
      return;
    }

    const size_t count = usersLength / sizeof(ENTRY_QUEUE_USER);
    const ENTRY_QUEUE_USER* user = packet->users;
    for (size_t i = 0; i < count; ++i, ++user) {
      CEntryQueueMgr::GetObj()->RemoveUser(user->GID);
    }
  }
}

// OFFSET: 0x00413419
// FUNCTION: fn_00750
void CZSPacketHandler::OnZI_JOB_CHANGE(const PACKET_ZI_JOB_CHANGE* packet) {
  CUserData* user = g_userMgr.SearchUser(packet->AID, packet->GID);
  if (user != NULL) {
    user->m_job = packet->job;
    if (4001 == user->m_job) {
      user->m_level = 1;
    }
    CParty* party = g_partyMgr.SearchParty(user->m_groupID);
    if (party != NULL) {
      CHARINFO_IN_GROUP* member = party->SearchMember(user->m_AID);
      if (member != NULL) {
        member->m_job = user->m_job;
        NAsyncWorkPtr workPtr(CAsyncWorkMgr::GetObj()->GetRecycleObjectPoolMgr(), CAsyncWorkUpdatePartyMemberInfo::m_cpWorkName);
        CAsyncWorkUpdatePartyMemberInfo* work = static_cast<CAsyncWorkUpdatePartyMemberInfo*>(workPtr.Get());
        if (work != NULL) {
          work->Set(user->m_groupID, user->m_GID, user->m_level, user->m_job);
          CAsyncWorkMgr::GetObj()->Request(workPtr);
        }
      }
    }
  }
}

// OFFSET: 0x0041358D
// FUNCTION: fn_00752
void CZSPacketHandler::OnZI_LOBBY_ADMISSION_ACCEPT(const PACKET_ZI_LOBBY_ADMISSION_ACCEPT* packet) {
  int zsid = CEntryQueueMgr::GetObj()->SearchZoneServerID(std::string(packet->lobbyName));
  if (zsid == -1) {
    PACKET_IZ_RESULT_LOBBY_ADMISSION_FAIL sendPacket = {};
    sendPacket.header = 0x2A5D;
    sendPacket.GID = packet->GID;
    sendPacket.result = 3;
    strncpy_s(sendPacket.queueName, sizeof(sendPacket.queueName), packet->queueName, _TRUNCATE);
    strncpy_s(sendPacket.lobbyName, sizeof(sendPacket.lobbyName), packet->lobbyName, _TRUNCATE);
    m_client->Send(sizeof(sendPacket), reinterpret_cast<char*>(&sendPacket));
    return;
  }

  PACKET_IZ_NOTIFY_LOBBY_ADMISSION_ACCEPT sendPacket = {};
  sendPacket.header = 0x2A5B;
  sendPacket.AID = packet->AID;
  sendPacket.GID = packet->GID;
  strncpy_s(sendPacket.queueName, sizeof(sendPacket.queueName), packet->queueName, _TRUNCATE);
  strncpy_s(sendPacket.lobbyName, sizeof(sendPacket.lobbyName), packet->lobbyName, _TRUNCATE);
  strncpy_s(sendPacket.mapName, sizeof(sendPacket.mapName), packet->mapName, _TRUNCATE);
  sendPacket.xPos = packet->xPos;
  sendPacket.yPos = packet->yPos;
  CZsvrMgr::GetObj()->Send(zsid, sizeof(sendPacket), reinterpret_cast<const char*>(&sendPacket));
}

// OFFSET: 0x004136B9
// FUNCTION: fn_00753
void CZSPacketHandler::OnZI_LOBBY_ADMISSION_REFUSE(const PACKET_ZI_LOBBY_ADMISSION_REFUSE* packet) {
  int zsid = CEntryQueueMgr::GetObj()->SearchZoneServerID(std::string(packet->lobbyName));
  if (zsid == -1) {
    PACKET_IZ_RESULT_LOBBY_ADMISSION_FAIL sendPacket = {};
    sendPacket.header = 0x2A61;
    sendPacket.GID = packet->GID;
    sendPacket.result = 3;
    strncpy_s(sendPacket.queueName, sizeof(sendPacket.queueName), packet->queueName, _TRUNCATE);
    strncpy_s(sendPacket.lobbyName, sizeof(sendPacket.lobbyName), packet->lobbyName, _TRUNCATE);
    m_client->Send(sizeof(sendPacket), reinterpret_cast<char*>(&sendPacket));
    return;
  }

  PACKET_IZ_NOTIFY_LOBBY_ADMISSION_REFUSE sendPacket = {};
  sendPacket.header = 0x2A5F;
  sendPacket.AID = packet->AID;
  sendPacket.GID = packet->GID;
  strncpy_s(sendPacket.queueName, sizeof(sendPacket.queueName), packet->queueName, _TRUNCATE);
  strncpy_s(sendPacket.lobbyName, sizeof(sendPacket.lobbyName), packet->lobbyName, _TRUNCATE);
  CZsvrMgr::GetObj()->Send(zsid, sizeof(sendPacket), reinterpret_cast<const char*>(&sendPacket));
}

// OFFSET: 0x004139F0
// FUNCTION: fn_00758
void CZSPacketHandler::OnZI_MEMORIALDUNGEON_SUBSCRIPTION2(int length) {
  char buffer[0x400] = {};
  if (m_recvQueue->GetData(length, buffer) == -1) {
    return;
  }
  PACKET_ZI_MEMORIALDUNGEON_SUBSCRIPTION2* packet = reinterpret_cast<PACKET_ZI_MEMORIALDUNGEON_SUBSCRIPTION2*>(buffer);
  unsigned int dungeonNameLength = packet->length - offsetof(PACKET_ZI_MEMORIALDUNGEON_SUBSCRIPTION2, dungeonName);
  packet->partyName[sizeof(packet->partyName) - 1] = 0;
  packet->dungeonName[dungeonNameLength] = 0;
  CParty* party = g_partyMgr.SearchParty(packet->partyID);
  if (party == NULL || packet->AID != party->GetMasterAID()) {
    CMemorialDungeonFileLog::GetObj()->WriteLog("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\zspackethandler.cpp", 0x11C3, 0,
                                                packet->partyID, "fail Subscription Error PartyID(%d)", packet->partyID);
    int sendLength = dungeonNameLength + sizeof(PACKET_IZ_MEMORIALDUNGEON_MSG2);
    char* sendBuffer = static_cast<char*>(_malloca(sendLength));
    if (sendBuffer == NULL) {
      NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\zspackethandler.cpp", 0x11C8,
                                            "Stack Memory Buffer is NULL.");
      return;
    }
    NMemoryHelper helper(sendBuffer, sendLength);
    PACKET_IZ_MEMORIALDUNGEON_MSG2* sendPacket =
        reinterpret_cast<PACKET_IZ_MEMORIALDUNGEON_MSG2*>(helper.Alloc(sizeof(PACKET_IZ_MEMORIALDUNGEON_MSG2)));
    sendPacket->header = 0x2A7B;
    sendPacket->notify = 0;
    sendPacket->AID = packet->AID;
    sendPacket->GID = packet->GID;
    if (dungeonNameLength > 0) {
      helper.Alloc(dungeonNameLength);
    }
    short sendPacketLength = static_cast<short>(helper.m_AllocatedSize);
    sendPacket->length = sendPacketLength;
    m_client->Send(sendPacketLength, reinterpret_cast<char*>(sendPacket));
    _freea(sendBuffer);
  } else {
    CMemorialDungeonMgr::GetObj()->Subscription(m_client->GetHSID(), packet->AID, packet->GID, std::string(packet->dungeonName),
                                            std::string(packet->partyName), packet->partyID, std::string(party->GetPartyName()));
  }
}
