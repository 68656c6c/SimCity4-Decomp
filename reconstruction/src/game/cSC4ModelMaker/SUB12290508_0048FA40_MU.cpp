#include "cISC4NetworkOccupant.h"
#include "cISC4TrafficNetworkMap.h"
#include "cISTETerrain.h"
#include "cS3DTransform.h"
#include "cSC4ModelMaker.h"
#include "cSCPropertyHelp.h"
#include "SC4ViewUtilities.h"

#include <math.h>
#pragma intrinsic(sin, cos, sqrt)

// One component of a vector as a struct around the float (inferred; the binary keeps the by-value copy of the fill
// value on the stack, which a plain float never does; same in 007CC290, 005A8ED0, 005EE360).
struct cVectorComponent_0048FA40
{
	float value;
};
inline void Fill(cS3DVector3 &vector, cVectorComponent_0048FA40 fill)
{
	for (int i = 0; i < 3; ++i)
		(&vector.x)[i] = fill.value;
}

extern cVectorComponent_0048FA40 DAT_00b216f8_0048FA40;   // fill value of a vector component that is not set
extern const float g_one_b0947c_0048FA40;   // 0x00B0947C (1.0f)
extern cISC4TrafficNetworkMap *DAT_00b43d54;

float GetRotationAngle(int32_t orientation);   // 0x007F6CB0
void RotateAbout_0048FA40(const cS3DVector3 &origin, const cS3DVector3 &point, float angle, int axis, cS3DVector3 *result);   // 0x005D7710

// codegen-only: forced, the original expands every call (tested plain: worse)
__forceinline void Normalize(cS3DVector3 &vector)
{
	float inverse = g_one_b0947c_0048FA40 / vector.Length();
	vector.x *= inverse;
	vector.y *= inverse;
	vector.z *= inverse;
}

// Copies a vector through an index that is looked up. With the plain copy of cS3DVector3.h 11 instructions come out in another order.
inline const float &Component(const cS3DVector3 &vector, int i) { return i == 0 ? vector.x : i == 1 ? vector.y : vector.z; }
inline void Assign(cS3DVector3 &to, const cS3DVector3 &from)
{
	to.x = Component(from, 0);
	to.y = Component(from, 1);
	to.z = Component(from, 2);
}

// The rotation about x, y and z in turn.
// codegen-only: forced (tested: as a plain function cl calls it)
__forceinline void SetRotationAngles(cS3DMatrix3 &rotation, float angleX, float angleY, float angleZ)
{
	float cosX = (float)cos(angleX);
	float sinX = (float)sin(angleX);
	float cosY = (float)cos(angleY);
	float sinY = (float)sin(angleY);
	float cosZ = (float)cos(angleZ);
	float sinZ = (float)sin(angleZ);
	float sinYcosX = sinY * cosX;
	float sinYsinX = sinY * sinX;
	rotation.rows[0][0] = cosZ * cosY;
	rotation.rows[0][1] = -(sinZ * cosY);
	rotation.rows[0][2] = sinY;
	rotation.rows[1][0] = sinYsinX * cosZ + sinZ * cosX;
	rotation.rows[1][1] = cosZ * cosX - sinYsinX * sinZ;
	rotation.rows[1][2] = -(cosY * sinX);
	rotation.rows[2][0] = sinZ * sinX - sinYcosX * cosZ;
	rotation.rows[2][1] = sinYcosX * sinZ + cosZ * sinX;
	rotation.rows[2][2] = cosY * cosX;
}

// Position and rotation of a model, tilted to the ground when the occupant asks for it.
#pragma code_seg(".text$0048FA40")
void cSC4ModelMaker::FindModelTransform(cISCPropertyHolder *properties, bool isFixed, int32_t orientation, const float *position, const float *offset, cS3DTransform *transform)
{
	bool followsGround = false;
	cSCPropertyHelp::GetPropertyValue(properties, 0x69f14d33, followsGround);
	cS3DVector3 origin;
	Fill(origin, DAT_00b216f8_0048FA40);
	float angle;
	if (isFixed)
	{
		angle = GetRotationAngle(orientation);
		if (offset)
		{
			origin.x = position[0] + offset[0];
			origin.y = position[1] + offset[1];
			origin.z = position[2] + offset[2];
		}
		else
			Assign(origin, *(const cS3DVector3 *)position);
	}
	else
	{
		angle = -viewUtilities->rotationAngle;
		if (offset)
		{
			float turn = GetRotationAngle(orientation);
			RotateAbout_0048FA40(cS3DVector3(0.0f, 0.0f, 0.0f), *(const cS3DVector3 *)offset, -turn, 1, &origin);
			origin.x += position[0];
			origin.y = position[1] + offset[1];
			origin.z += position[2];
		}
		else
			Assign(origin, *(const cS3DVector3 *)position);
	}
	SetRotationAngles(transform->rotation, 0.0f, angle, 0.0f);
	transform->changeFlags |= cS3DTransform::kRotated;
	++transform->changeCount;
	if (followsGround)
	{
		cISC4NetworkOccupant *network = DAT_00b43d54->FindNetworkOccupant(position, 0x1f4f, true);
		if (network || !terrain->IsPointHidden(position[0], position[2]))
		{
			// three plain values: unlike origin, the binary keeps no by-value copy of the fill value here
			cS3DVector3 up(DAT_00b216f8_0048FA40.value, DAT_00b216f8_0048FA40.value, DAT_00b216f8_0048FA40.value);
			if (network)
			{
				Assign(up, network->GetNormal(position[0], position[2]));
				Normalize(up);
			}
			else
				terrain->GetFaceNormal(position[0], position[2], up);
			if (up.y != 1.0f)
			{
				if (up.y < 0.866f)
				{
					if (up.x > 0.5f)
					{
						up.x = 0.5f;
						Normalize(up);
					}
					if (up.y < 0.866f && up.z > 0.5f)
					{
						up.z = 0.5f;
						Normalize(up);
					}
				}
				cS3DVector3 zero(0.0f, 0.0f, 0.0f);
				cS3DVector3 forward(0.0f, 0.0f, 1.0f);
				RotateAbout_0048FA40(zero, forward, -angle, 1, &forward);
				cS3DVector3 side;
				Fill(side, DAT_00b216f8_0048FA40);
				Assign(side, up.Cross(forward));
				Normalize(side);
				Assign(forward, side.Cross(up));
				transform->rotation.rows[0].Set(side.x, up.x, forward.x);
				transform->rotation.rows[1].Set(side.y, up.y, forward.y);
				transform->rotation.rows[2].Set(side.z, up.z, forward.z);
				transform->changeFlags |= cS3DTransform::kRotated;
				++transform->changeCount;
			}
		}
	}
	transform->SetPosition(origin);
}
#pragma code_seg()
