#ifndef SC4_CMEMBER170_H
#define SC4_CMEMBER170_H

#include "gzcom.h"

// destructor is a function of its own)
struct cMember170 {
	cMember170(uint32_t n);
 ~cMember170(); uint8_t d[0x1C]; int32_t selectionRule; int32_t maxSelection; };   // 0x00A6D837

#endif
