#include <string.h>
#pragma intrinsic(memset)
// cS3DModelInstanceAnimatedSprite_007FDCB0::cS3DModelInstanceAnimatedSprite_007FDCB0: a model instance that shows an animated, camera
// facing sprite. Members as in UpdateCorners (007FE400); transform and default values as in the integrated constructor
// 00802950 of the other model instance class.
extern float DAT_00b4e65c_007FDCB0;   // the default value of an unset vector component

struct cS3DVector3_007FDCB0
{
	float x, y, z;
	cS3DVector3_007FDCB0() : x(DAT_00b4e65c_007FDCB0), y(DAT_00b4e65c_007FDCB0), z(DAT_00b4e65c_007FDCB0) {}
	cS3DVector3_007FDCB0(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
	cS3DVector3_007FDCB0(const cS3DVector3_007FDCB0 &other) : x(other.x), y(other.y), z(other.z) {}
	void Set(float ax, float ay, float az) { x = ax; y = ay; z = az; }
	float &operator[](int i) { return (&x)[i]; }
};
struct cS3DMatrix3_007FDCB0
{
	cS3DVector3_007FDCB0 rows[3];
	// codegen-only: __forceinline, tested alone as a plain constructor: cl calls it (0.200), the original expands it
	__forceinline cS3DMatrix3_007FDCB0() {}
	void SetColumn_007FDCB0(int i, const cS3DVector3_007FDCB0 &v) { rows[0][i] = v.x; rows[1][i] = v.y; rows[2][i] = v.z; }
	void SetIdentity()
	{
		SetColumn_007FDCB0(0, cS3DVector3_007FDCB0(1.0f, 0.0f, 0.0f));
		SetColumn_007FDCB0(1, cS3DVector3_007FDCB0(0.0f, 1.0f, 0.0f));
		SetColumn_007FDCB0(2, cS3DVector3_007FDCB0(0.0f, 0.0f, 1.0f));
	}
};
struct cS3DTransform_007FDCB0
{
	unsigned char changeCount_007FDCB0;
	unsigned char changeFlags_007FDCB0;
	cS3DMatrix3_007FDCB0 rotation;   // +0x04
	cS3DVector3_007FDCB0 position;   // +0x28
	float scale;            // +0x34
	// codegen-only: __forceinline, tested alone as a plain constructor: cl calls it (0.165), the original expands it
	__forceinline cS3DTransform_007FDCB0() : changeCount_007FDCB0(0), changeFlags_007FDCB0(0) { SetIdentity(); }
	void SetIdentity()
	{
		rotation.SetIdentity();
		scale = 1.0f;
		position.Set(0.0f, 0.0f, 0.0f);
		changeFlags_007FDCB0 = 0;
		changeCount_007FDCB0 = 0;
	}
};
struct cS3DBox3_007FDCB0
{
	cS3DVector3_007FDCB0 min, max;
	cS3DBox3_007FDCB0() : min(0.0f, 0.0f, 0.0f), max(1.0f, 1.0f, 1.0f) {}
};
struct sSpriteFrame_007FDCB0         // size and origin in pixels
{
	unsigned int texture;
	float width, height;    // +0x04
	float originX, originY; // +0x0c
};
struct sSpriteVertex_007FDCB0
{
	float x, y, z;
	unsigned char blue, green, red, alpha;   // +0x0c
	float u, v;
};
class cSC4PackedRenderState_007FDCB0
{
public:
	cSC4PackedRenderState_007FDCB0() : state(0), mask(0) {}
	void Set(bool a, bool b, bool c, bool d, bool e, int mode, bool g, int h, int i, int j, int k, float l, int m, int n);   // 0x007D2B50
	unsigned int state, mask;
};
struct sPoolNode_007FDCB0            // 8 bytes, taken from the pool below
{
	int field_0x00;
	int field_0x04;
};
class cNodePool_007FDCB0
{
public:
	virtual void vfn_0x00_007FDCB0();
	struct sChunk_007FDCB0
	{
		sChunk_007FDCB0 *next, *previous;
		void *freeList;     // +0x08
		int usedCount;      // +0x0c
	};
	sChunk_007FDCB0 *current;        // +0x04
	sChunk_007FDCB0 *full;           // +0x08
	void *UseNextChunk_007FDCB0();   // 0x0090CF9A
	void *Allocate()
	{
		void *node = current->freeList;
		if (!node)
			node = UseNextChunk_007FDCB0();
		current->freeList = *static_cast<void **>(node);
		++current->usedCount;
		return node;
	}
};
extern cNodePool_007FDCB0 DAT_00b0e33c_007FDCB0;
void *AllocateMemory_007FDCB0(unsigned int size);     // 0x005E55E0

class cIS3DModelInstance_007FDCB0    // the virtual base, vtable 0x00AA1F38 while it is constructed
{
public:
	virtual void vfn_0x00_007FDCB0() = 0; virtual void vfn_0x04_007FDCB0() = 0; virtual void vfn_0x08_007FDCB0() = 0; virtual void vfn_0x0c_007FDCB0() = 0;
	virtual void vfn_0x10_007FDCB0() = 0; virtual void vfn_0x14_007FDCB0() = 0; virtual void vfn_0x18_007FDCB0() = 0; virtual void vfn_0x1c_007FDCB0() = 0;
	virtual void vfn_0x20_007FDCB0() = 0; virtual void vfn_0x24_007FDCB0() = 0; virtual void vfn_0x28_007FDCB0() = 0; virtual void vfn_0x2c_007FDCB0() = 0;
	virtual void vfn_0x30_007FDCB0() = 0; virtual void vfn_0x34_007FDCB0() = 0; virtual void vfn_0x38_007FDCB0() = 0; virtual void vfn_0x3c_007FDCB0() = 0;
	virtual void vfn_0x40_007FDCB0() = 0; virtual void vfn_0x44_007FDCB0() = 0; virtual void vfn_0x48_007FDCB0() = 0;
};
class cS3DModelInstanceAnimated_007FDCB0 : public virtual cIS3DModelInstance_007FDCB0
{
public:
	virtual void anim_0x00_007FDCB0() = 0; virtual void anim_0x04_007FDCB0() = 0; virtual void anim_0x08_007FDCB0() = 0; virtual void anim_0x0c_007FDCB0() = 0;
	virtual void anim_0x10_007FDCB0() = 0; virtual void anim_0x14_007FDCB0() = 0; virtual void anim_0x18_007FDCB0() = 0; virtual void anim_0x1c_007FDCB0() = 0;
	virtual void anim_0x20_007FDCB0() = 0;
	virtual void SetSubRange_007FDCB0() = 0; virtual void SetFrame_007FDCB0() = 0; virtual void GetCurrentFrame_007FDCB0() = 0;
	virtual void GetFrameCount_007FDCB0() = 0; virtual void Step_007FDCB0() = 0; virtual void SetSpeed_007FDCB0() = 0;
	virtual void Advance() = 0; virtual void SetAnimMode_007FDCB0() = 0; virtual void GetModelAnimHeader_007FDCB0() = 0;
};
class cS3DModelInstanceBasic_007FDCB0 : public virtual cIS3DModelInstance_007FDCB0
{
public:
	cS3DModelInstanceBasic_007FDCB0();        // 0x00801CF0
	virtual void basic_0x00_007FDCB0();

	int field_0x08, field_0x0c;
	short field_0x10;
	int type;                        // +0x14
	bool field_0x18, field_0x19;
	float color[3];                  // +0x1c
	float opacity;                   // +0x28
};
class cS3DModelInstanceAnimatedSprite_007FDCB0 : public cS3DModelInstanceAnimated_007FDCB0, public cS3DModelInstanceBasic_007FDCB0
{
public:
	cS3DModelInstanceAnimatedSprite_007FDCB0();   // 0x007FDCB0
	virtual void vfn_0x00_007FDCB0(); virtual void vfn_0x04_007FDCB0(); virtual void vfn_0x08_007FDCB0(); virtual void vfn_0x0c_007FDCB0();
	virtual void vfn_0x10_007FDCB0(); virtual void vfn_0x14_007FDCB0(); virtual void vfn_0x18_007FDCB0(); virtual void vfn_0x1c_007FDCB0();
	virtual void vfn_0x20_007FDCB0(); virtual void vfn_0x24_007FDCB0(); virtual void vfn_0x28_007FDCB0(); virtual void vfn_0x2c_007FDCB0();
	virtual void vfn_0x30_007FDCB0(); virtual void vfn_0x34_007FDCB0(); virtual void vfn_0x38_007FDCB0(); virtual void vfn_0x3c_007FDCB0();
	virtual void vfn_0x40_007FDCB0(); virtual void vfn_0x44_007FDCB0(); virtual void vfn_0x48_007FDCB0();
	virtual void anim_0x00_007FDCB0(); virtual void anim_0x04_007FDCB0(); virtual void anim_0x08_007FDCB0(); virtual void anim_0x0c_007FDCB0();
	virtual void anim_0x10_007FDCB0(); virtual void anim_0x14_007FDCB0(); virtual void anim_0x18_007FDCB0(); virtual void anim_0x1c_007FDCB0();
	virtual void anim_0x20_007FDCB0();
	virtual void SetSubRange_007FDCB0(); virtual void SetFrame_007FDCB0(); virtual void GetCurrentFrame_007FDCB0();
	virtual void GetFrameCount_007FDCB0(); virtual void Step_007FDCB0(); virtual void SetSpeed_007FDCB0();
	virtual void Advance(); virtual void SetAnimMode_007FDCB0(); virtual void GetModelAnimHeader_007FDCB0();
	virtual void basic_0x00_007FDCB0();

private:
	int field_0x34_007FDCB0;
	cS3DTransform_007FDCB0 transform;         // +0x38
	cS3DBox3_007FDCB0 bounds;                 // +0x70
	unsigned char field_0x88_007FDCB0;
	unsigned char field_0x89_007FDCB0;
	cSC4PackedRenderState_007FDCB0 renderState;   // +0x8c
	sSpriteFrame_007FDCB0 *frame_007FDCB0;             // +0x94
	int field_0x98_007FDCB0;
	bool field_0x9c_007FDCB0;
	bool field_0x9d_007FDCB0;
	unsigned char field_0x9e_007FDCB0;
	bool field_0x9f_007FDCB0;
	float field_0xa0_007FDCB0;
	int field_0xa4_007FDCB0;
	unsigned char field_0xa8_007FDCB0;
	unsigned char field_0xa9_007FDCB0;
	bool field_0xaa_007FDCB0;
	int field_0xac_007FDCB0;
	char pad_0xb0[0xc4 - 0xb0];      // not set here
	int field_0xc4_007FDCB0;
	sPoolNode_007FDCB0 *nodes[5];             // +0xc8
	sSpriteVertex_007FDCB0 vertices[4];       // +0xdc
	cS3DVector3_007FDCB0 corners[4];          // +0x13c
};

#pragma code_seg(".text$007FDCB0")
cS3DModelInstanceAnimatedSprite_007FDCB0::cS3DModelInstanceAnimatedSprite_007FDCB0()
	: field_0x34_007FDCB0(0), field_0x88_007FDCB0(0xff), field_0x89_007FDCB0(0xff), frame_007FDCB0(0), field_0x98_007FDCB0(0), field_0x9c_007FDCB0(true), field_0x9d_007FDCB0(true),
	  field_0x9e_007FDCB0(0xff), field_0x9f_007FDCB0(false), field_0xa0_007FDCB0(0.001f), field_0xa4_007FDCB0(0), field_0xa8_007FDCB0(3), field_0xa9_007FDCB0(1), field_0xaa_007FDCB0(false),
	  field_0xac_007FDCB0(0), field_0xc4_007FDCB0(0)
{
	type = 1;
	for (int i = 0; i < 5; ++i)
	{
		sPoolNode_007FDCB0 *node = static_cast<sPoolNode_007FDCB0 *>(DAT_00b0e33c_007FDCB0.Allocate());
		node->field_0x00 = 0;
		node->field_0x04 = 0;
		nodes[i] = node;
	}
	frame_007FDCB0 = static_cast<sSpriteFrame_007FDCB0 *>(AllocateMemory_007FDCB0(sizeof(sSpriteFrame_007FDCB0)));
	memset(frame_007FDCB0, 0, sizeof(sSpriteFrame_007FDCB0));
	memset(vertices, 0, sizeof(vertices));
	for (int j = 0; j < 4; ++j)
	{
		vertices[j].alpha = 0xff;
		vertices[j].red = 0xff;
		vertices[j].green = 0xff;
		vertices[j].blue = 0xff;
	}
	renderState.Set(true, true, true, true, true, 1, false, 3, 4, 5, 4, 0.5f, 1, -1);
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
