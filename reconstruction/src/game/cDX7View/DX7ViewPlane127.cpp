// nSGLDX7::cDX7View small method (/O2): stores two columns of a 4x4 matrix and transforms
// them by the matrix at +0xC4. Names inferred.
typedef unsigned char u8;
typedef unsigned int u32;

#define F(o) ((float *)((char *)this + (o)))

void MulVecMat(float *out, const float *v, const float *m);   // 0x008DA830

struct cDX7View
{
	void SetPlaneColumns(const u32 *m, u32 a, u32 b, u32 c);
	char unknown_0x00[0x1d2]; u8 field_0x1d2; char unknown_0x1d3[0x1]; u32 field_0x1d4; u32 field_0x1d8; u32 field_0x1dc;
	u32 field_0x1e0; u32 field_0x1e4; u32 field_0x1e8; u32 field_0x1ec; u32 field_0x1f0; char unknown_0x1f4[0x3c];
	u32 field_0x230;
};

#pragma code_seg(".text$008DBE20")
void cDX7View::SetPlaneColumns(const u32 *m, u32 a, u32 b, u32 c)
{
	if (field_0x230 > 0)
		return;
	if (m)
	{
		field_0x1d2 = 1;
		field_0x1d4 = m[0];
		field_0x1e4 = m[1];
		field_0x1d8 = m[4];
		field_0x1e8 = m[5];
		field_0x1dc = m[8];
		field_0x1ec = m[9];
		field_0x1e0 = m[12];
		field_0x1f0 = m[13];
		MulVecMat(F(0x1f4), F(0x1d4), F(0xc4));
		MulVecMat(F(0x204), F(0x1e4), F(0xc4));
	}
	else
		field_0x1d2 = 0;
}
#pragma code_seg()
