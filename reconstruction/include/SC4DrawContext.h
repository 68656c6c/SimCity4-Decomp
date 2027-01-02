#ifndef SC4DRAWCONTEXT_H
#define SC4DRAWCONTEXT_H

// The game's drawing state on top of the graphics driver. It remembers what is set and passes on only what changes.
//
// Layout: the constructor (007D5F10) writes the members up to 0x1fc, and 007C9B10 allocates 0x200 bytes. Only members that
// a method reads under the meaning given here have a name. viewUtilities, terrain and terrainView are named after what other
// classes read from them or store in them (see their lines). Names of members are ours.
// Method names: the Mac builds have a method of each name (`sc4 names evidence show <address>`), except GetLighting. That name
// is our own: it returns the flag that SetLighting compares with.

#include <vector>

class cIGZGDriver;
class cISTETerrain;
class cISTETerrainView;
class SC4ViewUtilities;
struct cGDCombiner;
struct cS3DMatrix4;
struct cS3DTransform;
struct cS3DVector3;
struct cS3DVector4;
struct cColor4;

// Depth, blend, alpha and texture environment states in two words. SetRenderState applies the states that differ.
struct cSC4PackedRenderState
{
	cSC4PackedRenderState() : flags(0), mask(0) {}
	// 0x007D2B50, name and types of the arguments from the Mac build
	void PackRenderState(bool, bool, bool, bool, bool, int, bool, int, int, int, int, float, int, int);

	unsigned int flags;
	unsigned int mask;                                                           // which bits of flags count (007D6320)
};

class SC4DrawContext
{
public:
	SC4DrawContext();                                                            // 0x007D5F10
	~SC4DrawContext();                                                           // 0x007D5BB0

	// single states
	void EnableColorMaskFlag(bool enable);                                       // 0x007D2760
	void EnableDepthTestFlag(bool enable);                                       // 0x007D27B0
	void EnableDepthMaskFlag(bool enable);                                       // 0x007D2800
	void EnableCullFaceFlag(bool enable);                                        // 0x007D2850
	void EnableAlphaTestFlag(bool enable);                                       // 0x007D3E90
	void EnableTextureStateFlag(bool enable, int stage);                         // 0x007D3EF0
	void EnableBlendStateFlag(bool enable);                                      // 0x007D4010
	void SetDepthFunc(int function);                                             // 0x007D28A0
	void SetBlendFunc(int source, int destination);                              // 0x007D28F0
	void SetAlphaFunc(int function, float reference);                            // 0x007D2F50
	void SetDepthOffset(int offset);                                             // 0x007D4480
	bool GetLighting();                                                          // 0x007D2A10
	void SetLighting(bool enable);                                               // 0x007D30D0
	void SetFog(bool enable, const float *color, float start, float end);        // 0x007D32D0

	// color
	void SetTransparency(float alpha);                                           // 0x007D2A20
	void ResetTransparency();                                                    // 0x007D2A30
	void SetShade(const cColor4 *shade);                                         // 0x007D3140
	void SetSelfLitShade(const cS3DVector3 *shade);                              // 0x007D31B0
	void ResetShade();                                                           // 0x007D3290

	// textures
	void SetTexture(int texture, int stage);                                     // 0x007D4070
	void SetTexEnvMode(int mode, int stage);                                     // 0x007D40B0
	void SetTexCoord(int source, int stage);                                     // 0x007D4180
	void SetTexWrapModes(int u, int v, int stage);                               // 0x007D41E0
	void SetTexFiltering(int minFilter, int magFilter, int stage);               // 0x007D4280
	void SetTexTransform4(const cS3DMatrix4 &transform, int stage);              // 0x007D4340
	void ClearTexTransform(int stage);                                           // 0x007D4420
	void SetTexCombiner(const cGDCombiner &combiner, int stage);                 // 0x007D3030
	void SetTexColor(const cS3DVector4 &color);                                  // 0x007D30B0

	// transforms
	void SetModelViewTransformChanged();                                         // 0x007D2750
	void ResetModelViewTransform();                                              // 0x007D2D20
	void SetModelTransform(const cS3DTransform &transform);                      // 0x007D3400
	void SetModelTransform(const cS3DMatrix4 *transform);                        // 0x007D4B80

	// whole states
	void SetRenderState(const cSC4PackedRenderState &state);                     // 0x007D4530
	void SetDefaultRenderState();                                                // 0x007D5200
	void SetDefaultRenderStateUnilaterally();                                    // 0x007D5230

	// drawing
	void SetVertexBuffer(int format, int count, const void *vertices);           // 0x007D2970
	void SetIndexBuffer(int count, const unsigned short *indices);               // 0x007D2980
	void DrawPrims(int type, int format, unsigned int count, const void *vertices); // 0x007D2990
	void DrawPrims(int type, int first, int count);                              // 0x007FC2D0
	void DrawPrimsIndexed(int type, int first, int count);                       // 0x007D29C0
	void DrawPrimsIndexed(int type, int count, const unsigned short *indices);   // 0x007D29F0

	int field_0x00;
	unsigned int pass;                                                           // +0x04, of the occupants (007C2EB0)
	char pad_0x08[0x14 - 0x08];
	int zoom;                                                                    // +0x14
	int rotation;                                                                // +0x18
	char pad_0x1c[0x20 - 0x1c];
	int field_0x20;
	SC4ViewUtilities *viewUtilities;                                             // +0x24, 0x00756750 calls its GetVisibleEdges() (0x007F7750)
	char pad_0x28[0x30 - 0x28];
	cIGZGDriver *driver;                                                         // +0x30
	char pad_0x34[0x38 - 0x34];
	void *field_0x38;                                                            // 0x0075BFD0 finds the settings of the view through it
	char pad_0x3c[0x48 - 0x3c];
	cISTETerrain *terrain;                                                       // +0x48, set by 0x007CB0B0 like the next
	cISTETerrainView *terrainView;                                               // +0x4c
	int field_0x50;
	std::vector<cS3DVector4> highlightColors;                                    // +0x54, set by 0x007D4F80, 0x0064C800 takes the color of a highlighted occupant from it
	char pad_0x60[0xbc - 0x60];
	int depthOffset;                                                             // +0xbc
	char pad_0xc0[0x200 - 0xc0];
};

#endif
