#ifndef SC4_CSC43DRENDER_H
#define SC4_CSC43DRENDER_H

// cSC43DRender: draws the city. Bases and virtual functions: the three class tables (0x00ABAB60, 0x00ABAB50 and 0x00ABAB38) that the constructor
// (0x007C9B10) stores at +0, +4 and +8. Names and arguments of the functions: the Mac build, unless the line says otherwise; only the functions that a
// source here defines or calls are declared beside the virtual ones. Layout: the constructor and the sources of the functions. The names of the
// members are ours, after the functions that use them.
#include <stddef.h>
#include <list>
#include <vector>
#include "cIGZMessageTarget2.h"
#include "cIGZSerializable.h"
#include "cISC43DRender.h"
#include "cRZAutoRefCount.h"
#include "cRZString.h"
#include "cRZTimer.h"
#include "cS3DVector3.h"
#include "SC4Rect.h"

class cISC4RenderProperties;
class cISTETerrain;
class SC4DrawContext;
class SC4QuadGrid;
class SC4ViewUtilities;
struct SC4QuadGridElement;

// How the screen shakes, 0x28 bytes. The name is the original one (names/mac64_pairs.tsv: 0x007CACD0, 0x00588F50). Layout: 0x007C6BC0, which fills one
// in, and the list of running shakes. The names of the members are ours.
class cSC4ShakeDescription
{
public:
	float duration;
	float fadeOut;
	std::vector<float> strength;   // spread evenly over the duration
	std::vector<float> speed;      // spread evenly over the duration
	float aspect;
	int32_t type;                  // 0 random, 1 sine
};

// The depth of a place on the screen: x * place.x + y * place.y + z * place.z + offset; 0x007C2F80 fills it in. The name is ours.
struct cDepthPlane { float x, y, z, offset; };

// One model of a draw list and the key that the list is sorted by.
struct cSC4ModelSortElement
{
	void Set(SC4QuadGridElement *element, const cDepthPlane &plane);   // 0x007C2EB0, the name is ours
	cIS3DModelInstance *model;
	uint32_t depth;
};

class cSC43DRender : public cISC43DRender, public cIGZMessageTarget2, public cIGZSerializable
{
public:
	struct Color
	{
		Color(float newRed, float newGreen, float newBlue, float newAlpha) : red(newRed), green(newGreen), blue(newBlue), alpha(newAlpha) {}
		float red, green, blue, alpha;
	};
	struct ViewObjectInfo { cISC4ViewObject3D *object; uint32_t field_0x04; };
	// A box in the world, empty at first.
	struct Box
	{
		Box() { low.x = 1.0f; low.y = 1.0f; low.z = 1.0f; high.x = 0.0f; high.y = 0.0f; high.z = 0.0f; }
		cS3DVector3 low;
		cS3DVector3 high;
	};
	// A change that 0x007C9600 carries out later. The name is ours.
	struct ModelChange
	{
		struct Data { int32_t field_0x00[4]; };
		ModelChange(cIS3DModelInstance *model, char type, char, const Data *data, const Box *box);   // 0x007C2E50
		ModelChange(const ModelChange &other);   // 0x007C3AD0
		cIS3DModelInstance *model;
		char type;       // +0x04, 0 to 5
		char unknown_0x05;
		Data data;       // +0x08
		Box box;         // +0x18, where the model was before
	};
	struct DirtyRectangle { int32_t field_0x00[7]; };
	struct ScreenShake
	{
		float startTime;
		float phase;
		bool hasPosition;
		float x, z;
		cSC4ShakeDescription description;
		int32_t id;
	};

	virtual bool QueryInterface(uint32_t riid, void **ppvObj);   // 0x007C1890
	virtual uint32_t AddRef();   // 0x004F7BA0
	virtual uint32_t Release();   // 0x007C3060

	virtual bool Init();   // 0x007C6410
	virtual bool Shutdown();   // 0x007C7070
	virtual void SetMapScaleFactor(int32_t);   // 0x007C9FA0
	virtual bool SetGraphicSystem(cIGZGraphicSystem2 *);   // 0x007C5D00
	virtual bool SetGDriver(cIGZGDriver *);   // 0x007C3BE0
	virtual void *GetViewUtilities();   // 0x007C9FB0
	virtual cISC4LightingManager *GetLightingManager();   // 0x007C1910
	virtual void *GetDrawContext();   // 0x004E82A0
	virtual void GetViewportSize(uint32_t &nX, uint32_t &nZ);   // 0x007C1920
	virtual void SetViewportSize(uint32_t nX, uint32_t nZ);   // 0x007C1940
	virtual void SetSubpixelImageBias(float, float);   // 0x007C1960
	virtual cS3DCamera *GetCamera();   // 0x007C9FC0
	virtual bool SetCamera(cS3DCamera *pCamera);   // 0x007C1980
	virtual cSC4CameraControl *GetCameraControl();   // 0x007C9FD0
	virtual void SetCameraControl(cSC4CameraControl *pControl);   // 0x007C1A00
	virtual void *GetProjectionMatrixEntries();   // 0x004E13E0
	virtual void *GetViewMatrixEntities();   // 0x004E13E0
	virtual bool ForceFullRedraw();   // 0x007C7DD0
	virtual bool Draw();   // 0x007CB530
	virtual bool TakeSnapshot(cIGZBuffer **, bool);   // 0x007C2530
	virtual bool TakeSnapshot(cIGZString &, bool);   // 0x007C2570
	virtual void Set3DCameraView();   // 0x007C1A50
	virtual void Set2DCameraView();   // 0x007C1A90
	virtual void SetUICameraView();   // 0x007C1AC0
	virtual bool IsModelInserted(cIS3DModelInstance *pModel);   // 0x007CA180
	virtual bool InsertModel(cIS3DModelInstance *pModel);   // 0x007CA200
	virtual bool RemoveModel(cIS3DModelInstance *pModel);   // 0x007CA3D0
	virtual bool MoveModel(cIS3DModelInstance *pModel);   // 0x007C9220
	virtual bool ChangeModel(cIS3DModelInstance *pModel, int32_t);   // 0x007C9320
	virtual bool AddViewObject(cISC4ViewObject3D *, int32_t, uint32_t);   // 0x007C5D90
	virtual bool RemoveViewObject(cISC4ViewObject3D *);   // 0x007C5AC0
	virtual bool FindViewObject(cISC4ViewObject3D *);   // 0x007C52F0
	virtual bool SetZoom(int32_t nZoomLevel);   // 0x007C22B0
	virtual bool ZoomIn();   // 0x007C22D0
	virtual bool ZoomOut();   // 0x007C22E0
	virtual bool SetRotation(int32_t nRotation);   // 0x007C22F0
	virtual bool RotateLeft();   // 0x007C2300
	virtual bool RotateRight();   // 0x007C2310
	virtual bool SetZoomAndRotation(int32_t nZoom, int32_t nRotation);   // 0x007C2320
	virtual int32_t StartScreenShake(float fIntensity, float fDuration);   // 0x007C6BC0
	virtual int32_t StartScreenShake(const cSC4ShakeDescription &, const cS3DVector2 *);   // 0x007CACD0
	virtual void StopScreenShake(uint32_t shakeID);   // 0x007C8630
	virtual void GetShakeOffsets(float &fX, float &fZ);   // 0x007C2330
	virtual void SetViewportClearColor(const float *);   // 0x007C2350
	virtual void ClearViewport(bool);   // 0x007C3F80
	virtual void ClearViewportWithSolidColor(const float *, bool, bool);   // 0x007C3350
	virtual void DrawViewportRectangle(const cRZRect &, const float *, bool, bool);   // 0x007C3400
	virtual bool DrawTexturedViewportRectangle(const cRZRect &, uint32_t, float, bool, bool);   // 0x007C2400
	virtual bool EnableBackgroundPicture(bool bEnable);   // 0x007C25E0
	virtual cIGZBuffer *GetBackgroundPicture(bool *inWorld);   // 0x007C25F0
	virtual bool SetBackgroundPicture(cIGZBuffer *, bool);   // 0x007C2610
	virtual bool SetBackgroundPicture(uint32_t, int32_t, int32_t, bool);   // 0x007C26D0
	virtual bool EnableTransparentBackground(bool);   // 0x007C2740
	virtual bool GetBackingStoreEnabled();   // 0x007C2750
	virtual bool SetBackingStoreEnabled(bool bEnabled);   // 0x007C2760
	virtual bool BorrowRenderSystem();   // 0x007C2CD0
	virtual bool ReturnRenderSystem();   // 0x007C2CE0
	virtual bool PickTerrain(const float *, const float *, float *, bool, bool);   // 0x007C35C0
	virtual bool PickTerrain(int32_t, int32_t, float *, bool, bool);   // 0x007C5000
	virtual bool PickTerrainAlways(const float *, const float *, float *, bool);   // 0x007C7E20
	virtual bool PickTerrainAlways(int32_t, int32_t, float *, bool);   // 0x007C50F0
	virtual bool Pick(int32_t, int32_t, cISC4OccupantFilter *, cIS3DModelInstance *&);   // 0x007C2220
	virtual bool Pick(int32_t, int32_t, const float *, const float *, cISC4OccupantFilter *, cIS3DModelInstance *&);   // 0x007C6830
	virtual bool GetModelsInVolume(const cS3DBoundingBox &, cIS3DModelInstance **, uint32_t &);   // 0x005BE2E0
	virtual bool IsModelVisible(cIS3DModelInstance *, int32_t nFrustumType);   // 0x007C51D0
	virtual bool IsModelVisible(SC43DGridElement *, int32_t nFrustumType);   // 0x007C5260
	virtual bool GetViewFogEnabled();   // 0x007C2C00
	virtual bool SetViewFogEnabled(bool bEnabled);   // 0x007C2C10
	virtual bool GetLightingEnabled();   // 0x007C2C30
	virtual bool SetLightingEnabled(bool bEnabled);   // 0x007C2C40
	virtual void GetStatsString1(cIGZString &sDataOut);   // 0x007C2D50
	virtual void GetStatsString2(cIGZString &sDataOut);   // 0x007C2DB0

	virtual bool DoMessage(cIGZMessage2 *message);   // 0x007CB0B0

	virtual bool Write(cIGZOStream &stream);   // 0x007C30F0
	virtual bool Read(cIGZIStream &stream);   // 0x007C3180
	virtual uint32_t GetGZCLSID();   // 0x007C9F90

	virtual ~cSC43DRender();   // 0x007CB090

	cSC43DRender();   // 0x007C9B10
	void WorldToContainerRect(const float *low, const float *high, SC4Rect<float> &rect, int32_t view);   // 0x007C1B30
	void GetViewFrustumContainerRect(SC4Rect<float> &rect);   // 0x007C1E10, the whole viewport; the name is ours
	void GetDrawFrustumContainerRect(SC4Rect<float> &rect);   // 0x007C1EF0, the rectangle to draw again; the name is ours
	void GetVisibleContainerRect(SC4Rect<float> &rect, int32_t frustumType);   // 0x007C1FD0, the name is not certain
	void GetViewportRayContainerRect(int32_t x, int32_t y, SC4Rect<float> &rect);   // 0x007C20E0
	bool CreateBackingStore(int32_t left, int32_t top, int32_t width, int32_t height);   // 0x007C2960, the name is ours
	bool RestoreBackingStore(int32_t sourceX, int32_t sourceY, int32_t width, int32_t height, int32_t x, int32_t y);   // 0x007C2AC0, the name is not certain
	void RestoreBackingStore();   // 0x007C38D0, the name is not certain
	void UpdateGridElementObjectFlags(cIS3DModelInstance *model, SC4QuadGridElement *element);   // 0x007C2B40
	void EndScroll();   // 0x007C3230, the name is ours
	bool MoveGridElement(SC4QuadGridElement *element, cIS3DModelInstance *model);   // 0x007C3790
	void DrawPreDynamicView();   // 0x007C3E10, the name is ours
	void DrawPostDynamicView();   // 0x007C3E50, the name is ours
	void UpdateVisibleTerrainMetrics();   // 0x007C4910
	bool ModelShouldGoIntoBackingStore(const SC4QuadGridElement *element);   // 0x007C5540
	void ReadProperties();   // 0x007C5F40
	bool HasModelChanges() const { return modelChanges.begin() != modelChanges.end(); }   // expanded in 0x007CB0B0; the name is ours
	void ClearModelChangeQueue();   // 0x007C6E30, the name is not certain
	void DoFullViewUpdate(int32_t reason);   // 0x007C7310
	void DrawStaticView();   // 0x007C7370
	void DrawDynamicView();   // 0x007C7830
	void UpdateViewportRect(const SC4Rect<int32_t> &rect);   // 0x007C94C0
	void AddDirtyBox(int32_t kind, const cS3DVector3 &low, const cS3DVector3 &high, cIS3DModelInstance *model, int32_t flags);   // 0x007C95B0, the name is ours
	void ProcessModelChangeQueue();   // 0x007C9600
	void DoTranslatedViewUpdate(int32_t x, int32_t y);   // 0x007CA4D0
	void DoViewZoomChange3(int32_t fromX, int32_t fromY, int32_t toX, int32_t toY);   // 0x007CAA60
	void DoViewRotationChange2(int32_t fromX, int32_t fromY, int32_t toX, int32_t toY);   // 0x007CAB30, the name is not certain

	bool flag_0x0C;                                      // +0xC
	cIGZUnknown *field_0x10;                             // +0x10
	cIGZUnknown *field_0x14;                             // +0x14, the interface 0x73283C of graphicSystem (0x007C5D00)
	cIGZGraphicSystem2 *graphicSystem;                   // +0x18
	cRZString field_0x1C;                                // +0x1C
	cRZString field_0x30;                                // +0x30
	cRZAutoRefCount<cIGZUnknown> field_0x44;             // +0x44
	cRZAutoRefCount<cISC4RenderProperties> renderProperties; // +0x48, the object at 0x00B43CC4 (0x007C6410)
	bool renderSystemLent;                               // +0x4C, cleared by 0x007C2CE0
	bool backgroundEnabled;                              // +0x4D, set by 0x007C25E0
	cIGZBuffer *backgroundPicture;                       // +0x50
	uint32_t backgroundTexture;                          // +0x54
	int32_t backgroundWidth;                             // +0x58
	int32_t backgroundHeight;                            // +0x5C
	bool backgroundInWorld;                              // +0x60, laid on the ground, else on the screen (0x007C3F80)
	bool flag_0x61;                                      // +0x61
	bool flag_0x62;                                      // +0x62
	bool flag_0x63;                                      // +0x63
	bool flag_0x64;                                      // +0x64
	bool backingStoreValid;                              // +0x65
	int32_t viewportWidth;                               // +0x68
	int32_t viewportHeight;                              // +0x6C
	int32_t drawCorners[4];                              // +0x70, the part of the viewport to draw: left, top, right, bottom
	float subpixelImageBiasX;                            // +0x80
	float subpixelImageBiasY;                            // +0x84
	cS3DCamera *camera;                                  // +0x88
	cSC4CameraControl *cameraControl;                    // +0x8C
	uint32_t field_0x90;                                 // +0x90
	uint32_t field_0x94;                                 // +0x94
	int32_t field_0x98[16];                              // +0x98
	cS3DCamera *camera_0xD8;                             // +0xD8
	int32_t currentView;                                 // +0xDC, 1 Set2DCameraView, 2 Set3DCameraView, 3 SetUICameraView (0x007C2CE0)
	int32_t field_0xE0;                                  // +0xE0
	int32_t field_0xE4;                                  // +0xE4
	bool lightingEnabled;                                // +0xE8
	bool viewFogEnabled;                                 // +0xE9
	Color fogColor;                                      // +0xEC
	float fogDensity;                                    // +0xFC
	float fogStart;                                      // +0x100
	float fogEnd;                                        // +0x104
	bool updating;                                       // +0x108
	bool flag_0x109;                                     // +0x109
	float cityWidth;                                     // +0x10C
	float cityDepth;                                     // +0x110
	SC4ViewUtilities *viewUtilities;                     // +0x114
	cISC4LightingManager *lightingManager;               // +0x118
	SC4DrawContext *drawContext;                         // +0x11C
	SC4QuadGrid *quadGrid;                               // +0x120
	float gridSize;                                      // +0x124, set by 0x007C2390
	std::vector<SC4QuadGridElement *> overlayElements;   // +0x128, the ones with kOverlay (0x007C7830); 0x007C6830 collects its candidates here
	std::vector<cSC4ModelSortElement> drawLists[3];      // +0x134, 0x007C7830 draws them in this order, only the first sorted front to back; 0x007C7370 uses the first two in turn
	int32_t field_0x158;                                 // +0x158
	int32_t field_0x15C;                                 // +0x15C
	bool viewRectValid;                                  // +0x160
	SC4Rect<float> viewRect;                             // +0x164
	bool drawRectValid;                                  // +0x174
	SC4Rect<float> drawRect;                             // +0x178
	std::list<ViewObjectInfo> viewObjects_0x188;         // +0x188, kind 3 (0x007C5D90)
	std::list<ViewObjectInfo> viewObjects_0x18C;         // +0x18C, kind 5
	std::list<ViewObjectInfo> viewObjects_0x190;         // +0x190, kind 0
	std::list<ViewObjectInfo> viewObjects_0x194;         // +0x194, kind 2
	cISC4ViewObject3D *terrainView;                      // +0x198, the view object of the terrain, compared first in 0x007C52F0
	cISTETerrain *terrain;                               // +0x19C
	bool flag_0x1A0;                                     // +0x1A0
	uint32_t clearBits;                                  // +0x1A4
	Color clearColor;                                    // +0x1A8
	float clearDepth;                                    // +0x1B8
	bool flag_0x1BC;                                     // +0x1BC
	int32_t field_0x1C0;                                 // +0x1C0
	std::vector<ModelChange> modelChanges;               // +0x1C4
	bool processingModelChanges;                         // +0x1D0
	std::list<DirtyRectangle> dirtyRectangles;           // +0x1D4
	int32_t field_0x1D8;                                 // +0x1D8
	bool flag_0x1DC;                                     // +0x1DC
	int32_t field_0x1E0;                                 // +0x1E0
	int32_t field_0x1E4;                                 // +0x1E4
	int32_t field_0x1E8;                                 // +0x1E8
	int32_t field_0x1EC;                                 // +0x1EC
	int32_t field_0x1F0;                                 // +0x1F0
	int32_t field_0x1F4;                                 // +0x1F4
	char unknown_0x1F8[4];                               // +0x1F8
	bool flag_0x1FC;                                     // +0x1FC
	bool flag_0x1FD;                                     // +0x1FD
	SC4Rect<int32_t> unchangedArea;                      // +0x200
	int32_t field_0x210;                                 // +0x210
	char unknown_0x214[4];                               // +0x214
	cRZTimer frameTimer;                                 // +0x218
	int32_t field_0x230;                                 // +0x230
	std::list<ScreenShake> shakes;                       // +0x234
	int32_t shakeCount;                                  // +0x238
	char unknown_0x23C[4];                               // +0x23C
	cRZTimer shakeTimer;                                 // +0x240
	int32_t shakeOffsetX;                                // +0x258
	int32_t shakeOffsetY;                                // +0x25C
	float lastShakeTime;                                 // +0x260
	int32_t field_0x264;                                 // +0x264
	float originX[4];                                    // +0x268, one for each rotation (0x007C1B30)
	float originY[4];                                    // +0x278
	int32_t field_0x288;                                 // +0x288
	int32_t field_0x28C;                                 // +0x28C
	int32_t field_0x290;                                 // +0x290
	int32_t field_0x294;                                 // +0x294
	int32_t field_0x298;                                 // +0x298
	int32_t field_0x29C;                                 // +0x29C
	int32_t field_0x2A0;                                 // +0x2A0
	uint32_t field_0x2A4;                                // +0x2A4, QGT, the first counter that GetStatsString2 shows; the letters are those of its text
	uint32_t field_0x2A8;                                // +0x2A8, MST
	int32_t field_0x2AC;                                 // +0x2AC
	uint32_t field_0x2B0;                                // +0x2B0, MTC, not set by the constructor
	uint32_t field_0x2B4;                                // +0x2B4, MC1
	uint32_t field_0x2B8;                                // +0x2B8, MDC
	int32_t field_0x2BC;                                 // +0x2BC
	uint32_t field_0x2C0;                                // +0x2C0, AIT
	uint32_t field_0x2C4;                                // +0x2C4, AMT
	uint32_t field_0x2C8;                                // +0x2C8, ART
	uint32_t field_0x2CC;                                // +0x2CC, TPT
	uint32_t field_0x2D0;                                // +0x2D0, MPT
	int32_t field_0x2D4;                                 // +0x2D4
	int32_t field_0x2D8;                                 // +0x2D8
	int32_t field_0x2DC;                                 // +0x2DC
	int32_t field_0x2E0;                                 // +0x2E0
};

struct cSC43DRenderLayout
{
	typedef char AtFlag_0x0C[offsetof(cSC43DRender, flag_0x0C) == 0xC ? 1 : -1];
	typedef char AtGraphicSystem[offsetof(cSC43DRender, graphicSystem) == 0x18 ? 1 : -1];
	typedef char AtRenderProperties[offsetof(cSC43DRender, renderProperties) == 0x48 ? 1 : -1];
	typedef char AtBackgroundPicture[offsetof(cSC43DRender, backgroundPicture) == 0x50 ? 1 : -1];
	typedef char AtViewportWidth[offsetof(cSC43DRender, viewportWidth) == 0x68 ? 1 : -1];
	typedef char AtCamera[offsetof(cSC43DRender, camera) == 0x88 ? 1 : -1];
	typedef char AtCurrentView[offsetof(cSC43DRender, currentView) == 0xDC ? 1 : -1];
	typedef char AtFogColor[offsetof(cSC43DRender, fogColor) == 0xEC ? 1 : -1];
	typedef char AtViewUtilities[offsetof(cSC43DRender, viewUtilities) == 0x114 ? 1 : -1];
	typedef char AtOverlayElements[offsetof(cSC43DRender, overlayElements) == 0x128 ? 1 : -1];
	typedef char AtDrawLists[offsetof(cSC43DRender, drawLists) == 0x134 ? 1 : -1];
	typedef char AtViewRect[offsetof(cSC43DRender, viewRect) == 0x164 ? 1 : -1];
	typedef char AtDrawRect[offsetof(cSC43DRender, drawRect) == 0x178 ? 1 : -1];
	typedef char AtTerrainView[offsetof(cSC43DRender, terrainView) == 0x198 ? 1 : -1];
	typedef char AtClearColor[offsetof(cSC43DRender, clearColor) == 0x1A8 ? 1 : -1];
	typedef char AtModelChanges[offsetof(cSC43DRender, modelChanges) == 0x1C4 ? 1 : -1];
	typedef char AtUnchangedArea[offsetof(cSC43DRender, unchangedArea) == 0x200 ? 1 : -1];
	typedef char AtFrameTimer[offsetof(cSC43DRender, frameTimer) == 0x218 ? 1 : -1];
	typedef char AtShakes[offsetof(cSC43DRender, shakes) == 0x234 ? 1 : -1];
	typedef char AtShakeTimer[offsetof(cSC43DRender, shakeTimer) == 0x240 ? 1 : -1];
	typedef char AtOriginX[offsetof(cSC43DRender, originX) == 0x268 ? 1 : -1];
};

#endif
