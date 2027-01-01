#ifndef SC4_CISC4VIEWOBJECT3D_H
#define SC4_CISC4VIEWOBJECT3D_H
// cISC4ViewObject3D (IID 0xC989F960): something that cSC43DRender draws together with the city, such as the terrain. 5 slots, all pure in its
// own class table (0x00A881C0). The Mac class tables name the class, its slots and their arguments (work/gx/classtables/pureslots.tsv).
// Results: 0x0075BFD0 and 0x00752700 of cSTETerrainView3D. Pick() writes the three coordinates of the place that the ray hits (0x00752700,
// through 0x0075A230 to 0x005D6FF0). Names of parameters are ours.
#include "gzcom.h"

class SC4DrawContext;
struct cS3DVector3;

class cISC4ViewObject3D : public cIGZUnknown
{
public:
	virtual bool Update(SC4DrawContext *context) = 0;   // slot 3
	virtual bool Pick(const cS3DVector3 &origin, const cS3DVector3 &direction, SC4DrawContext *context, float *hit) = 0;
};

#endif
