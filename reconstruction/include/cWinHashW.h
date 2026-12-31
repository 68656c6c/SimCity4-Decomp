#ifndef SC4_CWINHASHW_H
#define SC4_CWINHASHW_H
// The name is ours.

#include "cHashIterW.h"
#include "gzcom.h"

struct cHashNodeW;
class cIGZWin;

struct cWinHashW
{
	cHashNodeW *Find(cIGZWin *const *key);   // 0x009DB9B1
	uint32_t Erase(cIGZWin *const *key);   // 0x009DBCDB
	cHashIterW Begin();   // 0x0097C081
	uint8_t raw[0x14];
};

#endif
