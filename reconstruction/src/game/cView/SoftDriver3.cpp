// nSGLDX7-family software driver, part 4: texture-stage and state-word setters
// (view at object +8; see w18_dxa.cpp for the conventions).
typedef unsigned char u8;
typedef unsigned int u32;
typedef int i32;

struct sRS   // state word at +0x90 (bit layout inferred)
{
	u32 blendSrc : 3;
	u32 blendDst : 3;
	u32 alphaFunc : 3;
	u32 depthFunc : 3;
	u32 depthWrite : 1;
	u32 colorWrite : 1;
	u32 textureEnable : 1;
	u32 pad15 : 2;
	u32 texEnvMode : 3;
	u32 pad20 : 1;
	u32 minFilter : 3;
	u32 magFilter : 3;
};
struct sTS   // texture state word at +0x94
{
	u32 pad : 8;
	u32 wrapS : 2;
	u32 wrapT : 2;
};
#define RS (*(sRS *)((char *)this + 0x90))
#define TS (*(sTS *)((char *)this + 0x94))
#define W(o) (*(u32 *)((char *)this + (o)))
#define STAGE(o) (*(u32 *)((char *)this + W(0x230) * 32 + (o)))   // 32-byte stage records at +0x238

struct cView
{
	void TexStageCoord(u32 coord);
	void UpdateDepthOffset(u32 value);
	void TexEnv(u32 target, u32 paramType, u32 mode);
	char unknown_0x00[0x90]; u32 field_0x90; char unknown_0x94[0x124]; float field_0x1b8; u32 field_0x1bc; char unknown_0x1c0[0xe];
	u8 field_0x1ce; char unknown_0x1cf[0x4]; u8 field_0x1d3; char unknown_0x1d4[0x50]; u32 field_0x224; char unknown_0x228[0x8];
	u32 field_0x230; char unknown_0x234[0x18]; u32 field_0x24c; u32 field_0x250;
};

#pragma code_seg(".text$008DBDA0")
void cView::TexStageCoord(u32 coord)
{
	if (coord == 0x10)
	{
		field_0x1d3 = 1;
		STAGE(0x244) = field_0x230 * 8;
		STAGE(0x248) = field_0x224 + field_0x230 * 8;
	}
	else
	{
		STAGE(0x244) = coord * 8;
		STAGE(0x248) = field_0x224 + coord * 8;
	}
}

#pragma code_seg(".text$008DC0F0")
void cView::UpdateDepthOffset(u32 value)
{
	field_0x1bc = value;
	switch (RS.depthFunc)
	{
	case 2:
	case 3:
		field_0x1b8 = 0.5f - (float)(i32)value;
		break;
	case 4:
	case 5:
		field_0x1b8 = 0.5f + (float)(i32)value;
		break;
	default:
		field_0x1b8 = 0.5f;
	}
}

#pragma code_seg(".text$008DB210")
void cView::TexEnv(u32 target, u32 paramType, u32 mode)
{
	if (field_0x230 == 0)
	{
		switch (mode)
		{
		case 0:
		{
			u32 t = field_0x90 & 0xfff1ffff;
			field_0x24c = 0xffffffff;
			field_0x250 = 0xffffff;
			field_0x90 = t;
			field_0x1ce = 1;
			return;
		}
		case 1:
			field_0x24c = 0;
			field_0x250 = 0;
			RS.texEnvMode = 1;
			field_0x1ce = 1;
			return;
		case 3:
		{
			u32 t = (field_0x90 & 0xfff7ffff) | 0x60000;
			field_0x24c = 0;
			field_0x250 = 0;
			field_0x90 = t;
			break;
		}
		case 2:
			field_0x24c = 0;
			field_0x250 = 0;
			RS.texEnvMode = 2;
			field_0x1ce = 1;
			return;
		case 4:
		{
			u32 t = (field_0x90 & 0xfff9ffff) | 0x80000;
			field_0x24c = 0;
			field_0x250 = 0;
			field_0x90 = t;
			break;
		}
		}
		field_0x1ce = 1;
	}
}

#pragma code_seg()
