#ifndef SC4_CS3DTRANSFORM_H
#define SC4_CS3DTRANSFORM_H
// cS3DTransform: rotation, position and scale of a model (0x38 bytes). The class name is the original one; the names of the members are ours.
#include "cS3DMatrix3.h"

struct cS3DTransform
{
	enum { kTranslated = 1, kScaled = 2, kRotated = 4 };   // the bits of changeFlags

	__forceinline cS3DTransform() : changeCount(0), changeFlags(0) { SetIdentity(); }
	// For the sources that show the fill of the vector constructor: see cS3DVector3.h.
	__forceinline explicit cS3DTransform(const float &all) : changeCount(0), changeFlags(0), rotation(all), position(all) { SetIdentity(); }
	__forceinline cS3DTransform(const cS3DTransform &other) : changeCount(0), rotation(other.rotation), position(other.position), scale(other.scale)
	{
		changeFlags = other.changeFlags;
	}
	__forceinline cS3DTransform &operator=(const cS3DTransform &other)
	{
		++changeCount;
		rotation = other.rotation;
		position = other.position;
		scale = other.scale;
		changeFlags = other.changeFlags;
		return *this;
	}

	__forceinline void SetIdentity()
	{
		rotation.SetIdentity();
		scale = 1.0f;
		position.Set(0.0f, 0.0f, 0.0f);
		changeFlags = 0;
		changeCount = 0;
	}
	// Only a transform that something was set in changes, and the change is counted.
	__forceinline void Reset()
	{
		if (changeFlags) {
			rotation.SetIdentity();
			scale = 1.0f;
			position.Set(0.0f, 0.0f, 0.0f);
			changeFlags = 0;
			++changeCount;
		}
	}
	__forceinline void SetPosition(const cS3DVector3 &newPosition)
	{
		position = newPosition;
		changeFlags |= kTranslated;
		++changeCount;
	}
	__forceinline void SetScale(float newScale)
	{
		scale = newScale;
		if (newScale == 1.0f)
			changeFlags &= ~kScaled;
		else
			changeFlags |= kScaled;
		++changeCount;
	}
	__forceinline void SetRotation(const cS3DMatrix3 &newRotation)
	{
		rotation = newRotation;
		changeFlags |= kRotated;
		++changeCount;
	}
	__forceinline void ClearRotation()
	{
		if (changeFlags & kRotated) {
			rotation.SetIdentity();
			changeFlags &= ~kRotated;
			++changeCount;
		}
	}
	__forceinline void RotateX(float angle)
	{
		rotation.RotateX(angle);
		changeFlags |= kRotated;
		++changeCount;
	}
	__forceinline void RotateY(float angle)
	{
		rotation.RotateY(angle);
		changeFlags |= kRotated;
		++changeCount;
	}
	__forceinline void RotateZ(float angle)
	{
		rotation.RotateZ(angle);
		changeFlags |= kRotated;
		++changeCount;
	}
	__forceinline void TransformVector(cS3DVector3 &vector) const
	{
		vector = rotation * vector;
		vector *= scale;
	}
	__forceinline void TransformPoint(cS3DVector3 &point) const
	{
		point = rotation * point;
		point *= scale;
		point += position;
	}

	unsigned char changeCount;    // goes up with every change
	unsigned char changeFlags;    // what was set in: kTranslated ...
	cS3DMatrix3 rotation;         // +0x04
	cS3DVector3 position;         // +0x28
	float scale;                  // +0x34
};

#endif
