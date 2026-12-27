// cSC4CameraControl_007CC290::UpdateCameraPositionParams (0x7CC290; name from the integrated caller at 0x7CDC50; member names inferred).
// One component of a vector: a float with its own assignment (inferred; the binary keeps the by-value copy of the fill
// value on the stack, which a plain float never does; same in 005A8ED0, 005EE360, 005B0FE0).
struct cVectorComponent_007CC290
{
	float value;
	cVectorComponent_007CC290() {}
	cVectorComponent_007CC290 &operator=(const cVectorComponent_007CC290 &other) { value = other.value; return *this; }
};
extern cVectorComponent_007CC290 DAT_00b4e268_007CC290;                          // fill value of an unset vector component

struct cS3DVector2_007CC290
{
	cVectorComponent_007CC290 component[2];
	cS3DVector2_007CC290() { Fill(DAT_00b4e268_007CC290); }
	cS3DVector2_007CC290(float x, float y) { component[0].value = x; component[1].value = y; }
	void Fill(cVectorComponent_007CC290 value)
	{
		for (int i = 0; i < 2; ++i)
			component[i] = value;
	}
	float &X() { return component[0].value; }
	float &Y() { return component[1].value; }
	float X() const { return component[0].value; }
	float Y() const { return component[1].value; }
	cS3DVector2_007CC290(const cS3DVector2_007CC290 &other) { component[0] = other.component[0]; component[1] = other.component[1]; }
	cS3DVector2_007CC290 &operator=(const cS3DVector2_007CC290 &other) { component[0] = other.component[0]; component[1] = other.component[1]; return *this; }
	cS3DVector2_007CC290 &operator+=(const cS3DVector2_007CC290 &other) { X() += other.X(); Y() += other.Y(); return *this; }
};
struct cS3DVector3_007CC290
{
	float x, y, z;
	cS3DVector3_007CC290() {}
	cS3DVector3_007CC290(float x, float y, float z) : x(x), y(y), z(z) {}
	cS3DVector3_007CC290(const cS3DVector3_007CC290 &other) : x(other.x), y(other.y), z(other.z) {}
	cS3DVector3_007CC290 &operator=(const cS3DVector3_007CC290 &other) { x = other.x; y = other.y; z = other.z; return *this; }
	float LengthSquared() const { return x * x + y * y + z * z; }
	cS3DVector3_007CC290 operator-() const { return cS3DVector3_007CC290(-x, -y, -z); }
};
inline cS3DVector3_007CC290 operator+(const cS3DVector3_007CC290 &a, const cS3DVector3_007CC290 &b) { return cS3DVector3_007CC290(a.x + b.x, a.y + b.y, a.z + b.z); }
inline cS3DVector3_007CC290 operator-(const cS3DVector3_007CC290 &a, const cS3DVector3_007CC290 &b) { return cS3DVector3_007CC290(a.x - b.x, a.y - b.y, a.z - b.z); }
inline cS3DVector3_007CC290 operator*(const cS3DVector3_007CC290 &a, float scale) { return cS3DVector3_007CC290(a.x * scale, a.y * scale, a.z * scale); }
inline cS3DVector2_007CC290 operator+(const cS3DVector2_007CC290 &a, const cS3DVector2_007CC290 &b) { return cS3DVector2_007CC290(a.X() + b.X(), a.Y() + b.Y()); }
inline cS3DVector2_007CC290 operator*(const cS3DVector2_007CC290 &a, float scale) { cS3DVector2_007CC290 result(0.0f, 0.0f); result.X() = a.X() * scale; result.Y() = a.Y() * scale; return result; }
inline float Dot_007CC290(const cS3DVector3_007CC290 &a, const cS3DVector3_007CC290 &b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
struct sPlanePosition_007CC290 { cS3DVector2_007CC290 position, pixels; };
struct cS3DVector4_007CC290 { float x, y, z, w; };

struct cS3DTransform_007CC290
{
	float flags;                                               // type unknown
	cS3DVector3_007CC290 row[3];
};
class cS3DCamera_007CC290
{
public:
	void SetPosition(const cS3DVector3_007CC290 *position);
	void SetLookAt(const cS3DVector3_007CC290 *target, const cS3DVector3_007CC290 *up);
	void SetPixelOffset(const cS3DVector2_007CC290 *offset);
	bool Project(const cS3DVector3_007CC290 *point, cS3DVector3_007CC290 *screen_007CC290);
	const cS3DTransform_007CC290 *ViewTransform();
};
extern "C" void __cdecl PointAndVectorToPlaneEquation_007CC290(const cS3DVector3_007CC290 *point, const cS3DVector3_007CC290 *normal, cS3DVector4_007CC290 *plane);

// float to int through the mantissa of a large float, corrected when the value is a whole number
inline int FloorToInt_007CC290(float value)
{
	float shifted = (value - 0.5f) + 12582912.0f;
	int result = *reinterpret_cast<int *>(&shifted) - 0x4B400000;
	int next = result + 1;
	if (value == (float)next)
		result = next;
	return result;
}

class cSC4CameraControl_007CC290
{
public:
	void UpdateCameraPositionParams();
	void ConvertTarget_007CC290(cS3DVector3_007CC290 *target, int rotation);                     // 0x7CBA10
	void GetViewPlanePosition_007CC290(const cS3DVector3_007CC290 *point, cS3DVector2_007CC290 *result);
private:
	char pad_0x00[0x0c];
	cS3DCamera_007CC290 *camera;                                        // +0x0c
	cS3DVector3_007CC290 targetPlusOffset;                              // +0x10
	cS3DVector3_007CC290 target;                                        // +0x1c
	char pad_0x28[0x38 - 0x28];
	cS3DVector3_007CC290 cameraPosition;                                // +0x38
	cS3DVector3_007CC290 lookAt;                                        // +0x44
	char pad_0x50[0x5c - 0x50];
	cS3DVector3_007CC290 viewDirection;                                 // +0x5c
	cS3DVector3_007CC290 viewUp;                                        // +0x68
	cS3DVector3_007CC290 viewRight;                                     // +0x74
	cS3DVector4_007CC290 viewPlane;                                     // +0x80
	sPlanePosition_007CC290 planePosition;                              // +0x90
	sPlanePosition_007CC290 previousPlanePosition;                      // +0xa0
	cS3DVector2_007CC290 pixelOffset;                                    // +0xb0
	char pad_0xb8[0x10c - 0xb8];
	int rotation;                                              // +0x10c
	char pad_0x110[0x138 - 0x110];
	float pixelsPerUnit;                                       // +0x138
	cS3DVector3_007CC290 cameraOffset;                                  // +0x13c
};
#pragma code_seg(".text$007CC290")
void cSC4CameraControl_007CC290::UpdateCameraPositionParams()
{
	ConvertTarget_007CC290(&target, rotation);
	targetPlusOffset = target + cameraOffset;
	cS3DVector3_007CC290 toLookAt = lookAt - target;
	float t = 0.0f;
	float lengthSquared = cameraOffset.LengthSquared();
	if (lengthSquared > 0.0f)
		t = 1.0f - Dot_007CC290(toLookAt, cameraOffset) / lengthSquared;
	cameraPosition = cameraOffset * t + lookAt;
	camera->SetPosition(&cameraPosition);
	{
		camera->SetLookAt(&lookAt, &cS3DVector3_007CC290(0.0f, 1.0f, 0.0f));
		{
			cS3DVector2_007CC290 noOffset;
			camera->SetPixelOffset(&noOffset);
		}
		cS3DVector3_007CC290 screen_007CC290(DAT_00b4e268_007CC290.value, DAT_00b4e268_007CC290.value, DAT_00b4e268_007CC290.value);
		camera->Project(&target, &screen_007CC290);
		float fractionX = screen_007CC290.x - (float)FloorToInt_007CC290(screen_007CC290.x);
		float fractionY = -(screen_007CC290.y - (float)FloorToInt_007CC290(screen_007CC290.y));
		cS3DVector2_007CC290 offset(fractionX, fractionY);
		offset += pixelOffset;
		camera->SetPixelOffset(&offset);

		const cS3DVector3_007CC290 *row = camera->ViewTransform()->row;
		viewDirection = -row[2];
		viewRight = row[0];
		viewUp = row[1];
		PointAndVectorToPlaneEquation_007CC290(&cameraPosition, &viewDirection, &viewPlane);

		previousPlanePosition.position = planePosition.position;
		previousPlanePosition.pixels = planePosition.pixels;
		GetViewPlanePosition_007CC290(&cameraPosition, &planePosition.position);
		planePosition.pixels = planePosition.position * pixelsPerUnit + offset;
	}
}
#pragma code_seg()

// submitted: noratheexplora; model Claude Opus 5.6
