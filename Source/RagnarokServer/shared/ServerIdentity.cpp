#include "RagnarokServer/shared/ServerIdentity.h"

// OFFSET: 0x00452194
// FUNCTION: fn_02645
void ServerIdentity_Nation(SERVERIDENTITY_FUNC in_pFunc) {
  in_pFunc("_TAIWAN_VER");
}

// OFFSET: 0x004521A2
// FUNCTION: fn_02646
void ServerIdentity_Account(SERVERIDENTITY_FUNC in_pFunc) {
  in_pFunc("[account server identity start]");
  in_pFunc("__READ_SERVER_PORT_GLOBALINFO_DB\t// [2012/07/18, kimig82] Global DB\xbf\xa1\xbc\xad \xbe\xee\xc4\xab\xbf\xee\xc6\xae \xbc\xad\xb9\xf6 Port \xc1\xa4\xba\xb8\xb8\xa6 \xc0\xd0\xbe\xee\xbf\xc2\xb4\xd9.");
  in_pFunc("[account server identity end]");
}

// OFFSET: 0x004521C4
// FUNCTION: fn_02647
void ServerIdentity_Character(SERVERIDENTITY_FUNC in_pFunc) {
  in_pFunc("[character server identity start]");
  in_pFunc("__NOTIFY_ACCESSIBLE_MAPNAME_R2 //[9/10/2010] \xb0\xed\xb8\xb3\xb8\xca\xc5\xbb\xc3\xe2\xbd\xc3\xbd\xba\xc5\xdb \xb7\xe7\xbe\xc6\xb8\xa6 \xc0\xcc\xbf\xeb\xc7\xd1 \xb1\xe2\xb4\xc9\xc3\xdf\xb0\xa1");
  in_pFunc("__HSVR_READ_SERVERINFOTBL_PRIVATECOLUMN //[10/27/2012] \xbc\xad\xb9\xf6\xc0\xce\xc6\xf7\xc5\xd7\xc0\xcc\xba\xed\xc0\xc7 PrivateXXXX \xb0\xaa\xc0\xbb \xc0\xd0\xbe\xee\xbc\xad \xb8\xae\xbd\xbc\xbe\xc6\xc0\xcc\xc7\xc7\xbf\xcd\xc6\xf7\xc6\xae\xb8\xa6 \xbc\xb3\xc1\xa4\xc7\xd1\xb4\xd9-blreo");
  in_pFunc("__GR_EXPANSION_LEVEL_185_65 //[2018/05/23, jkcha,mjkim] 3\xc2\xf7\xc1\xf7\xbe\xf7\xb1\xba \xb7\xb9\xba\xa7\xc8\xae\xc0\xe5(\xc4\xb3\xb8\xaf\xc5\xcd:185,\xc1\xf7\xbe\xf7:65)http://ro1.rag.co.kr/redmine/issues/8193 ");
  in_pFunc("[character server identity end]");
}
