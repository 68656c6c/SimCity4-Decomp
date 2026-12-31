#ifndef SC4_CTEXTUREWEIGHTS_H
#define SC4_CTEXTUREWEIGHTS_H

#include "cTextureWeight.h"

struct cTextureWeights
{
	cTextureWeight weights[3];
	unsigned char GetAlpha(unsigned long texture) const
	{
		for (int i = 0; i < 3; ++i)
		{
			if (weights[i].texture == texture)
				return weights[i].alpha;
			if (weights[i].texture == 0)
				return 0;
		}
		return 0;
	}
};

#endif
