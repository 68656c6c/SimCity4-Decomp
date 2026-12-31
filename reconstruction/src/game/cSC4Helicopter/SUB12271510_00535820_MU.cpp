// cSC4Helicopter_00535820::GetNewDirection: picks a random point of the city, at least 100 above the ground there, and gives the
// direction from `position` to it.
#include <algorithm>
#include <math.h>
#pragma intrinsic(sqrt)
#include "cRZRandom.h"
#include "cISC4City.h"
#include "cS3DVector3.h"

extern const float DAT_00b09b34_00535820;   // 1.0f

__forceinline float LengthSquared_00535820(const cS3DVector3 &self)
{
		float sum = self.z * self.z;
		sum += self.y * self.y;
		sum += self.x * self.x;
		return sum;
	}

__forceinline float Length(const cS3DVector3 &self)
{ return (float)sqrt(LengthSquared_00535820(self)); }

__forceinline void Normalize(cS3DVector3 &self)
{
		float length = Length(self);
		if (length > 0.0f)
			self *= DAT_00b09b34_00535820 / length;
	}

extern cISC4City *DAT_00b43cec_00535820;
// The binary loads the city once for both calls of a product and again for the next product.
inline cISC4City *GetCity_00535820() { return DAT_00b43cec_00535820; }
extern cRZRandomSuper *DAT_00b21af4_00535820;

class cSC4Helicopter_00535820
{
public:
	float GetAltitude_00535820(const cS3DVector3 &at);          // 0x004FB0B0
	void GetNewDirection(const cS3DVector3 &position, cS3DVector3 &direction);
};

#pragma code_seg(".text$00535820")
void cSC4Helicopter_00535820::GetNewDirection(const cS3DVector3 &position, cS3DVector3 &direction)
{
	float width = GetCity_00535820()->CellWidthX() * (float)GetCity_00535820()->CellCountX();
	float depth = GetCity_00535820()->CellWidthZ() * (float)GetCity_00535820()->CellCountZ();
	direction.x = (float)DAT_00b21af4_00535820->RandomDoubleRangeUniform(0.0, width);
	direction.z = (float)DAT_00b21af4_00535820->RandomDoubleRangeUniform(0.0, depth);
	float altitude = GetAltitude_00535820(direction);
	direction[1] = std::max(position[1], altitude + 100.0f);
	direction -= position;
	Normalize(direction);
}
#pragma code_seg()
