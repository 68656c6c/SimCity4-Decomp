#ifndef SC4_CPTR48_H
#define SC4_CPTR48_H

#include "gzcom.h"

struct cPtr48 { cIGZUnknown *p; cPtr48() : p(0) {} ~cPtr48() { if (p) p->Release(); } };

#endif
