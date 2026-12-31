#ifndef SC4_CS3DMATRIX3_H
#define SC4_CS3DMATRIX3_H
// cS3DMatrix3: the engine's 3 by 3 matrix, three rows (0x24 bytes). The class name is the original one; the names of the members are ours.
#include "cS3DVector3.h"

struct cS3DMatrix3
{
	__forceinline cS3DMatrix3() {}
	// For the sources that show the fill of the vector constructor: see cS3DVector3.h.
	__forceinline explicit cS3DMatrix3(const float &all)
	{
		rows[0] = cS3DVector3(all);
		rows[1] = cS3DVector3(all);
		rows[2] = cS3DVector3(all);
	}
	__forceinline cS3DMatrix3(const cS3DVector3 &row0, const cS3DVector3 &row1, const cS3DVector3 &row2)
	{
		rows[0] = row0;
		rows[1] = row1;
		rows[2] = row2;
	}
	__forceinline cS3DMatrix3(const cS3DMatrix3 &other)
	{
		rows[0] = other.rows[0];
		rows[1] = other.rows[1];
		rows[2] = other.rows[2];
	}
	__forceinline cS3DMatrix3 &operator=(const cS3DMatrix3 &other)
	{
		rows[0] = other.rows[0];
		rows[1] = other.rows[1];
		rows[2] = other.rows[2];
		return *this;
	}

	__forceinline cS3DVector3 GetColumn(int index) const { return cS3DVector3(rows[0][index], rows[1][index], rows[2][index]); }
	__forceinline void SetColumn(int index, const cS3DVector3 &column)
	{
		rows[0][index] = column.x;
		rows[1][index] = column.y;
		rows[2][index] = column.z;
	}
	__forceinline void SetIdentity()
	{
		SetColumn(0, cS3DVector3(1.0f, 0.0f, 0.0f));
		SetColumn(1, cS3DVector3(0.0f, 1.0f, 0.0f));
		SetColumn(2, cS3DVector3(0.0f, 0.0f, 1.0f));
	}
	__forceinline void RotateX(float angle)
	{
		float cosine = (float)cos(angle);
		float sine = (float)sin(angle);
		cS3DVector3 up = GetColumn(1);
		cS3DVector3 front = GetColumn(2);
		SetColumn(1, up * cosine + front * sine);
		SetColumn(2, up * -sine + front * cosine);
	}
	__forceinline void RotateY(float angle)
	{
		float cosine = (float)cos(angle);
		float sine = (float)sin(angle);
		cS3DVector3 side = GetColumn(0);
		cS3DVector3 front = GetColumn(2);
		SetColumn(0, side * cosine - front * sine);
		SetColumn(2, side * sine + front * cosine);
	}
	__forceinline void RotateZ(float angle)
	{
		float cosine = (float)cos(angle);
		float sine = (float)sin(angle);
		cS3DVector3 side = GetColumn(0);
		cS3DVector3 up = GetColumn(1);
		SetColumn(0, side * cosine + up * sine);
		SetColumn(1, side * -sine + up * cosine);
	}

	__forceinline cS3DVector3 operator*(const cS3DVector3 &vector) const
	{
		return cS3DVector3(rows[0].Dot(vector), rows[1].Dot(vector), rows[2].Dot(vector));
	}

	cS3DVector3 rows[3];
};

#endif
