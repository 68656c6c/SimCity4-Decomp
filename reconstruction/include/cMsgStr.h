#ifndef SC4_CMSGSTR_H
#define SC4_CMSGSTR_H

#include "cTEStr.h"
#include "cTEVBase.h"

struct cTETmpStr;

class cMsgStr : public cTEVBase, public cTEStr
{
public:
	cMsgStr();   // 0x00578390 (a cRZString)
	cMsgStr(const cMsgStr &s, uint32_t pos, uint32_t n);   // 0x00408BE0
	~cMsgStr();   // 0x00414250
	cMsgStr &operator=(const cTETmpStr &src);   // 0x00424380
	uint32_t refCount;
};

#endif
