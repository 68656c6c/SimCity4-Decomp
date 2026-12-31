#ifndef SC4_CS3DMODELINSTANCEBASE_H
#define SC4_CS3DMODELINSTANCEBASE_H

struct cS3DBox3;

class cS3DModelInstanceBase
{
public:
	virtual void GetBoundingBox(cS3DBox3 *box);
};

#endif
