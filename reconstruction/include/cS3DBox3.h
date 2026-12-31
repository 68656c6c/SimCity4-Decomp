#ifndef SC4_CS3DBOX3_H
#define SC4_CS3DBOX3_H

#include "cS3DVector3.h"

struct cS3DBox3 {
	cS3DVector3 min;
	cS3DVector3 max;
	// an empty box: the minimum is above the maximum
	__forceinline cS3DBox3() { min.Set(1.0f, 1.0f, 1.0f); max.Set(0.0f, 0.0f, 0.0f); }
};

#endif
