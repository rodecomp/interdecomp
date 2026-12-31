#pragma once

typedef void (*SERVERIDENTITY_FUNC)(const char* in_pText);

void fn_02644(SERVERIDENTITY_FUNC in_pFunc);
void ServerIdentity_Nation(SERVERIDENTITY_FUNC in_pFunc);
void ServerIdentity_Account(SERVERIDENTITY_FUNC in_pFunc);
void ServerIdentity_Character(SERVERIDENTITY_FUNC in_pFunc);
